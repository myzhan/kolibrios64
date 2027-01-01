#pragma once
#include <stdio.h>
static int fileno(FILE *f) { return f && f->open ? 3 : -1; }
