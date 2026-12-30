/* SQLite 3.36.0, adapted from KolibriOS contrib/sdk/sources/sqlite3/kolibri_vfs.c.
 * The engine remains the original amalgamation. K64 uses 64-bit file
 * offsets and the native C library for all I/O and timing.
 * Named shared pages coordinate rollback-journal locks across processes. */
#include "sqlite3.h"
/* Keep assertion paths stable when rebuilding from different directories. */
#line 10 "vfs.c"
#include <assert.h>
#include <stdatomic.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/ksys.h>
#include <unistd.h>
#include <time.h>
#include <errno.h>
#include <fcntl.h>

#define SQLITE_DEMOVFS_BUFFERSZ 8192
#define MAXPATHNAME (PATH_MAX-1)

extern int __k64_absolute_path(char *,const char *);
sqlite3_vfs *sqlite3_kosvfs(void);

/* SQLite's rollback-journal locks belong to individual connections, even
 * when one thread uses multiple handles. Pages start zeroed and disappear
 * when the last user closes the mapping or exits. */
typedef struct {
  long tid;
  int level;
} KosLock;
#define KOS_LOCKS 128
typedef struct {
  atomic_long guard;
  KosLock holders[KOS_LOCKS];
} KosLockTable;
_Static_assert(sizeof(KosLockTable)<=4096, "lock table must fit one page");

static int kosUnlock(sqlite3_file *, int);

/*
** When using this VFS, the sqlite3_file* handles that SQLite uses are
** actually pointers to instances of type KosFile.
*/
typedef struct KosFile KosFile;
struct KosFile {
  sqlite3_file base;              /* Base class. Must be first. */
  int fd;
  int readonly;
  char region[32];
  KosLockTable *table;
  KosLock *held;
  char *removeOnClose;

  char *aBuffer;                  /* Pointer to malloc'd buffer */
  int nBuffer;                    /* Valid bytes of data in zBuffer */
  sqlite3_int64 iBufferOfst;      /* Offset in file of zBuffer[0] */
};

/*
** Write directly to the file passed as the first argument. Even if the
** file has a write-buffer (KosFile.aBuffer), ignore it.
*/
static int kosDirectWrite(
  KosFile *p,                    /* File handle */
  const void *zBuf,               /* Buffer containing data to write */
  int iAmt,                       /* Size of data to write in bytes */
  sqlite_int64 iOfst              /* File offset to write to */
){
  off_t ofst;                     /* Return value from lseek() */
  ssize_t nWrite;                  /* Return value from write() */

  ofst = lseek(p->fd, iOfst, SEEK_SET);
  if( ofst!=iOfst ){
    return SQLITE_IOERR_WRITE;
  }

  nWrite = write(p->fd, zBuf, iAmt);
  if( nWrite!=iAmt ){
    if( nWrite>=0 || errno==EDQUOT ) return SQLITE_FULL;
    return SQLITE_IOERR_WRITE;
  }

  return SQLITE_OK;
}

/*
** Flush the contents of the KosFile.aBuffer buffer to disk. This is a
** no-op if this particular file does not have a buffer (i.e. it is not
** a journal file) or if the buffer is currently empty.
*/

int sqlite3_os_init(void){
   return sqlite3_vfs_register(sqlite3_kosvfs(), 1);
}

static int kosFlushBuffer(KosFile *p){
  int rc = SQLITE_OK;
  if( p->nBuffer ){
    rc = kosDirectWrite(p, p->aBuffer, p->nBuffer, p->iBufferOfst);
    if( rc==SQLITE_OK ) p->nBuffer = 0;
  }
  return rc;
}

/*
** Close a file.
*/
static int kosClose(sqlite3_file *pFile){
  int rc;
  KosFile *p = (KosFile*)pFile;
  rc = kosFlushBuffer(p);
  sqlite3_free(p->aBuffer);
  if( close(p->fd) && rc==SQLITE_OK ) rc = SQLITE_IOERR_CLOSE;
  if( p->removeOnClose ){
    if( unlink(p->removeOnClose) && rc==SQLITE_OK ) rc = SQLITE_IOERR_DELETE;
    sqlite3_free(p->removeOnClose);
  }
  if( p->table ){
    kosUnlock(pFile, SQLITE_LOCK_NONE);
    _ksys_shm_close(p->region);
  }
  p->base.pMethods = 0;
  return rc;
}

/*
** Read data from a file.
*/
static int kosRead(
  sqlite3_file *pFile,
  void *zBuf,
  int iAmt,
  sqlite_int64 iOfst
){
  KosFile *p = (KosFile*)pFile;
  off_t ofst;                     /* Return value from lseek() */
  int nRead;                      /* Return value from read() */
  int rc;                         /* Return code from kosFlushBuffer() */

  /* Flush any data in the write buffer to disk in case this operation
  ** is trying to read data the file-region currently cached in the buffer.
  ** It would be possible to detect this case and possibly save an
  ** unnecessary write here, but in practice SQLite will rarely read from
  ** a journal file when there is data cached in the write-buffer.
  */
  rc = kosFlushBuffer(p);
  if( rc!=SQLITE_OK ){
    return rc;
  }

  ofst = lseek(p->fd, iOfst, SEEK_SET);
  if( ofst!=iOfst ){
    return SQLITE_IOERR_READ;
  }
  nRead = read(p->fd, zBuf, iAmt);

  if( nRead==iAmt ){
    return SQLITE_OK;
  }else if( nRead>=0 ){
    if( nRead<iAmt ){
      memset(&((char*)zBuf)[nRead], 0, iAmt-nRead);
    }
    return SQLITE_IOERR_SHORT_READ;
  }

  return SQLITE_IOERR_READ;
}

/*
** Write data to a crash-file.
*/
static int kosWrite(
  sqlite3_file *pFile,
  const void *zBuf,
  int iAmt,
  sqlite_int64 iOfst
){
  KosFile *p = (KosFile*)pFile;

  if( p->readonly ) return SQLITE_READONLY;
  if( p->aBuffer ){
    char *z = (char *)zBuf;       /* Pointer to remaining data to write */
    int n = iAmt;                 /* Number of bytes at z */
    sqlite3_int64 i = iOfst;      /* File offset to write to */

    while( n>0 ){
      int nCopy;                  /* Number of bytes to copy into buffer */

      /* If the buffer is full, or if this data is not being written directly
      ** following the data already buffered, flush the buffer. Flushing
      ** the buffer is a no-op if it is empty.
      */
      if( p->nBuffer==SQLITE_DEMOVFS_BUFFERSZ || p->iBufferOfst+p->nBuffer!=i ){
        int rc = kosFlushBuffer(p);
        if( rc!=SQLITE_OK ){
          return rc;
        }
      }
      assert( p->nBuffer==0 || p->iBufferOfst+p->nBuffer==i );
      p->iBufferOfst = i - p->nBuffer;

      /* Copy as much data as possible into the buffer. */
      nCopy = SQLITE_DEMOVFS_BUFFERSZ - p->nBuffer;
      if( nCopy>n ){
        nCopy = n;
      }
      memcpy(&p->aBuffer[p->nBuffer], z, nCopy);
      p->nBuffer += nCopy;

      n -= nCopy;
      i += nCopy;
      z += nCopy;
    }
  }else{
    return kosDirectWrite(p, zBuf, iAmt, iOfst);
  }

  return SQLITE_OK;
}


static int kosTruncate(sqlite3_file *pFile, sqlite_int64 size){
  KosFile *p = (KosFile*)pFile;
  int rc = kosFlushBuffer(p);
  if( rc!=SQLITE_OK ) return rc;
  if( p->readonly ) return SQLITE_READONLY;
  if( !ftruncate(p->fd, size) ) return SQLITE_OK;
  return errno==EDQUOT ? SQLITE_FULL : SQLITE_IOERR_TRUNCATE;
}

/* K64 completes write() synchronously. Drain the journal and verify the
 * media generation. No separate hardware cache barrier is exposed. */
static int kosSync(sqlite3_file *pFile, int flags){
  KosFile *p = (KosFile*)pFile;
  struct stat s;
  int rc = kosFlushBuffer(p);
  if( rc!=SQLITE_OK ) return rc;
  return fstat(p->fd, &s) ? SQLITE_IOERR_FSYNC : SQLITE_OK;
}

static int kosFileSize(sqlite3_file *pFile, sqlite_int64 *pSize){
  KosFile *p = (KosFile*)pFile;
  int rc;                         /* Return code from fstat() call */
  struct stat sStat;              /* Output of fstat() call */

  /* Flush the contents of the buffer to disk. As with the flush in the
  ** kosRead() method, it would be possible to avoid this and save a write
  ** here and there. But in practice this comes up so infrequently it is
  ** not worth the trouble.
  */
  rc = kosFlushBuffer(p);
  if( rc!=SQLITE_OK ){
    return rc;
  }

  rc = fstat(p->fd, &sStat);
  if( rc!=0 ) return SQLITE_IOERR_FSTAT;
  *pSize = sStat.st_size;
  return SQLITE_OK;
}


/* Hold the guard only while inspecting/changing the lock table. A process
 * may exit without calling xClose, including in this critical section.
 * TIDs distinguish a dead holder from a new occupant of its scheduler slot. */
static long kosEnter(KosLockTable *t){
  long me = _ksys_get_tid();
  for(;;){
    long guard = atomic_load_explicit(&t->guard, memory_order_relaxed);
    if( !guard || !_ksys_get_thread_slot(guard) ){
      if( atomic_compare_exchange_strong_explicit(&t->guard, &guard, me,
                memory_order_acquire, memory_order_relaxed) ) return me;
    }else{
      _ksys_thread_yield();
    }
  }
}
static void kosLeave(KosLockTable *t){
  atomic_store_explicit(&t->guard, 0, memory_order_release);
}

/* Drop abandoned locks before checking for active writers. In particular,
 * after a writer dies, the next reader must see its journal as hot. */
static int kosScan(KosLockTable *t, long me, KosLock *skip, KosLock **vacant){
  int highest = SQLITE_LOCK_NONE;
  for(int i=0; i<KOS_LOCKS; ++i){
    KosLock *lock = &t->holders[i];
    if( lock==skip ) continue;
    if( lock->tid && lock->tid!=me && !_ksys_get_thread_slot(lock->tid) )
      lock->tid = 0;
    if( !lock->tid ){
      if( vacant ) *vacant = lock;
    }else if( lock->level>highest ){
      highest = lock->level;
    }
  }
  return highest;
}

static int kosLock(sqlite3_file *pFile, int level){
  KosFile *p = (KosFile*)pFile;
  KosLockTable *t = p->table;
  if( !t || (p->held && p->held->level>=level) ) return SQLITE_OK;
  long me = kosEnter(t);
  KosLock *slot = p->held;
  int others = kosScan(t, me, slot, slot ? NULL : &slot);
  int rc = SQLITE_BUSY;
  /* A RESERVED writer can coexist with readers. An EXCLUSIVE request
   * waiting for readers to leave becomes PENDING and bars new readers. */
  if( slot && others<(level==SQLITE_LOCK_SHARED ? SQLITE_LOCK_PENDING
                                                : SQLITE_LOCK_RESERVED) ){
    slot->tid = me;
    p->held = slot;
    if( level==SQLITE_LOCK_EXCLUSIVE && others!=SQLITE_LOCK_NONE ){
      slot->level = SQLITE_LOCK_PENDING;
    }else{
      slot->level = level;
      rc = SQLITE_OK;
    }
  }
  kosLeave(t);
  return rc;
}

static int kosUnlock(sqlite3_file *pFile, int level){
  KosFile *p = (KosFile*)pFile;
  if( p->held ){
    kosEnter(p->table);
    p->held->level = level;
    if( level==SQLITE_LOCK_NONE ){
      p->held->tid = 0;
      p->held = NULL;
    }
    kosLeave(p->table);
  }
  return SQLITE_OK;
}

static int kosCheckReservedLock(sqlite3_file *pFile, int *pResOut){
  KosLockTable *t = ((KosFile*)pFile)->table;
  *pResOut = 0;
  if( t ){
    long me = kosEnter(t);
    *pResOut = kosScan(t, me, NULL, NULL)>=SQLITE_LOCK_RESERVED;
    kosLeave(t);
  }
  return SQLITE_OK;
}

static int kosFileControl(sqlite3_file *pFile, int op, void *pArg){
  KosFile *p = (KosFile*)pFile;
  if( op==SQLITE_FCNTL_LOCKSTATE ){
    *(int*)pArg = p->held ? p->held->level : SQLITE_LOCK_NONE;
    return SQLITE_OK;
  }
  return SQLITE_NOTFOUND;
}

/*
** The xSectorSize() and xDeviceCharacteristics() methods. These two
** may return special values allowing SQLite to optimize file-system
** access to some extent. But it is also safe to simply return 0.
*/
static int kosSectorSize(sqlite3_file *pFile){
  return 0;
}
static int kosDeviceCharacteristics(sqlite3_file *pFile){
  return 0;
}

/*
** Open a file handle.
*/
static int kosOpen(
  sqlite3_vfs *pVfs,              /* VFS */
  const char *zName,              /* File to open, or 0 for a temp file */
  sqlite3_file *pFile,            /* Pointer to KosFile struct to populate */
  int flags,                      /* Input SQLITE_OPEN_XXX flags */
  int *pOutFlags                  /* Output SQLITE_OPEN_XXX flags (or NULL) */
){
  static const sqlite3_io_methods kosio = {
    1,                            /* iVersion */
    kosClose,                    /* xClose */
    kosRead,                     /* xRead */
    kosWrite,                    /* xWrite */
    kosTruncate,                 /* xTruncate */
    kosSync,                     /* xSync */
    kosFileSize,                 /* xFileSize */
    kosLock,                     /* xLock */
    kosUnlock,                   /* xUnlock */
    kosCheckReservedLock,        /* xCheckReservedLock */
    kosFileControl,              /* xFileControl */
    kosSectorSize,               /* xSectorSize */
    kosDeviceCharacteristics     /* xDeviceCharacteristics */
  };

  KosFile *p = (KosFile*)pFile; /* Populate this structure */
  int oflags = 0;                 /* flags to pass to open() call */
  char *aBuf = 0;

  memset(p, 0, sizeof(KosFile));
  if( zName==0 ){
    return SQLITE_IOERR;
  }

  if( flags&SQLITE_OPEN_MAIN_JOURNAL ){
    aBuf = (char *)sqlite3_malloc(SQLITE_DEMOVFS_BUFFERSZ);
    if( !aBuf ){
      return SQLITE_NOMEM;
    }
  }

  if( flags&SQLITE_OPEN_EXCLUSIVE ) oflags |= O_EXCL;
  if( flags&SQLITE_OPEN_CREATE )    oflags |= O_CREAT;
  if( flags&SQLITE_OPEN_READONLY )  oflags |= O_RDONLY;
  if( flags&SQLITE_OPEN_READWRITE ) oflags |= O_RDWR;

  p->fd = open(zName, oflags, 0600);
  if( p->fd<0 && errno==EACCES && (flags&SQLITE_OPEN_MAIN_DB)
      && !(flags&SQLITE_OPEN_EXCLUSIVE) && (oflags&O_RDWR) ){
    flags &= ~(SQLITE_OPEN_READWRITE|SQLITE_OPEN_CREATE);
    flags |= SQLITE_OPEN_READONLY;
    p->fd = open(zName, O_RDONLY);
  }
  if( p->fd<0 ){
    sqlite3_free(aBuf);
    return SQLITE_CANTOPEN;
  }
  p->aBuffer = aBuf;
  p->readonly = flags&SQLITE_OPEN_READONLY;
  if( flags&SQLITE_OPEN_MAIN_DB ){
    struct stat s;
    char *mapping;
    if( fstat(p->fd, &s) ){
      kosClose(pFile);
      return SQLITE_IOERR_FSTAT;
    }
    sqlite3_snprintf(sizeof(p->region), p->region, "sqlite_%x_%x",
                     s.st_dev, s.st_ino);
    int rc = _ksys_shm_open(p->region, KSYS_SHM_OPEN_ALWAYS|KSYS_SHM_WRITE,
                            4096, &mapping);
    if( !mapping ){
      kosClose(pFile);
      return rc==10 ? SQLITE_BUSY : SQLITE_CANTOPEN;
    }
    p->table = (KosLockTable*)mapping;
  }
  if( flags&SQLITE_OPEN_DELETEONCLOSE ){
    p->removeOnClose = sqlite3_mprintf("%s", zName);
    if( !p->removeOnClose ){
      kosClose(pFile);
      return SQLITE_NOMEM;
    }
  }
  if( pOutFlags ) *pOutFlags = flags;
  p->base.pMethods = &kosio;
  return SQLITE_OK;
}

/* The filesystem service commits the directory update as part of unlink.
 * K64 cannot open directories as regular file descriptors. */
static int kosDelete(sqlite3_vfs *pVfs, const char *zPath, int dirSync){
  return !unlink(zPath) || errno==ENOENT ? SQLITE_OK : SQLITE_IOERR_DELETE;
}

static int kosAccess(
  sqlite3_vfs *pVfs,
  const char *zPath,
  int flags,
  int *pResOut
){
  int rc;                         /* access() return code */
  int eAccess = F_OK;             /* Second argument to access() */

  assert( flags==SQLITE_ACCESS_EXISTS       /* access(zPath, F_OK) */
       || flags==SQLITE_ACCESS_READ         /* access(zPath, R_OK) */
       || flags==SQLITE_ACCESS_READWRITE    /* access(zPath, R_OK|W_OK) */
  );

  if( flags==SQLITE_ACCESS_READWRITE ) eAccess = R_OK|W_OK;
  if( flags==SQLITE_ACCESS_READ )      eAccess = R_OK;

  rc = access(zPath, eAccess);
  *pResOut = (rc==0);
  return SQLITE_OK;
}


static int kosFullPathname(sqlite3_vfs *v, const char *name, int size, char *out){
  char path[PATH_MAX];
  int used = __k64_absolute_path(path, name);
  if( used<0 || used>=size ) return SQLITE_CANTOPEN;
  memcpy(out, path, used+1);
  return SQLITE_OK;
}

static int kosRandomness(sqlite3_vfs *v, int n, char *out){
  int done = 0;
  while( done<n ){
    long count = k64_random_bytes(out+done, n-done>256 ? 256 : n-done);
    if( count<=0 ) break;
    done += count;
  }
  return done;
}

static int kosSleep(sqlite3_vfs *v, int usecs){
  if( usecs<=0 ) return 0;
  long ticks = (usecs+9999L)/10000;
  k64_call(10,4,ticks,0,0);
  return ticks>214748 ? 2147483647 : ticks*10000;
}

static int kosCurrentTime(sqlite3_vfs *pVfs, double *pTime){
  time_t t = time(0);
  *pTime = t/86400.0 + 2440587.5;
  return SQLITE_OK;
}

/*
** This function returns a pointer to the VFS implemented in this file.
** To make the VFS available to SQLite:
**
**   sqlite3_vfs_register(sqlite3_kosvfs(), 1);
*/
sqlite3_vfs *sqlite3_kosvfs(void){
  static sqlite3_vfs kosvfs = {
    1,                            /* iVersion */
    sizeof(KosFile),             /* szOsFile */
    MAXPATHNAME,                  /* mxPathname */
    0,                            /* pNext */
    "kos",                       /* zName */
    0,                            /* pAppData */
    kosOpen,                     /* xOpen */
    kosDelete,                   /* xDelete */
    kosAccess,                   /* xAccess */
    kosFullPathname,             /* xFullPathname */
    0,                          /* xDlOpen */
    0,                          /* xDlError */
    0,                          /* xDlSym */
    0,                          /* xDlClose */
    kosRandomness,               /* xRandomness */
    kosSleep,                    /* xSleep */
    kosCurrentTime,              /* xCurrentTime */
  };
  return &kosvfs;
}

SQLITE_API int sqlite3_os_end(void){
  return SQLITE_OK;
}
