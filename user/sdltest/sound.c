// Callback-driven oscilloscope. With no WAV file, play a stereo test chord.
typedef struct {
    Uint8 *wav;
    Uint32 size,at;
    unsigned left,right,volume;
    SDL_AudioSpec stream;
    int trace[2][320];
} Scope;

static int triangle(unsigned *phase,unsigned frequency) {
    *phase=(*phase+frequency)%44100;
    return (*phase<22050 ? *phase : 44100-*phase)-11025;
}
static void sound_callback(void *opaque,Uint8 *stream,int bytes) {
    Scope *s=opaque;
    if (s->wav) {
        unsigned done=0;
        while (done<(unsigned)bytes) {
            unsigned n=s->size-s->at;
            if (n>(unsigned)bytes-done) n=bytes-done;
            SDL_MixAudio(stream+done,s->wav+s->at,n,s->volume);
            s->at=(s->at+n)%s->size;
            done+=n;
        }
    } else {
        short *out=(short *)stream;
        for (int i=0;i<bytes/2;i+=2) {
            out[i]=triangle(&s->left,440)*(int)s->volume/128;
            out[i+1]=triangle(&s->right,660)*(int)s->volume/128;
        }
    }
    unsigned step=(s->stream.format&255)/8;
    for (unsigned i=0;i<320;i++) {
        unsigned pos=i*s->stream.channels*step;
        for (unsigned c=0;c<2;c++) {
            unsigned offset=pos+(s->stream.channels==2 ? c*step : 0);
            s->trace[c][i]=sample_read(stream+offset,s->stream.format)/1024;
        }
    }
}
static void draw_scope(SDL_Surface *display,Scope *s) {
    int lines[2][320];
    SDL_LockAudio();
    for (int c=0;c<2;c++) for (int i=0;i<320;i++) lines[c][i]=s->trace[c][i];
    SDL_UnlockAudio();
    SDL_FillRect(display,0,0x102030);
    int paused=SDL_GetAudioStatus()==SDL_AUDIO_PAUSED;
    for (int c=0;c<2;c++) {
        int center=40+80*c;
        SDL_Rect axis={0,center,320,1};
        SDL_FillRect(display,&axis,0x38536a);
        for (int i=0;i<320;i++) {
            int a=lines[c][i ? i-1 : 0],b=lines[c][i];
            if (a>b) { int t=a; a=b; b=t; }
            SDL_Rect bar={i,center-b,1,b-a+1};
            SDL_FillRect(display,&bar,paused ? 0xbcbcbc : c ? 0xf4b44c : 0x4cd8be);
        }
    }
    SDL_Rect volume={0,160,s->volume*320/128,4};
    if (volume.w) SDL_FillRect(display,&volume,paused ? 0xbcbcbc : 0x62aaff);
    SDL_Flip(display);
}
static int sound_demo(const char *path) {
    Scope scope={.volume=128};
    if (SDL_Init(SDL_INIT_AUDIO|SDL_INIT_VIDEO)<0) return 1;
    SDL_Surface *display=SDL_SetVideoMode(320,164,32,0);
    if (!display) return 1;
    SDL_AudioSpec spec={.freq=44100,.format=AUDIO_S16SYS,.channels=2};
    if (*path && !SDL_LoadWAV(path,&spec,&scope.wav,&scope.size)) {
        SDL_WM_SetCaption("Invalid PCM WAV - Esc",0);
        SDL_FillRect(display,0,0x801010);
        SDL_Flip(display);
        SDL_Event e;
        while (SDL_WaitEvent(&e) && e.type!=SDL_QUIT && e.type!=SDL_KEYDOWN) {}
        return 1;
    }
    spec.samples=512;
    spec.callback=sound_callback;
    spec.userdata=&scope;
    int status=1;
    if (SDL_OpenAudio(&spec,&scope.stream)<0) goto done;
    SDL_WM_SetCaption("SDL Audio - Space pause, Up/Down volume",0);
    SDL_PauseAudio(0);
    int quit=0;
    while (!quit && SDL_GetAudioStatus()!=SDL_AUDIO_STOPPED) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type==SDL_QUIT) { quit=1; break; }
            if (e.type!=SDL_KEYDOWN) continue;
            int code=e.key.keysym.sym;
            if (code==SDLK_ESCAPE) { quit=1; break; }
            if (code==SDLK_SPACE) SDL_PauseAudio(SDL_GetAudioStatus()==SDL_AUDIO_PLAYING);
            SDL_LockAudio();
            if (code==SDLK_UP && scope.volume<128) scope.volume+=16;
            if (code==SDLK_DOWN && scope.volume) scope.volume-=16;
            SDL_UnlockAudio();
        }
        draw_scope(display,&scope);
        SDL_Delay(20);
    }
    status=!quit;
    SDL_CloseAudio();
done:
    SDL_FreeWAV(scope.wav);
    return status;
}
