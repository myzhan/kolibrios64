# SQLite 3.36.0 on KolibriOS64

Run `sqlite /data.db` from CMD or `term --exec /programs/sqlite.bin /data.db`
from Run. By default the console creates the database if it is missing.
Use `sqlite -readonly /data.db` to open an existing database for queries.
With no database argument the console uses an in-memory database.

```text
CREATE TABLE notes(id INTEGER PRIMARY KEY, body TEXT);
INSERT INTO notes VALUES(4294967297, '中文');
SELECT id,body FROM notes;
.tables
.schema
.quit
```

A statement may span several lines. Finish it with a semicolon.
Use `sqlite /data.db "SELECT * FROM notes;"` for one-shot execution
or `sqlite /data.db -read /setup.sql` to run a file. Output columns use
a vertical bar. The compact console supports `.tables`, `.schema`,
`.exit` and `.quit`. Other upstream shell commands are outside its scope.

## Build inside the guest

The boot volume carries the five source files in
`/kolibrios/develop/tcc/sqlite.zip`. The prebuilt console runs without
extracting them. To rebuild, use a writable volume with space for the
expanded sources (about 9 MiB), objects and executable. These commands
assume sufficient free space on the root volume. On a small RAM disk
use a larger writable volume for the output directory and build paths.

```text
unz -h -o / /kolibrios/develop/tcc/sqlite.zip
tcc -Werror -c /sqlite/engine.c -o /sql.o
tcc -Werror /sql.o /sqlite/vfs.c /sqlite/cli.c -lm -o /mine.bin
term --exec /mine.bin /data.db
```

To use the C API, include `sqlite3.h` and replace `cli.c` with your program.
Link the same engine object, `vfs.c` and `-lm`.

## Source and build products

The public-domain SQLite 3.36.0 amalgamation and header in `sqlite3.c.xz`
and `sqlite3.h.xz` preserve the bytes of
`KolibriOS/kolibrios/contrib/sdk/sources/sqlite3/{sqlite3.c,sqlite3.h}`.
The release and source ID are recorded in those files. The native C VFS
is derived from that directory's `kolibri_vfs.c`. The CLI uses the SQLite
C API. The engine configuration follows the same directory's Tupfile and
includes FTS4, FTS5, JSON1, RTree, Geopoly and SQL math functions.

From the repository root, run
`python3 -B user/ktcc/sqlite/build.py --unpack build/user-ktcc/sqlite`.
This offline step expands the sources and the KTCC-built `cli.img.xz`
and packages the guest sources as `sqlite.zip`.
Assemble `user/ktcc/sqlite/sqlite.asm` with fasm2. It replaces the generic
224-byte entry stub with the shared CMD foreground entry. The executable
body and initialized data retain their original offsets.

To verify the snapshots with the local 32-bit source tree, run
`python3 -B user/ktcc/sqlite/build.py --check --source ../kolibrios`.
Use `--refresh` in place of `--check` to regenerate them. The script
uses `tools/gen-ktcc.py --host-only` and fasm2. Pass `--host PATH` to reuse
a standalone KTCC compiler built from the current sources.
`tests/stage2-desktop/check-ktcc-sqlite.py` also compares the guest build
against the original image, tests both link modes, exercises concurrent
clients and validates the resulting FAT database with the host SQLite
library. Its recovery test exits a child after flushing dirty pages in an
uncommitted transaction. The parent keeps a connection open, recovers the
journal and checks that the interrupted update was rolled back.

## Transactions and storage

The engine uses in-memory temporary storage. Each connection must remain
on its opening thread. The engine is built with `SQLITE_THREADSAFE=0`, so
use separate processes for concurrent calls. Connections using the K64
VFS can share a database in rollback-journal mode. A reader can see the
last committed version during a writer's reserved lock. Once the writer
requests exclusive access, new readers receive `SQLITE_BUSY` until the
writer commits or rolls back. If another reader blocks `COMMIT`, retry
after it finishes or issue `ROLLBACK`. C clients can set a busy timeout
with `sqlite3_busy_timeout`.

The VFS keeps up to 128 active locks per database in a named shared page
keyed by the volume and normalized path. Disk aliases with different path
keys and programs that bypass the VFS do not participate in locking. Avoid
renaming or replacing an open file. The VFS supports rollback journals
only. It flushes journal data through synchronous filesystem writes. K64
has no separate hardware cache barrier for this API, so power-loss
durability has not been verified.
