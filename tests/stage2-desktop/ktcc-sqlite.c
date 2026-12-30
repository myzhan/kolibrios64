/* Exercise the public C API and the storage callbacks used by the CLI. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sqlite3.h"

#define CHECK(x) do { if (!(x)) { printf("SQLite check %d: %s\n",__LINE__,#x); return 1; } } while (0)

int main(void)
{
    sqlite3 *db=NULL, *other=NULL;
    sqlite3_stmt *statement=NULL;
    CHECK(sqlite3_open("/data.db",&db)==SQLITE_OK);
    CHECK(sqlite3_open("/DATA.DB",&other)!=SQLITE_OK);
    CHECK(sqlite3_close(other)==SQLITE_OK);
    CHECK(sqlite3_prepare_v2(db,"SELECT name,length(data) FROM inventory WHERE id=?",
                             -1,&statement,NULL)==SQLITE_OK);
    CHECK(sqlite3_bind_int64(statement,1,4294967297LL)==SQLITE_OK);
    CHECK(sqlite3_step(statement)==SQLITE_ROW);
    CHECK(!strcmp((const char *)sqlite3_column_text(statement,0),"中文"));
    CHECK(sqlite3_column_int(statement,1)==9000 && sqlite3_step(statement)==SQLITE_DONE);
    CHECK(sqlite3_finalize(statement)==SQLITE_OK);
    CHECK(sqlite3_close(db)==SQLITE_OK);

    sqlite3_vfs *v=sqlite3_vfs_find("kos");
    CHECK(v);
    sqlite3_file *f=calloc(1,v->szOsFile);
    const char *path="/truncate.jrn";
    int flags=SQLITE_OPEN_READWRITE|SQLITE_OPEN_CREATE|SQLITE_OPEN_MAIN_JOURNAL;
    CHECK(f && v->xOpen(v,path,f,flags,NULL)==SQLITE_OK);
    const sqlite3_io_methods *io=f->pMethods;
    CHECK(io->xWrite(f,"abcdef",6,0)==SQLITE_OK);
    CHECK(io->xTruncate(f,3)==SQLITE_OK);
    sqlite3_int64 size=-1;
    CHECK(io->xFileSize(f,&size)==SQLITE_OK && size==3);
    char data[7];
    memset(data,0xff,sizeof(data));
    CHECK(io->xRead(f,data,sizeof(data),0)==SQLITE_IOERR_SHORT_READ);
    CHECK(!memcmp(data,"abc\0\0\0",sizeof(data)));
    CHECK(io->xClose(f)==SQLITE_OK);
    free(f);
    CHECK(v->xDelete(v,path,1)==SQLITE_OK);
    int exists=1;
    CHECK(v->xAccess(v,path,SQLITE_ACCESS_EXISTS,&exists)==SQLITE_OK && !exists);
    puts("PASS SQLite C bindings and truncation");
    return 0;
}
