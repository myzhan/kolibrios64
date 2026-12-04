int beat_main(void) {
    sc.work=0xe6e6e6;sc.work_button=0xcccccc;sc.work_button_text=0x222222;
    sc.work_graph=0xf4f4f4;sc.work_text=0x222222;
    _ksys_draw_bar(0,0,BW,BH,sc.work);
    showCounterIndicator();showMeterIndicator();setTempoSelectorByTempo(&tempo,&tempoSelector);
    showTempoBar1(tempoSelector);showTempoBar2(tempo);showMeterBar(meter);showStartButton();
    _ksys_write_text(94,153,sc.work_text,"Author: JohnXenox",0);
    unsigned long deadline=0;
    for(;;) {
        unsigned long now=clock_ticks();
        if(!startButtonBit)deadline=0;
        else if(!deadline || now>=deadline) {
            counter=counter<meter?counter+1:1;
            int audio=OS(13,62,0,0,0);
            if(audio>=0)audio=play_sample(accentBeatFlags[counter-1]?"/SOUND/BEEP1.RAW":"/SOUND/BEEP2.RAW");
            if(audio && audio!=-12) {
                _ksys_draw_bar(8,150,310,22,sc.work);
                _ksys_write_text(15,153,0xaa0000,"Audio unavailable",0);
            }
            showCounterIndicator();
            unsigned step=6000/(unsigned)tempo;
            deadline=(deadline?deadline:now)+step;
            if(deadline<=now)deadline=now+step;
        }
        now=clock_ticks();
        switch(wait_ui(startButtonBit?(deadline>now?(long)(deadline-now):0):-1)) {
