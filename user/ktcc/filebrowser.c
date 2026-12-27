/* C port of programs/develop/libraries/box_lib/filebrowser.asm
 * File Browser control for Kolibri OS
 * Copyright (c) 2009-2013, Marat Zakiyanov aka Mario79, aka Mario
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *	 * Redistributions of source code must retain the above copyright
 *	   notice, this list of conditions and the following disclaimer.
 *	 * Redistributions in binary form must reproduce the above copyright
 *	   notice, this list of conditions and the following disclaimer in the
 *	   documentation and/or other materials provided with the distribution.
 *	 * Neither the name of the <organization> nor the
 *	   names of its contributors may be used to endorse or promote products
 *	   derived from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY Marat Zakiyanov ''AS IS'' AND ANY
 * EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL <copyright holder> BE LIABLE FOR ANY
 * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */
#include <clayer/filebrowser.h>

const unsigned version_FileBrowser = 0x00010001;

enum { MARK = 259, DETAILS = 22 };
typedef char fb_header_size[sizeof(struct fs_dirheader)==32 ? 1 : -1];
typedef char fb_record_size[sizeof(struct fsBDFE)==304 ? 1 : -1];

static struct fsBDFE *entries(filebrowser *fb)
{
    return (struct fsBDFE *)((struct fs_dirheader *)fb->folder_data + 1);
}

static int parent_entry(const struct fsBDFE *e)
{
    return e->fname[0]=='.' && e->fname[1]=='.' && !e->fname[2];
}

static unsigned upper(unsigned char c)
{
    if ((c>='a' && c<='z') || (c>=0xa0 && c<=0xaf)) return c-32;
    if (c>=0xe0 && c<=0xef) return c-80;
    return c==0xf1 ? 0xf0 : c;
}

/* ini_file_end need not point to a NUL. Compare complete extension keys. */
static unsigned icon_index(filebrowser *fb, const struct fsBDFE *e)
{
    if (e->filetype & fs_folder) return parent_entry(e) ? 1 : 0;
    const char *ext = fb->extension_start;
    const char *s = fb->ini_file_start, *end = fb->ini_file_end;
    if (!ext || !s || !end) return 2;
    unsigned n = fb->extension_size-2;
    while (s<end) {
        const char *p = s;
        while (s<end && *s!='\r' && *s!='\n') s++;
        const char *line = s;
        while (s<end && (*s=='\r' || *s=='\n')) ++s;
        if ((size_t)(line-p) < n+2 || p[n]!='=') continue;
        unsigned i=0;
        while (i<n && upper(p[i])==upper(ext[i])) ++i;
        if (i!=n) continue;
        p+=n+1;
        unsigned index=0;
        while (p<line && *p>='0' && *p<='9') {
            if (index>(UINT32_MAX-9)/10) return 2;
            index=index*10+(*p++-'0');
        }
        if (p==line && index<fb->icon_count) return index;
    }
    return 2;
}

static void draw_icon(filebrowser *fb, struct fsBDFE *e, unsigned y)
{
    unsigned w=fb->icon_size_xy>>16, h=fb->icon_size_xy&65535, depth=fb->icon_resolution_raw;
    if (!fb->icon_raw_area || !w || !h || !depth || depth>32 ||
        w+1>(fb->x_w&65535) || h>fb->line_size_y) return;
    unsigned i=icon_index(fb,e);
    if (i>=fb->icon_count) return;
    size_t stride=((w*depth+7)/8)*(size_t)h;
    if (i>=((UINTPTR_MAX-(uintptr_t)fb->icon_raw_area)/stride)) return;
    ksys_draw_bitmap_palette((char *)fb->icon_raw_area+i*stride,
        (fb->x_w>>16)+1, y+(fb->line_size_y-h)/2, w, h,
        depth, fb->icon_palette_raw, 0);
}

static void digits(char *dest, unsigned count, unsigned value)
{
    while (count) {
        dest[--count]='0'+value%10;
        value/=10;
    }
}

/* Produce the original fixed columns for extension, binary size and date.
 * Keep the full, unshortened extension for icon lookup. */
static unsigned describe(filebrowser *fb, struct fsBDFE *e, char *text)
{
    unsigned length=strnlen(e->fname,MARK);
    memset(text,' ',DETAILS);
    text[DETAILS]=0;
    fb->extension_start=NULL;
    fb->extension_size=0;
    if (e->filetype & fs_folder) {
        memcpy(text,"<DIR> -----",11);
    } else {
        unsigned i=length;
        while (i>1 && e->fname[i-1]!='.') --i;
        if (i>1 && i<length) {
            unsigned n=length-i;
            fb->extension_start=e->fname+i;
            fb->extension_size=n+2;
            length=i-1;
            memcpy(text,fb->extension_start,n>4 ? 3 : n);
            if (n>4) text[3]=text[4]='.';
        }
        uint64_t size=e->size;
        unsigned unit=0;
        while (size>=1024) { size >>= 10; ++unit; }
        int pos=10;
        if (unit) text[pos--]=" KMGTPE"[unit];
        do {
            text[pos--]='0'+size%10;
            size/=10;
        } while (size);
    }
    text[14]=text[17]='.';
    digits(text+12,2,e->dt_modified.day);
    digits(text+15,2,e->dt_modified.month);
    digits(text+18,4,e->dt_modified.year);
    fb->file_name_length=length;
    return length;
}

/* The row index in the public record is relative and measured in pixels.
 * Re-evaluate both bounds when the caller replaces a directory or resizes. */
static unsigned layout(filebrowser *fb)
{
    const struct fs_dirheader *header=fb->folder_data;
    unsigned h=fb->line_size_y;
    unsigned rows=h ? (fb->y_h&65535)/h : 0;
    unsigned count=header ? header->curn_blocks : 0;
    fb->max_panel_line=rows;
    fb->folder_block=count;
    if (!count || !rows) {
        fb->selected_BDVK_adress=NULL;
        fb->start_draw_line=fb->start_draw_cursor_line=0;
        return 0;
    }
    unsigned bottom=count>rows ? count-rows : 0;
    if (fb->start_draw_line>bottom) fb->start_draw_line=bottom;
    unsigned row=min(fb->start_draw_cursor_line/h,min(rows,count)-1);
    fb->start_draw_cursor_line=row*h;
    unsigned current=fb->start_draw_line+row;
    fb->selected_BDVK_adress=entries(fb)+current;
    return current;
}

static void paint(filebrowser *fb)
{
    unsigned x=fb->x_w>>16, y=fb->y_h>>16, w=fb->x_w&65535, h=fb->y_h&65535;
    unsigned lh=fb->line_size_y, margin=(fb->icon_size_xy>>16)+3;
    if (!w || !h || x+w>32768 || y+h>32768) return;
    _ksys_draw_bar(x,y,w,h,fb->background_color);
    unsigned fw=fb->font_size_xy>>16, fh=fb->font_size_xy&65535;
    if (!fw || !fh || !lh || margin>w || !fb->selected_BDVK_adress) return;
    unsigned cols=(w-margin)/fw;
    unsigned details=cols>DETAILS+4 ? DETAILS+1 : 0;
    unsigned name_cols=cols-details;
    fb->display_name_max_length=name_cols>2 ? name_cols-2 : 0;
    fb->max_name_temp_size=0;
    unsigned n=min(fb->max_panel_line,fb->folder_block-fb->start_draw_line);
    unsigned format=(fb->text_color & 0x07000000) | (fw>=8 && fh>=16 ? 0x10000000 : 0);
    for (unsigned row=0;row<n;row++,y+=lh) {
        struct fsBDFE *e=entries(fb)+fb->start_draw_line+row;
        int selected=fb->select_panel_counter && e==fb->selected_BDVK_adress;
        fb->draw_panel_selection_flag=selected;
        if (selected) _ksys_draw_bar(x+margin-1,y,w-margin+1,lh,fb->select_color);
        char *detail=fb->type_table ? fb->type_table : fb->type_storage;
        unsigned length=describe(fb,e,detail);
        draw_icon(fb,e,y);
        if (fh>lh) continue;
        unsigned top=y+(lh-fh+1)/2;
        fb->marked_file=e->fname[MARK]&1;
        unsigned rgb=selected ? fb->select_text_color : fb->text_color;
        if (fb->marked_file) rgb=fb->marked_text_color;
        unsigned color=format | (rgb&0xffffff);
        if (details && !parent_entry(e))
            _ksys_draw_text(detail,x+w-fw*DETAILS,top,DETAILS,color);
        unsigned limit=min(name_cols,255u);
        fb->temp_counter=length>limit;
        unsigned used=fb->temp_counter && limit>2 ? limit-2 : min(length,limit);
        char *name=fb->name_temp_area ? fb->name_temp_area : fb->name_storage;
        memcpy(name,e->fname,used);
        name[used]=0;
        if (used>fb->max_name_temp_size) fb->max_name_temp_size=used;
        if (used) _ksys_draw_text(name,x+margin,top,used,color);
        if (fb->temp_counter && limit>2)
            _ksys_draw_text("..",x+margin+fw*used,top,2,format|(fb->reduct_text_color&0xffffff));
    }
}

void FileBrowser_draw(filebrowser *fb)
{
    if (!fb) return;
    layout(fb);
    fb->marked_counter=0;
    for (unsigned i=0;i<fb->folder_block;i++)
        fb->marked_counter+=entries(fb)[i].fname[MARK]&1;
    paint(fb);
}

static void select_at(filebrowser *fb, unsigned first, unsigned current)
{
    fb->start_draw_cursor_line_2=fb->start_draw_cursor_line;
    if (fb->start_draw_line!=first) fb->draw_scroll_bar=1;
    fb->start_draw_line=first;
    fb->start_draw_cursor_line=(current-first)*fb->line_size_y;
    fb->selected_BDVK_adress=entries(fb)+current;
    fb->mouse_keys_delta=0;
}

static void activate(filebrowser *fb)
{
    fb->mouse_keys_delta=3;
    fb->max_name_temp_size=0;
}

static void toggle(filebrowser *fb, struct fsBDFE *e)
{
    if (parent_entry(e)) return;
    e->fname[MARK]=!(e->fname[MARK]&1);
    if (e->fname[MARK]) ++fb->marked_counter;
    else if (fb->marked_counter) --fb->marked_counter;
}

static unsigned search(filebrowser *fb, unsigned current)
{
    if (fb->key_action_num>=128) return current;
    unsigned mods=_ksys_get_control_key_state();
    unsigned plane=(mods&3) ? 2 : (mods&48) ? 3 : 1;
    char *map=fb->keymap_pointer ? fb->keymap_pointer : fb->keymap_storage;
    if (k64_call(13,101,0,plane,(long)map)<0) return current;
    unsigned key=upper(map[fb->key_action_num]);
    if (!key) return current;
    unsigned i=current;
    for (;;) {
        if (++i==fb->folder_block) i=0;
        if (i==current || upper(entries(fb)[i].fname[0])==key) return i;
    }
}

void FileBrowser_key(filebrowser *fb)
{
    if (!fb) return;
    unsigned current=layout(fb);
    if (!fb->selected_BDVK_adress) return;
    unsigned first=fb->start_draw_line, count=fb->folder_block;
    unsigned rows=fb->max_panel_line, bottom=count>rows ? count-rows : 0;
    switch (fb->key_action) {
    case FB_MARK:
        toggle(fb,fb->selected_BDVK_adress);
        /* Insert marks the file and steps to the next row. */
    case FB_DOWN:
        if (current<count-1 && ++current>=first+rows) ++first;
        break;
    case FB_UP:
        if (current && --current<first) --first;
        break;
    case FB_PAGE_DOWN:
        if (bottom-first<=rows) {
            first=bottom;
            current=count-1;
        } else {
            first+=rows;
            current+=rows;
        }
        break;
    case FB_PAGE_UP:
        if (!first) current=0;
        else {
            unsigned step=min(first,rows);
            first-=step;
            current-=step;
        }
        break;
    case FB_HOME: first=current=0; break;
    case FB_END: first=bottom; current=count-1; break;
    case FB_ENTER: activate(fb); return;
    case FB_MARK_ALL: case FB_UNMARK_ALL: case FB_INVERT_MARK:
        fb->marked_counter=0;
        for (unsigned i=0;i<count;i++) {
            struct fsBDFE *e=entries(fb)+i;
            unsigned mark=fb->key_action==FB_MARK_ALL;
            if (fb->key_action==FB_INVERT_MARK) mark=!(e->fname[MARK]&1);
            if (parent_entry(e)) mark=0;
            e->fname[MARK]=mark;
            fb->marked_counter+=mark;
        }
        break;
    case FB_SEARCH: {
        unsigned match=search(fb,current);
        if (match==current) return;
        current=match;
        first=min(bottom,current);
        break;
    }
    default: return;
    }
    select_at(fb,first,current);
    paint(fb);
}

void FileBrowser_mouse(filebrowser *fb)
{
    if (!fb) return;
    unsigned current=layout(fb);
    ksys_pos_t pos=_ksys_get_mouse_pos(KSYS_MOUSE_WINDOW_POS);
    unsigned state=_ksys_get_mouse_eventstate();
    fb->mouse_pos_old=fb->mouse_pos;
    fb->mouse_pos=pos.val;
    fb->mouse_keys_old=fb->mouse_keys;
    fb->mouse_keys=state&7;
    unsigned x=pos.x-(int)(fb->x_w>>16), y=pos.y-(int)(fb->y_h>>16);
    if (x>=(fb->x_w&65535) || y>=(fb->y_h&65535) || !fb->selected_BDVK_adress) return;
    unsigned first=fb->start_draw_line;
    int wheel=(short)_ksys_get_mouse_wheels();
    if (wheel) {
        long top=(long)first+wheel;
        long last=(long)fb->folder_block-fb->max_panel_line;
        if (top>last) top=last;
        if (top<0) top=0;
        if (top!=first) {
            select_at(fb,top,top+(current-first));
            paint(fb);
        }
        return;
    }
    unsigned pressed=((state>>8) | (fb->mouse_keys & ~fb->mouse_keys_old))&3;
    if (!pressed) {
        if (!(state&1) && fb->mouse_keys_delta==1) fb->mouse_keys_delta=2;
        return;
    }
    fb->select_flag=1;
    unsigned row=min(y/fb->line_size_y,min(fb->folder_block,fb->max_panel_line)-1);
    unsigned next=first+row;
    unsigned now=_ksys_get_tick_count();
    int again=next==current && fb->mouse_keys_delta==2 &&
              (int)(fb->mouse_keys_tick-now)>=0;
    select_at(fb,first,next);
    if (pressed&2) toggle(fb,fb->selected_BDVK_adress);
    else if (again) activate(fb);
    else {
        fb->mouse_keys_tick=now+fb->mouse_key_delay;
        fb->mouse_keys_delta=1;
    }
    paint(fb);
}
