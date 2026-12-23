// MIT, Artem Yashin (2020). See LICENSE.txt.
// Native port of programs/develop/libraries/nnp/nnp.asm.
#include "nnp.h"
#ifdef NNP_HOST
#include <stdlib.h>
#include <math.h>
#define allocate malloc
#define release free
static double sigmoid(double x) {return 1/(1+exp(-x));}
#else
extern void *allocate(unsigned long);
extern void release(void *);
extern __attribute__((visibility("hidden"))) double sigmoid(double);
#endif
static double dsigmoid(double y) {return y*(1-y);}
// K64 provides allocation directly, without the legacy callback table.
int lib_init(void) {return 0;}
void NNP_Destroy(NeuralNetwork *n) {
    if (!n) return;
    if (n->layers) release(n->layers);
    *n=(NeuralNetwork){0};
}
void NNP_Reset(NeuralNetwork *n) {
    for (unsigned i=0;i<n->layers_length;i++) {
        Layer l=n->layers[i];
        for (unsigned j=0;j<l.c_size;j++) {
            l.neurons[j]=0;
            l.biases[j]=2*nnp_random(&n->seed)-1;
            for (unsigned k=0;k<l.n_size;k++) l.weights[j][k]=2*nnp_random(&n->seed)-1;
        }
    }
}
int NNP_Create(NeuralNetwork *n,double rate,Activation act,Activation deriv,
               const unsigned *sizes,unsigned count) {
    if (!n || n->layers || !sizes || count<2 || !__builtin_isfinite(rate)) return -1;
    // Limit arithmetic to one request representable by PROCESS_BLOCK_ALLOC.
    unsigned max=0;
    unsigned long total=sizeof(Layer)*count;
    for (unsigned i=0;i<count;i++) {
        unsigned w=sizes[i],h=i+1<count?sizes[i+1]:0;
        if (!w || w>0x7fffffff/24 || h>0x7fffffff/24) return -1;
        total+=w*(24UL+8UL*h);
        if (total>0x7fffffff) return -1;
        if (w>max) max=w;
    }
    total+=24UL*max;
    if (total>0x7fffffff) return -1;
    Layer *layers=allocate(total);
    if (!layers) return -1;
    double *p=(double *)(layers+count);
    for (unsigned i=0;i<count;i++) {
        Layer *l=layers+i;
        l->c_size=sizes[i];
        l->n_size=i+1<count?sizes[i+1]:0;
        l->neurons=p; p+=l->c_size;
        l->biases=p; p+=l->c_size;
        l->weights=(double **)p; p+=l->c_size;
        for (unsigned j=0;j<l->c_size;j++) {
            l->weights[j]=p;
            p+=l->n_size;
        }
    }
    *n=(NeuralNetwork){rate,layers,count,0,act?act:sigmoid,deriv?deriv:dsigmoid,p,p+max,p+2*max};
    NNP_Reset(n);
    return 0;
}
double *NNP_FeedForward(NeuralNetwork *n,const double *input) {
    if (!n || !n->layers || !input) return 0;
    Layer *l=n->layers;
    for (unsigned j=0;j<l->c_size;j++) l->neurons[j]=input[j];
    for (unsigned i=1;i<n->layers_length;i++,l++) {
        for (unsigned j=0;j<l->n_size;j++) {
            double sum=0;
            for (unsigned k=0;k<l->c_size;k++) sum+=l->neurons[k]*l->weights[k][j];
            l[1].neurons[j]=n->activation(sum+l[1].biases[j]);
        }
    }
    return l->neurons;
}
void NNP_BackPropagation(NeuralNetwork *n,const double *target) {
    if (!n || !n->layers || !target) return;
    Layer *l=n->layers+n->layers_length-1;
    for (unsigned j=0;j<l->c_size;j++) n->errors[j]=target[j]-l->neurons[j];
    while (l>n->layers) {
        --l;
        for (unsigned j=0;j<l->n_size;j++) {
            double g=n->derivative(l[1].neurons[j])*n->errors[j]*n->learningRate;
            n->gradients[j]=g;
            l[1].biases[j]+=g;
        }
        // Propagate the unscaled errors through the old weights, as in
        // nnp.asm. Updating each row afterwards avoids a delta allocation.
        for (unsigned k=0;k<l->c_size;k++) {
            double error=0;
            for (unsigned j=0;j<l->n_size;j++) {
                error+=l->weights[k][j]*n->errors[j];
                l->weights[k][j]+=n->gradients[j]*l->neurons[k];
            }
            n->errorsNext[k]=error;
        }
        double *tmp=n->errors;
        n->errors=n->errorsNext;
        n->errorsNext=tmp;
    }
}
#include "model.h"
