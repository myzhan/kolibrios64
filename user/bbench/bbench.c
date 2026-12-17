/* BirdBench, native x86-64 port of cmm_apps/bbench, revision 1.
 * All timed operations run on the calling thread. Rates retain two decimals.
 */
typedef unsigned U;
typedef unsigned long L;
extern long native_call(long,long,long,long,long);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
extern void present(int,int), draw_text(int,int,U,const char *);
extern U key_event(void), click_event(void), volume_mask(void);
extern L clock_ticks(void), clock_ns(void), media_generation(void);
extern long guarded(long,const char *,const void *,L,L,L);
extern void copy_forward(void *,const void *), surface_store(void *,U);
extern U pixels[] __attribute__((visibility("hidden")));
extern const U icons[] __attribute__((visibility("hidden")));

enum { W=455,H=282,Y=42,N=17,MB=1048576,INK=0x121212,BG=0xf0f0f0,BLUE=0x4a90e2 };
static const char *const names[]={
    "Integer","Floating Point","Memory Copy","Memory Latency","Prime Sieve","Hash FNV-1a",
    "Fill Rate","Blit","Screen Read","Surface Write","Lines","Text",
    "Seq Write","Seq Read","Rand Write","Rand Read","File System"
};
static const char *const units[]={
    "MOps/s","MFLOP/s","MiB/s","Macc/s","Mcell/s","MiB/s",
    "MPix/s","MPix/s","MPix/s","MiB/s","Kline/s","Kchar/s",
    "MiB/s","MiB/s","MiB/s","MiB/s","op/s"
};
static const U refs[]={5000,2000,80000,1000,3000,10000,20000,10000,5000,100000,50000,30000,
                       5000,5000,1000,1000,50000};
static const char *const sections[]={"CPU","Graphics","Disk"};
static const int left[]={16,170,328};
static U *a,*b,enabled,target,available,stop,closing,menu;
static L rates[N],media,hz;
// Express measurements in hundredths of a unit per second. Use a full
// width product, including for memory bandwidth measured in bytes.
extern L rate_per_second(L units, L elapsed_ns, L unit_size);
enum { SECOND_NS=1000000000, POLL_NS=10000000 };
static volatile U sink;
static volatile float fsink;
static char footer[64],root[10],scratch[40],test_file[52],paths[20][52],html[8192],report[64];
static const char *status;

static char *append(char *dst,const char *s) {
    while (*s) *dst++=*s++;
    *dst=0;
    return dst;
}
static char *decimal_digits(char *s,L n,int digits) {
    if (n>=10 || digits>1) s=decimal_digits(s,n/10,digits-1);
    *s++='0'+n%10;
    *s=0;
    return s;
}
static char *num(char *s,L n) { return decimal_digits(s,n,1); }
static void box(int x,int y,int w,int h,U color) {
    for (int j=0;j<h;j++) for (int i=0;i<w;i++) pixels[(j+y)*W+x+i]=color;
}
static void poll_stop(void) {
    long e=OS(15,17,0,0,0);
    if (e&16) closing=stop=1;
    if ((e&1) && (key_event()>>8)==1) stop=1;
}
static U random_next(U seed) { return seed*1103515245+12345; }
static void cycle_init(void) {
    U seed=0x1a2b3c4d;
    for (U i=0;i<MB/2;i++) b[i]=i;
    for (U i=MB/2-1;i>0;i--) {
        seed=random_next(seed);
        U j=(seed>>8)%i, t=b[i];
        b[i]=b[j]; b[j]=t;
    }
}
static void cpu_unit(int test) {
    if (!test) {
        U x=0x12345678,y=0x9e3779b9,z=0x01234567,v=0xabcdef01;
        for (U i=0;i<50000;i++) {
            x=(((x+i)^0x55aa55aa)*3-i)*2;
            y=(((y+i)^0x33cc33cc)*3-i)*2;
            z=(((z+i)^0x0f0f0f0f)*3-i)*2;
            v=(((v+i)^0x5a5a5a5a)*3-i)*2;
        }
        sink=x^y^z^v;
    } else if (test==1) {
        float x=1,y=1.1f,z=1.2f,v=1.3f,p=1.0000151f,k=.9999847f;
        for (U i=0;i<62500;i++) {
            x=(x*p+k)*k-k; y=(y*p+k)*k-k;
            z=(z*p+k)*k-k; v=(v*p+k)*k-k;
        }
        fsink=x+y+z+v;
    } else if (test==2) copy_forward(b,a);
    else if (test==3) {
        U k=0;
        for (U i=0;i<250000;i++) k=b[b[b[b[k]]]];
        sink=k;
    } else if (test==4) {
        unsigned char *cells=(unsigned char *)b;
        __builtin_memset(cells,0,MB);
        for (int i=2;i<1000;i++) if (!cells[i])
            for (int j=i*i;j<1000000;j+=i) cells[j]=1;
        sink=cells[999999];
    } else {
        U hash=2166136261;
        for (U i=0;i<MB;i++) hash=(hash^((unsigned char *)a)[i])*16777619;
        sink=hash;
    }
}
static void line_pixels(int x,int y,int u,int v,U color) {
    int sx=x<u?1:-1,sy=y<v?1:-1,dx=(u-x)*sx,dy=(y-v)*sy,e=dx+dy;
    for (;;) {
        pixels[(y+Y)*W+x]=color;
        if (x==u && y==v) return;
        int twice=2*e;
        if (twice>=dy) {e+=dy;x+=sx;}
        if (twice<=dx) {e+=dx;y+=sy;}
    }
}
static L measure(int test) {
    if (test==3) cycle_init();
    int origin=OS(13,40,0,0,0);
    U *surface=pixels+W*Y;
    L multiplier=1, divisor=1;
    if (test==2) multiplier=2;
    if (test>=6 && test<=9) {
        multiplier=W*240; divisor=1000000;
        if (test==9) {multiplier*=4;divisor=MB;}
    }
    if (test==7) for (U i=0;i<W*240;i++) surface[i]=(i*0x030201)&0xffffff;
    L start=clock_ns(),now=start,count=0;
    do {
        U col=(count*0x123457)&0xffffff;
        if (test<6) cpu_unit(test);
        else if (test==6) box(0,Y,W,240,col);
        else if (test==8) {
            for (int j=0;j<240;j+=8)
                if (OS(13,112,b+j*W,origin+((j+Y)<<16),W|(8<<16))!=W*8*4) return 0;
        } else if (test==9) surface_store(surface,col);
        else if (test==10) {
            for (int j=0;j<1000;j++)
                line_pixels(j*7%W,j*13%240,j*29%W,j*23%240,(col+j)&0xffffff);
        } else if (test==11) {
            for (int j=0;j<50;j++) draw_text(j*11%(W-160),Y+j*17%225,col,"KolibriOS BirdBench!");
        }
        if (test>=6 && test!=8 && test!=9) present(W,H);
        count++;
        L previous=now;
        now=clock_ns();
        if (now-start>=SECOND_NS) break;
        if (now/POLL_NS!=previous/POLL_NS) poll_stop();
    } while (!stop);
    return stop?0:rate_per_second(count*multiplier,now-start,divisor);
}

static void volume_name(char *s,int slot) {
    if (slot<4) append(num(s,slot),":/");
    else append(num(append(s,"/tmp"),slot-4),"/");
}
static void scan_disks(void) {
    media=media_generation();
    available=(volume_mask()&15)|((OS(13,73,0,0,0)&1023)<<4);
    if (!(available&(1u<<target))) target=0;
    volume_name(root,target);
}
static long change(int op,const char *path) {
    return guarded(op,path,a,0,media,0);
}
static int prepare_disk(void) {
    char *p=append(append(scratch,root),"BB");
    for (int i=0;i<8;i++) {
        num(p,(clock_ticks()+i)%1000000);
        if (change(1,scratch)) continue;
        append(append(test_file,scratch),"/TEST.DAT");
        for (int j=0;j<20;j++) num(append(append(paths[j],scratch),j<10?"/F":"/D"),j);
        return 1;
    }
    return 0;
}
static int metadata(void) {
    int made=0,ok=1;
    for (;made<20;made++) if (change(made<10?5:1,paths[made])) { ok=0;break; }
    while (made>0) {
        --made;
        if (change(made<10?2:15,paths[made])) ok=0;
    }
    return ok;
}
static L disk_rate(int test) {
    int random=test==14 || test==15,reading=test==13 || test==15;
    U seed=0x12345678,block=random?4096:2*MB;
    long fd=-1;
    L result=0;
    if (test!=16) {
        if (change(5,test_file)) return 0;
        for (int i=0;i<(random?4:1);i++)
            if (guarded(18,test_file,a,2*MB,media,i*2*MB)) goto done;
        if (reading && (fd=OS(4,test_file,0,0,0))<0) goto done;
    }
    L start=clock_ns(),now=start,count=0;
    do {
        seed=random_next(seed);
        L offset=random?((seed>>8)%2048)*4096:0;
        if (test==16) {
            if (!metadata()) goto done;
        } else if (reading) {
            if (OS(7,fd,offset,0,0)!=(long)offset || OS(5,fd,b,block,0)!=block) goto done;
        } else if (guarded(18,test_file,a,block,media,offset)) goto done;
        count++;
        now=clock_ns();
        poll_stop();
    } while (!stop && now-start<SECOND_NS);
    if (!stop) result=rate_per_second(count*(test==16?40:block),now-start,test==16?1:MB);
done:
    if (fd>=0) OS(6,fd,0,0,0);
    if (test!=16 && change(2,test_file)) return 0;
    return result;
}

static U group(int s) {return (s==2?31u:63u)<<(s*6);}
static L score(int i) {return rates[i]*1000/refs[i];}
static L geometric(int s) {
    double product=1;
    int n=0;
    L high=0,low=0;
    for (int i=6*s;i<6*s+6 && i<N;i++) if (rates[i]) {
        L v=score(i);
        if (!v) v=1;
        product*=v;
        if (v>high) high=v;
        n++;
    }
    while (low<high) {
        L mid=(low+high+1)/2;
        double trial=1;
        for (int i=0;i<n;i++) trial*=mid;
        if (trial<=product) low=mid; else high=mid-1;
    }
    return low;
}
static char *field(char *p,const char *value,int width) {
    char *end=p+width;
    p=append(p,value);
    while (p<end) *p++=' ';
    return p;
}
static char *chart_row(char *p,const char *name,L value,const char *info,L maximum,int odd) {
    char numeric[24];
    num(numeric,value);
    p=field(field(field(p,name,20),numeric,8),info,16);
    int filled=value<maximum?26*value/maximum:26;
    p=append(p,odd?"<font bg=#4a90e2>":"<font bg=#2c7be5>");
    p=field(p,"",filled);
    p=append(p,odd?"</font><font bg=#e4e7ec>":"</font><font bg=#cdd2da>");
    return append(field(p,"",26-filled),"</font>\n");
}
static char *comparison(char *p) {
    // cpudb.h labels these as placeholders. Keep that distinction visible.
    static const char *const models[]={"This PC (TSC)","Intel Core i5-2400","AMD Athlon XP 2500+",
        "Intel Pentium 4","Intel Pentium III","Intel Atom N270","VIA C7"};
    static const U mhz[]={0,3100,1833,2400,1000,1600,1200};
    static const U scores[]={0,1600,360,300,180,420,150};
    L current=geometric(0);
    p=append(p,"<h3>CPU compare</h3>Other CPUs are examples from the upstream database.\n");
    for (int i=0;i<7;i++) {
        char info[32];
        append(num(info,i?mhz[i]:hz/1000000)," MHz");
        p=chart_row(p,models[i],i?scores[i]:current,info,current>1600?current:1600,i&1);
    }
    return p;
}
static char *timestamp(char *p,U date,U time) {
    p=decimal_digits(p,(date>>16)%100,2);
    p=decimal_digits(p,(date>>8)&255,2);
    p=decimal_digits(p,date&255,2);
    *p++='_';
    p=decimal_digits(p,(time>>16)&255,2);
    p=decimal_digits(p,(time>>8)&255,2);
    return decimal_digits(p,time&255,2);
}
static void results(void) {
    char *p=append(html,"<html><head><title>BirdBench</title></head><body><h1>BirdBench x86-64</h1>");
    p=append(append(p,footer),"<br>Single thread. Reference score = 1000.<pre>");
    for (int s=0;s<3;s++) if (enabled&group(s)) {
        p=append(append(p,"<h2>"),sections[s]);
        if (s==2) p=append(append(p," "),root);
        p=num(append(p," - "),geometric(s));
        p=append(p,"</h2>");
        for (int i=s*6;i<s*6+6 && i<N;i++) if (enabled&(1u<<i)) {
            if (!rates[i]) {p=append(field(p,names[i],20),"Unavailable\n");continue;}
            char info[48];
            char *fraction=decimal_digits(append(num(info,rates[i]/100),"."),rates[i]%100,2);
            append(append(fraction," "),units[i]);
            p=chart_row(p,names[i],score(i),info,3000,i&1);
        }
    }
    if ((enabled&63)==63 && geometric(0)) p=comparison(p);
    p=append(p,"</pre><p>Screen Read uses the compositor. Surface Write measures client memory.</p></body></html>");
    U date=OS(13,0,0,0,0),time=OS(13,3,0,0,0);
    for (int dest=0;dest<3;dest++) {
        if (!dest && !(available&16)) continue;
        if (dest==2 && !target) break;
        char *base=append(report,!dest?"/tmp0/":dest==1?"/":root);
        char *suffix=timestamp(append(base,"bb_"),date,time);
        for (int j=0;j<10;j++) {
            append(j?num(append(suffix,"_"),j):suffix,".htm");
            if (!guarded(5,report,html,p-html,media,0)) {
                status=report;
                if (OS(10,26,"/PROGRAMS/WEBVIEW.BIN",report,0)<0) status="Report saved. WebView unavailable.";
                return;
            }
        }
    }
    status="Could not create report on a writable disk.";
}

static void run_selected(void) {
    if (!enabled) return;
    if (media_generation()!=media) {
        scan_disks();
        status="Media changed. Select a disk and run again.";
        return;
    }
    long heap=OS(13,57,4*MB,0,0);
    if (heap<=0) {status="Not enough memory for 4 MiB work buffers.";return;}
    a=(U *)heap;b=a+MB/2;
    for (U i=0;i<MB/2;i++) a[i]=i*4;
    stop=0;
    int folder=0,total=0,index=0;
    for (int i=0;i<N;i++) {
        rates[i]=0;
        if (enabled&(1u<<i)) total++;
    }
    OS(13,99,1,0,1);
    for (int i=0;i<N && !stop;i++) if (enabled&(1u<<i)) {
        char title[64];
        char *p=append(append(title,"Running "),names[i]);
        append(num(append(num(append(p," ("),++index),"/"),total),")");
        box(0,0,W,H,BG);
        draw_text(16,12,INK,title);
        box(16,134,W-32,12,0xd6d6d6);
        box(16,134,(W-32)*index/total,12,BLUE);
        draw_text(156,166,INK,"Esc to cancel");
        present(W,H);
        if (i<12) rates[i]=measure(i);
        else {
            if (!folder) folder=prepare_disk()?1:-1;
            if (folder>0) rates[i]=disk_rate(i);
        }
        poll_stop();
    }
    int cleanup=folder==1 && change(15,scratch);
    OS(13,99,1,0,0);
    // Do not keep four MiB pinned while the report browser starts.
    OS(13,57,0,0,0);
    a=b=0;
    status=footer;
    if (!stop) results();
    if (cleanup) status="Could not remove benchmark directory.";
}
static void check_box(int x,int y,U flag,const char *title) {
    box(x,y+1,14,14,0x808080);
    box(x+1,y+2,12,12,0xffffff);
    if ((enabled&flag)==flag) {
        for (int j=0;j<4;j++) box(x+2+j,y+7+j,2,2,0x235d9a);
        for (int j=0;j<7;j++) box(x+5+j,y+10-j,2,2,0x235d9a);
    } else if (enabled&flag) box(x+3,y+7,8,3,BLUE);
    draw_text(x+20,y,INK,title);
}
static void flat(int x,const char *label,int primary) {
    box(x,220,70,24,primary?BLUE:0xd9d9d9);
    draw_text(x+20,224,primary?0xffffff:INK,label);
}
static void paint(void) {
    box(0,0,W,H,BG);
    for (int s=0;s<3;s++) {
        int x=left[s],ix=s==0?67:s==1?225:362;
        for (int j=0;j<1024;j++) pixels[(6+j/32)*W+ix+j%32]=icons[s*1024+j];
        check_box(x,52,group(s),sections[s]);
        box(x-1,74,s==2?116:140,2,0xc4c4c4);
        for (int i=s*6;i<s*6+6 && i<N;i++)
            check_box(x,82+22*(i%6),1u<<i,names[i]);
    }
    box(328,192,112,22,0xffffff);
    draw_text(332,195,INK,root);
    draw_text(424,195,INK,"v");
    flat(16,"All",0);flat(95,"None",0);flat(369,"Run",1);
    box(0,257,W,2,0xc4c4c4);
    draw_text(16,263,INK,status);
    if (menu) {
        int j=0;
        for (int slot=0;slot<14;slot++) if (available&(1u<<slot)) {
            char label[10];
            volume_name(label,slot);
            box(326,j*19,116,19,slot==(int)target?BLUE:0xffffff);
            draw_text(334,j*19+1,INK,label);
            j++;
        }
    }
    present(W,H);
}
static void choose(int x,int y) {
    if (menu) {
        menu=0;
        if (x>=326 && x<442) {
            int j=0;
            for (int slot=0;slot<14;slot++) if (available&(1u<<slot))
                if (j++==y/19) {target=slot;volume_name(root,slot);break;}
        }
        return;
    }
    if (y>=220 && y<244) {
        if (x>=16 && x<86) enabled=(1u<<N)-1;
        if (x>=95 && x<165) enabled=0;
        if (x>=369 && x<439) run_selected();
        return;
    }
    if (x<16 || x>=440) return;
    int s=x<170?0:x<328?1:2;
    if (y>=50 && y<74) {
        U mask=group(s);
        if ((enabled&mask)==mask) enabled&=~mask; else enabled|=mask;
    } else if (s==2 && y>=192 && y<214) {
        scan_disks();
        menu=1;
    } else if (y>=80 && y<212) {
        int i=s*6+(y-80)/22;
        if (i<N) enabled^=1u<<i;
    }
}
void bird_main(void) {
    enabled=(1u<<N)-1;
    scan_disks();
    long frequency=OS(13,118,0,0,0);
    hz=frequency>0?(L)frequency:0;
    char *p=num(append(footer,"TSC "),hz/1000000);
    p=num(append(p," MHz   RAM "),OS(13,85,0,0,0)/MB);
    U size=OS(13,9,0,0,0);
    p=num(append(p," MiB   Screen "),size&65535);
    num(append(p,"x"),size>>16);
    status=footer;
    while (!closing) {
        paint();
        long e=OS(15,1|2|16|2048,-1,0,0);
        if (e<0 || (e&16)) break;
        if (e&1) {
            U k=key_event()>>8;
            if (k==1) {if (menu) menu=0;else break;}
            if (k==28 && !menu) run_selected();
        }
        if (e&2) {
            U pos=click_event();
            if (pos!=~0u) choose(pos&65535,pos>>16);
        }
    }
}
