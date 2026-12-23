#include <assert.h>
#include <stdio.h>
#include <math.h>
#include <string.h>
#include "nnp.h"

static double identity(double x) {return x;}
static double one(double x) {(void)x;return 1;}
int main(void) {
    NeuralNetwork n={0};
    unsigned dims[]={2,3,3,2},bad[]={2,0,2};
    assert(lib_init()==0);
    assert(NNP_Create(&n,.01,0,0,bad,3)<0);
    assert(!NNP_Create(&n,.01,0,0,dims,4));
    assert(n.layers[0].biases[0]==1./32768-1);
    double input[]={.25,-.125},target[]={1,0};
    double initial=NNP_FeedForward(&n,input)[0];
    for (int k=0;k<200;k++) {
        NNP_FeedForward(&n,input);
        NNP_BackPropagation(&n,target);
    }
    double trained=NNP_FeedForward(&n,input)[0];
    assert(trained>initial);
    char json[4096],old[4096];
    long len=NNP_GetMemData(&n,NNP_FF_JSON,NULL,0);
    assert(len>0 && len<(long)sizeof json);
    assert(NNP_GetMemData(&n,NNP_FF_JSON,json,len)<0);
    assert(NNP_GetMemData(&n,NNP_FF_JSON,json,len+1)==len);
    NNP_Reset(&n);
    double reset=NNP_FeedForward(&n,input)[0];
    assert(reset!=trained);
    for (long i=0;i<len-1;i++) {
        assert(NNP_SetMemData(&n,NNP_FF_JSON,json,i));
        assert(NNP_FeedForward(&n,input)[0]==reset);
    }
    assert(!NNP_SetMemData(&n,NNP_FF_JSON,json,len));
    assert(fabs(NNP_FeedForward(&n,input)[0]-trained)<1e-13);
    // The original NNP_GetMemData writes neither enclosing braces nor
    // strict JSON. It adds a trailing comma after the last layer.
    strcpy(old,json+1);
    strcpy(strrchr(old,'}'),"");
    strcpy(strrchr(old,']'),",\n]");
    NNP_Reset(&n);
    assert(!NNP_SetMemData(&n,NNP_FF_JSON,old,strlen(old)));
    assert(fabs(NNP_FeedForward(&n,input)[0]-trained)<1e-13);
    strstr(json,"\"c_size\": 2")[10]='4';
    assert(NNP_SetMemData(&n,NNP_FF_JSON,json,len));
    assert(fabs(NNP_FeedForward(&n,input)[0]-trained)<1e-13);
    NNP_Destroy(&n);
    NNP_Destroy(&n);
    unsigned tiny[]={2,1};
    assert(!NNP_Create(&n,.25,identity,one,tiny,2));
    n.layers[0].weights[0][0]=2;
    n.layers[0].weights[1][0]=4;
    n.layers[1].biases[0]=0;
    assert(NNP_FeedForward(&n,input)[0]==0);
    NNP_BackPropagation(&n,target);
    assert(n.layers[0].weights[0][0]==2.0625 && n.layers[1].biases[0]==.25);
    NNP_Destroy(&n);
    puts("PASS NNP custom callbacks, training, JSON, legacy fragments, truncation and topology checks");
}
