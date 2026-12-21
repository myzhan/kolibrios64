// x86-64 backend for the upstream ProgramNode tree. Each generated
// image has its own runtime, expressions in EAX and variables at RBX.
typedef unsigned char Byte;
__attribute__((visibility("hidden"))) extern const Byte bas_image[], bas_body[], bas_index[], bas_limit[], bas_optional[],
    bas_neg[], bas_plus[], bas_minus[], bas_mul[], bas_div[], bas_input[], bas_input_next[],
    bas_number[], bas_string[], bas_newline[], bas_jump[], bas_call[],
    bas_return[], bas_exit[];
extern void save_image(const char *, const Byte *, unsigned);
static Byte *image;
static unsigned cursor;
enum { IMAGE_CAP = 1024*1024 };

static void compile_error(const char *reason) {
    printf("Compilation error: %s\n", reason);
    exit(1);
}
static void emit(unsigned value) {
    if (cursor == IMAGE_CAP) compile_error("program too large");
    image[cursor++] = value;
}
static void patch(unsigned at, unsigned value) {
    for (int i=0; i<4; ++i) image[at+i] = value >> (8*i);
}
static void emit32(unsigned value) {
    for (int i=0; i<4; ++i) emit(value >> (8*i));
}
static unsigned offset(const Byte *ptr) {
    return (unsigned)((unsigned long)ptr - (unsigned long)bas_image);
}
static void branch(unsigned opcode, const Byte *target) {
    emit(opcode);
    emit32(offset(target) - cursor - 4);
}
static void invoke_op(const Byte *target) { branch(0xe8, target); }

static void compile_expression(ExpressionNode *);
static void variable_op(unsigned opcode, int var) {
    if (var < 1 || var > 26) compile_error("invalid variable");
    emit(opcode); emit(0x43); emit(4*(var-1));  // [rbx + disp8]
}
static void compile_factor(FactorNode *node) {
    switch (node->class) {
    case FACTOR_VALUE: emit(0xb8); emit32(node->data.value); break;
    case FACTOR_VARIABLE: variable_op(0x8b,node->data.variable); break;
    case FACTOR_EXPRESSION: compile_expression(node->data.expression); break;
    default: compile_error("invalid factor");
    }
    if (node->sign == SIGN_NEGATIVE) invoke_op(bas_neg);
}
static void compile_term(TermNode *node) {
    compile_factor(node->factor);
    for (RightHandFactor *f=node->next; f; f=f->next) {
        emit(0x50);                     // push rax
        compile_factor(f->factor);
        emit(0x59);                     // pop rcx
        invoke_op(f->op == TERM_OPERATOR_DIVIDE ? bas_div : bas_mul);
    }
}
static void compile_expression(ExpressionNode *node) {
    compile_term(node->term);
    for (RightHandTerm *t=node->next; t; t=t->next) {
        emit(0x50);
        compile_term(t->term);
        emit(0x59);
        invoke_op(t->op == EXPRESSION_OPERATOR_MINUS ? bas_minus : bas_plus);
    }
}
static void compile_statement(StatementNode *s) {
    // All false branches in a chain of IFs skip to the next line.
    unsigned links = 0;
    while (s && s->class == STATEMENT_IF) {
        static const Byte inverse[] = {0x85,0x84,0x8d,0x8f,0x8e,0x8c};
        IfStatementNode *n=s->statement.ifn;
        compile_expression(n->left);
        emit(0x50);
        compile_expression(n->right);
        emit(0x59);
        emit(0x39); emit(0xc1);         // cmp ecx,eax
        emit(0x0f); emit(inverse[n->op]);
        unsigned last=cursor;
        emit32(links);
        links=last;
        s=n->statement;
    }
    if (s) switch (s->class) {
    case STATEMENT_NONE: break;
    case STATEMENT_LET:
        compile_expression(s->statement.letn->expression);
        variable_op(0x89,s->statement.letn->variable);
        break;
    case STATEMENT_PRINT:
        for (OutputNode *o=s->statement.printn->first; o; o=o->next) {
            if (o->class == OUTPUT_STRING) {
                const char *str=o->output.string;
                invoke_op(bas_string);
                do emit(*str); while (*str++);
            } else {
                compile_expression(o->output.expression);
                invoke_op(bas_number);
            }
        }
        invoke_op(bas_newline);
        break;
    case STATEMENT_INPUT:
        for (VariableListNode *v=s->statement.inputn->first; v; v=v->next) {
            invoke_op(v == s->statement.inputn->first ? bas_input : bas_input_next);
            variable_op(0x89,v->variable);
        }
        break;
    case STATEMENT_GOTO:
        compile_expression(s->statement.goton->label);
        branch(0xe9,bas_jump);
        break;
    case STATEMENT_GOSUB:
        compile_expression(s->statement.gosubn->label);
        invoke_op(bas_call);
        break;
    case STATEMENT_RETURN: branch(0xe9,bas_return); break;
    case STATEMENT_END: branch(0xe9,bas_exit); break;
    default: compile_error("invalid statement");
    }
    while (links) {
        unsigned prev=0;
        for (int i=3;i>=0;--i) prev=(prev<<8)|image[links+i];
        patch(links,cursor-links-4);
        links=prev;
    }
}
static void output_native(ProgramNode *program) {
    image=malloc(IMAGE_CAP);
    cursor=0;
    for (unsigned i=0;i<offset(bas_body);++i) emit(bas_image[i]);
    patch(offset(bas_limit),loptions->get_gosub_limit(loptions));
    patch(offset(bas_optional),loptions->get_line_numbers(loptions)==LINE_NUMBERS_OPTIONAL);
    // GOTO and GOSUB take arbitrary expressions. Retain a compact
    // label-to-code table in source order, including unnumbered lines.
    unsigned table=cursor;
    patch(offset(bas_index),table);
    for (ProgramLineNode *p=program->first;p;p=p->next) {
        emit32(p->label);
        emit32(0);
    }
    emit32(0); emit32(0);
    patch(offset(bas_body)-4,cursor-offset(bas_body));
    for (ProgramLineNode *p=program->first;p;p=p->next) {
        patch(table+4,cursor);
        table+=8;
        emit(0x41); emit(0xbf); emit32(p->label); // mov r15d, line label
        compile_statement(p->statement);
    }
    branch(0xe9,bas_exit);
    save_image(input_filename,image,cursor);
    free(image);
}
