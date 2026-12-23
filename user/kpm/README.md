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

The local extension `release.path` gives an absolute executable path. Without it, KPM checks `/PROGRAMS/<name>.BIN`. It checks the native header, flags and entry point. Optional `release.size` (decimal bytes) and `release.crc32` (eight hexadecimal digits) apply to the executable. `--list-installed` shows only passing entries. `--verify` reports each result and exits with status 1 if any check fails. A valid header alone does not verify program contents or dependencies.

The build generates a sorted catalog from `user/desktop-manifest.json`, grouping aliases by their source image. The version column records the native application ABI. Each entry includes the exact byte count and CRC32 of the assembled program. These detect accidental damage and do not authenticate a publisher.

KPM works offline and reads at most 2 MiB of XML and 4096 packages. It handles the required elements, quoted attributes, comments and basic XML escapes. DTDs and external entities are unsupported. Both `--install-all` and the original help spelling `--install all` report read-only mode and return status 1. There is no network download, archive extraction or execution of package contents.

## Development

```sh
python3 -B user/kpm/generate.py
python3 -B user/kpm/generate.py --catalog-only build/user-kpm/packages.xml
python3 -B tests/stage2-desktop/check-kpm.py --bin-dir build/fasm2
```

The first command regenerates the checked-in assembly include with Clang. Run the second after assembling all applications so that checksums match the packaged binaries. Run the test after assembling the native binaries.
