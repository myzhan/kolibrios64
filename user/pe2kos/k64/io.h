#pragma once
static FILE *_fileno(FILE *f) { return f; }
static void _chsize(FILE *f,unsigned n) {
    if(n>f->size || n<=entry) bad=true;
    else f->size=n;
}
