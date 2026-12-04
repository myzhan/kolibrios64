/* External levels are optional in the stock distribution. Ignore incomplete
 * packs and malformed maps, keeping all seven built-in levels playable. */
void load_external_levels() {
    long fd=native_call(4,(long)"/PROGRAMS/KOSLEVEL.PAK",0,0,0);
    if(fd<0) return;
    if(native_call(5,fd,(long)external_levels_count,1,0)!=1 || !external_levels_count[0]) {
        native_call(6,fd,0,0,0); return;
    }
    int total=400*external_levels_count[0], got=0;
    Byte *maps=new Byte[total];
    while(got<total) {
        long n=native_call(5,fd,(long)(maps+got),total-got,0);
        if(n<=0) break;
        got+=n;
    }
    native_call(6,fd,0,0,0);
    if(got==total) {
        for(int level=0;level<total;level+=400) {
            int players=0;
            for(int i=0;i<400;++i) {
                int cell=maps[level+i];
                if(cell>4) { delete[] maps; return; }
                players+=cell==2;
            }
            if(players!=1) { delete[] maps; return; }
        }
        externallevels=maps; external_levels_available=true;
    } else delete[] maps;
}
