/* Exercise the public C API and the storage callbacks used by the CLI. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ksys.h>
#include <sys/stat.h>
#include <unistd.h>
#include "sqlite3.h"

#define CHECK(x) do { if (!(x)) { printf("SQLite check %d: %s\n",__LINE__,#x); return 1; } } while (0)

#define EXEC(db,sql) sqlite3_exec((db),(sql),NULL,NULL,NULL)
#define UPDATE "UPDATE inventory SET name='pending' WHERE id=1"
#define SELECT "SELECT name FROM inventory WHERE id=1"

static int lock_level(sqlite3 *db)
{
    int value=-1;
    return sqlite3_file_control(db,"main",SQLITE_FCNTL_LOCKSTATE,&value)==SQLITE_OK ? value : -1;
}

static int matches(sqlite3 *db, const char *name)
{
    sqlite3_stmt *s=NULL;
    int ok=sqlite3_prepare_v2(db,SELECT,-1,&s,NULL)==SQLITE_OK &&
           sqlite3_step(s)==SQLITE_ROW && !strcmp((const char *)sqlite3_column_text(s,0),name);
    return sqlite3_finalize(s)==SQLITE_OK && ok;
}

/* Another instance of this KTCC program, with its own SQLite page cache. */
static int child(const char *mode)
{
    sqlite3 *db=NULL;
    CHECK(sqlite3_open("/DATA.DB",&db)==SQLITE_OK);
    if (!strcmp(mode,"reader")) {
        CHECK(matches(db,"beta"));
        CHECK(sqlite3_busy_timeout(db,10)==SQLITE_OK);
        CHECK(EXEC(db,"BEGIN IMMEDIATE")==SQLITE_BUSY);
    } else if (!strcmp(mode,"blocked")) {
        CHECK(EXEC(db,SELECT)==SQLITE_BUSY);
    } else if (!strcmp(mode,"abandon")) {
        CHECK(EXEC(db,"BEGIN IMMEDIATE;" UPDATE)==SQLITE_OK);
        CHECK(sqlite3_db_cacheflush(db)==SQLITE_OK);
        CHECK(lock_level(db)==SQLITE_LOCK_EXCLUSIVE);
        CHECK(!access("/data.db-journal",F_OK));
        _Exit(42); /* Leave the dirty database, journal and lock for the parent. */
    } else {
        return 2;
    }
    CHECK(sqlite3_close(db)==SQLITE_OK);
    return 0;
}

static int run(char *name, char *args, int status)
{
    long pid=_ksys_exec(name,args);
    if (pid<=0) return 0;
    k64_file_reply done=k64_file_transfer(10,11,pid,0,0,0,0);
    if (!done.result && done.count==status) return 1;
    printf("%s %s: wait=%ld exit=%ld\n",name,args,done.result,done.count);
    return 0;
}

/* Read through libc, bypassing SQLite's cache and journal recovery. */
static int snapshot(void *bytes, size_t size)
{
    FILE *f=fopen("/data.db","rb");
    if (!f) return 0;
    size_t used=fread(bytes,1,size,f);
    return !fclose(f) && used==size;
}

static int transactions(sqlite3 *db)
{
    sqlite3 *other=NULL;
    CHECK(sqlite3_open("/DATA.DB",&other)==SQLITE_OK);
    CHECK(EXEC(db,"BEGIN IMMEDIATE;" UPDATE)==SQLITE_OK);
    CHECK(lock_level(db)==SQLITE_LOCK_RESERVED);
    CHECK(run("/p.bin","reader",0));
    CHECK(run("/programs/sqlite.bin","/data.db " UPDATE,1));
    CHECK(EXEC(db,"ROLLBACK")==SQLITE_OK && matches(db,"beta"));

    CHECK(EXEC(db,"BEGIN;" SELECT)==SQLITE_OK);
    CHECK(lock_level(db)==SQLITE_LOCK_SHARED);
    CHECK(EXEC(other,"BEGIN IMMEDIATE;" UPDATE)==SQLITE_OK);
    CHECK(EXEC(other,"COMMIT")==SQLITE_BUSY);
    CHECK(lock_level(other)==SQLITE_LOCK_PENDING);
    CHECK(run("/p.bin","blocked",0));
    CHECK(EXEC(db,"COMMIT")==SQLITE_OK);
    CHECK(EXEC(other,"COMMIT")==SQLITE_OK && matches(db,"pending"));
    CHECK(sqlite3_close(other)==SQLITE_OK);
    CHECK(run("/programs/sqlite.bin","/data.db UPDATE inventory SET name='beta' WHERE id=1",0));
    CHECK(matches(db,"beta"));

    /* Keep this connection mapped while the other process exits. The next
       read must recover the journal before any new writer can commit. */
    struct stat st;
    CHECK(!stat("/data.db",&st) && st.st_size>0);
    size_t n=st.st_size;
    void *clean=malloc(n), *raw=malloc(n);
    CHECK(clean && raw && snapshot(clean,n));
    CHECK(run("/p.bin","abandon",42));
    CHECK(snapshot(raw,n) && memcmp(clean,raw,n));
    CHECK(!access("/data.db-journal",F_OK));
    CHECK(matches(db,"beta") && access("/data.db-journal",F_OK));
    CHECK(snapshot(raw,n) && !memcmp(clean,raw,n));
    free(raw);
    free(clean);
    CHECK(EXEC(db,"BEGIN EXCLUSIVE;ROLLBACK")==SQLITE_OK);
    CHECK(lock_level(db)==SQLITE_LOCK_NONE);
    puts("PASS SQLite transactions and hot journal recovery");
    return 0;
}

int main(int argc, char **argv)
{
    sqlite3 *db=NULL;
    sqlite3_stmt *statement=NULL;
    if (argc==2) return child(argv[1]);
    CHECK(sqlite3_open("/data.db",&db)==SQLITE_OK);
    CHECK(!transactions(db));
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
    CHECK(!f->pMethods);
    CHECK(v->xOpen(v,path,f,flags|SQLITE_OPEN_EXCLUSIVE,NULL)==SQLITE_CANTOPEN);
    CHECK(!f->pMethods);
    int mode=0;
    CHECK(v->xOpen(v,path,f,SQLITE_OPEN_READONLY,&mode)==SQLITE_OK);
    CHECK(mode==SQLITE_OPEN_READONLY);
    CHECK(io->xWrite(f,"x",1,0)==SQLITE_READONLY);
    CHECK(io->xTruncate(f,0)==SQLITE_READONLY);
    CHECK(io->xRead(f,data,3,0)==SQLITE_OK && !memcmp(data,"abc",3));
    CHECK(io->xClose(f)==SQLITE_OK);
    CHECK(v->xOpen(v,path,f,flags|SQLITE_OPEN_DELETEONCLOSE,NULL)==SQLITE_OK);
    CHECK(io->xWrite(f,"xyz",3,0)==SQLITE_OK);
    CHECK(io->xClose(f)==SQLITE_OK);
    int exists=1;
    CHECK(v->xAccess(v,path,SQLITE_ACCESS_EXISTS,&exists)==SQLITE_OK && !exists);
    CHECK(v->xDelete(v,path,1)==SQLITE_OK);

    /* Closing an active file without xUnlock must free just its own slot. */
    sqlite3_file *peer=calloc(1,v->szOsFile);
    flags=SQLITE_OPEN_READWRITE|SQLITE_OPEN_MAIN_DB;
    CHECK(peer && v->xOpen(v,"/data.db",f,flags,NULL)==SQLITE_OK);
    CHECK(v->xOpen(v,"/DATA.DB",peer,flags,NULL)==SQLITE_OK);
    CHECK(io->xLock(f,SQLITE_LOCK_SHARED)==SQLITE_OK);
    CHECK(io->xLock(f,SQLITE_LOCK_EXCLUSIVE)==SQLITE_OK);
    int reserved=0;
    CHECK(io->xCheckReservedLock(peer,&reserved)==SQLITE_OK && reserved);
    CHECK(io->xLock(peer,SQLITE_LOCK_SHARED)==SQLITE_BUSY);
    CHECK(io->xClose(f)==SQLITE_OK);
    CHECK(io->xCheckReservedLock(peer,&reserved)==SQLITE_OK && !reserved);
    CHECK(io->xLock(peer,SQLITE_LOCK_SHARED)==SQLITE_OK);
    CHECK(io->xClose(peer)==SQLITE_OK);
    free(peer);
    free(f);
    puts("PASS SQLite C bindings and truncation");
    return 0;
}
