/* Validate the entire MT vector before committing any of it. */
static tp_obj random_setstate(TP) {
    tp_obj state=TP_TYPE(TP_LIST);
    if (state.list.val->len!=N+1)
        tp_raise(tp_None,tp_string("setstate: expected 625 integers"));
    RandomObject next={0};
    unsigned nonzero=0;
    for (int i=0;i<=N;i++) {
        tp_obj item=state.list.val->items[i];
        double x=tp_type(tp,TP_NUMBER,item).number.val;
        if (!(x>=0 && x<=(i==N ? N:UINT32_MAX)) || (uint32_t)x!=x)
            tp_raise(tp_None,tp_string("setstate: invalid element"));
        if (i==N) next.index=(int)x;
        else nonzero|=next.state[i]=(uint32_t)x;
    }
    if (!nonzero) tp_raise(tp_None,tp_string("setstate: empty generator state"));
    next.has_seed=1;
    _gRandom=next;
    return tp_None;
}
