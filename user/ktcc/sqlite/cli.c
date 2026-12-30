/* A compact KTCC console for the SQLite 3.36.0 C API. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "sqlite3.h"

static int row(void *arg, int count, char **values, char **names)
{
    for (int i=0; i<count; ++i) {
        if (i) putchar('|');
        if (values[i]) fputs(values[i], stdout);
    }
    return putchar('\n')==EOF;
}

static int execute(sqlite3 *db, const char *sql)
{
    char *error=NULL;
    int rc=sqlite3_exec(db,sql,row,NULL,&error);
    if (rc!=SQLITE_OK) {
        fprintf(stderr,"SQL error %d: %s\n",rc,error?error:sqlite3_errmsg(db));
        sqlite3_free(error);
        return 1;
    }
    return 0;
}

static int read_sql(sqlite3 *db, FILE *in, int interactive)
{
    char *sql=NULL, line[1024];
    size_t used=0, capacity=0;
    int status=0;
    for (;;) {
        if (interactive) {
            fputs(used?"   ...> ":"sqlite> ",stdout);
            fflush(stdout);
        }
        if (!fgets(line,sizeof(line),in)) {
            if (ferror(in)) status=1;
            else if (used) status=execute(db,sql);
            break;
        }
        if (!used && line[0]=='.') {
            line[strcspn(line,"\r\n")]=0;
            if (!strcmp(line,".quit") || !strcmp(line,".exit")) break;
            if (!strcmp(line,".tables"))
                status=execute(db,"SELECT name FROM sqlite_master WHERE type IN ('table','view') ORDER BY name");
            else if (!strcmp(line,".schema"))
                status=execute(db,"SELECT sql||';' FROM sqlite_master WHERE sql IS NOT NULL ORDER BY name");
            else {
                fputs("Commands: .tables .schema .quit\n",stderr);
                status=1;
            }
            if (status && !interactive) break;
            continue;
        }
        size_t n=strlen(line);
        if (!used && strspn(line," \t\r\n")==n) continue;
        if (used+n+1>capacity) {
            capacity=(used+n+1)*2;
            char *more=realloc(sql,capacity);
            if (!more) { fputs("Out of memory\n",stderr); status=1; break; }
            sql=more;
        }
        memcpy(sql+used,line,n+1);
        used+=n;
        if (strchr(line,';') && sqlite3_complete(sql)) {
            status=execute(db,sql);
            used=0;
            if (status && !interactive) break;
        }
    }
    free(sql);
    return status;
}

int main(int argc, char **argv)
{
    if (argc==2 && !strcmp(argv[1],"--version")) {
        puts(sqlite3_libversion());
        return 0;
    }
    if (argc==2 && !strcmp(argv[1],"--help")) {
        puts("sqlite [-readonly] [database [SQL | -read script.sql]]");
        return 0;
    }
    int flags=SQLITE_OPEN_READWRITE|SQLITE_OPEN_CREATE;
    if (argc>1 && (!strcmp(argv[1],"-readonly") || !strcmp(argv[1],"--readonly"))) {
        flags=SQLITE_OPEN_READONLY;
        ++argv;
        --argc;
    }
    const char *name=argc>1?argv[1]:":memory:";
    sqlite3 *db=NULL;
    if (sqlite3_open_v2(name,&db,flags,NULL)!=SQLITE_OK) {
        fprintf(stderr,"Cannot open %s: %s\n",name,sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }
    int status=0;
    if (argc<=2) {
        int interactive=isatty(0);
        if (interactive) printf("SQLite %s  .tables  .schema  .quit\n",sqlite3_libversion());
        status=read_sql(db,stdin,interactive);
    } else if (!strcmp(argv[2],"-read")) {
        FILE *input=argc==4?fopen(argv[3],"rb"):NULL;
        if (!input) {
            fputs("Expected a readable SQL script after -read\n",stderr);
            status=1;
        } else {
            setvbuf(input,NULL,_IOFBF,4096);
            status=read_sql(db,input,0);
            fclose(input);
        }
    } else {
        /* All argument bytes and their separators fit in the K64 command
           buffer. Rejoin tokens for unquoted one-shot statements. */
        char sql[4096];
        size_t used=0;
        for (int i=2; i<argc; ++i) {
            size_t n=strlen(argv[i]);
            if (used+n+1>=sizeof(sql)) { status=1; break; }
            if (used) sql[used++]=' ';
            memcpy(sql+used,argv[i],n+1);
            used+=n;
        }
        if (!status) status=execute(db,sql);
    }
    if (sqlite3_close(db)!=SQLITE_OK) status=1;
    return status;
}
