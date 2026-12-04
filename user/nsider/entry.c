void nsider_main(void) {
    long buffer=OS(13,57,DESKTOP_W*DESKTOP_H*4,0,0,0);
    if (buffer<=0 || OS(13,28,0,0,0,0)<0) return;
    surface=(unsigned *)buffer;
    ScreenX=DESKTOP_W; ScreenY=DESKTOP_H;
    OffsetX=(ScreenX-Width)/2; OffsetY=(ScreenY-Height)/2;
    while (GAME_TYPE>=0) {
        _ksys_delay(GAME_TYPE==1?15-Max_Speed:1);
        Key=Arrow=0;
        if (OS(15,1,0,0,0,0)&1) {
            int k=keyboard_sample(),scan=k>>8;
            if (!(scan&128)) {
                Arrow=scan&127;
                Key=scan==1?27:k&255;
            }
        }
        if (GAME_TYPE==0) MainMenu();
        if (GAME_TYPE==1) GamePlay();
        if (GAME_TYPE==2) ShowHelp();
        if (GAME_TYPE==3) LevelEditor();
        if (GAME_TYPE==4) Authors();
        Update();
    }
}
