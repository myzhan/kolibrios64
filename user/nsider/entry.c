void nsider_main(void) {
    long size=acquire_screen();
    if (size<0) return;
    ScreenX=size&65535; ScreenY=size>>16;
    side=ScreenY<Height?ScreenY:Height;
    OffsetX=(ScreenX-side)/2; OffsetY=(ScreenY-side)/2;
    long buffer=OS(13,57,(Width*Height+ScreenX*STRIPE_ROWS)*sizeof(unsigned),0,0,0);
    if (buffer<=0) return;
    surface=(unsigned *)buffer;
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
