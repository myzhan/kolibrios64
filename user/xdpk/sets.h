/* SPDX-License-Identifier: BSD-2-Clause
 * XD Pascal's System.TSetStorage has eight 32-bit words. */
#ifndef XDPK_SETS_H
#define XDPK_SETS_H
typedef struct { unsigned bits[8]; } xp_set;

static xp_set xp_empty(void) {
    xp_set s={{0}};
    return s;
}
static xp_set xp_add_range(xp_set s,int first,int last) {
    if((unsigned)first>255 || (unsigned)last>255) xp_halt(201);
    for(int i=first;i<=last;i++) s.bits[i>>5]|=1u<<(i&31);
    return s;
}
static xp_set xp_add_element(xp_set s,int n) {
    return xp_add_range(s,n,n);
}
static int xp_in(int n,xp_set s) {
    return (unsigned)n<256 && (s.bits[n>>5]>>(n&31)&1);
}
static xp_set xp_combine(xp_set a,xp_set b,int op) {
    for(int i=0;i<8;i++) {
        if(op=='+') a.bits[i]|=b.bits[i];
        else if(op=='-') a.bits[i]&=~b.bits[i];
        else a.bits[i]&=b.bits[i];
    }
    return a;
}
static int xp_subset(xp_set a,xp_set b) {
    for(int i=0;i<8;i++) if(a.bits[i]&~b.bits[i]) return 0;
    return 1;
}
static int xp_equal_sets(xp_set a,xp_set b) {
    return xp_subset(a,b) && xp_subset(b,a);
}
#endif
