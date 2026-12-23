// Native port of programs/bcc32/newlib_example/main.c. No trailing newline.
extern long console_out(const char *,long);

int tool_main(void)
{
    const char text[]="hello";
    long sent=0;
    while (sent<5) {
        long n=console_out(text+sent,5-sent);
        if (n<=0) return 1;
        sent+=n;
    }
    return 0;
}
