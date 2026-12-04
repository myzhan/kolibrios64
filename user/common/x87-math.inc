; ST0=z -> 2^z. Keep the fractional part inside the F2XM1 domain.
exponent2:
        fld     st0
        frndint
        fxch    st1
        fsub    st0,st1
        f2xm1
        fld1
        faddp   st1,st0
        fscale
        fstp    st1
        ret
; ST0=x -> ST0=sqrt(1-x*x), ST1=x.
inverse_component:
        fld     st0
        fmul    st0,st0
        fld1
        fsubrp  st1,st0
        fsqrt
        ret
