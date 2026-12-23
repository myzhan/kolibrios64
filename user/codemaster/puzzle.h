// Native port of programs/games/codemaster/kolibri_puzzle.asm.
#define INTERVAL 0
enum { PUZZLE_TITLE, PUZZLE_PLAY, PUZZLE_SOLVED };
static int puzzle_scene;
static unsigned char rotations[64];

static void init(void) {
    puzzle_scene=PUZZLE_TITLE;
    for(int i=0;i<64;i++) rotations[i]=0;
}

static void draw_piece(int tile) {
    int left=(tile%8)*64, top=(tile/8)*64;
    int rotation=rotations[tile];
    for(int y=0;y<64;y++) for(int x=0;x<64;x++) {
        int u=rotation&1 ? y : x;
        int v=rotation&1 ? x : y;
        if(rotation>=2) u=63-u;
        if(rotation==1 || rotation==2) v=63-v;
        dot(64+left+x,64+top+y,pixel(IMG_KOLIBRI,left+u,top+v));
    }
}

static void draw(void) {
    image(IMG_WOOD1,0,0);
    image(IMG_WOOD1,0,576);
    image(IMG_WOOD2,0,64);
    image(IMG_WOOD2,576,64);
    image(IMG_X,600,8);
    for(int i=0;i<64;i++) draw_piece(i);
    if(puzzle_scene==PUZZLE_TITLE)
        outline(64,64,512,512,WHITE);
    if(puzzle_scene==PUZZLE_PLAY)
        for(int i=0;i<64;i++) outline(64+(i%8)*64,64+(i/8)*64,64,64,WHITE);
    if(puzzle_scene==PUZZLE_SOLVED) tint(IMG_SOLVED,132,13,WHITE,0);
    else tint(IMG_LOGO2,180,13,WHITE,0);
}

static int input(int ch,int scan,int x,int y,int press,int down,int tick) {
    (void)ch; (void)scan; (void)down; (void)tick;
    if(!press) return 0;
    if((unsigned)(x-600)<32 && (unsigned)(y-8)<32) return -1;
    if(puzzle_scene!=PUZZLE_PLAY) {
        // The original also randomizes the preview after a solved round.
        for(int i=0;i<64;i++) rotations[i]=1+rnd(3);
        puzzle_scene=puzzle_scene==PUZZLE_TITLE ? PUZZLE_PLAY : PUZZLE_TITLE;
        return 1;
    }
    if((unsigned)(x-64)>=512 || (unsigned)(y-64)>=512) return 0;
    int i=(y-64)/64*8+(x-64)/64;
    rotations[i]=(rotations[i]+1)&3;
    for(int j=0;j<64;j++) if(rotations[j]) return 1;
    puzzle_scene=PUZZLE_SOLVED;
    return 1;
}
