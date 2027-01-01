/* Complete the suboption interface declared by the Mesa getopt.h.
   Strings belong to the caller. Commas and '=' are replaced in place. */
char *suboptarg;

int getsubopt(char **options,char *const *tokens,char **value) {
    char *p=*options;
    *value=NULL;
    suboptarg=NULL;
    if(!p || !*p) return -1;
    suboptarg=p;
    char *end=strchr(p,',');
    if(end) { *end=0; *options=end+1; }
    else *options=p+strlen(p);
    char *equal=strchr(p,'=');
    size_t n=equal?(size_t)(equal-p):strlen(p);
    for(int i=0;tokens[i];++i) {
        if(strlen(tokens[i])==n && !strncmp(p,tokens[i],n)) {
            if(equal) { *equal=0; *value=equal+1; }
            return i;
        }
    }
    *value=p;
    return -1;
}
