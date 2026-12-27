/* No startup or libc is needed. UNICODE.K64 supplies the UTF-8 decoder. */
extern unsigned long utf8_count_codepoints(const char *text);

unsigned long count;

unsigned long add_text(const char *text)
{
    count += utf8_count_codepoints(text);
    return count;
}
