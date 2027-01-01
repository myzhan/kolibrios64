// Included after the original parser.cpp inside namespace parser.
static double variable(char *name) {
    const char *end = name;
    Reference ref;
    if (!reference(&end, &ref) || *end) return invalid();
    const double result = cell_value(current, ref);
    if (current->error) serror(ERR_BADVARIABLE);
    return result;
}

static double func_isnull(char *name) {
    const char *end = name;
    Reference ref;
    if (!reference(&end, &ref) || *end) return invalid();
    return !current->sheet->cell[ref.row][ref.col].text[0];
}

// A token fits in the cell that contains it. Do not split a signed
// exponent or advance beyond the NUL after trailing whitespace.
static int get_token() {
    token[0] = token[1] = 0;
    while (iswhite(*prog)) ++prog;
    if (code || !*prog) return token_type = DELIMITER;
    if (isdelim(*prog)) {
        char t = *prog++;
        token[0] = t;
        if ((t == '>' || t == '<' || t == '!') && *prog == '=') {
            token[1] = *prog++;
            token[2] = 0;
        }
        return token_type = DELIMITER;
    }
    if (isdigit(*prog) || *prog == '.') {
        const char *end = prog;
        if (number(&end, &literal)) {
            prog += end - prog;
            token[0] = '0';
            return token_type = NUMBER;
        }
    } else if (isalpha2(*prog)) {
        char *out = token;
        while (!isdelim(*prog)) {
            const char c = *prog++;
            *out++ = letter(c) ? upper(c) + ('a' - 'A') : c;
        }
        *out = 0;
        return token_type = look_up(token) ? FUNCTION : VARIABLE;
    }
    serror(ERR_BADNUMER);
    return token_type = DELIMITER;
}

// Keep right-associative powers and signed exponents. Parentheses and
// function arguments enter through level1 and share this recursion limit.
static void operand(double *hold) {
    *hold = 0;
    if (code || current->depth + nesting >= FORMULA_DEPTH) {
        serror(ERR_OVERFLOW);
        *token = 0;
        return;
    }
    ++nesting;
    if (*token == '+' || *token == '-') {
        char op = *token;
        get_token();
        level4(hold);
        unary(op, hold);
    } else {
        level6(hold);
        if (*token == '^') {
            get_token();
            double rhs;
            level4(&rhs);
            arith('^', hold, &rhs);
        }
    }
    --nesting;
}

// Fold a rectangle as it is visited. The two-node list uses the original
// reduction functions without allocating a linked list for up to 9801 cells.
struct Arguments {
    const func &fn;
    double_list args[3]{};
    unsigned count = 0;

    bool aggregate() const { return fn.args == INF_ARGS && fn.f.list != func_if; }

    void add(double value) {
        if (aggregate()) {
            if (!count) args[0].val = value;
            else {
                args[0].next = &args[1];
                args[1].val = value;
                args[0].val = fn.f.list == avg ? sum(args) : fn.f.list(args);
            }
        } else if (count < 3) {
            args[count].val = value;
            if (count) args[count - 1].next = &args[count];
        } else {
            serror(ERR_BADPARAM);
        }
        ++count;
    }

    bool range() {
        if (!aggregate() || token_type != VARIABLE || *spaces(prog) != ':') return false;
        Reference a, b;
        const char *start = token;
        const char *end = spaces(spaces(prog) + 1);
        if (!reference(&start, &a) || *start || !reference(&end, &b)) {
            serror(ERR_BADVARIABLE);
            return true;
        }
        for (int row = smaller(a.row,b.row); row <= greater(a.row,b.row); ++row)
            for (int col = smaller(a.col,b.col); col <= greater(a.col,b.col); ++col) {
                add(cell_value(current, {(unsigned)row,(unsigned)col,0,0}));
                if (current->error) { serror(ERR_BADVARIABLE); return true; }
            }
        prog += end - prog;
        get_token();
        return true;
    }

    double result() {
        if (aggregate()) {
            if (!count) return invalid();
            return fn.f.list == avg ? args[0].val / count : args[0].val;
        }
        if (fn.args == INF_ARGS) return count == 3 ? fn.f.list(args) : invalid();
        if (count != (unsigned)fn.args) return invalid();
        if (!count) return fn.f.zero();
        if (count == 1) return fn.f.one(args[0].val);
        return fn.f.two(args[0].val, args[1].val);
    }
};

static void calc_function(double *hold) {
    const int index = look_up(token);
    if (!index) { serror(ERR_BADFUNCTION); return; }
    Arguments call{functions[index]};
    get_token();
    if (*token != '(') { serror(ERR_NOBRACKET); return; }
    get_token();
    if (call.fn.args == STR_ARG) {
        if (token_type != VARIABLE) { serror(ERR_BADVARIABLE); return; }
        *hold = call.fn.f.text(token);
        get_token();
        return;
    }
    while (!code && *token != ')') {
        if (!call.range()) {
            double value = 0;
            level1(&value);
            if (!code) call.add(value);
        }
        if (*token != ',' && *token != ';') break;
        get_token();
        if (*token == ')') serror(ERR_BADPARAM);
    }
    if (!code) *hold = call.result();
}

// Recursive references evaluate another cell. Restore every piece of the
// original global parser state before continuing the parent's expression.
struct SavedExpression {
    char *saved_token = token, *saved_prog = prog;
    int saved_type = token_type, saved_code = code;
    double saved_literal = literal;
    Formula *saved_formula = current;
    unsigned saved_nesting = nesting;
    ~SavedExpression() {
        token = saved_token;
        prog = saved_prog;
        token_type = saved_type;
        code = saved_code;
        literal = saved_literal;
        current = saved_formula;
        nesting = saved_nesting;
    }
};

static double evaluate(Formula &formula, char *input) {
    SavedExpression save;
    static char tokens[FORMULA_DEPTH][CELL_BYTES];
    current = &formula;
    token = tokens[formula.depth - 1];
    nesting = 0;
    find_var = variable;
    set_exp(input);
    double value = 0;
    if (!get_exp(&value) || *token) formula.error = 1;
    return value;
}

#undef NULL
