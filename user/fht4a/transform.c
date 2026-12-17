/* A 16-point radix-4 Hartley transform for the FHT4A example. */
struct complex {
    double real, imag;
};

static void dft4(const struct complex input[4], struct complex output[4])
{
    struct complex even_sum = {input[0].real + input[2].real, input[0].imag + input[2].imag};
    struct complex even_diff = {input[0].real - input[2].real, input[0].imag - input[2].imag};
    struct complex odd_sum = {input[1].real + input[3].real, input[1].imag + input[3].imag};
    struct complex odd_diff = {input[1].real - input[3].real, input[1].imag - input[3].imag};
    output[0] = (struct complex){even_sum.real + odd_sum.real, even_sum.imag + odd_sum.imag};
    output[1] = (struct complex){even_diff.real + odd_diff.imag, even_diff.imag - odd_diff.real};
    output[2] = (struct complex){even_sum.real - odd_sum.real, even_sum.imag - odd_sum.imag};
    output[3] = (struct complex){even_diff.real - odd_diff.imag, even_diff.imag + odd_diff.real};
}

void hartley16(double values[16])
{
    /* exp(-i * 2*pi*j/16), j = 0..9. No higher power is needed below. */
    static const struct complex roots[] = {
        {1, 0}, {0.9238795325112867, -0.3826834323650898},
        {0.7071067811865476, -0.7071067811865476},
        {0.3826834323650898, -0.9238795325112867}, {0, -1},
        {-0.3826834323650898, -0.9238795325112867},
        {-0.7071067811865476, -0.7071067811865476},
        {-0.9238795325112867, -0.3826834323650898}, {-1, 0},
        {-0.9238795325112867, 0.3826834323650898}
    };
    struct complex stage[4][4];
    struct complex input[4], output[4];
    for (unsigned n = 0; n < 4; ++n) {
        for (unsigned m = 0; m < 4; ++m) input[m] = (struct complex){values[n + 4*m], 0};
        dft4(input, stage[n]);
    }
    for (unsigned k = 0; k < 4; ++k) {
        for (unsigned n = 0; n < 4; ++n) {
            struct complex x = stage[n][k], w = roots[n*k];
            input[n] = (struct complex){x.real*w.real - x.imag*w.imag,
                                        x.real*w.imag + x.imag*w.real};
        }
        dft4(input, output);
        for (unsigned l = 0; l < 4; ++l) values[k + 4*l] = output[l].real - output[l].imag;
    }
}
