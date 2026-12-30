/* Runtime emitted by Tiny BASIC 1.0.4 -Oc. The generator supplies
   BAS_LIMIT, bas_target(), variable declarations and the program body. */
#include <stdio.h>
#include <stdlib.h>

static int bas_pc, bas_line, bas_depth;
static int bas_stack[BAS_LIMIT ? BAS_LIMIT : 1];
static int bas_target(int label);

static void bas_error(int code, const char *message)
{
    printf("Runtime error: %s",message);
    if (bas_line) printf(", line label %d",bas_line);
    putchar('\n');
    exit(code);
}

static int bas_check(int value)
{
    if (value < -32768 || value > 32767) bas_error(15,"Overflow");
    return value;
}

/* The operands are already checked. All four operations fit in a C int
   before narrowing, including -32768 divided by -1. */
static int bas_op(int left, int op, int right)
{
    switch (op) {
    case '+': return bas_check(left + right);
    case '-': return bas_check(left - right);
    case '*': return bas_check(left * right);
    default:
        if (!right) bas_error(14,"Divide by zero");
        return bas_check(left / right);
    }
}

static int bas_input(int first)
{
    static int ch;
    int sign, value=0;
    if (first) ch=0;
    do {
        sign=ch=='-' ? -1 : 1;
        ch=getchar();
        if (ch==EOF || ch==4) exit(1);
    } while (ch<'0' || ch>'9');
    do {
        value=bas_check(10*value+sign*(ch-'0'));
        ch=getchar();
    } while (ch>='0' && ch<='9');
    return value;
}

/* bas_pc already points to the following statement. */
static void bas_exec(int label)
{
    if (bas_depth>=BAS_LIMIT) bas_error(17,"Too many gosubs");
    bas_stack[bas_depth++]=bas_pc;
    bas_pc=bas_target(label);
}

static void bas_return(void)
{
    if (!bas_depth) bas_error(13,"RETURN without GOSUB");
    bas_pc=bas_stack[--bas_depth];
}
