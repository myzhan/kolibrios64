// The original recursively opened another dialog on every +/- key.
// Keep the 0.1 to 10 days/sec scale in tenths to make 0.9 -> 1.0 exact.
double showChangeSpeedDialog() {
    int rate=(int)(day_step*10+0.5);
    for(;;) {
        string msg=txt(daysPerSecond,rate/10);
        if(rate<10) msg+=txt(".%d",rate);
        if(rate==100) msg+=" max";
        if(rate==1) msg+=" min";
        drawModalWindow(msg.c_str(),changeSpeedTitle,changeSpeedButtons);
        char key=getAnswer('+','-','Y','y');
        if(key=='y' || key=='Y') return rate/10.0;
        if(key=='+' && rate<100) rate+=rate>=10 ? 10 : 1;
        if(key=='-' && rate>1) rate-=rate>10 ? 10 : 1;
    }
}
