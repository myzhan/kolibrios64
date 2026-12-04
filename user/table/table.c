#include "table.h"

enum { WIDTH = 718, HEIGHT = 490, HEADER = 30, BAR = 446, GRID_RIGHT = 701 };
enum { KEY = 1, POINTER = 2, SCROLL = 8, CLOSE = 16 };
enum { NORMAL, EDIT_CELL, EDIT_PATH, CONFIRM };
enum { NO_ACTION, LOAD, SAVE, CLEAR, EXIT };
enum { DRAG_NONE, DRAG_SELECT, DRAG_WIDTH, DRAG_HEIGHT, DRAG_FILL };
enum { WHITE = 0xffffff, GRID = 0xa0a0a0, PAPER = 0xe9e7e3, ACTIVE = 0xe0e0ff,
       HEADER_ACTIVE = 0xc4c5ba, INK = 0, ACCENT = 0x304f86 };

U32 frame[WIDTH * HEIGHT];
extern unsigned char *glyphs(void);
extern int key_event(void);
extern int click_event(void);
extern unsigned long table_pointer(void);
extern int table_modifiers(void);
extern unsigned long clock_ticks(void);
extern void present(int width, int height);

static unsigned current_row, current_col, anchor_row, anchor_col, top_row, left_col;
static unsigned clip_rows, clip_cols, clip_origin_row, clip_origin_col;
static unsigned row_edge[SIDE+1], col_edge[SIDE+1], visible_rows, visible_cols;
static unsigned mode, action, cursor, edit_length, edit_selected;
static unsigned drag, drag_index, drag_origin, drag_size, fill_row, fill_col;
static int dirty, show_formulas, finished;
static int last_hit;
static unsigned long last_tick;
static char path[PATH_BYTES], edit[CELL_BYTES];
static const char *message;

static void box(int x, int y, int width, int height, U32 color) {
    if (x < 0 || y < 0 || x >= WIDTH || y >= HEIGHT) return;
    if (width > WIDTH - x) width = WIDTH - x;
    if (height > HEIGHT - y) height = HEIGHT - y;
    for (int dy=0;dy<height;++dy)
        for (int dx=0;dx<width;++dx) frame[(y+dy)*WIDTH+x+dx]=color;
}

static void text(int x, int y, int right, int bottom, const char *s) {
    const unsigned char *font = glyphs();
    for (; *s && x+7<right; ++s, x+=8) {
        const unsigned char *glyph = font + (unsigned char)*s * 16;
        for (int row=0;row<16 && y+row<bottom;++row)
            for (int bit=0;bit<8;++bit)
                if (glyph[row] & (1<<bit)) frame[(y+row)*WIDTH+x+bit] = INK;
    }
}

static void fill_edges(const unsigned short *sizes, unsigned first, unsigned origin,
                       unsigned limit, unsigned *edges, unsigned *count) {
    unsigned n = 0;
    edges[0] = origin;
    while (first+n<SIDE && edges[n]<limit) {
        edges[n+1]=smaller(edges[n]+sizes[first+n],limit);
        ++n;
    }
    *count=n;
}

static unsigned scroll_to(const unsigned short *sizes, unsigned first, unsigned target, unsigned area) {
    if (target<first) return target;
    unsigned used = 0;
    for (unsigned i=first;i<=target;++i) used+=sizes[i];
    while (used>area && first<target) used-=sizes[first++];
    return first;
}

static void follow_selection(void) {
    left_col=scroll_to(storage->sheet.width,left_col,current_col,GRID_RIGHT-HEADER);
    top_row=scroll_to(storage->sheet.height,top_row,current_row,BAR-42);
}

static void button(int x, const char *name) {
    box(x,BAR+6,50,23,GRID);
    box(x+1,BAR+7,48,21,PAPER);
    int width=8*(int)length(name);
    text(x+(50-width)/2,BAR+10,x+50,BAR+29,name);
}

static void draw(void) {
    Sheet *sheet=&storage->sheet;
    fill_edges(sheet->width,left_col,HEADER,GRID_RIGHT,col_edge,&visible_cols);
    fill_edges(sheet->height,top_row,21,BAR-16,row_edge,&visible_rows);
    box(0,0,WIDTH,HEIGHT,PAPER);
    box(0,0,GRID_RIGHT,BAR-16,GRID);
    box(1,1,HEADER-2,19,PAPER);
    unsigned min_row=smaller(current_row,anchor_row), max_row=greater(current_row,anchor_row);
    unsigned min_col=smaller(current_col,anchor_col), max_col=greater(current_col,anchor_col);
    if (drag==DRAG_FILL) {
        min_row=smaller(current_row,fill_row); max_row=greater(current_row,fill_row);
        min_col=smaller(current_col,fill_col); max_col=greater(current_col,fill_col);
    }
    char label[12];
    for (unsigned c=0;c<visible_cols;++c) {
        unsigned col=left_col+c;
        int x=col_edge[c], w=col_edge[c+1]-x;
        box(x,0,w-1,20,col>=min_col && col<=max_col ? HEADER_ACTIVE : PAPER);
        int bytes=column_text(label,col);
        text(x+greater(2,(w-bytes*8)/2),2,x+w-1,21,label);
    }
    for (unsigned r=0;r<visible_rows;++r) {
        unsigned row=top_row+r;
        int y=row_edge[r], h=row_edge[r+1]-y;
        int bytes=uint_text(label,row+1);
        box(0,y,HEADER-1,h-1,row>=min_row && row<=max_row ? HEADER_ACTIVE : PAPER);
        text(greater(2,(HEADER-bytes*8)/2),y+2,HEADER-1,y+h-1,label);
        for (unsigned c=0;c<visible_cols;++c) {
            unsigned col=left_col+c;
            int x=col_edge[c], w=col_edge[c+1]-x;
            int selected=row>=min_row && row<=max_row && col>=min_col && col<=max_col;
            box(x,y,w-1,h-1,selected ? ACTIVE : WHITE);
            if (row==current_row && col==current_col && w>3 && h>3) {
                box(x,y,w-1,1,ACCENT); box(x,y,1,h-1,ACCENT);
                box(x+w-2,y,1,h-1,ACCENT); box(x,y+h-2,w-1,1,ACCENT);
                if (current_row==anchor_row && current_col==anchor_col && w>=6 && h>=6)
                    box(x+w-5,y+h-5,4,4,ACCENT);
            }
            char number[32];
            const char *value=show_formulas ? sheet->cell[row][col].text :
                                              formatted_cell(sheet,row,col,number);
            text(x+4,y+2,x+w-2,y+h-1,value);
        }
    }
    box(GRID_RIGHT+3,21,10,BAR-37,WHITE);
    box(GRID_RIGHT+3,21+top_row*(BAR-50)/SIDE,10,12,HEADER_ACTIVE);
    box(HEADER,BAR-13,GRID_RIGHT-HEADER,10,WHITE);
    box(HEADER+left_col*(GRID_RIGHT-HEADER-12)/SIDE,BAR-13,12,10,HEADER_ACTIVE);
    text(5,BAR+9,82,HEIGHT,"Filename:");
    box(80,BAR+6,464,23,WHITE);
    text(84,BAR+9,542,HEIGHT,path);
    button(550,"Save"); button(605,"Load"); button(660,"New");

    if (mode==EDIT_CELL || mode==EDIT_PATH) {
        unsigned start=cursor>74 ? cursor-74 : 0;
        box(3,BAR-39,WIDTH-7,25,ACCENT);
        box(4,BAR-38,WIDTH-9,23,WHITE);
        text(8,BAR-36,106,BAR-15,mode==EDIT_CELL ? "Cell:" : "Filename:");
        if (edit_selected) box(111,BAR-37,smaller(592,(edit_length-start)*8),18,ACTIVE);
        text(111,BAR-36,WIDTH-6,BAR-15,edit+start);
        box(111+(cursor-start)*8,BAR-20,7,1,ACCENT);
    } else if (mode==CONFIRM) {
        box(130,196,458,66,ACCENT);
        box(132,198,454,62,PAPER);
        text(140,207,585,250,"Discard unsaved changes?");
        text(140,231,585,255,"Enter Discard     Esc Cancel");
    } else if (message) text(5,BAR+29,WIDTH-8,HEIGHT,message);
    present(WIDTH,HEIGHT);
}

static void refresh(void) {
    dirty=1;
    message=0;
    recalculate(&storage->sheet);
}

static void select_cell(int row,int col,int extend) {
    current_row=smaller(greater(0,row),SIDE-1);
    current_col=smaller(greater(0,col),SIDE-1);
    if (!extend) { anchor_row=current_row; anchor_col=current_col; }
    follow_selection();
}

static void reset_view(void) {
    top_row=left_col=0;
    select_cell(0,0,0);
    dirty=0;
    last_hit=-1;
}

static void perform(unsigned request) {
    if (request==EXIT) { finished=1; return; }
    if (request==CLEAR) {
        empty_sheet(&storage->sheet);
        reset_view();
        message="New table.";
    } else if (request==LOAD) {
        if (load_sheet(path)) { reset_view(); message="File loaded."; }
        else message="Could not load the table.";
    } else if (request==SAVE) {
        if (save_sheet(path)) {
            if (!csv_name(path)) dirty=0;
            message=csv_name(path) ? "CSV exported." : "File saved.";
        } else message="Could not save the table.";
    }
}

static void request(unsigned operation) {
    if (dirty && (operation==EXIT || operation==LOAD || operation==CLEAR)) {
        mode=CONFIRM; action=operation;
    } else perform(operation);
}

static void begin_edit(unsigned kind,unsigned request,const char *value) {
    mode=kind; action=request;
    copy_string(edit,value,kind==EDIT_PATH ? PATH_BYTES : CELL_BYTES);
    cursor=edit_length=length(edit);
    edit_selected=0;
}

static void set_path(const char *value) {
    int absolute=value[0]=='/' || (digit(value[0]) && value[1]==':' && value[2]=='/');
    unsigned prefix=!absolute && *value;
    if (prefix) path[0]='/';
    copy_string(path+prefix,value,PATH_BYTES-prefix);
}

static void editor_key(unsigned scan,unsigned ch,int ctrl) {
    if (scan==1) { mode=NORMAL; return; }
    if (scan==0x1c) {
        unsigned previous=mode;
        mode=NORMAL;
        if (previous==EDIT_PATH) {
            if (edit[0]) set_path(edit);
            if (action) request(action);
        } else {
            copy_string(storage->sheet.cell[current_row][current_col].text,edit,CELL_BYTES);
            refresh();
        }
        return;
    }
    if (ctrl) {
        if (scan==0x1e) { edit_selected=1; cursor=edit_length; }
        return;
    }
    if (edit_selected) {
        edit_selected=0;
        if (scan==0x0e || scan==0x153 || (ch>=32 && ch!=127)) {
            edit[0]=0; cursor=edit_length=0;
        }
    }
    if (scan==0x147) cursor=0;
    else if (scan==0x14f) cursor=edit_length;
    else if (scan==0x14b && cursor) --cursor;
    else if (scan==0x14d && cursor<edit_length) ++cursor;
    else if ((scan==0x0e && cursor) || (scan==0x153 && cursor<edit_length)) {
        if (scan==0x0e) --cursor;
        for (unsigned i=cursor;i<edit_length;++i) edit[i]=edit[i+1];
        --edit_length;
    } else if (ch>=32 && ch!=127 && edit_length+1u<(mode==EDIT_PATH ? PATH_BYTES : CELL_BYTES)) {
        for (unsigned i=edit_length+1;i>cursor;--i) edit[i]=edit[i-1];
        edit[cursor++]=ch;
        ++edit_length;
    }
}

static void copy_cells(int cutting) {
    unsigned top=smaller(anchor_row,current_row), left=smaller(anchor_col,current_col);
    clip_rows=greater(anchor_row,current_row)-top+1;
    clip_cols=greater(anchor_col,current_col)-left+1;
    for (unsigned r=0;r<clip_rows;++r)
        for (unsigned c=0;c<clip_cols;++c) {
            char *source=storage->sheet.cell[top+r][left+c].text;
            copy_string(storage->clipboard[r][c],source,CELL_BYTES);
            if (cutting) source[0]=0;
        }
    clip_origin_row=top;
    clip_origin_col=left;
    if (cutting) refresh();
}

static void paste_cells(void) {
    if (!clip_rows || !clip_cols) return;
    unsigned top=smaller(anchor_row,current_row), left=smaller(anchor_col,current_col);
    if (top+clip_rows>SIDE || left+clip_cols>SIDE) { message="Selection does not fit."; return; }
    for (unsigned r=0;r<clip_rows;++r)
        for (unsigned c=0;c<clip_cols;++c) {
            if (!translated(storage->incoming.cell[r][c].text,storage->clipboard[r][c],
                            (int)left-(int)clip_origin_col,(int)top-(int)clip_origin_row)) {
                message="A pasted formula would leave the table.";
                return;
            }
        }
    for (unsigned r=0;r<clip_rows;++r)
        for (unsigned c=0;c<clip_cols;++c)
            copy_string(storage->sheet.cell[top+r][left+c].text,storage->incoming.cell[r][c].text,CELL_BYTES);
    refresh();
}

static void fill_cells(void) {
    if (fill_row==current_row && fill_col==current_col) return;
    unsigned first_row=smaller(fill_row,current_row), end_row=greater(fill_row,current_row);
    unsigned first_col=smaller(fill_col,current_col), end_col=greater(fill_col,current_col);
    Sheet *sheet=&storage->sheet;
    const char *source=sheet->cell[current_row][current_col].text;
    for (unsigned r=first_row;r<=end_row;++r)
        for (unsigned c=first_col;c<=end_col;++c)
            if (!translated(storage->incoming.cell[r][c].text,source,(int)c-(int)current_col,
                            (int)r-(int)current_row)) {
                message="A filled formula would leave the table.";
                return;
            }
    for (unsigned r=first_row;r<=end_row;++r)
        for (unsigned c=first_col;c<=end_col;++c)
            copy_string(sheet->cell[r][c].text,storage->incoming.cell[r][c].text,CELL_BYTES);
    anchor_row=current_row; anchor_col=current_col;
    select_cell(fill_row,fill_col,1);
    refresh();
}

static void keyboard(unsigned key,int modifiers) {
    unsigned scan=key>>8, ch=key&255;
    if (!scan || (scan&0x80)) return;
    if (mode==CONFIRM) {
        if (scan==1) mode=NORMAL;
        else if (scan==0x1c) { mode=NORMAL; perform(action); }
        return;
    }
    if (mode!=NORMAL) { editor_key(scan,ch,modifiers&4); return; }
    int shift=modifiers&3, ctrl=modifiers&4;
    int row=current_row,col=current_col;
    if (ctrl) {
        switch (scan) {
        case 0x1e: anchor_row=anchor_col=0; current_row=current_col=SIDE-1; return;
        case 0x2e: copy_cells(0); return;
        case 0x2d: copy_cells(1); return;
        case 0x2f: paste_cells(); return;
        case 0x21: show_formulas=!show_formulas; return;
        case 0x18: begin_edit(EDIT_PATH,LOAD,path); return;
        case 0x1f: begin_edit(EDIT_PATH,SAVE,path); return;
        case 0x31: request(CLEAR); return;
        }
    }
    switch (scan) {
    case 1: request(EXIT); return;
    case 0x3c: case 0x1c: begin_edit(EDIT_CELL,0,storage->sheet.cell[row][col].text); return;
    case 0x3d: begin_edit(EDIT_PATH,LOAD,path); return;
    case 0x3e: begin_edit(EDIT_PATH,SAVE,path); return;
    case 0x3f: return;
    case 0x148: --row; break;
    case 0x150: ++row; break;
    case 0x14b: --col; break;
    case 0x14d: case 0x0f: col+=scan==0x0f && shift ? -1 : 1; break;
    case 0x147: col=0; if (ctrl) row=0; break;
    case 0x14f: col=SIDE-1; if (ctrl) row=SIDE-1; break;
    case 0x149: row-=greater(1,visible_rows-1); break;
    case 0x151: row+=greater(1,visible_rows-1); break;
    case 0x153:
        for (unsigned r=smaller(anchor_row,row);r<=(unsigned)greater(anchor_row,row);++r)
            for (unsigned c=smaller(anchor_col,col);c<=(unsigned)greater(anchor_col,col);++c)
                storage->sheet.cell[r][c].text[0]=0;
        refresh(); return;
    default:
        if (!ctrl && ch>=32 && ch!=127) {
            char first[2]={(char)ch,0};
            begin_edit(EDIT_CELL,0,first);
        }
        return;
    }
    select_cell(row,col,shift && scan!=0x0f);
}

static int hit_index(const unsigned *edges,unsigned count,unsigned position) {
    for (unsigned i=0;i<count;++i)
        if (position>=edges[i] && position<edges[i+1]) return i;
    return -1;
}

static int divider(const unsigned *edges,unsigned count,unsigned position,unsigned limit) {
    for (unsigned i=1;i<=count;++i) {
        unsigned x=edges[i];
        if (x<limit && x>=position && x-position<=3) return i-1;
    }
    return -1;
}

static void click(unsigned xy) {
    if (mode!=NORMAL) return;
    unsigned x=xy&0xffff,y=xy>>16;
    if (y>=BAR+6 && y<BAR+30) {
        if (x>=550 && x<600) request(SAVE);
        else if (x>=605 && x<655) request(LOAD);
        else if (x>=660 && x<710) request(CLEAR);
        else if (x>=80 && x<544) begin_edit(EDIT_PATH,NO_ACTION,path);
        return;
    }
    int row=hit_index(row_edge,visible_rows,y),col=hit_index(col_edge,visible_cols,x);
    if (y<21) {
        int boundary=divider(col_edge,visible_cols,x,GRID_RIGHT);
        if (boundary>=0) {
            drag=DRAG_WIDTH; drag_origin=x; drag_index=left_col+boundary;
            drag_size=storage->sheet.width[drag_index]; return;
        }
    } else if (x<HEADER) {
        int boundary=divider(row_edge,visible_rows,y,BAR-16);
        if (boundary>=0) {
            drag=DRAG_HEIGHT; drag_origin=y; drag_index=top_row+boundary;
            drag_size=storage->sheet.height[drag_index]; return;
        }
    }
    if (x>=GRID_RIGHT && y>=21 && y<BAR-16) {
        top_row=smaller(SIDE-1,(y-21)*SIDE/(BAR-37)); return;
    }
    if (y>=BAR-16 && y<BAR && x>=HEADER && x<GRID_RIGHT) {
        left_col=smaller(SIDE-1,(x-HEADER)*SIDE/(GRID_RIGHT-HEADER)); return;
    }
    if (row<0 || col<0) {
        if (x<HEADER && y<21) keyboard((0x1e<<8),4);
        else if (row>=0 && x<HEADER) {
            current_row=anchor_row=top_row+row; current_col=SIDE-1; anchor_col=0;
        } else if (col>=0 && y<21) {
            current_col=anchor_col=left_col+col; current_row=SIDE-1; anchor_row=0;
        }
        return;
    }
    if (top_row+row==current_row && left_col+col==current_col &&
        current_row==anchor_row && current_col==anchor_col &&
        x+5>=col_edge[col+1] && y+5>=row_edge[row+1]) {
        drag=DRAG_FILL; fill_row=current_row; fill_col=current_col; return;
    }
    select_cell(top_row+row,left_col+col,table_modifiers()&3);
    int hit=current_row*SIDE+current_col;
    unsigned long tick=clock_ticks();
    if (hit==last_hit && tick-last_tick<=40)
        begin_edit(EDIT_CELL,0,storage->sheet.cell[current_row][current_col].text);
    else drag=DRAG_SELECT;
    last_hit=hit; last_tick=tick;
}

static int track_drag(void) {
    unsigned long data=table_pointer();
    if (!(data >> 32 & 1)) {
        if (drag==DRAG_FILL) fill_cells();
        drag=DRAG_NONE;
        return 1;
    }
    unsigned x=data&0xffff,y=(data>>16)&0xffff;
    if (drag==DRAG_WIDTH || drag==DRAG_HEIGHT) {
        unsigned position=drag==DRAG_WIDTH ? x : y;
        unsigned limit=drag==DRAG_WIDTH ? (GRID_RIGHT-HEADER)/2 : (BAR-37)/2;
        unsigned size=smaller(limit,greater(15,(int)drag_size+(int)position-(int)drag_origin));
        unsigned short *sizes=drag==DRAG_WIDTH ? storage->sheet.width : storage->sheet.height;
        if (sizes[drag_index]==size) return 0;
        sizes[drag_index]=size;
        dirty=1; message=0;
        return 1;
    }
    int row=hit_index(row_edge,visible_rows,y),col=hit_index(col_edge,visible_cols,x);
    if (row<0 || col<0) return 0;
    unsigned target_row=top_row+row,target_col=left_col+col;
    if (drag==DRAG_FILL) {
        if (target_row==fill_row && target_col==fill_col) return 0;
        fill_row=target_row; fill_col=target_col;
    } else {
        if (target_row==current_row && target_col==current_col) return 0;
        select_cell(target_row,target_col,1);
        last_hit=-1;
    }
    return 1;
}

void table_main(const char *argument) {
    long heap=OS(SYS_SYSTEM,HEAP_RESIZE,sizeof *storage,0,0);
    if (heap<0) return;
    storage=(Storage*)heap;
    empty_sheet(&storage->sheet);
    reset_view();
    if (*argument) { set_path(argument); perform(LOAD); }
    else set_path("/TABLE.TBL");
    int repaint=1;
    while (!finished) {
        if (repaint) draw();
        long event=OS(SYS_WAIT_EVENT,KEY|POINTER|SCROLL|CLOSE,drag ? 1 : -1,0,0);
        if (event<0) break;
        repaint=event!=0;
        if (event&CLOSE) { drag=DRAG_NONE; request(EXIT); }
        else if (event&KEY) {
            unsigned key=(unsigned)key_event();
            keyboard(key,table_modifiers());
        }
        if (event&POINTER) {
            int xy=click_event();
            if (xy>=0) click(xy);
        }
        if (event&SCROLL) {
            long steps=OS(SYS_SYSTEM,50,0,0,0);
            if (mode==NORMAL) top_row=smaller(SIDE-1,greater(0,(long)top_row-steps));
        }
        if (drag) repaint|=track_drag();
    }
}
