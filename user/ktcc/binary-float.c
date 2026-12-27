/* Keep the leading significand and guard/sticky bits of a hexadecimal
 * or binary literal. The radix point is accounted for by the caller. */
typedef struct {
    unsigned long long mant;
    int bits, discarded, guard, sticky;
} BinaryLiteral;

static void binary_digit(BinaryLiteral *x,int shift,int digit)
{
    while(shift--) {
        int bit=(digit>>shift)&1;
        if(!x->bits && !bit) continue;
        if(x->bits<64) {
            x->mant=(x->mant<<1)|bit;
            x->bits++;
        } else if(!x->discarded++) x->guard=bit;
        else x->sticky|=bit;
    }
}

/* Round once to the target significand, accounting for subnormals.
 * Carrying past bit 63 increments the exponent instead of wrapping. */
static long double binary_value(BinaryLiteral *x,int exponent,int suffix)
{
    int precision=suffix=='L'?64:suffix=='F'?24:53;
    int minimum=suffix=='L'?-16445:suffix=='F'?-149:-1074;
    int shift=x->bits-precision;
    int guard=x->guard,sticky=x->sticky;
    unsigned long long m=x->mant;
    if(!m) return 0;
    exponent+=x->discarded;
    if(shift<minimum-exponent) shift=minimum-exponent;
    if(shift>x->bits) return 0;
    while(shift-->0) {
        sticky|=guard;
        guard=m&1;
        m>>=1;
        exponent++;
    }
    if(guard && (sticky || (m&1))) {
        if(++m==0) {
            m=1;
            exponent+=64;
        }
    }
    return ldexpl((long double)(unsigned)(m>>32)*4294967296.0L+(unsigned)m,exponent);
}
