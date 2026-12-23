static long integer_arg(TP,tp_obj arg) {
    double x=tp_type(tp,TP_NUMBER,arg).number.val;
    if (!(x>=INT32_MIN && x<=INT32_MAX))
        tp_raise(0,tp_string("random: integer out of range"));
    return (long)x;
}

static tp_obj random_randrange(TP) {
    long a=integer_arg(tp,TP_OBJ());
    tp_obj stop=TP_DEFAULT(tp_None);
    long step=integer_arg(tp,TP_DEFAULT(tp_number(1)));
    if (step<=0) tp_raise(tp_None,tp_string("randrange: expected a positive step"));
    if (stop.type==TP_NONE) {
        // Original tests allow zero and negative one-argument ranges.
        return tp_number((long)(random_random(tp).number.val*a));
    }
    long b=integer_arg(tp,stop);
    if (b<=a) tp_raise(tp_None,tp_string("randrange: empty range"));
    long count=(b-a+step-1)/step;
    return tp_number(a+step*(long)(count*random_random(tp).number.val));
}
static tp_obj random_randint(TP) {
    long a=integer_arg(tp,TP_OBJ());
    long b=integer_arg(tp,TP_OBJ());
    if (b<a) tp_raise(tp_None,tp_string("randint: reversed bounds"));
    return tp_number(a+(long)((b-a+1)*random_random(tp).number.val));
}
static tp_obj random_shuffle(TP) {
    tp_obj seq=TP_TYPE(TP_LIST);
    tp_obj *v=seq.list.val->items;
    for (int i=seq.list.val->len-1;i>0;--i) {
        int j=(int)((i+1)*random_random(tp).number.val);
        tp_obj swap=v[i];
        v[i]=v[j];
        v[j]=swap;
    }
    return tp_None;
}
