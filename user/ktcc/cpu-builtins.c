/* GNU x86 CPU queries for K64. Emit the probe in the target translation
   unit, so neither the build machine nor the linking mode selects a path. */
enum { K64_ECX = 1, K64_EDX = 2, K64_EBX = 3 };
typedef struct {
    const char *name;
    unsigned leaf;
    int reg, bit;
} K64Feature;

static const K64Feature k64_cpu_features[] = {
    {"cmov", 1, K64_EDX, 15}, {"mmx", 1, K64_EDX, 23},
    {"fxsr", 1, K64_EDX, 24}, {"sse", 1, K64_EDX, 25},
    {"sse2", 1, K64_EDX, 26}, {"sse3", 1, K64_ECX, 0},
    {"pclmul", 1, K64_ECX, 1}, {"ssse3", 1, K64_ECX, 9},
    {"cmpxchg16b", 1, K64_ECX, 13}, {"sse4.1", 1, K64_ECX, 19},
    {"sse4.2", 1, K64_ECX, 20}, {"movbe", 1, K64_ECX, 22},
    {"popcnt", 1, K64_ECX, 23}, {"aes", 1, K64_ECX, 25},
    {"rdrnd", 1, K64_ECX, 30}, {"bmi", 7, K64_EBX, 3},
    {"bmi2", 7, K64_EBX, 8}, {"rtm", 7, K64_EBX, 11},
    {"rdseed", 7, K64_EBX, 18}, {"adx", 7, K64_EBX, 19},
    {"clflushopt", 7, K64_EBX, 23}, {"clwb", 7, K64_EBX, 24},
    {"sha", 7, K64_EBX, 29}, {"rdpid", 7, K64_ECX, 22},
    {"lahf_lm", 0x80000001U, K64_ECX, 0}, {"lzcnt", 0x80000001U, K64_ECX, 5},
    {"sse4a", 0x80000001U, K64_ECX, 6}, {"prfchw", 0x80000001U, K64_ECX, 8},
    {"tbm", 0x80000001U, K64_ECX, 21}, {"3dnowp", 0x80000001U, K64_EDX, 30},
    {"3dnow", 0x80000001U, K64_EDX, 31},
    {NULL, 0, 0, 0}
};

/* These instructions need an OS-managed YMM context, including on
   systems which expose the AVX CPUID bit but leave XCR0 at x87/SSE. */
static const K64Feature k64_ymm_features[] = {
    {"avx", 1, K64_ECX, 28}, {"f16c", 1, K64_ECX, 29},
    {"fma", 1, K64_ECX, 12}, {"avx2", 7, K64_EBX, 5},
    {"vaes", 7, K64_ECX, 9}, {"vpclmulqdq", 7, K64_ECX, 10},
    {"xop", 0x80000001U, K64_ECX, 11}, {"fma4", 0x80000001U, K64_ECX, 16},
    {NULL, 0, 0, 0}
};

/* K64 does not enable opmask/ZMM state. XSAVES is supervisor-only. */
static const char *const k64_disabled_features[] = {
    "xsaves",
    "avx512f", "avx512cd", "avx512dq", "avx512bw", "avx512vl",
    "avx512ifma", "avx512vbmi", "avx512vbmi2", "avx512vnni",
    "avx512bitalg", "avx512vpopcntdq", "avx512fp16", "avx512bf16",
    "x86-64-v4", NULL
};

static void k64_emit_cpuid(unsigned leaf)
{
    oad(0xb8, leaf);                 /* mov eax,leaf */
    o(0xc931);                       /* xor ecx,ecx (subleaf 0) */
    o(0xa20f);                       /* cpuid */
}

/* A request above the highest valid leaf may return data for a different
   leaf. Guard the basic and extended ranges separately. */
static int k64_check_leaf(unsigned leaf, int miss)
{
    if (leaf != 1) {
        k64_emit_cpuid(leaf & 0x80000000U);
        oad(0x3d, leaf);              /* cmp eax,leaf */
        miss = oad(0x820f, miss);    /* jb absent */
    }
    k64_emit_cpuid(leaf);
    return miss;
}

static int k64_require_bits(int reg, unsigned mask, int miss)
{
    g(0x81);
    oad(0xe0 + reg, mask);           /* and reg,mask */
    g(0x81);
    oad(0xf8 + reg, mask);           /* cmp reg,mask */
    return oad(0x850f, miss);        /* jne absent */
}

static void k64_cpu_name(char *name, int capacity)
{
    int depth = 0;
    while (tok == '(') {
        ++depth;
        next();
    }
    if (tok != TOK_STR)
        tcc_error("CPU query requires a string literal");
    while (tok == TOK_STR) {
        int n = tokc.str.size - 1;
        if (n < 0 || n >= capacity || strlen(tokc.str.data) != n)
            tcc_error("invalid CPU query string");
        memcpy(name, tokc.str.data, n);
        name += n;
        capacity -= n;
        next();
    }
    *name = 0;
    while (depth-- > 0)
        skip(')');
}

static void k64_cpu_builtin(int op)
{
    char name[48];
    const char *vendor = NULL;
    const K64Feature *feature = NULL;
    int i, level = 0, miss = 0, ymm = 0, xsave = 0, vnni = 0;
    next();
    skip('(');
    if (op != TOK_builtin_cpu_init)
        k64_cpu_name(name, sizeof(name));
    skip(')');
    if (op == TOK_builtin_cpu_is) {
        if (!strcmp(name, "intel")) vendor = "GenuineIntel";
        else if (!strcmp(name, "amd")) vendor = "AuthenticAMD";
        else tcc_error("unsupported CPU vendor '%s'", name);
    } else if (op == TOK_builtin_cpu_supports) {
        for (feature = k64_cpu_features; feature->name; ++feature)
            if (!strcmp(feature->name, name))
                break;
        if (!feature->name) {
            for (feature = k64_ymm_features; feature->name; ++feature)
                if (!strcmp(feature->name, name)) {
                    ymm = 1;
                    break;
                }
        }
        if (!feature->name) {
            if (!strcmp(name, "x86-64")) level = 1;
            else if (!strcmp(name, "x86-64-v2")) level = 2;
            else if (!strcmp(name, "x86-64-v3")) level = 3;
            else if (!strcmp(name, "xsave")) xsave = 1;
            else if (!strcmp(name, "xsaveopt")) xsave = 2;
            else if (!strcmp(name, "xsavec")) xsave = 3;
            else if (!strcmp(name, "avxvnni")) vnni = 1;
            else {
                for (i = 0; k64_disabled_features[i]; ++i)
                    if (!strcmp(k64_disabled_features[i], name))
                        break;
                if (!k64_disabled_features[i])
                    tcc_error("unsupported CPU feature '%s'", name);
            }
        }
    }
    /* Materialize a pending comparison before CPUID changes registers
       and the probe's tests replace the integer flags. */
    vseti(VT_LOCAL, 0);
    if (op == TOK_builtin_cpu_init)
        vtop->type.t = VT_VOID;
    if (nocode_wanted) {
        k64_note_effect();
        return;
    }
    save_regs(1);
    vtop->r = TREG_RAX;
    if (feature && !feature->name && !level && !xsave && !vnni) {
        o(0xc031);                   /* xor eax,eax */
        return;
    }
    g(0x53);                         /* preserve SysV RBX */
    if (op == TOK_builtin_cpu_init) {
        /* No shared cache: a query always reads the executing CPU. */
        k64_emit_cpuid(0);
        g(0x5b);
        return;
    }
    if (ymm || vnni || level == 3 || xsave) {
        /* CPUID.OSXSAVE must be tested before executing XGETBV. */
        k64_emit_cpuid(1);
        miss = k64_require_bits(K64_ECX, xsave ? 0x0c000000 : 0x1c000000, miss);
        o(0xc931);                   /* xor ecx,ecx */
        o(0xd0010f);                 /* xgetbv */
        miss = k64_require_bits(0, xsave ? 3 : 7, miss);
    }
    if (xsave) {
        if (xsave > 1) {
            miss = k64_check_leaf(0x0d, miss);
            oad(0xb8, 0x0d);
            oad(0xb9, 1);
            o(0xa20f);
            miss = k64_require_bits(0, xsave == 2 ? 1 : 2, miss);
        }
    } else if (vnni) {
        miss = k64_check_leaf(7, miss);
        oad(0x3d, 1);                /* subleaf one must exist */
        miss = oad(0x820f, miss);
        oad(0xb8, 7);
        oad(0xb9, 1);
        o(0xa20f);
        miss = k64_require_bits(0, 1U << 4, miss);
    } else if (vendor) {
        static const unsigned char regs[] = {K64_EBX, K64_EDX, K64_ECX};
        k64_emit_cpuid(0);
        for (i = 0; i < 3; ++i) {
            unsigned word;
            memcpy(&word, vendor + i * 4, 4);
            g(0x81);
            oad(0xf8 + regs[i], word);
            miss = oad(0x850f, miss);
        }
    } else if (level) {
        /* K64 already runs in long mode. v2 additionally requires
           SSE3, SSSE3, CX16, SSE4.1, SSE4.2, POPCNT and LAHF/SAHF. */
        k64_emit_cpuid(1);
        miss = k64_require_bits(K64_EDX, 0x07808101, miss);
        if (level >= 2) {
            /* v3 adds FMA, MOVBE, F16C, LZCNT, BMI1, AVX2 and BMI2
               in addition to the AVX context checked above. */
            miss = k64_require_bits(K64_ECX, 0x00982201 |
                (level == 3 ? 0x20401000 : 0), miss);
            miss = k64_check_leaf(0x80000001U, miss);
            miss = k64_require_bits(K64_ECX, level == 3 ? 0x21 : 1, miss);
            if (level == 3) {
                miss = k64_check_leaf(7, miss);
                miss = k64_require_bits(K64_EBX, 0x128, miss);
            }
        }
    } else {
        miss = k64_check_leaf(feature->leaf, miss);
        miss = k64_require_bits(feature->reg, 1U << feature->bit, miss);
    }
    oad(0xb8, 1);                    /* mov eax,1 */
    o(0x02eb);                       /* jmp done */
    gsym(miss);
    o(0xc031);                       /* absent: xor eax,eax */
    g(0x5b);                         /* done: pop rbx */
}
