/* Adapt generatec.c to a bounded GOSUB stack. Dispatch by source ordinal
 * so repeated optional labels remain legal and GOTO 0 can distinguish
 * the first unnumbered line from the beginning of the program. */
static void append(char **out, const char *text)
{
    size_t n=strlen(*out);
    *out=realloc(*out,n+strlen(text)+1);
    strcpy(*out+n,text);
}

static void generate(CProgram *c_program, ProgramNode *program)
{
    this=c_program;
    data=(Private *)c_program->private_data;
    char text[96];
    sprintf(text,"#define BAS_LIMIT %d\n",options->get_gosub_limit(options));
    append(&this->c_output,text);
    append(&this->c_output, /* TRANSLATED_RUNTIME */);
    append(&this->c_output,"\nstatic int bas_target(int label)\n{\n");
    const char *test=options->get_line_numbers(options)==LINE_NUMBERS_OPTIONAL ? "==" : "<=";
    int pc=0, seen_zero=0;
    for (ProgramLineNode *p=program->first; p; p=p->next,++pc) {
        if (p->label || !seen_zero) {
            sprintf(text,"    if (label%s%d) return %d;\n",test,p->label,pc);
            append(&this->c_output,text);
            if (!p->label) seen_zero=1;
        }
        sprintf(text,"    case %d: bas_line=%d; ",pc,p->label);
        append(&data->code,text);
        char *statement=output_statement(p->statement);
        if (statement) {
            append(&data->code,statement);
            free(statement);
        }
        append(&data->code," break;\n");
    }
    append(&this->c_output,"    bas_error(1,\"Invalid line number\");\n    return 0;\n}\n\n");
    generate_variables();
    append(&this->c_output,"int main(void)\n{\n    for (;;) switch (bas_pc++) {\n");
    append(&this->c_output,data->code);
    append(&this->c_output,"    default: return 0;\n    }\n}\n");
}
