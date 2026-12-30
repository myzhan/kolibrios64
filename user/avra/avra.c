// SPDX-License-Identifier: GPL-3.0-or-later
// Single translation unit to keep the original AVRA modules in C.
#include "runtime.h"
#include "src/misc.h"
#include "src/args.h"
#include "src/avra.h"
#include "src/device.h"
#include "src/args.c"
#include "src/coff.c"
#include "src/avra.c"
#include "src/device.c"
#include "src/directiv.c"
#include "src/expr.c"
#include "src/file.c"
#include "src/macro.c"
#include "src/map.c"
#include "src/mnemonic.c"
#include "src/parser.c"
#include "src/stdextra.c"

static const char usage[] =
    "Usage: avra [options] input.asm\n"
    "  -D NAME[=value]  Define a constant (repeatable)\n"
    "  -I directory     Add an include directory (repeatable)\n"
    "  -o file          Program HEX output (default input.hex)\n"
    "  -e file          EEPROM HEX output (default input.eep.hex)\n"
    "  --coff           Generate AVR Studio COFF debug information (.cof)\n"
    "  -d file          Set the COFF output filename and enable --coff\n"
    "  -l file          Generate a listing\n"
    "  -m file          Generate a symbol map\n"
    "  -W NoRegDef      Suppress register alias warnings\n"
    "  --max_errors n   Stop after n errors (default 10)\n"
    "  --devices        List supported AVR devices\n"
    "  --version        Show version\n"
    "The AVR Studio object file is written to input.obj.\n";

static struct args *options(int n) {
    struct args *a=alloc_args(ARG_COUNT);
    define_arg(a, ARG_DEFINE, ARGTYPE_STRING_MULTISINGLE, 'D', "define", NULL);
    define_arg(a, ARG_INCLUDEPATH, ARGTYPE_STRING_MULTISINGLE, 'I', "includepath", NULL);
    define_arg(a, ARG_LISTMAC, ARGTYPE_BOOLEAN, 0, "listmac", "1");
    define_arg(a, ARG_MAX_ERRORS, ARGTYPE_STRING, 0, "max_errors", "10");
    define_arg(a, ARG_COFF, ARGTYPE_BOOLEAN, 0, "coff", NULL);
    define_arg(a, ARG_DEVICES, ARGTYPE_BOOLEAN, 0, "devices", NULL);
    define_arg(a, ARG_VER, ARGTYPE_BOOLEAN, 0, "version", NULL);
    define_arg(a, ARG_HELP, ARGTYPE_BOOLEAN, 'h', "help", NULL);
    define_arg(a, ARG_WRAP, ARGTYPE_BOOLEAN, 'w', "wrap", NULL);
    define_arg(a, ARG_WARNINGS, ARGTYPE_STRING_MULTISINGLE, 'W', "warn", NULL);
    define_arg(a, ARG_FILEFORMAT, ARGTYPE_CHAR_ATTACHED, 'f', "filetype", NULL);
    define_arg(a, ARG_LISTFILE, ARGTYPE_STRING, 'l', "listfile", NULL);
    define_arg(a, ARG_OUTFILE, ARGTYPE_STRING, 'o', "outfile", NULL);
    define_arg(a, ARG_MAPFILE, ARGTYPE_STRING, 'm', "mapfile", NULL);
    define_arg(a, ARG_DEBUGFILE, ARGTYPE_STRING, 'd', "debugfile", NULL);
    define_arg(a, ARG_EEPFILE, ARGTYPE_STRING, 'e', "eepfile", NULL);
    char **argv=malloc((n+1)*sizeof(*argv));
    argv[0]="avra";
    memcpy(argv+1,paths,n*sizeof(*paths));
    return read_args(a,n+1,argv)?a:NULL;
}

int tool_main(const char *args) {
    int n=split_args(args);
    long p=avra_reserve(ARENA);
    if (p<=0 || n<0) fatal("invalid arguments or out of memory");
    pool=(byte *)p;
    terminal_out.capacity=16384;
    terminal_out.data=malloc(terminal_out.capacity);
    printf(title,VER_MAJOR,VER_MINOR,VER_RELEASE,VER_BUILD,VER_DATE);
    struct args *a=options(n);
    if (!a) return 1;
    if (!n || GET_ARG(a,ARG_HELP)) { print(usage); return 0; }
    if (GET_ARG(a,ARG_VER)) return 0;
    if (GET_ARG(a,ARG_DEVICES)) { list_devices(); return 0; }
    if (GET_ARG(a,ARG_WRAP)
        || (GET_ARG(a,ARG_FILEFORMAT) && GET_ARG(a,ARG_FILEFORMAT)!=(void *)INTEL))
        fatal("unsupported output format or option");
    if (!a->first_data || a->first_data->next) fatal("expected one source file");
    struct prog_info *pi=get_pi(a);
    if (pi->max_errors<=0) fatal("invalid error limit");
    get_rootpath(pi,a);
    if (*pi->root_path) add_arg((struct data_list **)&GET_ARG(a,ARG_INCLUDEPATH),pi->root_path);
    if (assemble(pi)) {
        printf("Assembly aborted with %d errors and %d warnings.\n",pi->error_count,pi->warning_count);
        return 1;
    }
    for (unsigned j=0;j<noutputs;j++) {
        FILE *f=&outputs[j];
        if (save_output(f->name,f->data,f->size)<0) {
            printf("avra: cannot write %s\n",f->name);
            return 1;
        }
    }
    printf("Assembly complete with no errors (%d warnings).\n",pi->warning_count);
    return 0;
}
