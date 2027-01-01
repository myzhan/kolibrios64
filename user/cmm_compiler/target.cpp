// Select a target before initializing either compiler's private data segment.
// Keep -o, /OPATH and unqualified builds native unless a format is explicit.
extern "C" bool sphinx_target(const char *command) {
    if (!command) return false;
    while (*command) {
        if (*command == ' ' || *command == '\t') { ++command; continue; }
        bool quoted = false;
        char word[9];
        unsigned length = 0;
        while (*command && (quoted || (*command != ' ' && *command != '\t'))) {
            char ch = *command++;
            if (ch == '"') quoted = !quoted;
            else if (length < sizeof word)
                word[length++] = ch >= 'a' && ch <= 'z' ? ch - 32 : ch;
        }
        if (length == 2 && word[0] == '-' && word[1] == '-') return false;
        if (length < 2 || length == sizeof word || (word[0] != '/' && word[0] != '-'))
            continue;
        const char *formats = "MEOS B32 COFF OBJ SOBJ W32 W32C D32 DLL ROM EXE TEXE SYS";
        while (*formats) {
            unsigned i = 1;
            while (*formats && *formats != ' ') {
                if (i < length && word[i] == *formats) ++i;
                else i = sizeof word;
                ++formats;
            }
            if (i == length) return true;
            if (*formats) ++formats;
        }
    }
    return false;
}
