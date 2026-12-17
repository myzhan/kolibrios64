/* Raw DEFLATE encoder. Each input block has an independent match chain. */
enum { BLOCK_BYTES=32768, HASH_SIZE=8192 };

static int head[HASH_SIZE], previous[BLOCK_BYTES];
static unsigned bits, bit_count, coded;
static unsigned char encoded[BLOCK_BYTES * 2];

static void bits_put(unsigned value, unsigned count)
{
    bits|=value<<bit_count;
    bit_count+=count;
    while(bit_count>=8) {
        encoded[coded++]=bits;
        bits>>=8;
        bit_count-=8;
    }
}

static unsigned reverse(unsigned value, unsigned count)
{
    unsigned result=0;
    while(count--) {
        result=(result<<1)|(value&1);
        value>>=1;
    }
    return result;
}

static void literal(unsigned symbol)
{
    if(symbol<144) bits_put(reverse(0x30+symbol,8),8);
    else if(symbol<256) bits_put(reverse(0x190+symbol-144,9),9);
    else if(symbol<280) bits_put(reverse(symbol-256,7),7);
    else bits_put(reverse(0xc0+symbol-280,8),8);
}

static void match(unsigned length, unsigned distance)
{
    static const unsigned short lengths[]={
        3,4,5,6,7,8,9,10,11,13,15,17,19,23,27,31,35,43,51,59,67,83,99,115,
        131,163,195,227,258
    };
    static const unsigned short distances[]={
        1,2,3,4,5,7,9,13,17,25,33,49,65,97,129,193,257,385,513,769,1025,
        1537,2049,3073,4097,6145,8193,12289,16385,24577
    };
    unsigned code=0;
    while(code<28 && lengths[code+1]<=length) ++code;
    literal(257+code);
    if(code>=8 && code<28) bits_put(length-lengths[code],(code-4)/4);
    code=0;
    while(code<29 && distances[code+1]<=distance) ++code;
    bits_put(reverse(code,5),5);
    if(code>=4) bits_put(distance-distances[code],code/2-1);
}

static int insert(const unsigned char *data, int at, int size)
{
    if(size-at<3) return -1;
    unsigned hash=((data[at]*251u+data[at+1])*251u+data[at+2])&(HASH_SIZE-1);
    int candidate=head[hash];
    previous[at]=candidate;
    head[hash]=at;
    return candidate;
}

static unsigned deflate_block(const unsigned char *data, int size, int last, int level)
{
    coded=0;
    for(int i=0;i<HASH_SIZE;++i) head[i]=-1;
    bits_put(2|last,3);             /* BFINAL followed by fixed Huffman BTYPE */
    for(int at=0;at<size;) {
        int best=2, distance=0;
        int max=size-at<258 ? size-at : 258;
        int limit=1<<(level-1);
        for(int candidate=insert(data,at,size);candidate>=0 && limit--;candidate=previous[candidate]) {
            int n=0;
            while(n<max && data[candidate+n]==data[at+n]) ++n;
            if(n>best) {
                best=n;
                distance=at-candidate;
                if(n==max) break;
            }
        }
        if(!distance) {
            literal(data[at++]);
        } else {
            match(best,distance);
            for(int end=at+best;++at<end;) insert(data,at,size);
        }
    }
    literal(256);
    if(last && bit_count) bits_put(0,8-bit_count);
    return coded;
}
