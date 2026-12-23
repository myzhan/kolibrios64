/* Rendering for programs/games/life3. The original toolbar PNG is a
 * vertical strip of ten 21x21 icons, stored here as packed BGRX. */
static const int icon_x[10]={5,35,60,85,115,140,170,195,220,245};
static int zoom;
static long origin_x,origin_y;
static unsigned age_color[64];

/* middle_colors truncates each channel before averaging. A linear ramp
 * would produce different colors, particularly at the youngest ages. */
static void middle_colors(int lo,int hi) {
    int mid=(lo+hi)/2;
    if (mid==lo) return;
    age_color[mid]=((age_color[lo]&0xfefefe)+(age_color[hi]&0xfefefe))>>1;
    middle_colors(lo,mid);
    middle_colors(mid,hi);
}

static void reset_view(void) {
    if (!zoom) {
        zoom=3;
        age_color[0]=0xff0000;
        age_color[63]=0x0000ff;
        middle_colors(0,63);
    }
    origin_x=W/2/zoom;
    origin_y=(H-35)/2/zoom;
}

static void resize_view(int old_w,int old_h) {
    origin_x+=W/2/zoom-old_w/2/zoom;
    origin_y+=(H-35)/2/zoom-(old_h-35)/2/zoom;
}

static void view_action(int button) {
    int next=zoom;
    switch (button) {
    case 9: if (zoom<16) ++next; break;
    case 10: if (zoom>1) --next; break;
    case 11: origin_y+=(H-35)/4/zoom; return;
    case 12: origin_y-=(H-35)/4/zoom; return;
    case 13: origin_x+=W/4/zoom; return;
    case 14: origin_x-=W/4/zoom; return;
    default: return;
    }
    origin_x+=W/2/next-W/2/zoom;
    origin_y+=(H-35)/2/next-(H-35)/2/zoom;
    zoom=next;
}

static void draw_cell(int x,int y,unsigned age) {
    long left=(origin_x+x)*zoom, top=(origin_y+y)*zoom;
    if (left<0 || left>=W || top<0 || top>=H-35) return;
    rect((int)left,(int)top+35,zoom,zoom,age_color[age<64 ? age : 63]);
}

static void counter(int y,const char *label,unsigned value,int width) {
    char digits[6];
    digits[width]=0;
    while (width) {
        digits[--width]='0'+value%10;
        value/=10;
    }
    text(295,y,label,colors[8]);
    text(367,y,digits,colors[8]);
}

static void paint(void) {
    rect(0,0,W,35,colors[5]);
    const unsigned *icons=toolbar_icons();
    for (int i=0;i<10;++i)
        for (int y=0;y<21 && y+5<H;++y)
            for (int x=0;x<21 && icon_x[i]+x<W;++x)
                pixels[(y+5)*W+icon_x[i]+x]=icons[(i*21+y)*21+x];
    counter(5,"      Zoom:",zoom,2);
    counter(14,"Generation:",generation,5);
    counter(23,"Population:",population,5);
    rect(0,35,W,H-35,0xffffd0);
    each_cell(draw_cell);
}
