/* GNU assembly macros. Preserve punctuation and whitespace until expansion:
   operands such as 8(%r12,%r13,4) and label suffixes must be tokenized again.
   Input is already processed by CPP for .S, never for a raw .s file. */
#define ASM_MAX_PARAMS 64
typedef struct {
    char *name, *value;
    int required, rest, assigned;
} AsmParam;

typedef struct AsmMacro {
    struct AsmMacro *next;
    int name, count;
    unsigned uses;
    char *header, *body;
    AsmParam params[ASM_MAX_PARAMS];
} AsmMacro;

static void asm_macro_free(AsmMacro *m)
{
    tcc_free(m->header);
    tcc_free(m->body);
    tcc_free(m);
}

static void asm_macro_clear(TCCState *s)
{
    while (s->asm_macros) {
        AsmMacro *m = s->asm_macros;
        s->asm_macros = m->next;
        asm_macro_free(m);
    }
    s->asm_serial = s->asm_depth = s->asm_calls = s->asm_leaving = 0;
}

static AsmMacro **asm_lookup(TCCState *s, int name)
{
    AsmMacro **p = &s->asm_macros;
    while (*p && (*p)->name != name)
        p = &(*p)->next;
    return p;
}

static int asm_eol(void)
{
    return tok == ';' || tok == TOK_LINEFEED || tok == TOK_EOF;
}

/* Keep quoted strings as PP tokens. Otherwise parsing a string before
   substitution would interpret e.g. \n as an escape instead of a formal. */
static char *asm_collect(int end)
{
    int flags = parse_flags, level = 1, first = 1;
    CString text;
    cstr_new(&text);
    parse_flags = (flags | PARSE_FLAG_SPACES | PARSE_FLAG_ACCEPT_STRAYS) & ~PARSE_FLAG_TOK_STR;
    for (;;) {
        next();
        if (!end && asm_eol())
            break;
        if (tok == TOK_EOF)
            tcc_error("missing %s", get_tok_str(end, NULL));
        if (first && tok != ' ' && tok != '\t') {
            if (tok == end && !--level) {
                parse_flags = flags;
                next();
                if (!asm_eol())
                    expect("end of macro or repeat");
                break;
            }
            if (end == TOK_ASMDIR_endm && tok == TOK_ASMDIR_macro)
                ++level;
            if (end == TOK_ASMDIR_endr && (tok == TOK_ASMDIR_rept ||
                    tok == TOK_ASMDIR_irp || tok == TOK_ASMDIR_irpc))
                ++level;
            first = 0;
        }
        if (asm_eol())
            first = 1;
        cstr_cat(&text, get_tok_str(tok, &tokc), -1);
    }
    parse_flags = flags;
    cstr_ccat(&text, 0);
    /* CString uses the preprocessor's temporary allocator. Macro bodies
       and headers can live across subsequent inline asm statements. */
    char *copy = tcc_strdup(text.data);
    cstr_free(&text);
    return copy;
}

static char *asm_spaces(char *p)
{
    while (*p == ' ' || *p == '\t')
        ++p;
    return p;
}

static int asm_name_char(int c)
{
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
           (c >= '0' && c <= '9') || c == '_';
}

/* Split only at top level. Preserve commas in indexed addresses, quoted
   strings and parenthesized constants. Strip a matching pair of quotes. */
static char *asm_argument(char **cursor, int rest)
{
    char *arg = asm_spaces(*cursor), *p = arg, *end;
    int depth = 0, quote = 0;
    while (*p) {
        int c = *p;
        if (quote) {
            if (c == '\\' && p[1])
                ++p;
            else if (c == quote)
                quote = 0;
        } else if (c == '"' || c == '\'') {
            quote = c;
        } else if (c == '(' || c == '[') {
            ++depth;
        } else if (c == ')' || c == ']') {
            --depth;
        } else if (!depth && !rest && (c == ',' || c == ' ' || c == '\t')) {
            break;
        }
        ++p;
    }
    if (depth || quote)
        tcc_error("unbalanced assembler argument");
    end = p;
    p = asm_spaces(p);
    if (*p == ',')
        ++p;
    *cursor = asm_spaces(p);
    while (end > arg && (end[-1] == ' ' || end[-1] == '\t'))
        --end;
    if (!rest && end - arg >= 2 && *arg == '"' && end[-1] == '"')
        ++arg, --end;
    *end = 0;
    return arg;
}

static int asm_text_condition(int command)
{
    char *line = asm_collect(0), *p = asm_spaces(line);
    int result;
    if (command == TOK_ASMDIR_ifb || command == TOK_ASMDIR_ifnb) {
        result = !*p;
    } else {
        char *left, *right;
        int quoted = 0;
        char *comma = p;
        while (*comma && (*comma != ',' || quoted)) {
            if (*comma == '\\' && comma[1])
                ++comma;
            else if (*comma == '"')
                quoted = !quoted;
            ++comma;
        }
        if (!*comma)
            expect("comma in string comparison");
        *comma++ = 0;
        left = asm_argument(&p, 0);
        right = asm_argument(&comma, 0);
        if (*p || *comma)
            tcc_error("unexpected string comparison operand");
        result = !strcmp(left, right);
    }
    tcc_free(line);
    return command == TOK_ASMDIR_ifnb || command == TOK_ASMDIR_ifnc ? !result : result;
}

static int asm_param_index(AsmParam *params, int n, const char *name, int len)
{
    int i;
    for (i = 0; i < n; i++)
        if (strlen(params[i].name) == len && !memcmp(params[i].name, name, len))
            return i;
    return -1;
}

static void asm_define(TCCState *s)
{
    char *args;
    AsmMacro *m;
    next();
    if (tok < TOK_IDENT)
        expect("macro name");
    if (*asm_lookup(s, tok))
        tcc_error("duplicate assembler macro");
    m = tcc_mallocz(sizeof(*m));
    m->name = tok;
    m->next = s->asm_macros;
    s->asm_macros = m;
    m->header = asm_collect(0);
    args = asm_spaces(m->header);
    if (*args == ',')
        args = asm_spaces(args + 1);
    while (*args) {
        AsmParam *param = &m->params[m->count];
        char *p;
        if (m->count == ASM_MAX_PARAMS)
            tcc_error("too many macro parameters");
        p = param->name = asm_argument(&args, 0);
        while (asm_name_char(*p))
            ++p;
        if (p == param->name || asm_param_index(m->params, m->count, param->name, p-param->name) >= 0)
            tcc_error("invalid or duplicate macro parameter");
        param->value = "";
        if (*p == '=') {
            param->value = p+1;
        } else if (!strcmp(p, ":req")) {
            param->required = 1;
        } else if (!strcmp(p, ":vararg") && !*args) {
            param->rest = 1;
        } else if (*p) {
            tcc_error("invalid macro qualifier");
        }
        *p = 0;
        ++m->count;
    }
    m->body = asm_collect(TOK_ASMDIR_endm);
}

/* Re-enter the ordinary parser without resetting the section, local labels,
   CPP include stack or the caller's conditional branch stack. */
static void asm_expand(TCCState *s, const char *body, AsmParam *params, int n,
                       int is_macro, unsigned count)
{
    int flags = parse_flags, saved_ch = ch, saved_tok_flags = tok_flags;
    BufferedFile *parent = file;
    ParseState state;
    CString out;
    unsigned serial = s->asm_serial;
    const char *p;
    if (++s->asm_depth > 32)
        tcc_error("assembler expansion nesting too deep");
    if (is_macro) {
        ++s->asm_serial;
        ++s->asm_calls;
    }
    cstr_new(&out);
    for (p = body; *p; ) {
        if (*p != '\\' || !p[1]) {
            cstr_ccat(&out, *p++);
        } else if (p[1] == '(' && p[2] == ')') {
            p += 3;
        } else if (is_macro && (p[1] == '@' || p[1] == '+')) {
            char buf[24];
            snprintf(buf, sizeof(buf), "%u", p[1] == '@' ? serial : count);
            cstr_cat(&out, buf, -1);
            p += 2;
        } else {
            const char *start = ++p;
            int i;
            while (asm_name_char(*p))
                ++p;
            i = asm_param_index(params, n, start, p-start);
            if (i >= 0)
                cstr_cat(&out, params[i].value, -1);
            else {
                /* Nested iterator or a literal escape in a string. */
                cstr_ccat(&out, '\\');
                if (start != p)
                    cstr_cat(&out, start, p-start);
            }
        }
        if (out.size > KT_OBJECT_LIMIT)
            tcc_error("assembler expansion too large");
    }
    cstr_ccat(&out, '\n');
    save_parse_state(&state);
    tcc_open_bf(s, file->filename, out.size);
    memcpy(file->buffer, out.data, out.size);
    cstr_free(&out);
    macro_ptr = NULL;
    tcc_assemble_internal(s, 0);
    /* .exitm may have short-circuited a nested .include. */
    while (file->prev != parent) {
        --s->include_stack_ptr;
        tcc_close();
    }
    tcc_close();
    restore_parse_state(&state);
    parse_flags = flags;
    tok_flags = saved_tok_flags;
    ch = saved_ch;
    --s->asm_depth;
    if (is_macro) {
        --s->asm_calls;
        s->asm_leaving = 0;
    }
}

static void asm_invoke(TCCState *s, AsmMacro *m)
{
    AsmParam args[ASM_MAX_PARAMS];
    char *line = asm_collect(0), *p = asm_spaces(line);
    int i = 0, keyed = 0;
    memcpy(args, m->params, m->count * sizeof(*args));
    while (*p) {
        char *key = p, *value;
        while (asm_name_char(*key))
            ++key;
        if (key != p && *key == '=' && key[1] != '=') {
            i = asm_param_index(args, m->count, p, key-p);
            if (i < 0)
                tcc_error("unknown macro parameter");
            p = key+1;
            keyed = 1;
        } else if (keyed) {
            tcc_error("positional argument after keyword");
        }
        if (i >= m->count || args[i].assigned)
            tcc_error("too many or repeated macro arguments");
        value = asm_argument(&p, args[i].rest);
        if (*value)
            args[i].value = value;
        args[i++].assigned = 1;
    }
    for (i = 0; i < m->count; i++)
        if (args[i].required && !*args[i].value)
            tcc_error("missing required macro argument '%s'", args[i].name);
    asm_expand(s, m->body, args, m->count, 1, m->uses++);
    tcc_free(line);
}

static void asm_repeat(TCCState *s)
{
    int command = tok, times = 0;
    char *body, *list = NULL, *p = NULL;
    AsmParam item = {0};
    next();
    if (command == TOK_ASMDIR_rept) {
        ExprValue e;
        asm_expr(s, &e);
        if (e.sym || e.v > KT_OBJECT_LIMIT)
            tcc_error("invalid repeat count");
        times = e.v;
        if (!asm_eol())
            expect("end of repeat count");
    } else {
        if (tok < TOK_IDENT)
            expect("iterator name");
        item.name = tcc_strdup(get_tok_str(tok, NULL));
        next();
        if (tok != ',')
            expect("comma after iterator");
        list = asm_collect(0);
        p = asm_spaces(list);
    }
    body = asm_collect(TOK_ASMDIR_endr);
    if (command == TOK_ASMDIR_rept) {
        while (times-- > 0 && !s->asm_leaving)
            asm_expand(s, body, NULL, 0, 0, 0);
    } else if (command == TOK_ASMDIR_irp) {
        do {
            item.value = asm_argument(&p, 0);
            asm_expand(s, body, &item, 1, 0, 0);
        } while (*p && !s->asm_leaving);
    } else {
        char c[2] = {0};
        if (*p == '"')
            p = asm_argument(&p, 0);
        item.value = c;
        do {
            c[0] = *p;
            asm_expand(s, body, &item, 1, 0, 0);
        } while (*p && *++p && !s->asm_leaving);
    }
    tcc_free(item.name);
    tcc_free(list);
    tcc_free(body);
}
