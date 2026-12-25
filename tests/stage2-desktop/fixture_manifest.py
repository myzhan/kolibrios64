"""Use the suite's captured FAT32 payloads when building per-case images."""
import json
import os
from pathlib import Path
import runpy
import struct


def fixture_manifest(builder, default):
    return builder['load_manifest'](os.environ.get('K64_TEST_DESKTOP_MANIFEST',default))


def snapshot_manifest(image, dest, root):
    """Extract from the boot image itself so concurrent builds cannot mix generations."""
    model=runpy.run_path(str(root/'tests/stage2-fs/fat32_model.py'))
    volume=model['Fat32'](image.read_bytes(),long_names=True)
    dest.mkdir()
    paths={}
    def visit(directory):
        for entry in volume.readdir(directory):
            path=directory.rstrip('/')+'/'+entry.name
            if entry.is_dir:
                visit(path)
            elif path not in ('/ROMS/IBM.CH8','/ROMS/TETRIS1.CH8'):
                payload=dest/str(len(paths))
                payload.write_bytes(volume.read(path))
                paths[path]=str(payload)
    visit('/')
    target=dest/'manifest.json'
    target.write_text(json.dumps(paths))
    return target


def seed_dock(source, art):
    # First boot creates a Docky record on the live volume. Seed a
    # valid one so every sector can be compared with the source.
    dock = art/'dock.cfg'
    dock.write_bytes(struct.pack('<4sIII40x128s128s', b'KDK1', 0, 0, 1,
                                  b'/PROGRAMS/RUN.BIN', b'').ljust(4752, b'\0'))
    source['/SETTINGS/DOCKY64.CFG'] = dock
