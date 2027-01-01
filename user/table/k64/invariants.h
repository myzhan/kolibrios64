// Verify boundary cases at compile time, without executing the desktop app.
constexpr bool reference_cases() {
    const char *source = "$CU$99:B2";
    Reference ref{};
    if (!reference(&source, &ref) || ref.row != SIDE - 1 || ref.col != SIDE - 1 ||
        !ref.fixed_row || !ref.fixed_col || *source != ':') return false;
    ++source;
    if (!reference(&source, &ref) || ref.row != 1 || ref.col != 1 ||
        ref.fixed_row || ref.fixed_col || *source) return false;
    source = "CV1";
    if (reference(&source, &ref)) return false;
    source = "A100";
    return !reference(&source, &ref);
}

constexpr bool number_cases() {
    const char *source = "-.5E+2;25e-1)";
    double result = 0;
    if (!number(&source, &result) || result != -50 || *source != ';') return false;
    ++source;
    if (!number(&source, &result) || result != 2.5 || *source != ')') return false;
    source = "1e-";
    if (number(&source, &result)) return false;
    source = "2e309";
    return !number(&source, &result);
}

// Reading a different union member is forbidden in a constant expression.
// Reject entries whose parameter counts do not match their call signatures.
constexpr bool signatures() {
    for (int i = 1; i < max_func; ++i) {
        const auto &fn = functions[i];
        if (!*fn.name) return false;
        switch (fn.args) {
        case 0: if (!fn.f.zero) return false; break;
        case 1: if (!fn.f.one) return false; break;
        case 2: if (!fn.f.two) return false; break;
        case INF_ARGS: if (!fn.f.list) return false; break;
        case STR_ARG: if (!fn.f.text) return false; break;
        default: return false;
        }
    }
    return true;
}

static_assert(reference_cases());
static_assert(number_cases());
static_assert(signatures());
