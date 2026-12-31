#!/usr/bin/env python3
"""Build a deterministic FAT32 image for the desktop and boot tests."""

import argparse
import hashlib
import json
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_OUT = ROOT / "build" / "fs-v1" / "disk.img"

# ----------------------------------------------------------------------
# frozen geometry and metadata constants (determinism contract)
# ----------------------------------------------------------------------

BPS = 512                       # bytes per sector
RESERVED_SECTORS = 32
NUM_FATS = 2
MEDIA = 0xF8                    # fixed disk
SECTORS_PER_TRACK = 63          # cosmetic CHS, LBA is authoritative
NUM_HEADS = 255
HIDDEN_SECTORS = 0

FAT32_MIN_CLUSTERS = 65525
FAT32_MAX_CLUSTERS = 0x0FFFFFF5
FAT32_EOC = 0x0FFFFFFF              # end-of-chain marker written by this builder
FAT32_BAD = 0x0FFFFFF7

ATTR_READ_ONLY = 0x01           # files are marked read-only on disk too
ATTR_DIRECTORY = 0x10
ATTR_VOLUME_ID = 0x08

# every date/time field is a fixed constant: 2026-01-01 00:00:00
FAT_DATE = ((2026 - 1980) << 9) | (1 << 5) | 1     # 0x5C21
FAT_TIME = 0
VOLUME_ID = 0x4B4F4C42          # "KOLB", fixed
VOLUME_LABEL = b"KOLIBRI64  "   # 11 bytes, also the root volume entry
OEM_NAME = b"KOLIBR64"          # 8 bytes
FS_TYPE = b"FAT32   "           # 8 bytes, informational only

BOOT_SIG = 0x29                 # extended BPB present
DRIVE_NUMBER = 0x80

DEFAULT_SIZE_MIB = 34
DESKTOP_SIZE_MIB = 42  # minimum for automatic desktop images
# Replacing a full-screen wallpaper keeps the previous cache until commit.
# Include both KBG headers, cluster rounding and space for settings.
DESKTOP_RESERVE_BYTES = 2 * (1024 * 768 * 4 + 512) + 64 * 1024
BOOT_LIMIT_MIB = 148


class BuildError(Exception):
    """Invalid geometry, name or content."""


def compute_geometry(total_sectors, spc):
    # Size the FAT from a conservative upper bound on available clusters.
    upper = (total_sectors - RESERVED_SECTORS) // spc
    spf = ((upper + 2) * 4 + BPS - 1) // BPS
    data_lba = RESERVED_SECTORS + NUM_FATS * spf
    data_sectors = total_sectors - data_lba
    return {"total_sectors": total_sectors, "spc": spc, "spf": spf,
            "clusters": data_sectors // spc, "data_sectors": data_sectors,
            "fat_start": RESERVED_SECTORS * BPS, "root_start": data_lba * BPS,
            "data_start": data_lba * BPS, "cluster_bytes": spc * BPS}


def pick_geometry(size_mib):
    total_sectors = size_mib * 1024 * 1024 // BPS
    for spc in (1, 2, 4, 8, 16, 32, 64, 128):
        geo = compute_geometry(total_sectors, spc)
        if FAT32_MIN_CLUSTERS <= geo["clusters"] <= FAT32_MAX_CLUSTERS:
            return geo
    raise BuildError(f"{size_mib} MiB is outside the supported FAT32 geometry")


def encode_83(component):
    """One path component -> 11-byte FAT short name, uppercased."""
    if component in (".", "..") or not component:
        raise BuildError(f"invalid 8.3 component {component!r}")
    if not component.isascii():
        raise BuildError(f"non-ASCII short name: {component!r}")
    up = component.upper()
    if up.count(".") > 1:
        raise BuildError(f"8.3 name has more than one dot: {component!r}")
    base, _, ext = up.partition(".")
    if not 1 <= len(base) <= 8 or len(ext) > 3:
        raise BuildError(f"8.3 name out of bounds: {component!r}")
    if not re.fullmatch(r"[A-Z0-9_\-{}~!#$%&()'@^`]{1,8}", base) or \
       (ext and not re.fullmatch(r"[A-Z0-9_\-{}~!#$%&()'@^`]{1,3}", ext)):
        raise BuildError(f"8.3 name has illegal characters: {component!r}")
    return (base.ljust(8) + ext.ljust(3)).encode("ascii")


def split_image_path(path):
    parts = [p for p in path.split("/") if p]
    if not parts or not path.startswith("/"):
        raise BuildError(f"image path must be absolute: {path!r}")
    for p in parts:
        if (p in ('.','..') or p[-1] in ' .' or
                any(ord(c)<32 or 0xd800<=ord(c)<=0xdfff or c in '<>:"\\|?*' for c in p) or len(p.encode('utf-16le'))>510):
            raise BuildError(f"invalid FAT32 component {p!r}")
    return parts


def parse_api_digests():
    """Frozen ROM sha256 qwords from user/chip8/api.inc, big-endian."""
    text = (ROOT / "user" / "chip8" / "api.inc").read_text()
    out = {}
    for name in ("IBM", "TETRIS"):
        words = []
        for k in range(4):
            m = re.search(rf"^ROM_{name}_SHA{k}\s*=\s*(0x[0-9A-Fa-f]+)",
                          text, re.M)
            if not m:
                raise BuildError(f"ROM_{name}_SHA{k} missing from api.inc")
            words.append(int(m.group(1), 16))
        out[name] = struct.pack(">4Q", *words).hex()
    return out


def frozen_rom(fname, key, size):
    data = (ROOT / "user" / "chip8" / "roms" / fname).read_bytes()
    if len(data) != size:
        raise BuildError(f"{fname}: {len(data)} bytes, frozen size is {size}")
    digests = parse_api_digests()
    actual = hashlib.sha256(data).hexdigest()
    if actual != digests[key]:
        raise BuildError(f"{fname}: sha256 {actual} != frozen {digests[key]}")
    return data


# ----------------------------------------------------------------------
# image assembly
# ----------------------------------------------------------------------

def dir_entry(name11, attr, cluster, size):
    e = bytearray(32)
    e[0:11] = name11
    e[11] = attr
    e[12] = 0                   # NT reserved
    e[13] = 0                   # creation tenth
    struct.pack_into("<HHH", e, 14, FAT_TIME, FAT_DATE, FAT_DATE)
    struct.pack_into("<H", e, 20, cluster >> 16)
    struct.pack_into("<HH", e, 22, FAT_TIME, FAT_DATE)
    struct.pack_into("<HI", e, 26, cluster & 0xFFFF, size)
    return bytes(e)


class Tree:
    """Insertion-ordered directory tree; dict order fixes allocation."""

    def __init__(self):
        self.root = {}          # name -> node; node = {"dir": {...}} or {"data": bytes}

    def add_dir(self, parts):
        node = self.root
        for p in parts:
            child = node.setdefault(p, {"dir": {}})
            if "data" in child:
                raise BuildError(f"directory {p!r} collides with a file")
            node = child["dir"]
        return node

    def add_file(self, parts, data, attr=ATTR_READ_ONLY):
        parent = self.add_dir(parts[:-1])
        name = parts[-1]
        if name in parent:
            raise BuildError(f"duplicate image entry {'/'.join(parts)!r}")
        parent[name] = {"data": data, "attr": attr}


def prepare_directory(node):
    """Reserve every literal short name before assigning aliases in this directory."""
    short_names=set()
    folded=set()
    for name,child in node.items():
        if name.casefold() in folded:
            raise BuildError(f"case-insensitive name collision at {name!r}")
        folded.add(name.casefold())
        try:
            child["alias"]=encode_83(name)
            short_names.add(child["alias"])
        except BuildError:
            pass
    slots=0
    for name,child in node.items():
        prefix=bytearray()
        needs_alias = "alias" not in child
        if needs_alias:
            stem,sep,ext=name.rpartition('.')
            if not sep: stem,ext=name,''
            def clean(s):
                return re.sub(r"[^A-Z0-9_-]", "_", s.upper())
            stem,ext=clean(stem) or '_',clean(ext)[:3]
            n=1
            while True:
                suffix=f"~{n}"
                if len(suffix)>=8: raise BuildError(f"no short alias for {name!r}")
                alias=encode_83(stem[:8-len(suffix)]+suffix+('.'+ext if ext else ''))
                if alias not in short_names: break
                n+=1
            child["alias"]=alias
            short_names.add(alias)
        # The guest writer also retains the original spelling in VFAT slots.
        if needs_alias or name != name.upper():
            checksum=0
            for c in child["alias"]: checksum=(((checksum>>1)|((checksum&1)<<7))+c)&255
            utf=name.encode("utf-16le")
            count=(len(utf)+25)//26
            if len(utf)%26: utf=(utf+b"\0\0").ljust(count*26,b"\xff")
            for seq in range(count,0,-1):
                chunk=utf[(seq-1)*26:seq*26]
                entry=bytearray(32)
                entry[0]=seq|(0x40 if seq==count else 0)
                entry[11]=0x0f; entry[13]=checksum
                entry[1:11],entry[14:26],entry[28:32]=chunk[:10],chunk[10:22],chunk[22:]
                prefix.extend(entry)
        child["lfn"]=prefix
        slots+=1+len(prefix)//32
        if "dir" in child: child["slots"]=prepare_directory(child["dir"])
    return slots


def build_image(size_mib=None, manifest=None, *, data_reserve_bytes=None,
                include_roms=True, diagnostic_big=False, hidden_sectors=HIDDEN_SECTORS,
                writable_paths=("/SETTINGS/SYSTEM.INI", "/SETTINGS/NETWORK.INI",
                                "/SYS/SETTINGS/SYSTEM.INI", "/SYS/SETTINGS/RDSAVE.INI",
                                "/SYS/SETTINGS/ASSOC.INI", "/SETTINGS/ASSOC.INI", "/SETTINGS/LANG.INI", "/SETTINGS/APP.INI",
                                "/SETTINGS/KFAR.INI", "/SETTINGS/KEYMAP.KEY", "/SETTINGS/TASKBAR.INI",
                                "/SYS/SETTINGS/TASKBAR.INI", "/SYS/SETTINGS/APPICONS.INI", "/SYS/NOTES.TXT",
                                "/SETTINGS/ICON.INI", "/SETTINGS/APP_PLUS.INI", "/SYS/SETTINGS/DOCKY.INI",
                                "/KOLIBRIOS/UTILS/TEDIT/T_EDIT.INI", "/EXAMPLE.CMD")):
    # Data disks for tests can contain entire other disks and never enter
    # the EFI loader. Size them from the actual directory tree as well.
    if data_reserve_bytes is not None and (size_mib is not None or data_reserve_bytes < 0):
        raise BuildError("automatic data disk reserve requires a nonnegative value and no fixed size")
    # Keep the frozen geometry of minimal images and all explicit sizes.
    desktop = size_mib is None and manifest and any(
        path.upper() == "/PROGRAMS/SYSPANEL.BIN" for path in manifest)
    if size_mib is None:
        size_mib = DESKTOP_SIZE_MIB if desktop else DEFAULT_SIZE_MIB
    writable = {path.upper() for path in writable_paths}
    geo = pick_geometry(size_mib)
    cb = geo["cluster_bytes"]

    tree = Tree()
    if include_roms:
        tree.add_dir(["ROMS"])
        tree.add_dir(["PROGRAMS"])
        tree.add_file(["ROMS", "IBM.CH8"], frozen_rom("ibm.ch8", "IBM", 132))
        tree.add_file(["ROMS", "TETRIS1.CH8"], frozen_rom("tetris1.ch8", "TETRIS", 494))
    if diagnostic_big:
        tree.add_file(["PROGRAMS", "BIG.BIN"], bytes((i * 7 + 3) & 255 for i in range(8229)))
    if manifest:
        for image_path, host_path in manifest.items():
            parts = split_image_path(image_path)
            host = Path(host_path)
            if not host.is_absolute():
                host = ROOT / host
            if host.is_dir():
                tree.add_dir(parts)
                for file in sorted(host.rglob('*')):
                    dest=image_path.rstrip('/')+'/'+file.relative_to(host).as_posix()
                    if file.is_dir():
                        tree.add_dir(split_image_path(dest))
                    elif file.is_file():
                        tree.add_file(split_image_path(dest),file.read_bytes(),0 if dest.upper() in writable else ATTR_READ_ONLY)
            else:
                tree.add_file(parts, host.read_bytes(), 0 if image_path.upper() in writable else ATTR_READ_ONLY)

    root_slots = prepare_directory(tree.root)
    if desktop or data_reserve_bytes is not None:
        # Count clusters after long-name allocation. Each directory also
        # needs a volume label (root) or dot and dot-dot entries (children).
        def required(node, slots, unit):
            count = (slots * 32 + unit - 1) // unit
            for child in node.values():
                if "dir" in child:
                    count += required(child["dir"], child["slots"] + 2, unit)
                else:
                    count += (len(child["data"]) + unit - 1) // unit
            return count

        reserve = DESKTOP_RESERVE_BYTES if data_reserve_bytes is None else data_reserve_bytes
        while (geo["clusters"] - required(tree.root, root_slots + 1, cb)) * cb < reserve:
            if data_reserve_bytes is None and size_mib >= BOOT_LIMIT_MIB:
                raise BuildError("desktop and screenshot reserve exceed the loader RAM disk limit")
            size_mib += 1
            geo = pick_geometry(size_mib)
            cb = geo["cluster_bytes"]

    img = bytearray(geo["total_sectors"] * BPS)
    fat = bytearray(geo["spf"] * BPS)
    struct.pack_into("<II", fat, 0, 0x0FFFFFF8, FAT32_EOC)   # media + EOC reserved entries
    next_cluster = 2

    def alloc(count):
        nonlocal next_cluster
        first = next_cluster
        if first + count > geo["clusters"] + 2:
            raise BuildError("image full: cluster heap exhausted")
        for c in range(first, first + count - 1):
            struct.pack_into("<I", fat, c * 4, c + 1)
        struct.pack_into("<I", fat, (first + count - 1) * 4, FAT32_EOC)
        next_cluster += count
        return first

    def cluster_off(c):
        return geo["data_start"] + (c - 2) * cb

    def write_child(child):
        name11 = child["alias"]
        if "dir" in child:
            length = (child["slots"] + 2) * 32
            first = alloc((length + cb - 1) // cb)
            child["cluster"] = first
            return child["lfn"] + dir_entry(name11, ATTR_DIRECTORY, first, 0)

        data = child["data"]
        if not data:
            return child["lfn"] + dir_entry(name11, child["attr"], 0, 0)
        first = alloc((len(data) + cb - 1) // cb)
        offset = cluster_off(first)
        img[offset:offset + len(data)] = data
        return child["lfn"] + dir_entry(name11, child["attr"], first, len(data))

    def write_dir(node, own_cluster, parent_cluster):
        entries = [dir_entry(b".          ", ATTR_DIRECTORY, own_cluster, 0),
                   dir_entry(b"..         ", ATTR_DIRECTORY, parent_cluster, 0)]
        entries.extend(write_child(child) for child in node.values())
        offset = cluster_off(own_cluster)
        data = b"".join(entries)
        img[offset:offset + len(data)] = data
        for child in node.values():
            if "dir" in child:
                write_dir(child["dir"], child["cluster"], own_cluster)

    root_size = ((root_slots + 1) * 32 + cb - 1) // cb
    root_cluster = alloc(root_size)
    geo["root_sectors"] = root_size * geo["spc"]
    root_entries = [dir_entry(VOLUME_LABEL, ATTR_VOLUME_ID, 0, 0)]
    root_entries.extend(write_child(child) for child in tree.root.values())
    root_data = b"".join(root_entries)
    img[geo["root_start"]:geo["root_start"] + len(root_data)] = root_data
    for child in tree.root.values():
        if "dir" in child:
            write_dir(child["dir"], child["cluster"], 0)

    # both FATs, byte-identical
    for k in range(NUM_FATS):
        off = geo["fat_start"] + k * geo["spf"] * BPS
        img[off:off + len(fat)] = fat

    # boot sector / BPB
    boot = bytearray(BPS)
    boot[0:3] = b"\xEB\x58\x90"
    boot[3:11] = OEM_NAME
    struct.pack_into("<HBHBHHBHHHII", boot, 11,
                     BPS, geo["spc"], RESERVED_SECTORS, NUM_FATS, 0,
                     0, MEDIA, 0, SECTORS_PER_TRACK, NUM_HEADS,
                     hidden_sectors, geo["total_sectors"])
    struct.pack_into("<IHHIHH", boot, 36, geo["spf"], 0, 0, root_cluster, 1, 6)
    boot[64] = DRIVE_NUMBER
    boot[66] = BOOT_SIG
    struct.pack_into("<I", boot, 67, VOLUME_ID)
    boot[71:82] = VOLUME_LABEL
    boot[82:90] = FS_TYPE
    boot[510:512] = b"\x55\xAA"
    info = bytearray(BPS)
    struct.pack_into("<I", info, 0, 0x41615252)
    struct.pack_into("<III", info, 484, 0x61417272, 0xffffffff, 0xffffffff)
    struct.pack_into("<I", info, 508, 0xaa550000)
    for sector in (0, 6):
        img[sector * BPS:(sector + 1) * BPS] = boot
        img[(sector + 1) * BPS:(sector + 2) * BPS] = info

    if not FAT32_MIN_CLUSTERS <= geo["clusters"] <= FAT32_MAX_CLUSTERS:
        raise BuildError("cluster count outside the FAT32 range")
    return bytes(img), geo


def write_efi_disk(output, manifest):
    """Write one MBR EFI system partition with the supplied firmware-visible files."""
    from tempfile import NamedTemporaryFile

    start = 2048
    payload = sum(Path(path).stat().st_size for path in manifest.values())
    mib = 1024 * 1024
    size_mib = max(DEFAULT_SIZE_MIB, (payload + payload // 50 + mib - 1) // mib + 1)
    volume, geometry = build_image(size_mib, manifest, include_roms=False, hidden_sectors=start)
    mbr = bytearray(BPS)
    struct.pack_into("<B3xB3xII", mbr, 446, 0, 0xEF, start, geometry["total_sectors"])
    mbr[510:512] = bytes.fromhex("55 aa")
    output = Path(output)
    with NamedTemporaryFile(dir=output.parent, delete=False) as disk:
        temporary = Path(disk.name)
    try:
        with temporary.open("wb") as disk:
            disk.write(mbr)
            disk.seek(start * BPS)
            disk.write(volume)
        temporary.replace(output)
    finally:
        temporary.unlink(missing_ok=True)


def load_manifest(path):
    obj = json.loads(Path(path).read_text())
    if not isinstance(obj, dict) or not all(
            isinstance(k, str) and isinstance(v, str) for k, v in obj.items()):
        raise BuildError("manifest must be a JSON object of path -> host path")
    return obj


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--out", default=str(DEFAULT_OUT),
                    help="output image path (default build/fs-v1/disk.img)")
    ap.add_argument("--size-mib", type=int,
                    help=f"image size in MiB (default {DEFAULT_SIZE_MIB}, desktop at least {DESKTOP_SIZE_MIB})")
    ap.add_argument("--manifest", default=None,
                    help="JSON object mapping image paths to host files")
    ap.add_argument("--diagnostic-big", action="store_true",
                    help="include the cross-cluster read fixture /PROGRAMS/BIG.BIN")
    args = ap.parse_args(argv)

    manifest = load_manifest(args.manifest) if args.manifest else None
    img, geo = build_image(args.size_mib, manifest, diagnostic_big=args.diagnostic_big)
    # determinism gate: a second build must be byte-identical
    img2, _ = build_image(args.size_mib, manifest, diagnostic_big=args.diagnostic_big)
    if img != img2:
        print("FAIL: repeated build is not byte-identical", file=sys.stderr)
        return 1

    out = Path(args.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_bytes(img)
    sha = hashlib.sha256(img).hexdigest()
    print(f"image: {out}")
    print(f"size: {len(img)} bytes ({len(img) // (1024 * 1024)} MiB)")
    print(f"sha256: {sha}")
    print(f"geometry: bps={BPS} spc={geo['spc']} reserved={RESERVED_SECTORS} "
          f"fats={NUM_FATS} spf={geo['spf']} root_sectors={geo['root_sectors']} "
          f"total_sectors={geo['total_sectors']} clusters={geo['clusters']} "
          f"cluster_bytes={geo['cluster_bytes']}")
    print(f"areas: fat_start={geo['fat_start']} root_start={geo['root_start']} "
          f"data_start={geo['data_start']}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
