#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../../user/cnc_editor/document.h"

static NcDocument doc;
static char input[NC_MAX_BYTES], output[NC_MAX_BYTES];
int main(void) {
    FILE *f=fopen("user/cnc_editor/kolibri.NC","rb");
    assert(f);
    int size=(int)fread(input,1,sizeof input,f);
    assert(feof(f) && !ferror(f));
    fclose(f);
    assert(nc_parse(&doc,input,size) && doc.count==552);
    int lengths[3]={511,11,14}, runs=0;
    for(int i=0;i<doc.count;) {
        if(!doc.row[i].point) {i++;continue;}
        int first=i;
        while(i<doc.count && doc.row[i].point) i++;
        assert(runs<3 && i-first==lengths[runs]);
        runs++;
    }
    assert(runs==3 && nc_write(&doc,output,size)==size && !memcmp(input,output,size));
    assert(nc_write(&doc,output,size-1)==-1);
    doc.row[5].selected=doc.row[6].selected=1;
    assert(!nc_shift(&doc,0,doc.count,-1));
    assert(nc_shift(&doc,0,doc.count,1)==2 && nc_shift(&doc,0,doc.count,-1)==2);
    assert(nc_write(&doc,output,size)==size && !memcmp(input,output,size));
    const char src[]=";comment\nG1 F100 Z0\r\n x-1.2Y+.50 Z3 ; A\rX2 Y4";
    const char want[]=";comment\nG1 F100 Z0\r\n x12.375Y+.50 Z3 ; A\rX2 Y-0.000001";
    assert(nc_parse(&doc,src,sizeof src-1) && doc.count==4);
    assert(!nc_parse(&doc,"A\0B",3) && doc.source==src);
    assert(!nc_set(doc.row+1,0,0) && !nc_set(doc.row+2,1,1000001));
    assert(nc_set(doc.row+2,0,12.375) && nc_set(doc.row+3,1,-0.000001));
    assert(nc_write(&doc,output,sizeof output)==sizeof want-1 && !memcmp(output,want,sizeof want-1));
    puts("PASS CNC command grouping, point order, bounded edits and lossless NC round trip");
}
