/* Commit a complete file through the K64 streaming API. */
static int publish(const char *path, const unsigned char *p, unsigned n) {
    if (call(11,6,path,0,0)!=0) return -1;
    while(n) {
        unsigned piece=n>16384?16384:n;
        if(call(11,7,p,piece,0)!=0) goto fail;
        n-=piece;p+=piece;
    }
    if (call(11,8,0,0,0)==0) return 0;
fail:
    call(11,9,0,0,0);
    return -1;
}
