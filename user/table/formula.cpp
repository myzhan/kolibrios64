#include "table.h"

enum { FORMULA_DEPTH = 20 };
typedef struct { unsigned row, col; unsigned fixed_row, fixed_col; } Reference;
struct Formula { Sheet *sheet; unsigned depth; int error; };

static const char *spaces(const char *s) {
    while (*s == ' ' || *s == '\t') ++s;
    return s;
}

static constexpr int number(const char **text, double *value) {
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

static constexpr int reference(const char **input, Reference *ref) {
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

namespace parser {
    static double evaluate(Formula &formula, char *input);
}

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
    Formula child = {caller->sheet, caller->depth + 1, 0};
    double value = parser::evaluate(child, cell->text + 1);
    if (child.error || !(value <= 1e100 && value >= -1e100)) {
        caller->error = 1;
        cell->state = BAD_FORMULA;
        return 0;
    }
    cell->state = CALCULATED;
    return cell->value = value;
}

namespace parser {
#include "upstream/parser.cpp"
#include "k64/invariants.h"
#include "k64/evaluator.h"
}

static void recalculate(Sheet *sheet) {
    for (unsigned row = 0; row < SIDE; ++row)
        for (unsigned col = 0; col < SIDE; ++col) sheet->cell[row][col].state = FRESH;
}

static const char *formatted_cell(Sheet *sheet, unsigned row, unsigned col, char *number_out) {
    Cell *cell = &sheet->cell[row][col];
    if (cell->text[0] != '=') return cell->text;
    Reference ref = {row,col,0,0};
    Formula f = {sheet,0,0};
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
