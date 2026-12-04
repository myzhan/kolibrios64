/* KPCK fixes lc=3, lp=0, pb=2. Decode straight into the application's output
 * buffer with the SDK's checked input lengths and fixed probability storage. */
static unsigned short probabilities[16384];
static void *prob_alloc(void *ctx, size_t size) {
    (void)ctx;
    return size<=sizeof(probabilities)?probabilities:0;
}
static void prob_free(void *ctx,void *ptr) { (void)ctx; (void)ptr; }
int decode_kp(Byte *output, unsigned size, const Byte *stream,unsigned bytes) {
    ISzAlloc alloc={prob_alloc,prob_free};
    ELzmaStatus status;
    SizeT in=bytes,out=size;
    Byte props[5]={0x5d,(Byte)size,(Byte)(size>>8),(Byte)(size>>16),(Byte)(size>>24)};
    int result=LzmaDecode(output,&out,stream,&in,props,5,LZMA_FINISH_END,&status,&alloc);
    return result==SZ_OK && out==size && (status==LZMA_STATUS_FINISHED_WITH_MARK ||
                                         status==LZMA_STATUS_MAYBE_FINISHED_WITHOUT_MARK);
}
