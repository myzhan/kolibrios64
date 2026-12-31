/* Keep the upstream command line and parser for normal options. Expand
 * the SDK's one-argument-per-line response files here so -include applies
 * in order to each C input, including files named in nested recipes. */
typedef struct {
    char **items;
    int count, literal, header;
} Arguments;

static char prelude[IO_BUF_SIZE];
static int prelude_len;

static int add_argument(Arguments *args, const char *value, unsigned depth)
{
    if (args->header) {
        size_t n = strlen(value);
        if (!n || n >= sizeof(file->filename) || strpbrk(value,"\"\r\n") ||
            value[n-1]=='\\' || n+prelude_len+32 >= sizeof prelude) {
            fprintf(stderr,"tcc: invalid or excessive -include path\n");
            return -1;
        }
        prelude_len += sprintf(prelude+prelude_len, "#include \"%s\"\n", value);
        args->header = 0;
        return 0;
    }
    if (!args->literal) {
        if (!strcmp(value,"-fimplicit-long") || !strcmp(value,"-fno-implicit-long")) {
            implicit_long = value[2] == 'i';
            return 0;
        }
        if (!strcmp(value,"-include")) {
            args->header = 1;
            return 0;
        }
        if (*value=='@' && value[1]) {
            FILE *list;
            char line[sizeof file->filename];
            if (depth >= 16 || !(list=fopen(value+1,"rb"))) {
                fprintf(stderr,"tcc: cannot open or recursively include '%s'\n",value+1);
                return -1;
            }
            int rc = 0;
            while (fgets(line,sizeof line,list)) {
                if (!strchr(line,'\n') && !feof(list)) {
                    fprintf(stderr,"tcc: response line too long in '%s'\n",value+1);
                    rc = -1;
                    break;
                }
                char *arg = trimfront(trimback(line,strchr(line,0)));
                if (*arg && *arg!=';' && add_argument(args,arg,depth+1)) {
                    rc = -1;
                    break;
                }
            }
            if (ferror(list)) rc = -1;
            fclose(list);
            return rc;
        }
        /* The remaining strings are the source and its argument vector. */
        if (!strncmp(value,"-run",4)) args->literal = 1;
    }
    dynarray_add((void ***)&args->items,&args->count,tcc_strdup(value));
    return 0;
}

static int add_input(TCCState *s, const char *name, int type)
{
    if (type == TCC_FILETYPE_BINARY && def_equal(tcc_fileextension(name),".def")) {
        if (!native_target(s) && s->output_type != TCC_OUTPUT_MEMORY)
            tcc_error("definition files require native output");
        read_def(&definitions,name);
        dynarray_add((void ***)&s->target_deps,&s->nb_target_deps,tcc_strdup(name));
        return 0;
    }
    if (!prelude_len || type != TCC_FILETYPE_C)
        return tcc_add_file(s,name,type);
    parse_flags = 0;
    if (tcc_open(s,name) < 0) {
        tcc_error_noabort("file '%s' not found",name);
        return -1;
    }
    dynarray_add((void ***)&s->target_deps,&s->nb_target_deps,tcc_strdup(name));
    /* tcc_open leaves a fresh IO_BUF_SIZE buffer. Once this prefix has
     * been consumed, tccpp refills from offset zero of the original fd. */
    memcpy(file->buffer,prelude,prelude_len);
    file->buf_end = file->buffer + prelude_len;
    *file->buf_end = CH_EOB;
    int rc = s->output_type == TCC_OUTPUT_PREPROCESS ? tcc_preprocess(s) : tcc_compile(s);
    tcc_close();
    return rc;
}

/* Keep archive selection in the original driver. K64 also supplies
 * import definitions in the SDK and in user -L directories. */
static int add_native_library(TCCState *s, const char *name)
{
    int rc = tcc_add_library(s,name);
    if (rc >= 0 || (!native_target(s) && s->output_type != TCC_OUTPUT_MEMORY))
        return rc;
    for (int i = 0; i < s->nb_library_paths; ++i) {
        for (int prefix = 0; prefix <= 1; ++prefix) {
            char path[4096];
            int n = snprintf(path,sizeof(path),"%s/%s%s.def",s->library_paths[i],
                             prefix ? "lib" : "",name);
            if (n < 0 || n >= sizeof(path)) continue;
            struct stat st;
            if (!stat(path,&st)) return add_input(s,path,TCC_FILETYPE_BINARY);
        }
    }
    return rc;
}

/* Match the native compiler's target before processing user -D and -U.
 * A Unix target would select the wrong port in cross-platform sources. */
static TCCState *native_compiler(void)
{
    TCCState *s = tcc_new();
    tcc_undefine_symbol(s,"__STDC_HOSTED__");
    tcc_define_symbol(s,"__STDC_HOSTED__","0");
    tcc_undefine_symbol(s,"__unix__");
    tcc_undefine_symbol(s,"__unix");
    tcc_undefine_symbol(s,"unix");
    tcc_undefine_symbol(s,"__linux__");
    tcc_undefine_symbol(s,"__linux");
    tcc_undefine_symbol(s,"linux");
    tcc_define_symbol(s,"__KOLIBRIOS64__","1");
    tcc_define_symbol(s,"__STDC_NO_ATOMICS__","1");
    /* Use TinyCC's built-in constant token, including in static storage. */
    tcc_define_symbol(s,"__builtin_huge_val()",  "__inf__");
    tcc_define_symbol(s,"__builtin_huge_valf()", "((float)__inf__)");
    tcc_define_symbol(s,"__builtin_huge_vall()", "((long double)__inf__)");
    tcc_define_symbol(s,"__builtin_inf()",  "__inf__");
    tcc_define_symbol(s,"__builtin_inff()", "((float)__inf__)");
    tcc_define_symbol(s,"__builtin_infl()", "((long double)__inf__)");
    /* Evaluate the operand exactly once, even when it contains a call.
     * This vintage of the frontend supports GNU statement expressions. */
    tcc_define_symbol(s,"__builtin_bswap32(x)",
        "({ unsigned __k64_v=(x); (__k64_v<<24) | ((__k64_v&0xff00U)<<8) | "
        "((__k64_v>>8)&0xff00U) | (__k64_v>>24); })");
    return s;
}

static int upstream_main(int argc, char **argv);
int main(int argc, char **argv)
{
    Arguments args = {0};
    int rc = 1;
    dynarray_add((void ***)&args.items,&args.count,tcc_strdup(argv[0]));
    for (int i = 1; i < argc; i++)
        if (add_argument(&args,argv[i],0)) goto done;
    if (args.header) {
        fprintf(stderr,"tcc: missing argument to -include\n");
        goto done;
    }
    if (prelude_len) prelude_len += sprintf(prelude+prelude_len,"#line 1\n");
    dynarray_add((void ***)&args.items,&args.count,NULL);
    rc = upstream_main(args.count-1,args.items);
done:
    dynarray_reset(&args.items,&args.count);
    return rc;
}
