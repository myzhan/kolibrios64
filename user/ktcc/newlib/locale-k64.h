/* K64 has no per-process environment or external locale files. */
static const char *__get_locale_env(struct _reent *p,int category) {
    return "C.UTF-8";
}

static char *loadlocale(struct _reent *p,int category) {
    const char *name=new_categories[category];
    if (!strcmp(name,"POSIX") || !strcmp(name,"C")) name="C";
    else if (!strcasecmp(name,"C.UTF-8") || !strcasecmp(name,"C.UTF8")) name="C.UTF-8";
    else {
        errno=EINVAL;
        return NULL;
    }
    return strcpy(current_categories[category],name);
}
