    /* A single scan finds the same three nearest points. All coordinates
       are integral, so we can order squared distances before taking roots. */
    for (i=0;i<ts;i++) for (j=0;j<ts;j++) {
        int a=ts*ts,b=a,c=a;
        for (p=0;p<num_points;p++) {
            dx=abs(j-x[p]);
            dy=abs(i-y[p]);
            if (cyclic) {
                if (dx>ts/2) dx=ts-dx;
                if (dy>ts/2) dy=ts-dy;
            }
            int d=dx*dx+dy*dy;
            if (d<a) { c=b; b=a; a=d; }
            else if (d<b) { c=b; b=d; }
            else if (d<c) c=d;
        }
        float v=k1*rs_pow(sqrtf(a),pow1);
        if (k2!=0) v+=k2*rs_pow(sqrtf(b),pow2);
        if (k3!=0) v+=k3*rs_pow(sqrtf(c),pow3);
        rs_gen_reg.tex[dest*rs_gen_reg.tex_length+i*ts+j]=v;
    }
