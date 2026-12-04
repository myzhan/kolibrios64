#include "table.h"

enum { FORMULA_DEPTH = 20 };
typedef struct { unsigned row, col; unsigned fixed_row, fixed_col; } Reference;
typedef struct { const char *next; Sheet *sheet; unsigned depth; int error; } Formula;

static const char *spaces(const char *s) {
    while (*s == ' ' || *s == '\t') ++s;
    return s;
}

static int number(const char **text, double *value) {
    const char *s = *text;
    int negative = *s == '-';
    if (*s == '+' || negative) ++s;
    if (!digit(*s) && (*s != '.' || !digit(s[1]))) return 0;
    double n = 0;
    while (digit(*s)) n = n * 10 + (*s++ - '0');
    if (*s == '.') {
        ++s;
        double scale = 0.1;
        while (digit(*s)) { n += (*s++ - '0') * scale; scale *= 0.1; }
    }
    if (upper(*s) == 'E') {
        const char *exp = s + 1;
        int down = *exp == '-';
        if (*exp == '+' || down) ++exp;
        if (!digit(*exp)) return 0;
        unsigned e = 0;
        while (digit(*exp)) {
            e = e * 10 + (*exp++ - '0');
            if (e > 308) return 0;
        }
        while (e--) n = down ? n / 10 : n * 10;
        s = exp;
    }
    *value = negative ? -n : n;
    *text = s;
    return 1;
}

static int reference(const char **input, Reference *ref) {
    const char *s = *input;
    unsigned col = 0, row = 0;
    ref->fixed_col = *s == '$';
    s += ref->fixed_col;
    if (!letter(*s)) return 0;
    while (letter(*s)) {
        col = col * 26 + (upper(*s++) - 'A' + 1);
        if (col > SIDE) return 0;
    }
    ref->fixed_row = *s == '$';
    s += ref->fixed_row;
    if (!digit(*s)) return 0;
    while (digit(*s)) {
        row = row * 10 + (*s++ - '0');
        if (row > SIDE) return 0;
    }
    if (!row || letter(*s) || *s == '$') return 0;
    ref->row = row - 1;
    ref->col = col - 1;
    *input = s;
    return 1;
}

static double expression(Formula *f, unsigned min_level, unsigned nesting);
extern double table_math(unsigned operation, double value);
enum { M_SIN, M_COS, M_TAN, M_COT, M_ASIN, M_ACOS, M_ATAN, M_LOG, M_EXP, M_SQRT };
static const double epsilon = 1e-6;

static double cell_value(Formula *caller, Reference ref) {
    Cell *cell = &caller->sheet->cell[ref.row][ref.col];
    if (!cell->text[0]) return 0;
    if (cell->text[0] != '=') {
        const char *s = spaces(cell->text);
        double value = 0;
        if (!number(&s, &value) || *spaces(s)) caller->error = 1;
        return value;
    }
    if (cell->state == CALCULATED) return cell->value;
    if (cell->state == BAD_FORMULA || cell->state == VISITING ||
        caller->depth >= FORMULA_DEPTH) {
        caller->error = 1;
        return 0;
    }
    cell->state = VISITING;
    Formula child = {cell->text + 1, caller->sheet, caller->depth + 1, 0};
    double value = expression(&child, 1, 0);
    if (child.error || *spaces(child.next) || !(value <= 1e100 && value >= -1e100)) {
        caller->error = 1;
        cell->state = BAD_FORMULA;
        return 0;
    }
    cell->state = CALCULATED;
    return cell->value = value;
}

static double power(Formula *f, double base, double exponent) {
    if (!(exponent >= -1024 && exponent <= 1024) || (!base && exponent < 0)) {
        f->error = 1; return 0;
    }
    if (exponent != (int)exponent) {
        if (base > 0) return table_math(M_EXP, exponent * table_math(M_LOG, base));
        if (base < 0) f->error = 1;
        return 0;
    }
    if (exponent < 0) { exponent = -exponent; base = 1.0 / base; }
    double result = 1;
    for (unsigned n = (unsigned)exponent; n; n >>= 1) {
        if (n & 1) result *= base;
        base *= base;
    }
    return result;
}

static int named(const char *name, unsigned count, const char *expected) {
    unsigned i = 0;
    while (i < count && expected[i] && upper(name[i]) == expected[i]) ++i;
    return i == count && !expected[i];
}

enum { SUM, AVG, MIN, MAX, ABS, FLOOR, CEIL, ROUND, POW, IF, AND, OR, XOR, PI, EPS,
       SIN, COS, TAN, COT, ASIN, ACOS, ATAN, LOG, EXP, SQRT, ISNULL, RAND, UNKNOWN };
static const char *const names[] = {
    "SUM","AVG","MIN","MAX","ABS","FLOOR","CEIL","ROUND","POW","IF","AND","OR","XOR","PI","EPS",
    "SIN","COS","TG","CTG","ARCSIN","ARCCOS","ARCTG","LOG","EXP","SQRT","ISNULL","RAND"
};
static unsigned random_seed;

static void accumulate(unsigned kind, double value, double *aggregate, unsigned *count) {
    if (kind == MIN) {
        if (!*count || value < *aggregate) *aggregate = value;
    } else if (kind == MAX) {
        if (!*count || value > *aggregate) *aggregate = value;
    } else *aggregate += value;
    ++*count;
}

static double function(Formula *f, const char *name, unsigned size, unsigned nesting) {
    unsigned kind = 0;
    while (kind < UNKNOWN && !named(name, size, names[kind])) ++kind;
    if (kind == UNKNOWN) { f->error = 1; return 0; }
    const char *s = spaces(name + size);
    if (*s != '(') { f->error = 1; return 0; }
    f->next = spaces(s + 1);
    if (kind == ISNULL) {
        const char *end = f->next;
        Reference ref;
        if (!reference(&end,&ref) || *spaces(end) != ')') { f->error=1; return 0; }
        f->next=spaces(end)+1;
        return !f->sheet->cell[ref.row][ref.col].text[0];
    }
    double args[3] = {0,0,0}, aggregate = 0;
    unsigned count = 0;
    while (*f->next != ')' && !f->error) {
        const char *probe = f->next;
        Reference start, end;
        int is_range = kind <= MAX && reference(&probe, &start) && *spaces(probe) == ':';
        if (is_range) {
            probe = spaces(spaces(probe) + 1);
            if (!reference(&probe, &end)) { f->error = 1; break; }
            for (int row = smaller(start.row,end.row); row <= greater(start.row,end.row); ++row)
                for (int col = smaller(start.col,end.col); col <= greater(start.col,end.col); ++col) {
                    Reference item = {(unsigned)row,(unsigned)col,0,0};
                    accumulate(kind, cell_value(f,item), &aggregate, &count);
                }
            f->next = probe;
        } else {
            double value = expression(f, 1, nesting + 1);
            if (count < 3) args[count] = value;
            accumulate(kind, value, &aggregate, &count);
        }
        f->next = spaces(f->next);
        if (*f->next == ')') break;
        if (*f->next != ',' && *f->next != ';') { f->error = 1; break; }
        f->next = spaces(f->next + 1);
        if (*f->next == ')') f->error = 1;
    }
    if (f->error || *f->next != ')') { f->error = 1; return 0; }
    ++f->next;
    if (kind <= MAX && count) return kind == AVG ? aggregate / count : aggregate;
    if (!count && kind == PI) return 3.14159265358979323846;
    if (!count && kind == EPS) return epsilon;
    if (count == 3 && kind == IF) return args[0] ? args[1] : args[2];
    if (count == 2) {
        if (kind == AND) return args[0] && args[1];
        if (kind == OR) return args[0] || args[1];
        if (kind == XOR) return (args[0] != 0) != (args[1] != 0);
        if (kind == POW) return power(f,args[0],args[1]);
    }
    double a = args[0];
    if (count == 1) {
        if (kind == ABS) return a < 0 ? -a : a;
        if (kind >= SIN && kind <= SQRT) {
            int invalid = a != a || ((kind <= COT) && (a < -1e15 || a > 1e15)) ||
                          ((kind == ASIN || kind == ACOS) && (a < -1 || a > 1)) ||
                          (kind == LOG && a <= 0) || (kind == SQRT && a < 0);
            if (!invalid) return table_math(kind-SIN, a);
        }
        if (kind == RAND && a >= 1 && a <= 65536) {
            unsigned next = 257 * random_seed + 739;
            random_seed = next & 65535;
            return next % (unsigned)a;
        }
        if (kind >= FLOOR && kind <= ROUND && a > -1e16 && a < 1e16) {
            long long truncated = (long long)a;
            if (kind == FLOOR) return truncated - (a < truncated);
            if (kind == CEIL) return truncated + (a > truncated);
            return (long long)(a < 0 ? a - .5 : a + .5);
        }
    }
    f->error = 1;
    return 0;
}

static unsigned precedence(char op) {
    switch (op) {
    case '<': case '>': case '#': case '=': case '!': return 1;
    case '+': case '-': return 2;
    case '*': case '/': case '%': return 3;
    case '^': return 4;
    default: return 0;
    }
}

static double operation(Formula *f, char op, int inclusive, double a, double b) {
    switch (op) {
    case '+': return a + b;
    case '-': return a - b;
    case '*': return a * b;
    case '/': if (b <= -epsilon || b >= epsilon) return a / b; break;
    case '%':
        if ((b <= -epsilon || b >= epsilon) && a / b > -1e16 && a / b < 1e16) {
            double quotient = a / b;
            long long integer = (long long)quotient;
            return a - (integer - (quotient < integer)) * b;
        }
        break;
    case '^': return power(f,a,b);
    case '<': return inclusive ? a <= b + epsilon : a < b - epsilon;
    case '>': return inclusive ? a >= b - epsilon : a > b + epsilon;
    case '=': return a - b <= epsilon && b - a <= epsilon;
    case '#': return a - b > epsilon || b - a > epsilon;
    case '!': if (inclusive) return a - b > epsilon || b - a > epsilon; break;
    }
    f->error = 1;
    return 0;
}

static double expression(Formula *f, unsigned min_level, unsigned nesting) {
    const char *s = spaces(f->next);
    if (f->error || nesting + f->depth >= FORMULA_DEPTH) { f->error = 1; return 0; }
    f->next = s;
    double a = 0;
    if (*s == '+' || *s == '-') {
        f->next = s + 1;
        a = expression(f, 4, nesting + 1);
        if (*s == '-') a = -a;
    } else if (*s == '(') {
        f->next = s + 1;
        a = expression(f, 1, nesting + 1);
        f->next = spaces(f->next);
        if (*f->next == ')') ++f->next;
        else f->error = 1;
    } else {
        Reference ref;
        const char *p = s;
        if (reference(&p, &ref)) { f->next = p; a = cell_value(f, ref); }
        else if (letter(*p)) {
            while (letter(*p)) ++p;
            a = function(f, s, p - s, nesting);
        } else if (!number(&f->next, &a)) f->error = 1;
    }
    while (!f->error) {
        const char *p = spaces(f->next);
        unsigned level = precedence(*p);
        if (level < min_level) break;
        int inclusive = (*p=='<' || *p=='>' || *p=='!') && p[1]=='=';
        f->next = p + 1 + inclusive;
        double b = expression(f, level + (*p != '^'), nesting + 1);
        a = operation(f, *p, inclusive, a, b);
    }
    return a;
}

static void recalculate(Sheet *sheet) {
    for (unsigned row = 0; row < SIDE; ++row)
        for (unsigned col = 0; col < SIDE; ++col) sheet->cell[row][col].state = FRESH;
}

static const char *formatted_cell(Sheet *sheet, unsigned row, unsigned col, char *number_out) {
    Cell *cell = &sheet->cell[row][col];
    if (cell->text[0] != '=') return cell->text;
    Reference ref = {row,col,0,0};
    Formula f = {0,sheet,0,0};
    double value = cell_value(&f, ref);
    if (f.error) return "#";
    char *out = number_out;
    if (value < 0) { *out++ = '-'; value = -value; }
    int exponent = 0;
    if (value >= 1e9 || (value && value < 1e-6)) {
        while (value >= 10) { value /= 10; ++exponent; }
        while (value < 1) { value *= 10; --exponent; }
    }
    unsigned integer = (unsigned)value;
    unsigned fraction = (unsigned)((value - integer)*1000000 + .5);
    if (fraction >= 1000000) { ++integer; fraction = 0; }
    out += uint_text(out, integer);
    if (fraction) {
        *out++ = '.';
        char *decimal = out;
        for (unsigned place = 100000; place; place /= 10) {
            *out++ = '0' + fraction / place;
            fraction %= place;
        }
        while (out > decimal && out[-1] == '0') --out;
    }
    if (exponent) {
        *out++ = 'E';
        *out++ = exponent < 0 ? '-' : '+';
        out += uint_text(out, exponent < 0 ? -exponent : exponent);
    }
    *out = 0;
    return number_out;
}

static int translated(char *out, const char *src, int dx, int dy) {
    unsigned written = 0;
    if (*src != '=') { copy_string(out,src,CELL_BYTES); return 1; }
    while (*src) {
        const char *end = src;
        Reference ref;
        double literal;
        if ((digit(*src) || *src=='.') && number(&end,&literal)) {
            unsigned n = end-src;
            if (written+n >= CELL_BYTES) return 0;
            while (src<end) out[written++]=*src++;
            continue;
        }
        char token[12];
        unsigned n = 0;
        if (reference(&end,&ref)) {
            int row = (int)ref.row + (ref.fixed_row ? 0 : dy);
            int col = (int)ref.col + (ref.fixed_col ? 0 : dx);
            if (row < 0 || row >= SIDE || col < 0 || col >= SIDE) return 0;
            if (ref.fixed_col) token[n++] = '$';
            n += column_text(token+n,col);
            if (ref.fixed_row) token[n++] = '$';
            n += uint_text(token+n,row+1);
            src = end;
        } else token[n++] = *src++;
        if (written + n >= CELL_BYTES) return 0;
        for (unsigned i=0;i<n;++i) out[written++] = token[i];
    }
    out[written] = 0;
    return 1;
}
