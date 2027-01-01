/* Command line from programs/fs/minizip/miniunz.c. The native entry
   allocates the directory, selection and extraction buffers for driver.c. */
#include "zip-cli.h"

extern char archive_path[], output_path[], cli_text[];
extern char *cli_filters[], *password;
extern unsigned filter_count;
extern unsigned char flatten, list_only, overwrite;

/* Return -1 for usage, 0/1 after a terminal launch or 2 to open the ZIP. */
int miniunz_options(const char *command)
{
    if(OS(SYS_CONSOLE,CON_INFO,0,0,0)!=CON_ATTACHED)
        return launch(cli_text,command);

    char *next=cli_text, *p;
    int option;
    const char *directory=".";
    while((p=next_arg(&command,&next,&option))) {
        if(option) {
            if(!p[1]) return -1;
            while(*++p) {
                int c=*p|32;
                if(c=='l' || c=='v') list_only=1;
                else if(c=='e' || c=='x') flatten=c=='e';
                else if(c=='o') overwrite=1;
                else if((c=='d' || c=='p') && !p[1]) {
                    char *value=next_arg(&command,&next,&option);
                    if(!value) return -1;
                    if(c=='d') directory=value;
                    else password=value;
                } else return -1;
            }
        } else if(!*archive_path) {
            if(!native_path(archive_path,p)) return -1;
        } else {
            if(filter_count) return -1;
            cli_filters[filter_count++]=p;
        }
    }
    if(*command || !*archive_path || !native_path(output_path,directory)) return -1;
    return 2;
}
