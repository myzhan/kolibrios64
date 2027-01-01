# KPM

Run `kpm` in Terminal for help. Launching KPM from Run opens a terminal automatically.

```
kpm --list-packages
kpm --list-installed --filter games
kpm --verify /tmp0/1/packages.xml
kpm --list-packages "/data/local index.xml" --filter player
```

KPM reads `/KOLIBRIOS/KPM/PACKAGES.XML` unless a file is specified. It accepts the attribute layout from KolibriOS `contrib/other/kpm/collection.cpp` and prints the original `name-version-group` rows. Filters search names, group names and description titles, ignoring ASCII case. Filtered results also show the title.

```xml
<collection>
  <package name="run" version="K64APP01" group="system">
    <description title="Launch programs" />
    <release file="RUN.BIN" path="/PROGRAMS/RUN.BIN" />
  </package>
</collection>
```

The local extension `release.path` gives an absolute executable path. Without it, KPM checks `/PROGRAMS/<name>.BIN`. It checks the native header, flags and entry point, including segmented images and optional stack reservations. The loader resolves individual imports. Optional `release.size` (decimal bytes) and `release.crc32` (eight hexadecimal digits) apply to the executable. `--list-installed` shows only passing entries. `--verify` reports each result and exits with status 1 if any check fails. A valid header alone does not verify program contents or dependencies.

The build generates a sorted catalog from `user/desktop-manifest.json`, grouping aliases by their source image. The version column records the native application ABI. Each entry includes the exact byte count and CRC32 of the assembled program. These detect accidental damage and do not authenticate a publisher.

KPM works offline and reads at most 2 MiB of XML and 4096 packages. It handles the required elements, quoted attributes, comments and basic XML escapes. DTDs and external entities are unsupported. Both `--install-all` and the original help spelling `--install all` report read-only mode and return status 1. There is no network download, archive extraction or execution of package contents.

## Source and development

`upstream/` holds six byte-exact files from KolibriOS
`contrib/other/kpm` at `8d5545ae78b17a01ba5580f8ea35e7a8e899e357`.
The generator copies these into a temporary directory, extracts the option
table from `kpm.c` and `build_server_list` from `utils.c`, then applies
`k64.patch`. It compiles the C client and the adapted upstream
`collection.cpp` as separate x86-64 translation units. The assembly entry
includes both generated files, `kpm.inc` and `collection.inc`.

The C front end calls `build_server_list`, which calls the C++ implementation
of `load_collection_file` with C linkage. The XML reader in `kpm.c` and the
element view in `catalog.h` supply the subset needed by the collection loader.
The reader limits nesting to 16 levels and attributes to 32 per element.
The C++ loader uses the original linked lists with three extra release
fields. It checks required child elements and borrows strings from the
catalog. The C list builder validates package fields and moves the nodes into
the report list. All nodes and strings share a growable 32 MiB maximum arena
released after reporting. Native argument handling, filtering, verification
and console output remain in C. The original HTTP and installation paths
are excluded.

```sh
python3 -B user/kpm/generate.py --clang clang-18
python3 -B user/kpm/generate.py --clang clang-18 --source ../kolibrios --check
python3 -B user/kpm/generate.py --catalog-only build/user-kpm/packages.xml
python3 -B tests/stage2-desktop/check-kpm.py --bin-dir build/fasm2
```

Regeneration needs LLVM 18 and `patch`. The optional `--source` compares
the six imported files against a local KolibriOS tree and `--check` compares
the generated includes without writing them. The ordinary fasm2 build uses
the checked-in includes. Generate the inventory after assembling all
applications so the checksums match the packaged binaries, then run the
guest test against a development build.
