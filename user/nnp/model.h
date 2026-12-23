// NNP model interchange. Read the original unwrapped fragment as well as
// complete JSON. Layer dimensions always come from the destination network.
typedef struct { char *data; unsigned long pos,cap; int bad; } Writer;
static void put(Writer *w,char c) {
    if (w->pos<w->cap) w->data[w->pos]=c;
    w->pos++;
}
static void literal(Writer *w,const char *p) {while (*p) put(w,*p++);}
static void integer(Writer *w,unsigned n) {
    char buf[10];
    unsigned k=0;
    do {buf[k++]='0'+n%10;n/=10;} while(n);
    while(k) put(w,buf[--k]);
}
static void number(Writer *w,double v) {
    if (!__builtin_isfinite(v)) {w->bad=1;return;}
    if (v==0) {put(w,'0');return;}
    if (v<0) {put(w,'-');v=-v;}
    int exp=0;
    long double x=v;
    while (x>=10) {x/=10;exp++;}
    while (x<1) {x*=10;exp--;}
    // Seventeen significant digits, including the digit before the point.
    unsigned long m=(unsigned long)(x*10000000000000000UL+0.5);
    if (m==100000000000000000UL) {m/=10;exp++;}
    char buf[17];
    for (int j=16;j>=0;j--) {buf[j]='0'+m%10;m/=10;}
    int end=16;
    while (end && buf[end]=='0') end--;
    put(w,buf[0]);
    if (end) put(w,'.');
    for (int j=1;j<=end;j++) put(w,buf[j]);
    if (exp) {
        put(w,'e');
        if (exp<0) {put(w,'-');exp=-exp;}
        integer(w,exp);
    }
}
static void vector(Writer *w,const double *p,unsigned n) {
    put(w,'[');
    for (unsigned j=0;j<n;j++) {
        if (j) literal(w,", ");
        number(w,p[j]);
    }
    put(w,']');
}
long NNP_GetMemData(const NeuralNetwork *n,unsigned format,char *data,unsigned long cap) {
    if (!n || !n->layers || format!=NNP_FF_JSON || (!data && cap)) return -1;
    Writer w={data,0,cap,0};
    literal(&w,"{\"learningRate\": ");
    number(&w,n->learningRate);
    literal(&w,",\n\"layers_length\": ");
    integer(&w,n->layers_length);
    literal(&w,",\n\"layers\": [");
    for (unsigned i=0;i<n->layers_length;i++) {
        const Layer *l=n->layers+i;
        if (i) put(&w,',');
        literal(&w,"\n\t{\"c_size\": ");integer(&w,l->c_size);
        literal(&w,",\n\t\"n_size\": ");integer(&w,l->n_size);
        literal(&w,",\n\t\"neurons\": ");vector(&w,l->neurons,l->c_size);
        literal(&w,",\n\t\"biases\": ");vector(&w,l->biases,l->c_size);
        literal(&w,",\n\t\"weights\": [");
        if (l->n_size) for (unsigned k=0;k<l->c_size;k++) {
            if (k) put(&w,',');
            literal(&w,"\n\t\t");
            vector(&w,l->weights[k],l->n_size);
        }
        literal(&w,"]}");
    }
    literal(&w,"\n]}\n");
    if (w.bad || (data && cap<=w.pos)) {
        if (cap) data[0]=0;
        return -1;
    }
    if (data) data[w.pos]=0;
    return w.pos;
}
typedef struct {const char *p,*end;int apply;} Reader;
static void space(Reader *r) {
    while(r->p<r->end && (*r->p==' ' || *r->p=='\r' || *r->p=='\n' || *r->p=='\t')) r->p++;
}
static int take(Reader *r,const char *s) {
    space(r);
    const char *p=r->p;
    while (*s) if (p==r->end || *p++!=*s++) return 0;
    r->p=p;
    return 1;
}
static int digit(Reader *r) {return r->p<r->end && *r->p>='0' && *r->p<='9';}
static int read_number(Reader *r,double *dest) {
    space(r);
    int sign=take(r,"-"),power=0;
    if (!digit(r)) return 0;
    long double x=0;
    do {x=10*x+(*r->p++-'0');} while(digit(r));
    if (take(r,".")) {
        if (!digit(r)) return 0;
        do {
            if (--power < -1000) return 0;
            x=10*x+(*r->p++-'0');
        } while(digit(r));
    }
    if (take(r,"e") || take(r,"E")) {
        int e=0,neg=take(r,"-");
        if (!neg) take(r,"+");
        if (!digit(r)) return 0;
        do {
            e=e*10+(*r->p++-'0');
            if (e>1000) return 0;
        } while(digit(r));
        power+=neg?-e:e;
    }
    for (;power<0;power++) x/=10;
    for (;power>0;power--) x*=10;
    double v=sign?-x:x;
    if (!__builtin_isfinite(v)) return 0;
    *dest=v;
    return 1;
}
static int dimension(Reader *r,const char *name,unsigned expected) {
    double v;
    return take(r,name) && take(r,":") && read_number(r,&v) && v==expected;
}
static int read_vector(Reader *r,double *dst,unsigned n) {
    if (!take(r,"[")) return 0;
    for (unsigned i=0;i<n;i++) {
        double v;
        if ((i && !take(r,",")) || !read_number(r,&v)) return 0;
        if (r->apply) dst[i]=v;
    }
    return take(r,"]");
}
static const char *read_model(Reader *r,NeuralNetwork *n) {
    int wrapped=take(r,"{");
    double rate;
    if (!take(r,"\"learningRate\"") || !take(r,":") || !read_number(r,&rate)) return "Missing learning rate";
    if (!take(r,",") || !dimension(r,"\"layers_length\"",n->layers_length)) return "Wrong layer count";
    if (!take(r,",") || !take(r,"\"layers\"") || !take(r,":") || !take(r,"[")) return "Missing layers";
    for (unsigned i=0;i<n->layers_length;i++) {
        Layer *l=n->layers+i;
        if ((i && !take(r,",")) || !take(r,"{") || !dimension(r,"\"c_size\"",l->c_size) ||
            !take(r,",") || !dimension(r,"\"n_size\"",l->n_size)) return "Wrong layer dimensions";
        if (!take(r,",") || !take(r,"\"neurons\"") || !take(r,":") ||
            !read_vector(r,l->neurons,l->c_size)) return "Invalid neurons";
        if (!take(r,",") || !take(r,"\"biases\"") || !take(r,":") ||
            !read_vector(r,l->biases,l->c_size)) return "Invalid biases";
        if (!take(r,",") || !take(r,"\"weights\"") || !take(r,":") || !take(r,"[")) return "Missing weights";
        if (l->n_size) for (unsigned k=0;k<l->c_size;k++) {
            if ((k && !take(r,",")) || !read_vector(r,l->weights[k],l->n_size)) return "Invalid weights";
        }
        if (!take(r,"]") || !take(r,"}")) return "Truncated layer";
    }
    if (!wrapped) take(r,",");
    if (!take(r,"]") || (wrapped && !take(r,"}"))) return "Incomplete model";
    space(r);
    if (r->p!=r->end) return "Trailing data";
    if (r->apply) n->learningRate=rate;
    return 0;
}
const char *NNP_SetMemData(NeuralNetwork *n,unsigned format,const char *data,unsigned long len) {
    if (!n || !n->layers || format!=NNP_FF_JSON || !data || len>0x7fffffff) return "Invalid model input";
    if (len && !data[len-1]) len--;
    // Validate the entire file before touching the active network.
    Reader parse={data,data+len,0};
    const char *error=read_model(&parse,n);
    if (error) return error;
    parse.p=data;
    parse.apply=1;
    return read_model(&parse,n);
}
