/* Nonzero nocode_wanted suppresses code generation. Predicates also need
   to distinguish a pure expression from a suppressed store or call.
   Unevaluated subexpressions like sizeof save and restore nocode_wanted. */
enum { K64_TRACK_EFFECTS = 2, K64_HAS_EFFECTS = 3 };

static void k64_note_effect(void)
{
    if (nocode_wanted == K64_TRACK_EFFECTS)
        nocode_wanted = K64_HAS_EFFECTS;
}
