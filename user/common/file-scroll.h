// Shared vertical track in client pixels. The two endpoints must select
// exactly the first and last page even when the thumb has a minimum size.
typedef struct { int length, travel, limit, offset; } FileScroll;
static FileScroll file_scroll(int height,int rows,int count,int top) {
    FileScroll s={height,0,0,0};
    if(count>rows && height>10) {
        s.length=height*rows/count;
        if(s.length<9) s.length=9;
        s.travel=height-s.length;
        s.limit=count-rows;
        s.offset=top*s.travel/s.limit;
    }
    return s;
}
static int file_scroll_drag(FileScroll s,int offset) {
    if(offset<=0 || !s.travel) return 0;
    if(offset>=s.travel) return s.limit;
    return (offset*s.limit+s.travel/2)/s.travel;
}
