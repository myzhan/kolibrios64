#include <assert.h>
#include "../../user/freecell/classic-rules.h"

int main(void) {
    for (unsigned seed=0;seed<4096;++seed) {
        init_rules(seed);
        for (int p=0;p<16;++p) assert(!count[p]);
        for (int round=0;round<4;++round) {
            deal(seed);
            unsigned long long seen=0;
            for (int p=0;p<16;++p) {
                assert(count[p]==(p<8?6+(p<4):0));
                for (int i=0;i<count[p];++i) {
                    int c=cards[p][i];
                    assert((unsigned)c<52);
                    seen|=1ULL<<c;
                }
            }
            assert(seen==(1ULL<<52)-1);
        }
    }
    clear_table();
    cards[0][count[0]++]=4;
    cards[0][count[0]++]=0;
    cards[1][count[1]++]=5;
    cards[2][count[2]++]=6;
    click(0); click(1);
    assert(selected==0 && count[0]==2);  /* Same color. */
    click(2);
    assert(count[0]==1 && cards[2][1]==0 && selected==-1);
    click(0); click(13);
    assert(selected==0 && !count[13]);  /* Must start with an ace. */
    click(8); click(8); click(8);
    assert(count[8]==1 && selected==-1);
    click(2); click(8);
    assert(selected==2 && count[8]==1);
    click(13); click(13);
    assert(selected==-1 && cards[13][0]==0);
    click(1); click(13);
    assert(selected==1 && count[13]==1);
    click(1); click(8); click(13);
    assert(count[13]==2 && cards[13][1]==4 && !count[8]);
}
