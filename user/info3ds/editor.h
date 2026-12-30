// SPDX-License-Identifier: GPL-2.0-only
// Separate Info3DS window, using the same TinyGL client. The parent keeps
// the original chunks alive and services edits while browsing other nodes.
extern long new_pair(long *local),pipe_io(long op,long h,void *p,long n,long flags);
typedef struct { long endpoint; U nv,nf; } Session;
static long editor_pid,channel;
static U target;
static int stream_all(int op,long h,Byte *p,U length) {
    while(length) {
        long n=pipe_io(op,h,p,length,0);
        if(n<=0) return 0;
        p+=n;length-=n;
    }
    return 1;
}
static void close_endpoint(long h) {
    if(h>0) native_call(10,21,h,0,0);
}
static void launch_editor(void) {
    static char executable[4096];
    if(editor_pid) {native_call(13,99,4,editor_pid,0);return;}
    U idx=visible[sel];
    if(nodes[idx].id!=0x4110 || !records(&nodes[idx])) {
        status="Select a nonempty vertices list (4110)";
        return;
    }
    U parent=idx;
    while(parent && nodes[parent].level>=nodes[idx].level) parent--;
    Node *faces=NULL;
    for(U i=parent+1;i<nodes[parent].end;i=nodes[i].end)
        if(nodes[i].id==0x4120) {faces=&nodes[i];break;}
    // The coordinate window is another instance of this executable.
    // PROCESS_EXEC_PATH also works on installations without a .BIN alias.
    if(native_call(10,31,(long)executable,sizeof executable,0)<=0) {
        status="Cannot locate the coordinate editor";
        return;
    }
    Session s={0,records(&nodes[idx]),faces?records(faces):0};
    s.endpoint=new_pair(&channel);
    if(s.endpoint<0) {channel=0;status="No local socket available";return;}
    long pid=native_call(10,26,(long)executable,(long)"@coords",0);
    if(pid<=0) {status="Cannot start coordinate window";goto fail;}
    editor_pid=pid;
    target=idx;
    if(native_call(10,22,s.endpoint,pid,0) ||
       native_call(10,6,pid,(long)&s,sizeof s)<0 ||
       !stream_all(20,channel,i3_data+nodes[idx].off+8,s.nv*12) ||
       (s.nf && !stream_all(20,channel,i3_data+faces->off+8,s.nf*8))) {
        status="Coordinate window failed";
        goto fail;
    }
    status="Coordinate window open";
    return;
fail:
    close_endpoint(s.endpoint);close_endpoint(channel);
    channel=0;
}
static int receive_edits(void) {
    static Change batch[64];
    static U pending;
    int refresh=0;
    while(channel>0) {
        Byte *data=(Byte *)batch;
        long n=pipe_io(19,channel,data+pending,sizeof batch-pending,1);
        if(n==-12) break;
        if(n<=0) {
            pending=0;
            close_endpoint(channel);channel=0;
            status="Coordinate window closed";
            refresh=1;
            break;
        }
        n+=pending;
        for(U i=0;i<n/sizeof(Change);i++) {
            Node *vertex=&nodes[target];
            if(apply_change(i3_data+vertex->off+8,records(vertex),&batch[i])) {
                dirty=1;refresh=1;
            }
        }
        pending=n%sizeof(Change);
        for(U i=0;i<pending;i++) data[i]=data[n-pending+i];
    }
    if(!channel && editor_pid && native_call(10,5,editor_pid,0,0)!=-12) editor_pid=0;
    return refresh;
}

enum { EDIT_ROWS=21 };
static Byte *changed,*points;
static U top,selected,used;
static int axis=-1;
static char input[16];
static void focus_row(U i) {
    row=i;
    if(i<top) top=i;
    if(i>=top+EDIT_ROWS) top=i-EDIT_ROWS+1;
    axis=-1;
    used=0;
    input[0]=0;
    status="";
}
static void edit_field(int k) {
    axis=k;used=0;input[0]=0;
    status="Enter applies   Esc cancels";
}
static void draw_editor(void) {
    rect(0,0,W,H,0xcccccc);
    for(int i=0;i<8;i++) {
        rect(6+i*83,5,79,22,0xf4f4f4);
        label_text(14+83*i,12,0x181818,i==0?"Mark":i==1?"Clear":
                   i==2?"Average X":i==3?"Average Y":i==4?"Average Z":
                   i==5?"Fill/Line":i==6?"Light":"Smooth");
    }
    rect(6,34,302,420,0xffffff);
    rect(6,34,302,22,0xb0cfff);
    label_text(12,41,0x003c86,"Vertex       X              Y              Z");
    for(U i=top;i<records(&nodes[2]) && i<top+EDIT_ROWS;i++) {
        int y=62+16*(i-top);
        if(i==row) rect(6,y-3,302,16,0xffe192);
        if(marked[i]) rect(8,y,8,8,0x1685a0);
        if(changed[i]) label_text(17,y,0xbc3000,"*");
        digits(23,y,i,10,5);
        for(U k=0;k<3;k++) field(54+84*k,y,number(points+12*i+4*k));
    }
    for(int k=0;k<3;k++) {
        int x=10+99*k;
        label_text(x,404,0x183759,k==0?"X":k==1?"Y":"Z");
        rect(x,416,96,24,k==axis?0xffe192:0xe3eaf1);
        if(k==axis) label_text(x+2,423,0x222222,input);
        else field(x+4,423,number(points+12*row+4*k));
    }
    rect(314,34,360,420,0xffffd4);
    label_text(324,44,0x003c86,"Selected");
    digits(382,44,selected,10,5);
    label_text(430,44,0x003c86,unlit?"Light off":"Light on");
    label_text(510,44,0x003c86,smooth?"Smooth":"Flat");
    label_text(324,61,0x003c86,"Click X, Y or Z below the list to replace a value");
    preview(&nodes[2]);
    label_text(320,438,0x7a3100,*status?status:"Space marks a vertex   Drag rotates   Esc closes");
    present(W,H);
}
static int publish(long out,U i) {
    Change change;
    change.index=i;
    for(U k=0;k<3;k++) change.xyz[k]=i3_dword(points+12*i+4*k);
    changed[i]=1;
    return stream_all(20,out,(Byte *)&change,sizeof change);
}
static int editor_action(Session *s,int cmd) {
    status="";
    if(cmd==0) {marked[row]^=1;if(marked[row]) selected++;else selected--;}
    else if(cmd==1) {
        for(U i=0;i<s->nv;i++) marked[i]=0;
        selected=0;
    } else if(cmd<=4) {
        if(!average_coord(points,s->nv,marked,cmd-2)) status="Mark two or more vertices first";
        else for(U i=0;i<s->nv;i++) if(marked[i] && !publish(s->endpoint,i)) return 0;
    } else if(cmd==5) {hide_mesh=0;style=(style+1)%3;}
    else if(cmd==6) unlit^=1;
    else if(cmd==7) smooth^=1;
    return 1;
}
static void coordinate_window(void) {
    Session s;
    if(native_call(15,64,500,0,0)!=64 ||
       native_call(10,7,(long)&s,sizeof s,0)!=sizeof s) return;
    U size=make_mesh(heap,s.nv,s.nf);
    if(!size) return;
    points=heap+20;
    if(!stream_all(19,s.endpoint,points,12*s.nv) ||
       !stream_all(19,s.endpoint,points+12*s.nv+8,8*s.nf)) return;
    if(!index_file(heap,size)) return;
    marked=heap+CAP;changed=marked+65536;
    pitch=55;yaw=25;zoom=1;view=MODEL;
    if(native_call(13,31,W|(H<<16),280|(200<<16),0)) return;
    native_call(13,35,(long)"Vertex coordinates",18,0);
    focus_row(0);
    int drag=0,ox=0,oy=0,refresh=1;
    for(;;) {
        if(refresh) draw_editor();
        refresh=0;
        long e=native_call(15,11|128,drag?1:-1,s.endpoint,0);
        if(e<0 || (e&128)) return;
        if(e&1) {
            int event=key_event(),k=(event>>8)&255,c=event&255;
            if(axis>=0) {
                if(k==1) focus_row(row);
                else if(k==28 || k==15) {
                    float value;
                    if(!decimal_coord(input,&value)) status="Invalid coordinate";
                    else {
                        set_coord(points+12*row+4*axis,value);
                        if(!publish(s.endpoint,row)) return;
                        int next=(axis+1)%3;
                        focus_row(row);
                        if(k==15) edit_field(next);
                    }
                } else if(k==14 && used) input[--used]=0;
                else if(used<sizeof input-1 && ((c>='0' && c<='9') || c=='.' || c=='-' || c=='+')) {
                    input[used++]=c;input[used]=0;
                }
            } else if(k==1) return;
            else if(k==72 && row) focus_row(row-1);
            else if(k==80 && row+1<s.nv) focus_row(row+1);
            else if(k==71) focus_row(0);
            else if(k==79) focus_row(s.nv-1);
            else if(k==73) focus_row(row>EDIT_ROWS?row-EDIT_ROWS:0);
            else if(k==81) focus_row(row+EDIT_ROWS<s.nv?row+EDIT_ROWS:s.nv-1);
            else if(k==57) {if(!editor_action(&s,0)) return;}
            else if(k==45 || k==21 || k==44 || k==28) edit_field(k==21?1:k==44?2:0);
            refresh=1;
        }
        if(e&8) {turn((int)native_call(13,50,0,0,0));refresh=1;}
        if((e&2) || drag) {
            unsigned long m=block_pointer();
            U flags=m>>32;
            int x=m&65535,y=(m>>16)&65535;
            if((U)m==~0u) {drag=0;continue;}
            if(flags&256) {
                if(y>=5 && y<27 && x>=6 && x<670) {
                    focus_row(row);
                    if(!editor_action(&s,(x-6)/83)) return;
                } else if(x<308 && y>=59 && y<59+16*EDIT_ROWS) {
                    U i=top+(y-59)/16;
                    if(i<s.nv) {
                        focus_row(i);
                        if(x<23 && !editor_action(&s,0)) return;
                    }
                } else if(x>=10 && x<307 && y>=402 && y<440) edit_field((x-10)/99);
                else if(x>=320 && y>=76) {drag=1;ox=x;oy=y;}
                refresh=1;
            }
            if(!(flags&1)) drag=0;
            if(drag && (x!=ox || y!=oy)) {
                pitch+=(y-oy)*.7f;yaw+=(x-ox)*.7f;ox=x;oy=y;refresh=1;
            }
        }
    }
}
