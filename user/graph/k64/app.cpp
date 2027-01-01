// /SYS/GRAPH, single-series C++ edition. The parser emits a postfix
// program on file load so repainting never has to reparse the formula.
namespace graph {
#include "func.h"
#include "func.cpp"

constexpr int max_points = 16384;
constexpr unsigned max_ops = 2048;
static double points[max_points * 2];
static int point_count, point_index;

struct Op { char kind; double value; };
static Op program[max_ops];
static double values[max_ops];
static unsigned used, nesting;
static bool recording;
static double literal;
static char *limit;
static void emit(char kind, double value = 0);
static bool number(char *&s, double &value);

#include "parser.cpp"

static void emit(char kind, double value) {
    if (used == max_ops) serror(ERR_OVERFLOW);
    else program[used++] = {kind, value};
}

// The loader supplies a sentinel at limit. Use convert's consumed length
// rather than a magic floating-point error value that a file could contain.
static bool number(char *&s, double &value) {
    char *first = s + (*s == '-');
    if (!isdigit(*first) && !((*first == '.' || *first == ',') && isdigit(first[1])))
        return false;
    int length;
    value = convert(s, &length);
    s += length;
    return fabs(value) <= 1e200;
}

static void skip_space(char *&s) {
    while (s < limit && iswhite(*s)) ++s;
}

static bool coordinate(char *&s, double &value) {
    skip_space(s);
    return number(s, value) && (s == limit || iswhite(*s));
}

// 0 invalid, 1 ordered pairs, 2 expression. Input belongs to the window.
extern "C" int graph_load(char *s, char *end, double *bounds) {
    limit = end;
    for (int i = 0; i < 4; ++i)
        if (!coordinate(s, bounds[i])) return 0;
    for (int i = 0; i < 4; i += 2) {
        double extent = bounds[i+1] - bounds[i];
        if (extent < 1e-200 || extent > 1e200) return 0;
    }

    point_count = point_index = 0;
    used = nesting = 0;
    skip_space(s);
    if (*s == '=') {
        double ignored = 0;
        set_exp(s + 1, 0);
        recording = true;
        get_exp(&ignored);
        recording = false;
        return !code && !*token && prog == end && used ? 2 : 0;
    }
    while (s < end) {
        if (point_count == max_points) return 0;
        double *pair = points + 2 * point_count;
        if (!coordinate(s, pair[0]) || !coordinate(s, pair[1])) return 0;
        if (point_count && pair[0] <= pair[-2]) return 0;
        ++point_count;
        skip_space(s);
    }
    return point_count ? 1 : 0;
}

// Apply the original parser's arithmetic, unary and function dispatch.
// An invalid intermediate breaks just this sample, even if a later
// operation would have hidden the error (e.g. sqrt(-1)^0).
static double evaluate(double x) {
    unsigned top = 0;
    code = 0;
    for (unsigned i = 0; i < used; ++i) {
        auto &op = program[i];
        if (op.kind == 'N') values[top++] = op.value;
        else if (op.kind == 'X') values[top++] = x;
        else if (!top) return invalid();
        else if (op.kind == '~') unary('-', &values[top-1]);
        else if (op.kind > 0 && op.kind < max_func)
            values[top-1] = functions[op.kind].f(values[top-1]);
        else {
            if (top < 2) return invalid();
            --top;
            arith(op.kind, &values[top-1], &values[top]);
        }
        if (code || !__builtin_isfinite(values[top-1])) return invalid();
    }
    return top == 1 ? values[0] : invalid();
}

#include "hello.cpp"

extern "C" double graph_evaluate(double x) {
    return fu(x);
}
} // namespace graph
