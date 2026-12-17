// Vox Creator uses three consecutive front-facing X/Z sections. Each source
// is top-down RGB with black pixels omitted from the silhouette.
typedef struct {
    U *texture[3], *ring[3];
    int width[3],size,y;
} Sections;
static void creator_section(Sections *s,int y) {
    int n=s->size;
    U *dst=s->ring[y%3],*top=s->texture[0]+(n-1-y)*n;
    for(int x=0;x<n;x++) {
        int first=1;
        for(int row=0;row<n;row++) {
            U color=top[x]?s->texture[2][row*n+x]:0;
            if(color && first) {color=top[x];first=0;}
            dst[row*n+x]=color;
        }
    }
    for(int row=0;row<n;row++) {
        U c=s->texture[1][row*n+y];
        for(int x=n-1;x>=0;x--) {
            U *v=dst+row*n+x;
            if(!c) *v=0;
            else if(*v) {*v=c;break;}
        }
    }
}
static int prepare_sections(Sections *s,Tree *t,int append,U *scratch) {
    int n=s->width[0];
    if(n<3 || n>1024 || s->width[1]!=n || s->width[2]!=n) return 0;
    int level=0;
    while((1<<level)<n) level++;
    if(!append) {
        static const Byte empty[]={2,0,0,0,0,1,2,3,4,5,6,7,0,0,0,0};
        decode_tree(t,empty,sizeof empty);
    }
    t->header[0]=level;
    s->size=n;s->y=0;
    for(int i=0;i<3;i++) s->ring[i]=scratch+i*n*n;
    creator_section(s,0);
    return 1;
}
// One plane per scheduler turn lets Stop leave a valid partial model.
static int next_section(Sections *s,Tree *t) {
    int n=s->size,y=s->y;
    if(y>=n) return 0;
    if(y+1<n) creator_section(s,y+1);
    U *prev=s->ring[(y+2)%3],*cur=s->ring[y%3],*next=s->ring[(y+1)%3];
    for(int row=0;row<n;row++) for(int x=0;x<n;x++) {
        int i=row*n+x;
        if(!cur[i]) continue;
        if(y && y+1<n && row && row+1<n && x && x+1<n &&
           prev[i] && next[i] && cur[i-1] && cur[i+1] && cur[i-n] && cur[i+n]) continue;
        if(voxel(t,x,y,n-1-row,cur[i],1)==EMPTY) return -1;
    }
    return ++s->y<n;
}
