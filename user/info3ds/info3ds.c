// SPDX-License-Identifier: GPL-2.0-only
// Native client for programs/develop/info3ds.
#include <GL/gl.h>
#include <stddef.h>
typedef unsigned int U;
typedef unsigned char Byte;
#include "model.h"
#include "coords.h"
enum { W=680,H=460,V=352,R=24,HEX=0,MODEL=1,ROWS=2 };
extern long native_call(long,long,long,long,long),load_bounded(const char *,void *,long);
extern unsigned long block_pointer(void);
extern int key_event(void);
extern void present(int,int),tgl_open(U *,int,int,void *,size_t);
extern const Byte *glyphs(void);
extern const char *choose_model(int);
extern __attribute__((visibility("hidden"))) U frame[];
static Byte *heap;
static U compact,plain,*pixels,visible[LIMIT],total,first,sel,page,view,style,dirty;
static float pitch,yaw,zoom;
static U row,unlit,smooth;
static Byte *marked;
static void turn(int delta);
static const char *status;
static char path[4096];
extern int get_setting(const char *,const char *,Byte *,int,char *,int);
static U back_color,point_color,selection_color,axes[3],show_points,hide_mesh;
static U setting(int len,const char *key,U fallback,int rgb) {
    char text[80];
    if(len<=0 || !get_setting("Window 3d",key,heap,len,text,sizeof text)) return fallback;
    char *p=text;
    U value=0;
    for(int i=0;i<(rgb?3:1);i++) {
        while(*p==' ' || *p=='\t') p++;
        if(*p<'0' || *p>'9') return fallback;
        U c=0;
        while(*p>='0' && *p<='9') {
            c=c*10+*p++-'0';
            if(c>(rgb?255:1)) return fallback;
        }
        value=256*value+c;
        while(*p==' ' || *p=='\t') p++;
        if(rgb && i<2 && *p++!=',') return fallback;
    }
    return !*p || *p==';' || *p=='#'?value:fallback;
}
static void settings(void) {
    long n=load_bounded("/KOLIBRIOS/3D/INFO3DS/INFO3DS.INI",heap,16384);
    show_points=setting(n,"draw_vertices",1,0);
    style=!setting(n,"draw_faces",1,0)?2:!setting(n,"draw_faces_fill",1,0);
    hide_mesh=style==2 && !show_points;
    smooth=setting(n,"draw_smooth",0,0);
    unlit=!setting(n,"draw_light",1,0);
    plain=!setting(n,"draw_faces_material",1,0);
    back_color=setting(n,"col_bkgnd",0x002040,1);
    point_color=setting(n,"col_vertices",0xffffff,1);
    selection_color=setting(n,"col_select",0xffff00,1);
    default_color=setting(n,"col_faces",0x80c0c0,1);
    axes[0]=setting(n,"col_ox",0xff0000,1);
    axes[1]=setting(n,"col_oy",0x0000ff,1);
    axes[2]=setting(n,"col_oz",0x00ff00,1);
    glClearColor((back_color>>16)/255.f,((back_color>>8)&255)/255.f,(back_color&255)/255.f,0);
}
static void tint(U c) {
    glColor3f((c>>16)/255.f,((c>>8)&255)/255.f,(c&255)/255.f);
}
static void remember(const char *file) {
    U i=0;
    while(i<4095 && file[i]) {path[i]=file[i];i++;}
    path[i]=0;
}
static void flatten(void) {
    total=0;
    for(U i=0;i<count;i=nodes[i].fold?nodes[i].end:i+1)
        if(!compact || !i || nodes[i].id==0x4000 || nodes[i].id==0xafff)
            visible[total++]=i;
    if(sel>=total) sel=total?total-1:0;
    if(sel<first) first=sel;
    if(sel>=first+R) first=sel-R+1;
    page=0;
}
static void i3_load(const char *file) {
    if(!file) return;
    Byte *buf=i3_data==heap?heap+CAP:heap;
    long size=load_bounded(file,buf,CAP);
    if(size<6) {status="Cannot read file";return;}
    int stl=i3_word(buf)!=0x4d4d || i3_dword(buf+2)!=(U)size;
    if(stl) {
        size=from_stl(heap+2*CAP,buf,size);
        if(!size) {status="Invalid 3DS or binary STL";return;}
        for(U i=0;i<size;i++) buf[i]=heap[2*CAP+i];
    }
    Byte *old=i3_data;
    U prior=bytes;
    if(!index_file(buf,size)) {
        index_file(old,prior);
        sel=first=0;flatten();
        status="Invalid chunk size or nesting";return;
    }
    remember(file);
    dirty=stl;sel=first=0;flatten();
    pitch=55;yaw=25;zoom=1;
    status=stl?"STL converted to 3DS":"";
}
typedef struct { float x,y,z; } Normal;
static float brightness(Normal a) {
    if(unlit) return 1;
    return .3f+.7f*__builtin_fabsf(a.x*.3f+a.y*.5f+a.z*.8f)/
           __builtin_sqrtf(a.x*a.x+a.y*a.y+a.z*a.z+1e-30f);
}
static void preview(Node *chosen) {
    U start=chosen-nodes;
    while(start && nodes[start].id!=0x4100 && nodes[start].id!=0x4000 &&
          nodes[start].id!=0x3d3d) {
        U level=nodes[start].level;
        while(start && nodes[start].level>=level) start--;
    }
    U stop=nodes[start].end;
    float lo[3]={1e13f,1e13f,1e13f},hi[3]={-1e13f,-1e13f,-1e13f};
    for(U i=start;i<stop;i++) if(nodes[i].id==0x4110) {
        Byte *v=i3_data+nodes[i].off+6;
        for(U j=0;j<i3_word(v)*3;j++) {
            float a=number(v+2+4*j);
            if(a<lo[j%3]) lo[j%3]=a;
            if(a>hi[j%3]) hi[j%3]=a;
        }
    }
    float span=0;
    for(int k=0;k<3;k++) {
        if(hi[k]-lo[k]>span) span=hi[k]-lo[k];
        lo[k]=(hi[k]+lo[k])*.5f;
    }
    glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    glRotatef(pitch,1,0,0);
    glRotatef(yaw,0,0,1);
    glPolygonMode(GL_FRONT_AND_BACK,style==1?GL_LINE:style==2?GL_POINT:GL_FILL);
    if(span<=1e-18f) span=1;
    for(U i=start;!hide_mesh && i<stop;i++) if(nodes[i].id==0x4100) {
        Byte *v=NULL,*f=NULL;
        U faces=0;
        U *colors=(U *)(heap+2*CAP);
        for(U j=i+1;j<nodes[i].end;j=nodes[j].end) {
            if(nodes[j].id==0x4110) v=i3_data+nodes[j].off+6;
            if(nodes[j].id==0x4120) {faces=j;f=i3_data+nodes[j].off+6;}
        }
        if(!v) continue;
        if(!f || !i3_word(f) || style==2) {
            if(show_points || style==2) {
                glBegin(GL_POINTS);
                tint(point_color);
                for(U j=0;j<i3_word(v);j++) {
                    Byte *p=v+2+12*j;
                    float s=1.38f/span;
                    glVertex3f((number(p)-lo[0])*s*zoom,(number(p+4)-lo[1])*s*zoom,
                               (number(p+8)-lo[2])*s);
                }
                glEnd();
            }
        } else {
            if(!plain) face_colors(faces,colors);
            Normal *normals=(Normal *)(colors+65536);
            if(smooth) for(U j=0;j<i3_word(v);j++)
                normals[j].x=normals[j].y=normals[j].z=0;
            for(int pass=smooth;pass>=0;pass--) {
                if(!pass) glBegin(GL_TRIANGLES);
                for(U j=0;j<i3_word(f);j++) {
                    Byte *face=f+2+8*j;
                    if(i3_word(face)>=i3_word(v)||i3_word(face+2)>=i3_word(v)||i3_word(face+4)>=i3_word(v)) continue;
                    float pos[3][3];
                    for(U a=0;a<3;a++) {
                        Byte *p=v+2+12*i3_word(face+2*a);
                        for(U k=0;k<3;k++) pos[a][k]=(number(p+4*k)-lo[k])*(1.38f/span);
                    }
                    float x=pos[1][0]-pos[0][0],y=pos[1][1]-pos[0][1],z=pos[1][2]-pos[0][2];
                    float u=pos[2][0]-pos[0][0],b=pos[2][1]-pos[0][1],c=pos[2][2]-pos[0][2];
                    float nx=y*c-z*b,ny=z*u-x*c,nz=x*b-y*u;
                    U rgb=plain?default_color:colors[j];
                    for(U a=0;a<3;a++) {
                        Normal *n=normals+i3_word(face+2*a);
                        if(pass) {
                            n->x+=nx;n->y+=ny;n->z+=nz;
                            continue;
                        }
                        float light=brightness(smooth?*n:(Normal){nx,ny,nz})/255;
                        glColor3f((rgb>>16)*light,((rgb>>8)&255)*light,(rgb&255)*light);
                        glVertex3f(pos[a][0]*zoom,pos[a][1]*zoom,pos[a][2]);
                    }
                }
                if(!pass) glEnd();
            }
        }
        if(marked) {
            glDisable(GL_DEPTH_TEST);
            glBegin(GL_LINES);
            float scale=1.38f/span;
            for(U j=0;j<i3_word(v);j++) if(marked[j] || j==row) {
                Byte *p=v+2+j*12;
                float x=(number(p)-lo[0])*scale*zoom;
                float y=(number(p+4)-lo[1])*scale*zoom;
                float z=(number(p+8)-lo[2])*scale;
                float r=j==row?.034f:.022f;
                tint(j==row?0xff4c00:selection_color);
                glVertex3f(x-r,y,z);glVertex3f(x+r,y,z);
                glVertex3f(x,y-r,z);glVertex3f(x,y+r,z);
                glVertex3f(x,y,z-r);glVertex3f(x,y,z+r);
            }
            glEnd();
            glEnable(GL_DEPTH_TEST);
        }
    }
    if(marked) {
        glDisable(GL_DEPTH_TEST);
        glBegin(GL_LINES);
        for(int k=0;k<3;k++) {
            tint(axes[k]);
            glVertex3f(0,0,0);
            glVertex3f(k==0?.4f:0,k==1?.4f:0,k==2?.4f:0);
        }
        glEnd();
        glEnable(GL_DEPTH_TEST);
    }
    for(int y=0;y<V;y++) for(int x=0;x<V;x++) frame[(y+76)*W+x+320]=pixels[y*V+x];
}
static void rect(int x,int y,int w,int h,U rgb) {
    for(int j=y;j<y+h;j++) for(int i=x;i<x+w;i++) frame[j*W+i]=rgb;
}
static void label_text(int x,int y,U rgb,const char *s) {
    for(;*s && x+6<W;s++,x+=6) {
        const Byte *p=glyphs()+9*(Byte)*s;
        for(int j=0;j<9;j++) for(int i=0;i<6;i++)
            if(p[j]&(1<<i)) frame[(j+y)*W+x+i]=rgb;
    }
}
static void digits(int x,int y,U n,U base,int width) {
    char buf[12];buf[width]=0;
    while(width) {
        buf[--width]="0123456789ABCDEF"[n%base];
        n/=base;
        if(base==10 && !n) while(width) buf[--width]=' ';
    }
    label_text(x,y,0x183759,buf);
}
static void field(int x,int y,float f) {
    if(f<0) {label_text(x,y,0,"-");f=-f;}
    if(f>=10000000) {label_text(x+8,y,0,"out of range");return;}
    digits(x+6,y,(U)f,10,7);
    label_text(x+48,y,0,".");
    U fraction=(U)((f-(U)f)*100000);
    for(int i=4;i>=0;i--) {
        digits(x+54+i*6,y,fraction%10,10,1);
        fraction/=10;
    }
}
static U records(Node *n) {
    return n->id==0x4110 || n->id==0x4120 || n->id==0x4140?i3_word(i3_data+n->off+6):0;
}
#include "editor.h"
static void draw(void) {
    rect(0,0,W,H,0xcccccc);
    for(int i=0;i<7;i++) {
        rect(6+76*i,5,72,22,0xf4f4f4);
        label_text(15+76*i,12,0x181818,i==0?"Open":i==1?"Save as":i==2?"Delete":
                   i==3?"Hex":i==4?"3D":i==5?"List":"Fill/Line");
    }
    if(total && nodes[visible[sel]].id==0x4110) {
        rect(538,5,70,22,0xf4f4f4);
        label_text(543,12,0x181818,"Edit (E)");
    }
    if(dirty) label_text(613,12,0x991c00,"* Modified");
    rect(6,34,302,420,0xffffff);
    rect(6,34,302,22,0xb0cfff);
    label_text(13,41,0x003c86,"Chunk");
    digits(51,41,total?sel+1:0,10,4);
    label_text(82,41,0x003c86,"of");
    digits(103,41,total,10,4);
    label_text(148,41,0x003c86,compact?"T: Full tree":"T: Objects/materials");
    for(U k=first;k<total && k<first+R;k++) {
        U idx=visible[k];
        Node *n=&nodes[idx];
        U depth=compact?(idx!=0):n->level;
        int x=12+9*depth,y=61+16*(k-first);
        if(k==sel) rect(6,y-3,302,16,0xffe192);
        for(U d=0;d<depth;d++) rect(15+d*9,y-4,1,16,0xd7a024);
        label_text(x,y,0x345379,(!compact || !idx) && n->end>idx+1?(n->fold?"+":"-"):" ");
        digits(x+10,y,n->id,16,4);
        const char *s=node_name(idx);
        char buf[48];int j=0;
        while(s[j] && x+46+6*j<307 && j<47) {buf[j]=s[j];j++;}
        buf[j]=0;label_text(x+40,y,0x702a91,buf);
    }
    rect(314,34,360,420,0xffffd4);
    label_text(320,39,0x0039bd,path);
    if(total) {
        Node *n=&nodes[visible[sel]];
        label_text(320,52,0x226113,"Offset");digits(365,52,n->off,16,8);
        label_text(430,52,0x226113,"Size");digits(465,52,n->size,16,8);
        label_text(320,65,0x026587,description(n->id));
        U nr=records(n);
        if(nr) digits(603,65,nr,10,6);
        if(view==MODEL && n->id==0xafff) {
            rect(320,76,V,V,back_color);
            rect(372,128,248,248,diffuse(visible[sel]));
            label_text(380,395,0xffffff,node_name(visible[sel]));
        } else if(view==MODEL) preview(n);
        else if(view==ROWS && nr) {
            for(U k=page;k<nr && k<page+24;k++) {
                Byte *p=i3_data+n->off+8+k*(n->id==0x4110?12:8);
                int y=81+14*(k-page);
                digits(320,y,k,10,5);
                if(n->id==0x4120) for(int j=0;j<4;j++) digits(360+j*68,y,i3_word(p+2*j),10,5);
                else for(int j=0;j<(n->id==0x4110?3:2);j++) field(360+100*j,y,number(p+4*j));
            }
        } else {
            for(U k=0;k<24*12 && page*12+k<n->size;k++) {
                U b=i3_data[n->off+page*12+k];
                int y=81+14*(k/12);
                digits(320+18*(k%12),y,b,16,2);
                char t[2]={b>=32 && b<127?b:'.',0};
                label_text(545+8*(k%12),y,0x79634a,t);
            }
        }
    }
    label_text(320,438,0x7a3100,status && *status?status:
               view==MODEL?"Drag rotate  Wheel zoom  Space mode  M color  L light  S soft":"PgUp/PgDn scroll   F3 open   F2 save as");
    present(W,H);
}
static void action(int i) {
    status="";
    if(editor_pid && (i==0 || i==2)) {status="Close the coordinate window first";return;}
    if(i==0) {
        if(dirty==1) {status="Open again to discard changes";dirty=2;return;}
        dirty=dirty?1:0;
        i3_load(choose_model(0));
    } else if(i==1 && total) {
        const char *out=choose_model(1);
        if(!out) return;
        if(native_call(11,0,(long)out,(long)i3_data,bytes)) status="Save failed";
        else {remember(out);dirty=0;status="Saved";}
    } else if(i==2 && total) {
        if(!remove_chunk(visible[sel])) status="Protected chunk";
        else {dirty=1;flatten();}
    } else if(i>=3 && i<=5) {view=i-3;page=0;}
    else if(i==6) {hide_mesh=0;view=MODEL;style=(style+1)%3;}
}
static void turn(int delta) {
    if(view==MODEL) {
        if(delta<0 && zoom<8) zoom*=1.2f;
        if(delta>0 && zoom>.1f) zoom/=1.2f;
    } else if(total) {
        Node *n=&nodes[visible[sel]];
        U max=view==ROWS && records(n)?records(n):(n->size+11)/12;
        int next=(int)page+delta;
        page=next<0?0:(U)next>=max?max-1:(U)next;
    }
}
void info_main(const char *arg,int usermode) {
    long p=native_call(13,57,4*CAP,0,0);
    if(p<0) return;
    heap=(Byte *)p;
    pixels=(U *)(heap+3*CAP);
    tgl_open(pixels,V,V,pixels+V*V,CAP-V*V*4);
    glViewport(0,0,V,V);
    glEnable(GL_DEPTH_TEST);
    settings();
    if(arg && arg[0]=='@' && arg[1]=='c' && arg[2]=='o' && arg[3]=='o' &&
       arg[4]=='r' && arg[5]=='d' && arg[6]=='s' && !arg[7]) {
        coordinate_window();
        return;
    }
    compact=view=usermode;
    i3_load(arg && *arg?arg:usermode?"/3D/MODELS/knight.3ds":"/3D/HOUSE.3DS");
    int drag=0,ox=0,oy=0,refresh=1;
    for(;;) {
        if(refresh) draw();
        refresh=0;
        long e=native_call(15,11|(channel>0?128:0)|(editor_pid?256:0),drag?1:-1,channel,editor_pid);
        if(e<0) break;
        if(e&(128|256)) refresh|=receive_edits();
        if(e&1) {
            int k=(key_event()>>8)&255;
            if(k==1) break;
            if(k==61) action(0);
            else if(k==60) action(1);
            else if(k==83) action(2);
            else if(k==20) {
                compact^=1;
                sel=first=0;
                for(U i=0;i<count;i++) nodes[i].fold=0;
                flatten();
            }
            else if(k==18 && total) launch_editor();
            else if(k==31) smooth^=1;
            else if(k==38) unlit^=1;
            else if(k==50) plain^=1;
            else if(k==57) action(6);
            else if(k>=2 && k<=4) action(k+1);
            else if(k==73 || k==81) turn(k==73?-24:24);
            else if(total) {
                Node *n=&nodes[visible[sel]];
                if(k==72 && sel) sel--;
                if(k==80 && sel+1<total) sel++;
                if(k==71) sel=0;
                if(k==79) sel=total-1;
                if(k==75 && (!compact || !sel)) n->fold=1;
                if(k==77) n->fold=0;
                if(k==28) {
                    if(records(n)) view=ROWS;
                    else if(!compact || !sel) n->fold^=1;
                }
                flatten();
            }
            refresh=1;
        }
        if(e&8) {turn((int)native_call(13,50,0,0,0)<0?-3:3);refresh=1;}
        if((e&2)||drag) {
            unsigned long m=block_pointer();
            U flags=m>>32;
            int x=m&65535,y=(m>>16)&65535;
            if((U)m==~0u) {drag=0;continue;}
            if(flags&256) {
                if(y>=5 && y<27 && x>=6 && x<538) action((x-6)/76);
                else if(y>=5 && y<27 && x>=538 && x<608 && total) launch_editor();
                else if(x<308 && y>=58 && y<58+16*R) {
                    U row=first+(y-58)/16;
                    if(row<total) {
                        Node *n=&nodes[visible[row]];
                        if((!compact || !row) && x<22+9*n->level) n->fold^=1;
                        else if(row==sel && records(n)) view=ROWS;
                        sel=row;flatten();
                    }
                } else if(view==MODEL && x>=320 && y>=76) {drag=1;ox=x;oy=y;}
                refresh=1;
            }
            if(!(flags&1)) drag=0;
            if(drag && (x!=ox || y!=oy)) {
                pitch+=(y-oy)*.7f;yaw+=(x-ox)*.7f;ox=x;oy=y;refresh=1;
            }
        }
    }
}
