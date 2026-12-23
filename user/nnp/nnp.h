// MIT, Artem Yashin (2020). Native SysV AMD64 adaptation of nnp.asm.
#ifndef K64_NNP_H
#define K64_NNP_H
#define NNP_FF_JSON 0x6e6f736a
typedef double (*Activation)(double);
typedef struct {
    unsigned c_size,n_size;
    double *neurons,*biases,**weights;
} Layer;
typedef struct {
    double learningRate;
    Layer *layers;
    unsigned layers_length,seed;
    Activation activation,derivative;
    double *errors,*errorsNext,*gradients;
} NeuralNetwork;
#ifdef NNP_CLIENT
#define NNP_ENTRY(ret,name) static ret (*name)
#else
#define NNP_ENTRY(ret,name) ret name
#endif
NNP_ENTRY(int,lib_init)(void);
// Zero-initialize before Create. Returns 0 on success. Null callbacks
// select the original sigmoid and its derivative, evaluated on the output.
NNP_ENTRY(int,NNP_Create)(NeuralNetwork *,double,Activation,Activation,const unsigned *,unsigned);
NNP_ENTRY(void,NNP_Reset)(NeuralNetwork *);
NNP_ENTRY(double *,NNP_FeedForward)(NeuralNetwork *,const double *);
NNP_ENTRY(void,NNP_BackPropagation)(NeuralNetwork *,const double *);
// Get returns bytes excluding NUL, or -1 on error. Use NULL,0 for sizing.
// Set accepts the original JSON fragment or a complete object with the same
// fields in the same order. It returns NULL on success or an error message.
NNP_ENTRY(long,NNP_GetMemData)(const NeuralNetwork *,unsigned,char *,unsigned long);
NNP_ENTRY(const char *,NNP_SetMemData)(NeuralNetwork *,unsigned,const char *,unsigned long);
NNP_ENTRY(void,NNP_Destroy)(NeuralNetwork *);
#undef NNP_ENTRY
static inline double nnp_random(unsigned *seed) {
    *seed=*seed*22695477u+1;
    return (*seed&65535)/65536.0;
}
#endif
