#!/usr/bin/env python3
# Copyright (C) KolibriOS team 2025-2025. All rights reserved.
# Distributed under terms of the GNU General Public License v2
#
# Host model tests for the stage 2 memory management module, task 28.
#
# The module itself cannot be executed here: it needs a CPUID that reports
# a physical width, CR3, EFER and real physical memory. The tests therefore
# work on two things that can be checked without running a machine:
#
#  1. the real assembler output. layout.asm is assembled twice by this
#     script, once at 0 and once at the kernel base, and the image is
#     inspected: contract constants, record offsets, entry prologues, the
#     zeroed data block, the end of the image;
#  2. a host model of the documented algorithms. The model reads the page
#     tables, the BootInfo records and the memory maps out of the very
#     bytes the assembler emitted, and its answers are compared against
#     the expectations that layout.asm stores next to each fixture.
#
# The fixture expectations are written by hand in layout.asm, so a model
# that drifts away from the contract fails the comparison instead of
# agreeing with itself.
#
# Usage:
#   python3 tests/stage2-mm/check.py [--keep] [--verbose]
#                                    [--root DIR] [--out DIR] [--no-fixtures]
#
# Environment:
#   FASMG     fasm2 host executable (default: ../fasm2 bootstrap build)
#   FASM2_DIR fasm2 checkout, used for the include directory
#
# No QEMU, no image and no repository file other than build/stage2-b/ is
# touched.

import os
import shutil
import struct
import subprocess
import sys
import tempfile
import traceback
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
TESTS = ROOT / 'tests' / 'stage2-mm'
BUILD = ROOT / 'build' / 'stage2-b'

# ------------------------------------------------------------------
# the handover contract, a private copy for the tests
# ------------------------------------------------------------------

PAGE_SHIFT = 12
PAGE_SIZE = 0x1000
PHYS_LIMIT = 0x100000000
PFN_COUNT = PHYS_LIMIT // PAGE_SIZE
BITMAP_BYTES = PFN_COUNT // 8
KERNEL_BASE = 0xFFFFFFFF80000000
WINDOW_BASE = 0xFFFFC00000000000
WINDOW_LIMIT = 0xFFFFC20000000000
WINDOW_SIZE = WINDOW_LIMIT - WINDOW_BASE
HEAP_BASE = WINDOW_BASE
HEAP_LIMIT = 0xFFFFC00001000000
HEAP_MAX = HEAP_LIMIT - HEAP_BASE
HEAP_INITIAL = 0x10000
PHYS_BITS = 52
PA_MASK = ((1 << PHYS_BITS) - 1) & ~(PAGE_SIZE - 1)
MASK64 = 0xFFFFFFFFFFFFFFFF

PTE_P = 0x001
PTE_RW = 0x002
PTE_US = 0x004
PTE_PWT = 0x008
PTE_PCD = 0x010
PTE_PS = 0x080
PTE_G = 0x100
PTE_PAT = 0x1000
PTE_NX = 0x8000000000000000

MAP_RW = PTE_RW
MAP_NX = PTE_NX
# APP-v1 (task 113): US joins the allowed set; the public window itself
# still refuses every user mapping, and the protect path keeps RW|NX only
MAP_US = PTE_US
MAP_ALLOWED = MAP_RW | MAP_NX | MAP_US
PROTECT_ALLOWED = MAP_RW | MAP_NX

# MMIO mapping: fixed leaf flags, the LAPIC window and the core test slot
MMIO_LAPIC_VA = 0xFFFFC00002000000
MMIO_FLAGS = PTE_PCD | PTE_RW | PTE_NX
CORE_TEST_SLOT = 386

# FS-v1 M3 (task 133): the adjudicated user VA domain, the task 120
# plan B layout above the identity map, and its frozen table budget
USER_VA_BASE = 0x100400000
USER_VA_LIMIT = 0x100800000
USER_VA_SIZE = USER_VA_LIMIT - USER_VA_BASE
USER_CODE_BASE = USER_VA_BASE
USER_CODE_SIZE = 0x4000
USER_DATA_BASE = 0x100600000
USER_DATA_SIZE = 0x200000
USER_STACK_SIZE = 0x4000
USER_PML4_SLOT = 0
USER_PDPT_INDEX = 4
USER_TABLE_BUDGET = 3

# BootInfo feature flags and the GOP handover formats
BOOTINFO_FLAG_MAP = 0x01
BOOTINFO_FLAG_FRAMEBUFFER = 0x02
BOOTINFO_FLAG_RSDP = 0x04
BOOTINFO_FLAG_INITRAMFS = 0x08
BOOTINFO_FLAG_EFI_RESET = 0x10
BOOTINFO_FLAG_ABIT_BOARD = 0x20
BOOTINFO_FLAG_RAMDISK_SPLIT = 0x40
BOOTINFO_FLAG_KNOWN = 0x7F
GOP_PIXEL_RGBX8888 = 0
GOP_PIXEL_BGRX8888 = 1
GOP_PIXEL_BITMASK = 2
GOP_PIXEL_BLT_ONLY = 3
GOP_PIXEL_FORMAT_MAX = GOP_PIXEL_BITMASK

OK = 0
EINVAL = -1
ENOMEM = -2
ENOENT = -3
EEXIST = -4
EPERM = -5
ENOTSUP = -6
ENOTREADY = -7
EALREADY = -8
EIO = -9
EOVERFLOW = -10
EFAULT = -11
EBUSY = -12

VQ_PRESENT = 1
VQ_RW = 2
VQ_US = 4
VQ_NX = PTE_NX

EFI_CONVENTIONAL = 7
EFI_MEMORY_WB = 0x8
EFI_MEMORY_WP = 0x1000
EFI_MEMORY_RP = 0x2000
EFI_MEMORY_NV = 0x8000
EFI_MEMORY_RO = 0x20000
EFI_MEMORY_RUNTIME = 0x8000000000000000
EFI_MEMORY_RESERVED = (EFI_MEMORY_RUNTIME | EFI_MEMORY_RP |
                       EFI_MEMORY_RO | EFI_MEMORY_WP | EFI_MEMORY_NV)

EFI_DESC_MIN = 40
MAP_MAX_SIZE = 0x40000
MAP_MAX_DESCS = 6553
IMAGE_MAX = 0x4000000
DESC_RECORD = 16
CR3_PIN_MAX = 64
TABLE_WALK_MAX = 64

BOOTINFO_SIZE = 208
INIT_PARAMS_SIZE = 64
PMM_STATE_SIZE = 64
VMM_STATE_SIZE = 64
HEAP_STATE_SIZE = 48
BOOT_STATE_SIZE = 128
PMM_STATS_SIZE = 48
VMM_QUERY_SIZE = 40
HEAP_STATS_SIZE = 32

# record offsets, written out again on purpose: the manifest is compared
# against these values, so a silent change of the layout fails the test
EXPECT_OFFSETS = {
    'MM_BOOTINFO.signature': 0,
    'MM_BOOTINFO.version': 8,
    'MM_BOOTINFO.struct_size': 12,
    'MM_BOOTINFO.flags': 16,
    'MM_BOOTINFO.memmap_addr': 24,
    'MM_BOOTINFO.memmap_size': 32,
    'MM_BOOTINFO.memmap_desc_size': 40,
    'MM_BOOTINFO.memmap_desc_version': 44,
    'MM_BOOTINFO.memmap_desc_count': 48,
    'MM_BOOTINFO.kernel_phys_start': 56,
    'MM_BOOTINFO.kernel_phys_end': 64,
    'MM_BOOTINFO.stack_phys_start': 72,
    'MM_BOOTINFO.stack_phys_end': 80,
    'MM_BOOTINFO.gop_framebuffer_addr': 88,
    'MM_BOOTINFO.rsdp_addr': 120,
    'MM_BOOTINFO.initramfs_addr': 128,
    'MM_BOOTINFO.initramfs_size': 136,
    'MM_BOOTINFO.efi_reset_system': 144,
    'MM_BOOTINFO.reserved': 152,
    'MM_MEM_DESC.type': 0,
    'MM_MEM_DESC.phys_start': 8,
    'MM_MEM_DESC.virt_start': 16,
    'MM_MEM_DESC.pages': 24,
    'MM_MEM_DESC.attributes': 32,
    'MM_INIT_PARAMS.version': 0,
    'MM_INIT_PARAMS.size': 4,
    'MM_INIT_PARAMS.bootinfo_va': 8,
    'MM_INIT_PARAMS.bootinfo_phys': 16,
    'MM_INIT_PARAMS.cr3_phys': 24,
    'MM_INIT_PARAMS.stack_top_va': 32,
    'MM_INIT_PARAMS.flags': 40,
    'MM_INIT_PARAMS.reserved1': 48,
    'MM_INIT_PARAMS.reserved2': 56,
    'MM_PMM_STATE.ready': 0,
    'MM_PMM_STATE.managed_limit': 8,
    'MM_PMM_STATE.total_pages': 16,
    'MM_PMM_STATE.free_pages': 24,
    'MM_PMM_STATE.allocated_pages': 32,
    'MM_PMM_STATE.reserved_pages': 40,
    'MM_PMM_STATE.next_pfn': 48,
    'MM_PMM_STATE.root_phys': 56,
    'MM_VMM_STATE.ready': 0,
    'MM_VMM_STATE.phys_bits': 4,
    'MM_VMM_STATE.root_phys': 8,
    'MM_VMM_STATE.pa_mask': 16,
    'MM_VMM_STATE.window_base': 24,
    'MM_VMM_STATE.window_limit': 32,
    'MM_VMM_STATE.table_allocs': 40,
    'MM_VMM_STATE.table_drops': 48,
    'MM_HEAP_STATE.ready': 0,
    'MM_HEAP_STATE.base': 8,
    'MM_HEAP_STATE.brk': 16,
    'MM_HEAP_STATE.mapped_end': 24,
    'MM_HEAP_STATE.limit': 32,
    'MM_HEAP_STATE.reserved': 40,
    'MM_BOOT_STATE.bootinfo_phys': 0,
    'MM_BOOT_STATE.cr3_phys': 8,
    'MM_BOOT_STATE.memmap_phys': 16,
    'MM_BOOT_STATE.memmap_size': 24,
    'MM_BOOT_STATE.kernel_start': 32,
    'MM_BOOT_STATE.kernel_end': 40,
    'MM_BOOT_STATE.stack_start': 48,
    'MM_BOOT_STATE.stack_end': 56,
    'MM_BOOT_STATE.stack_top_va': 64,
    'MM_BOOT_STATE.desc_stride': 72,
    'MM_BOOT_STATE.desc_count': 76,
    'MM_PMM_STATS.managed_limit': 0,
    'MM_PMM_STATS.total': 8,
    'MM_PMM_STATS.free': 16,
    'MM_PMM_STATS.allocated': 24,
    'MM_PMM_STATS.reserved': 32,
    'MM_PMM_STATS.next_pfn': 40,
    'MM_VMM_QUERY.physical_address': 0,
    'MM_VMM_QUERY.leaf_entry_va': 8,
    'MM_VMM_QUERY.raw_leaf': 16,
    'MM_VMM_QUERY.page_size': 24,
    'MM_VMM_QUERY.effective_flags': 32,
    'MM_HEAP_STATS.base': 0,
    'MM_HEAP_STATS.brk': 8,
    'MM_HEAP_STATS.mapped_end': 16,
    'MM_HEAP_STATS.limit': 24,
}

EXPECT_CONSTANTS = {
    'MM_PAGE_SHIFT': 12,
    'MM_PAGE_SIZE': 0x1000,
    'MM_PHYS_LIMIT': 0x100000000,
    'MM_PFN_COUNT': 0x100000,
    'MM_BITMAP_BYTES': 0x20000,
    'MM_KERNEL_BASE': 0xFFFFFFFF80000000,
    'MM_WINDOW_BASE': 0xFFFFC00000000000,
    'MM_WINDOW_LIMIT': 0xFFFFC20000000000,
    'MM_WINDOW_SIZE': 0x20000000000,
    'MM_HEAP_BASE': 0xFFFFC00000000000,
    'MM_HEAP_LIMIT': 0xFFFFC00001000000,
    'MM_HEAP_MAX': 0x1000000,
    'MM_HEAP_INITIAL': 0x10000,
    'MM_PTE_NX': 0x8000000000000000,
    'MM_PTE_ADDR_MASK': 0x000FFFFFFFFFF000,
    'MM_MAP_ALLOWED': 0x8000000000000006,
    'MM_MAP_US': 0x004,
    'MM_BOOTINFO_SIZE': 208,
    'MM_INIT_PARAMS_size': 64,
    'MM_EFI_DESC_MIN_SIZE': 40,
    'MM_MAP_MAX_SIZE': 0x40000,
    'MM_MAP_MAX_DESCS': 6553,
    'MM_IMAGE_MAX': IMAGE_MAX,
    'MM_CR3_PIN_MAX': 64,
    'MM_TABLE_WALK_MAX': 64,
    'MM_OK': 0,
    'MM_EINVAL': -1,
    'MM_ENOMEM': -2,
    'MM_ENOENT': -3,
    'MM_EEXIST': -4,
    'MM_EPERM': -5,
    'MM_ENOTSUP': -6,
    'MM_ENOTREADY': -7,
    'MM_EALREADY': -8,
    'MM_EIO': -9,
    'MM_EOVERFLOW': -10,
    'MM_EFAULT': -11,
    'MM_EBUSY': -12,
    'MM_MMIO_LAPIC_VA': 0xFFFFC00002000000,
    'MM_MMIO_FLAGS': 0x8000000000000012,
    'MM_CORE_TEST_SLOT': 386,
    'MM_BOOTINFO_FLAG_MAP': 0x01,
    'MM_BOOTINFO_FLAG_FRAMEBUFFER': 0x02,
    'MM_BOOTINFO_FLAG_RSDP': 0x04,
    'MM_BOOTINFO_FLAG_INITRAMFS': 0x08,
    'MM_BOOTINFO_FLAG_EFI_RESET': 0x10,
    'MM_BOOTINFO_FLAG_ABIT_BOARD': 0x20,
    'MM_BOOTINFO_FLAG_RAMDISK_SPLIT': BOOTINFO_FLAG_RAMDISK_SPLIT,
    'MM_BOOTINFO.initramfs_tail_addr': 152,
    'MM_RAMDISK_SPLIT_BYTES': 36 * 1024 * 1024,
    'MM_RAMDISK_CHUNK_BYTES': 4 * 1024 * 1024,
    'MM_BOOTINFO_FLAG_KNOWN': BOOTINFO_FLAG_KNOWN,
    'MM_GOP_PIXEL_FORMAT_MAX': 2,
    'MM_USER_VA_BASE': 0x100400000,
    'MM_USER_VA_LIMIT': 0x100800000,
    'MM_USER_VA_SIZE': 0x400000,
    'MM_USER_CODE_BASE': 0x100400000,
    'MM_USER_CODE_SIZE': 0x4000,
    'MM_USER_DATA_BASE': 0x100600000,
    'MM_USER_DATA_SIZE': 0x200000,
    'MM_USER_STACK_SIZE': 0x4000,
    'MM_USER_PML4_SLOT': 0,
    'MM_USER_PDPT_INDEX': 4,
    'MM_USER_TABLE_BUDGET': 3,
}

EXPECT_QUERY_FLAGS = {
    'MM_VQ_PRESENT': 1,
    'MM_VQ_RW': 2,
    'MM_VQ_US': 4,
    'MM_VQ_NX': PTE_NX,
}

# manifest order, identical to the list in layout.asm
MANIFEST_NAMES = """
magic version org
data_start data_end bitmap_eligible bitmap_allocated bitmap_pinned
desc_scratch table_seen table_seen_count pmm_state vmm_state heap_state
heap_allocs heap_grows
boot_state test_fail test_fail_hits test_selftest_mask pmm_stats_scratch
heap_stats_scratch selftest_query test_pages
pmm_init pmm_alloc_page pmm_free_page pmm_get_stats pmm_selftest
vmm_init vmm_query vmm_map_page vmm_unmap_page vmm_boot_protect vmm_selftest
heap_init heap_alloc heap_free heap_get_stats heap_selftest mm_selftest
mm_params_validate mm_cpu_phys_bits mm_desc_is_eligible mm_pin_range
mm_pin_table_page mm_pin_tables mm_memmap_validate mm_memmap_mark
mm_bootmap_build mm_bitmap_clear mm_bitmap_fill mm_bitmap_count mm_pfn_zero
mm_pmm_hook mm_pfn_next_free mm_pfn_alloc mm_pmm_alloc_table
mm_pmm_drop_table mm_pmm_recount mm_vmm_resolve mm_vmm_protect_pass mm_heap_grow
MM_PAGE_SHIFT MM_PAGE_SIZE MM_PHYS_LIMIT MM_PFN_COUNT MM_BITMAP_BYTES
MM_KERNEL_BASE MM_WINDOW_BASE MM_WINDOW_LIMIT MM_WINDOW_SIZE MM_HEAP_BASE
MM_HEAP_LIMIT MM_HEAP_MAX MM_HEAP_INITIAL MM_PTE_NX MM_PTE_ADDR_MASK
MM_MAP_ALLOWED MM_MAP_US MM_BOOTINFO_SIZE MM_INIT_PARAMS_size MM_EFI_DESC_MIN_SIZE
MM_MAP_MAX_SIZE MM_MAP_MAX_DESCS MM_IMAGE_MAX MM_CR3_PIN_MAX MM_TABLE_WALK_MAX
MM_OK MM_EINVAL MM_ENOMEM MM_ENOENT MM_EEXIST MM_EPERM MM_ENOTSUP
MM_ENOTREADY MM_EALREADY MM_EIO MM_EOVERFLOW MM_EFAULT MM_EBUSY
MM_BOOTINFO.signature MM_BOOTINFO.version MM_BOOTINFO.struct_size
MM_BOOTINFO.flags MM_BOOTINFO.memmap_addr MM_BOOTINFO.memmap_size
MM_BOOTINFO.memmap_desc_size MM_BOOTINFO.memmap_desc_version
MM_BOOTINFO.memmap_desc_count MM_BOOTINFO.kernel_phys_start
MM_BOOTINFO.kernel_phys_end MM_BOOTINFO.stack_phys_start
MM_BOOTINFO.stack_phys_end MM_BOOTINFO.gop_framebuffer_addr
MM_BOOTINFO.rsdp_addr MM_BOOTINFO.initramfs_addr MM_BOOTINFO.initramfs_size
MM_BOOTINFO.efi_reset_system MM_BOOTINFO.reserved MM_MEM_DESC.type MM_MEM_DESC.phys_start
MM_MEM_DESC.virt_start MM_MEM_DESC.pages MM_MEM_DESC.attributes
MM_INIT_PARAMS.version MM_INIT_PARAMS.size MM_INIT_PARAMS.bootinfo_va
MM_INIT_PARAMS.bootinfo_phys MM_INIT_PARAMS.cr3_phys
MM_INIT_PARAMS.stack_top_va MM_INIT_PARAMS.flags MM_INIT_PARAMS.reserved1
MM_INIT_PARAMS.reserved2 MM_PMM_STATE.ready MM_PMM_STATE.managed_limit
MM_PMM_STATE.total_pages MM_PMM_STATE.free_pages MM_PMM_STATE.allocated_pages
MM_PMM_STATE.reserved_pages MM_PMM_STATE.next_pfn MM_PMM_STATE.root_phys
MM_VMM_STATE.ready
MM_VMM_STATE.phys_bits MM_VMM_STATE.root_phys MM_VMM_STATE.pa_mask
MM_VMM_STATE.window_base MM_VMM_STATE.window_limit
MM_VMM_STATE.table_allocs MM_VMM_STATE.table_drops MM_HEAP_STATE.ready
MM_HEAP_STATE.base MM_HEAP_STATE.brk MM_HEAP_STATE.mapped_end
MM_HEAP_STATE.limit MM_HEAP_STATE.reserved
MM_BOOT_STATE.bootinfo_phys MM_BOOT_STATE.cr3_phys
MM_BOOT_STATE.memmap_phys MM_BOOT_STATE.memmap_size MM_BOOT_STATE.kernel_start
MM_BOOT_STATE.kernel_end MM_BOOT_STATE.stack_start MM_BOOT_STATE.stack_end
MM_BOOT_STATE.stack_top_va MM_BOOT_STATE.desc_stride MM_BOOT_STATE.desc_count
MM_PMM_STATS.managed_limit MM_PMM_STATS.total MM_PMM_STATS.free
MM_PMM_STATS.allocated MM_PMM_STATS.reserved MM_PMM_STATS.next_pfn
MM_VMM_QUERY.physical_address MM_VMM_QUERY.leaf_entry_va
MM_VMM_QUERY.raw_leaf MM_VMM_QUERY.page_size MM_VMM_QUERY.effective_flags
MM_HEAP_STATS.base MM_HEAP_STATS.brk MM_HEAP_STATS.mapped_end
MM_HEAP_STATS.limit
MM_VQ_PRESENT MM_VQ_RW MM_VQ_US MM_VQ_NX
fx_pml4 fx_pdpt fx_pd fx_pt fx2_base fx_ps_pml4 fx_4g_pml4 fx_many_base
fx_high_boot fx_high_map fx_count fx_table qry_count qry_table map_count
map_table unmap_count unmap_table ip_stride40 ip_high ip_badver
kern_pml4 kern_pt
vmm_map_mmio MM_MMIO_LAPIC_VA MM_MMIO_FLAGS MM_CORE_TEST_SLOT
mmio_count mmio_table
MM_BOOTINFO_FLAG_MAP MM_BOOTINFO_FLAG_FRAMEBUFFER MM_BOOTINFO_FLAG_RSDP
MM_BOOTINFO_FLAG_INITRAMFS MM_BOOTINFO_FLAG_EFI_RESET MM_BOOTINFO_FLAG_ABIT_BOARD MM_BOOTINFO_FLAG_RAMDISK_SPLIT
MM_BOOTINFO.initramfs_tail_addr MM_RAMDISK_SPLIT_BYTES MM_RAMDISK_CHUNK_BYTES MM_BOOTINFO_FLAG_KNOWN MM_GOP_PIXEL_FORMAT_MAX
vmm_map_user_page MM_USER_VA_BASE MM_USER_VA_LIMIT MM_USER_VA_SIZE
MM_USER_CODE_BASE MM_USER_CODE_SIZE MM_USER_DATA_BASE MM_USER_DATA_SIZE
MM_USER_STACK_SIZE MM_USER_PML4_SLOT MM_USER_PDPT_INDEX MM_USER_TABLE_BUDGET
umap_count umap_table vmm_unmap_user_page
""".split()

PUBLIC_ENTRIES = [
    'pmm_init', 'pmm_alloc_page', 'pmm_free_page', 'pmm_get_stats',
    'pmm_selftest',
    'vmm_init', 'vmm_query', 'vmm_map_page', 'vmm_map_mmio', 'vmm_unmap_page',
    'vmm_map_user_page', 'vmm_unmap_user_page',
    'vmm_boot_protect',
    'vmm_selftest', 'heap_init', 'heap_alloc', 'heap_free', 'heap_get_stats',
    'heap_selftest', 'mm_selftest',
]

INTERNAL_HELPERS = [
    'mm_params_validate', 'mm_cpu_phys_bits', 'mm_desc_is_eligible',
    'mm_pin_range', 'mm_pin_table_page', 'mm_pin_tables',
    'mm_memmap_validate', 'mm_memmap_mark', 'mm_bootmap_build',
    'mm_bitmap_clear', 'mm_bitmap_fill', 'mm_bitmap_count', 'mm_pfn_zero',
    'mm_pmm_hook',
    'mm_pfn_next_free', 'mm_pfn_alloc', 'mm_pmm_alloc_table',
    'mm_pmm_drop_table', 'mm_pmm_recount', 'mm_vmm_resolve',
    'mm_vmm_protect_pass',
    'mm_heap_grow',
]

# prologue bytes of every public entry: the callee saved frame of mm_enter,
# or the leading cld of the entries that save registers by hand
FRAME = bytes([0x55, 0x53, 0x56, 0x57])
PROLOGUES = {
    'pmm_free_page': bytes([0xFC]),
    'heap_free': bytes([0xFC]), 'heap_get_stats': bytes([0xFC]),
}


def frame_prologue(entry):
    return PROLOGUES.get(entry, FRAME)


# ------------------------------------------------------------------
# a sparse model of physical memory
# ------------------------------------------------------------------
# The image occupies the low part of the space and is the only memory the
# assembler produced. Everything the model allocates later (page table
# pages, heap data pages) lives in zero filled pages it creates on demand.

class Mem:
    def __init__(self, image):
        self.image = bytearray(image)
        self.pages = {}

    def read_bytes(self, addr, size):
        if addr < 0:
            raise ValueError('negative address')
        out = bytearray(size)
        pos = 0
        while pos < size:
            a = addr + pos
            pfn, off = a >> PAGE_SHIFT, a & (PAGE_SIZE - 1)
            n = min(size - pos, PAGE_SIZE - off)
            start = pfn << PAGE_SHIFT
            if start + PAGE_SIZE <= len(self.image):
                out[pos:pos + n] = self.image[start + off:start + off + n]
            else:
                blk = self.pages.get(pfn)
                if blk is not None:
                    out[pos:pos + n] = blk[off:off + n]
            pos += n
        return bytes(out)

    def write_bytes(self, addr, data):
        pos = 0
        while pos < len(data):
            a = addr + pos
            pfn, off = a >> PAGE_SHIFT, a & (PAGE_SIZE - 1)
            n = min(len(data) - pos, PAGE_SIZE - off)
            start = pfn << PAGE_SHIFT
            if start + PAGE_SIZE <= len(self.image):
                self.image[start + off:start + off + n] = data[pos:pos + n]
            else:
                blk = self.pages.setdefault(pfn, bytearray(PAGE_SIZE))
                blk[off:off + n] = data[pos:pos + n]
            pos += n

    def q(self, addr):
        return struct.unpack('<Q', self.read_bytes(addr, 8))[0]

    def d(self, addr):
        return struct.unpack('<I', self.read_bytes(addr, 4))[0]

    def sq(self, addr):
        v = self.q(addr)
        return v - (1 << 64) if v & (1 << 63) else v

    def setq(self, addr, value):
        self.write_bytes(addr, struct.pack('<Q', value & MASK64))

    def page_zeroed(self, addr):
        return self.read_bytes(addr, PAGE_SIZE) == bytes(PAGE_SIZE)

    def zero_page(self, addr):
        self.write_bytes(addr, bytes(PAGE_SIZE))

    def snapshot(self):
        return (bytes(self.image), {k: bytes(v) for k, v in self.pages.items()})

    def restore(self, snap):
        self.image = bytearray(snap[0])
        self.pages = {k: bytearray(v) for k, v in snap[1].items()}

# ------------------------------------------------------------------
# assembler driver
# ------------------------------------------------------------------

def fasm2_dir():
    env = os.environ.get('FASM2_DIR')
    return Path(env).resolve() if env else ROOT.parent / 'fasm2'


def find_host():
    env = os.environ.get('FASMG')
    if env:
        path = Path(env)
        if not path.is_file():
            raise SystemExit('FASMG does not name a file: %s' % env)
        return str(path)
    host = fasm2_dir() / 'build' / 'fasm2-bootstrap' / 'fasmg-macos-x64'
    if host.is_file():
        return str(host)
    for name in ('fasm2', 'fasmg'):
        found = shutil.which(name)
        if found:
            return found
    raise SystemExit('no fasm2 host found, set FASMG to the executable')


def assemble(org, tag):
    """Assemble the probe at one link base and return the image bytes."""
    BUILD.mkdir(parents=True, exist_ok=True)
    driver = BUILD / ('mmprobe-%s.asm' % tag)
    output = BUILD / ('mmprobe-%s.bin' % tag)
    driver.write_text(
        '; generated by tests/stage2-mm/check.py\n'
        'MM_PROBE_ORG = 0x%X\n'
        'include "%s"\n' % (org & MASK64, str(TESTS / 'layout.asm')))
    env = dict(os.environ)
    env['INCLUDE'] = str(fasm2_dir() / 'include')
    if output.exists():
        output.unlink()
    cmd = [find_host(), '-e100', "-iInclude 'fasm2.inc'",
           str(driver), str(output)]
    result = subprocess.run(cmd, env=env, cwd=str(ROOT),
                            stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    text = result.stdout.decode('utf-8', 'replace')
    if result.returncode != 0 or not output.is_file():
        raise SystemExit('the probe did not assemble at 0x%X\n%s'
                         % (org & MASK64, text))
    return output.read_bytes(), text


# ------------------------------------------------------------------
# result bookkeeping
# ------------------------------------------------------------------

class Checker:
    def __init__(self):
        self.failures = []
        self.checks = 0
        self.section = ''

    def start(self, name):
        self.section = name
        print('  [%s]' % name)

    def ok(self, condition, what):
        self.checks += 1
        if not condition:
            self.failures.append('%s: %s' % (self.section, what))
        return condition

    def eq(self, got, want, what):
        if isinstance(got, (bytes, bytearray)) or isinstance(want, (bytes, bytearray)):
            # a whole image compared byte by byte: report a summary, never the
            # two megabyte blobs, or the log becomes unreadable
            got, want = bytes(got), bytes(want)
            if got == want:
                return self.ok(True, what)
            span = min(len(got), len(want))
            first = next((i for i in range(span) if got[i] != want[i]), span)
            differ = sum(1 for a, b in zip(got, want) if a != b)
            return self.ok(False, '%s: %d bytes differ, first at %#x (%#x != %#x)'
                           % (what, differ + abs(len(got) - len(want)), first,
                              got[first] if first < len(got) else -1,
                              want[first] if first < len(want) else -1))
        return self.ok(got == want,
                       '%s: expected %r, got %r' % (what, want, got))

    def report(self):
        for line in self.failures:
            print('  FAIL %s' % line)
        print('%d checks, %d failed' % (self.checks, len(self.failures)))
        return not self.failures


# ------------------------------------------------------------------
# manifest
# ------------------------------------------------------------------

def load_manifest(img):
    """Read the manifest, which always starts the image file."""
    man = {}
    for index, name in enumerate(MANIFEST_NAMES):
        man[name] = struct.unpack_from('<Q', img, index * 8)[0]
    return man


def manifest_slots(img):
    """How many qwords the file can hold, to catch a truncated manifest."""
    return len(img) // 8


def signed(value):
    return value - (1 << 64) if value & (1 << 63) else value


# ------------------------------------------------------------------
# section 1: image shape, contract constants, entry points
# ------------------------------------------------------------------

def check_image(chk, man, img, org, label):
    chk.start('image %s' % label)
    chk.eq(bytes(struct.pack('<Q', man['magic'])), b'K64MMP01',
           'manifest magic')
    chk.eq(man['version'], 3, 'manifest version')
    chk.eq(man['org'], org, 'manifest org')

    data_start, data_end = man['data_start'], man['data_end']
    chk.eq(data_start % PAGE_SIZE, 0, 'data block start is page aligned')
    chk.eq(data_end % PAGE_SIZE, 0, 'data block end is page aligned')
    chk.eq(data_end - org, len(img), 'the image ends exactly on mm_data_end')
    chk.ok(data_end - data_start >= 3 * BITMAP_BYTES + MAP_MAX_DESCS * DESC_RECORD,
           'the data block holds the bitmaps and the scratch area')

    # the data block is emitted as zero bytes, nothing in it is initialised
    block = img[data_start - org:data_end - org]
    chk.ok(block == bytes(len(block)), 'the whole data block is zero filled')

    # the three bitmaps are contiguous and cover the low 4 GiB
    chk.eq(man['bitmap_eligible'], data_start, 'eligible bitmap address')
    chk.eq(man['bitmap_allocated'], data_start + BITMAP_BYTES,
           'allocated bitmap address')
    chk.eq(man['bitmap_pinned'], data_start + 2 * BITMAP_BYTES,
           'pinned bitmap address')
    chk.eq(man['desc_scratch'], data_start + 3 * BITMAP_BYTES,
           'descriptor scratch address')
    chk.eq(man['table_seen'], man['desc_scratch'] + MAP_MAX_DESCS * DESC_RECORD,
           'table scratch follows the descriptor scratch')
    chk.eq(man['table_seen'] + CR3_PIN_MAX * 8, man['table_seen_count'],
           'the table scratch holds exactly one entry per pinnable page')

    # state blocks are adjacent, page internal and have the documented size
    chk.eq(man['vmm_state'] - man['pmm_state'], PMM_STATE_SIZE,
           'PMM state size')
    chk.eq(man['heap_state'] - man['vmm_state'], VMM_STATE_SIZE,
           'VMM state size')
    chk.eq(man['heap_allocs'] - man['heap_state'], HEAP_STATE_SIZE,
           'heap state size')
    chk.eq(man['heap_grows'] - man['heap_allocs'], 8,
           'the private allocation counter follows the heap state')
    chk.eq(man['boot_state'] - man['heap_grows'], 8,
           'the private growth counter follows the allocation counter')
    chk.eq(man['test_fail'] - man['boot_state'], BOOT_STATE_SIZE,
           'boot state size')
    chk.eq(man['pmm_stats_scratch'] - man['test_selftest_mask'], 8,
           'the test hooks are three words and one mask')
    chk.eq(man['heap_stats_scratch'] - man['pmm_stats_scratch'],
           PMM_STATS_SIZE, 'PMM statistics size')
    chk.eq(man['selftest_query'] - man['heap_stats_scratch'],
           HEAP_STATS_SIZE, 'heap statistics size')
    chk.eq(man['test_pages'] - man['selftest_query'], VMM_QUERY_SIZE,
           'query record size')
    for name in ('table_seen', 'table_seen_count', 'pmm_state', 'vmm_state',
                 'heap_state', 'heap_allocs', 'heap_grows', 'boot_state',
                 'test_fail', 'test_fail_hits',
                 'test_selftest_mask', 'pmm_stats_scratch',
                 'heap_stats_scratch', 'selftest_query', 'test_pages'):
        chk.ok(data_start <= man[name] < data_end,
               '%s lives inside the data block' % name)
    chk.ok(man['test_pages'] + 32 <= data_end,
           'the four test pages fit into the data block')

    # every entry point is code, before the data block, and starts with the
    # documented prologue so a misplaced label is caught
    code = {}
    for entry in PUBLIC_ENTRIES + INTERNAL_HELPERS:
        addr = man[entry]
        chk.ok(org <= addr < data_start, '%s is inside the code' % entry)
        code[entry] = addr
    for entry in PUBLIC_ENTRIES:
        addr = man[entry]
        want = frame_prologue(entry)
        got = img[addr - org:addr - org + len(want)]
        chk.eq(got, want, '%s starts with its documented prologue' % entry)
    chk.eq(len(set(code.values())), len(code),
           'no two entry points share an address')
    chk.ok(man['mm_selftest'] > man['heap_selftest'],
           'the aggregate selftest is emitted after the module')


def check_contract(chk, man):
    chk.start('contract')
    for name, want in EXPECT_CONSTANTS.items():
        # the manifest is read unsigned, the table may hold negative codes
        chk.eq(man[name] & MASK64, want & MASK64, 'constant %s' % name)
    for name, want in EXPECT_QUERY_FLAGS.items():
        chk.eq(man[name], want, 'query flag %s' % name)
    for name, want in EXPECT_OFFSETS.items():
        chk.eq(man[name], want, 'record offset %s' % name)


# ------------------------------------------------------------------
# section 2: BootInfo parsing, the page maps and the pin sets
# ------------------------------------------------------------------

class State:
    """What pmm_init builds: the two maps, the state block and the tables.

    The pinned bitmap starts as all ones once the parameters validated;
    marking conventional memory clears the pin of every eligible page and
    the reservations set it again. The model therefore keeps the explicit
    pin set only and derives the effective pin of a frame from it: a frame
    is pinned when it is not eligible or when a reservation named it.
    """

    def __init__(self):
        self.eligible = set()
        self.pinned = set()
        self.filled = False
        self.table_seen = []
        self.boot = {}
        self.params = {}

    def is_pinned(self, pfn):
        return self.filled and (pfn not in self.eligible
                                or pfn in self.pinned)

    def pinned_count(self):
        if not self.filled:
            return 0
        return PFN_COUNT - len(self.eligible - self.pinned)


def mm_pin_range(state, start, end):
    """Mirror of mm_pin_range: every page the byte range touches."""
    end = min(end, PHYS_LIMIT)
    if start >= end:
        return
    first = start >> PAGE_SHIFT
    last = min((end + PAGE_SIZE - 1) >> PAGE_SHIFT, PFN_COUNT)
    for pfn in range(first, last):
        state.pinned.add(pfn)


def mm_pin_table_page(chk, mem, state, paddr):
    """Mirror of mm_pin_table_page, plus the model's own read check."""
    if paddr >= PHYS_LIMIT or paddr & (PAGE_SIZE - 1):
        return ENOTSUP
    if paddr in state.table_seen:
        return EALREADY
    if len(state.table_seen) >= CR3_PIN_MAX:
        return ENOTSUP
    state.table_seen.append(paddr)
    state.pinned.add(paddr >> PAGE_SHIFT)
    return OK


def mm_pin_tables(chk, mem, state, cr3):
    status = mm_pin_table_page(chk, mem, state, cr3)
    if status != OK:
        return status
    pa_mask = PA_MASK
    for i4 in range(512):
        entry = mem.q(cr3 + i4 * 8)
        if not entry & PTE_P:
            continue
        if entry & PTE_PS:
            return EINVAL
        pdpt = entry & pa_mask
        status = mm_pin_table_page(chk, mem, state, pdpt)
        if status == EALREADY:
            continue
        if status != OK:
            return status
        for i3 in range(512):
            e3 = mem.q(pdpt + i3 * 8)
            if not e3 & PTE_P or e3 & PTE_PS:
                continue
            pd = e3 & pa_mask
            status = mm_pin_table_page(chk, mem, state, pd)
            if status == EALREADY:
                continue
            if status != OK:
                return status
            for i2 in range(512):
                e2 = mem.q(pd + i2 * 8)
                if not e2 & PTE_P or e2 & PTE_PS:
                    continue
                status = mm_pin_table_page(chk, mem, state, e2 & pa_mask)
                if status == EALREADY:
                    continue
                if status != OK:
                    return status
    return OK


def mm_params_validate(mem, ip):
    if ip == 0:
        return EINVAL
    ip &= MASK64
    if mem.d(ip) != 1 or mem.d(ip + 4) != INIT_PARAMS_SIZE:
        return EINVAL
    if mem.q(ip + 40):
        return EINVAL
    if mem.q(ip + 48) or mem.q(ip + 56):
        return EINVAL
    cr3 = mem.q(ip + 24)
    if cr3 & (PAGE_SIZE - 1) or cr3 == 0 or cr3 >= PHYS_LIMIT:
        return EINVAL
    va, phys = mem.q(ip + 8), mem.q(ip + 16)
    if va != phys or va == 0 or va & 7:
        return EINVAL
    if va + BOOTINFO_SIZE > PHYS_LIMIT:
        return EINVAL
    top = mem.q(ip + 32)
    if top == 0 or top & 15 or top < KERNEL_BASE:
        return EINVAL
    return OK


def mm_bootmap_build(chk, mem, state, ip, runtime_disk=False):
    status = mm_params_validate(mem, ip)
    if status != OK:
        return status
    # pmm_init fills the pinned bitmap with ones right after the parameter
    # check and before the BootInfo parser runs
    state.filled = True
    ip &= MASK64
    boot_phys = mem.q(ip + 16)
    state.params = {'cr3': mem.q(ip + 24),
                    'stack_top': mem.q(ip + 32),
                    'boot': boot_phys}
    b = boot_phys
    if mem.q(b) != int.from_bytes(b'K64BOOTI', 'little'):
        return EINVAL
    if mem.d(b + 8) != 1 or mem.d(b + 12) != BOOTINFO_SIZE:
        return EINVAL
    # flags: unknown bits are refused, the memory map is mandatory, the
    # framebuffer feature is optional
    flags = mem.q(b + 16)
    if flags & ~BOOTINFO_FLAG_KNOWN & MASK64:
        return EINVAL
    if not flags & BOOTINFO_FLAG_MAP:
        return EINVAL
    if mem.q(b + 120) or flags & BOOTINFO_FLAG_EFI_RESET or mem.q(b + 144):
        return EINVAL
    # The hosted probe runs without a disk. The runtime fixture additionally
    # models its scatter list, in the existing seven reserved qwords.
    extents = []
    split = bool(flags & BOOTINFO_FLAG_RAMDISK_SPLIT)
    if runtime_disk and flags & BOOTINFO_FLAG_INITRAMFS:
        total = mem.q(b + 136)
        if total == 0 or total > 148 << 20 or total % 512:
            return EINVAL
        head = (36 << 20) if split else total
        if split and total <= head:
            return EINVAL
        extents.append((mem.q(b + 128), head))
        chunk = (4 if total <= 64 << 20 else 8 if total <= 92 << 20 else 16) << 20
        for i, start in enumerate(range(head, total, chunk)):
            extents.append((mem.q(b + 152 + 8*i), min(chunk, total - start)))
    elif split or mem.q(b + 128) or mem.q(b + 136):
        return EINVAL
    if not flags & BOOTINFO_FLAG_FRAMEBUFFER:
        features = 0
        for off in (88, 96, 104, 108, 112, 116):
            features |= mem.q(b + off)
        if features:
            return EINVAL
    else:
        # the framebuffer may be absent from the memory map, so no
        # physical range or overlap check applies to it
        fb_addr, fb_size = mem.q(b + 88), mem.q(b + 96)
        width, height = mem.d(b + 104), mem.d(b + 108)
        fmt, pitch = mem.d(b + 112), mem.d(b + 116)
        if fb_addr == 0 or fb_size == 0 or width == 0 or height == 0:
            return EINVAL
        if pitch < width:
            return EINVAL
        if fmt > GOP_PIXEL_FORMAT_MAX:
            return EINVAL
        # size >= pixels_per_line * height * 4, the 32bpp budget
        if fb_size < pitch * height * 4:
            return EINVAL
    for i in range(max(0, len(extents) - 1), 7):
        if mem.q(b + 152 + i * 8):
            return EINVAL

    map_addr, map_size = mem.q(b + 24), mem.q(b + 32)
    if map_addr == 0 or map_size == 0:
        return EINVAL
    if map_addr >= PHYS_LIMIT or map_size > MAP_MAX_SIZE:
        return EINVAL
    if map_addr + map_size > PHYS_LIMIT:
        return EINVAL
    stride = mem.d(b + 40)
    if stride < EFI_DESC_MIN or stride & 7:
        return EINVAL
    if mem.d(b + 44) != 1:
        return EINVAL
    count = mem.q(b + 48)
    if count == 0 or count > MAP_MAX_DESCS:
        return EINVAL
    if count * stride != map_size:
        return EINVAL
    state.boot.update({'memmap': map_addr, 'map_size': map_size,
                       'stride': stride, 'count': count})

    kstart, kend = mem.q(b + 56), mem.q(b + 64)
    if kstart == 0 or kstart & (PAGE_SIZE - 1) or kend & (PAGE_SIZE - 1):
        return EINVAL
    if kend <= kstart or kend - kstart > IMAGE_MAX:
        return EINVAL
    sstart, send = mem.q(b + 72), mem.q(b + 80)
    if sstart & (PAGE_SIZE - 1) or send & (PAGE_SIZE - 1):
        return EINVAL
    if send <= sstart or sstart < kstart or send != kend:
        return EINVAL
    state.boot.update({'kernel': (kstart, kend), 'stack': (sstart, send)})

    top = state.params['stack_top']
    if top < KERNEL_BASE:
        return EINVAL
    # the stack top is the exact conversion of the BootInfo range, not
    # just any address inside the stack
    if top - KERNEL_BASE + kstart != send:
        return EINVAL
    state.boot['stack_top_phys'] = send

    physical_limit = 1 << PHYS_BITS
    ranges = []
    for index in range(count):
        desc = map_addr + index * stride
        pages = mem.q(desc + 24)
        if pages == 0:
            return EINVAL
        phys = mem.q(desc + 8)
        if phys & (PAGE_SIZE - 1):
            return EINVAL
        size = pages * PAGE_SIZE
        if size > MASK64:
            return EINVAL
        end = phys + size
        if end > MASK64:
            return EINVAL
        if end > physical_limit:
            return EINVAL
        ranges.append((phys, end))
    ranges.sort()
    for i in range(1, len(ranges)):
        if ranges[i - 1][1] > ranges[i][0]:
            return EINVAL

    occupied = [(kstart, kend), (b, b + BOOTINFO_SIZE), (map_addr, map_addr + map_size)]
    for start, size in extents:
        end = start + size
        if start < 0x100000 or start % PAGE_SIZE or end > PHYS_LIMIT:
            return EINVAL
        if any(start < hi and end > lo for lo, hi in occupied):
            return EINVAL
        if not any(mem.d(d) == 2 and mem.q(d+8) <= start and
                   end <= mem.q(d+8) + mem.q(d+24)*PAGE_SIZE
                   for d in range(map_addr, map_addr + map_size, stride)):
            return EINVAL
        occupied.append((start, end))

    # only conventional WB memory without a reserved attribute is ours
    for index in range(count):
        desc = map_addr + index * stride
        kind = mem.d(desc)
        attrs = mem.q(desc + 32)
        if kind != EFI_CONVENTIONAL or not attrs & EFI_MEMORY_WB:
            continue
        if attrs & EFI_MEMORY_RESERVED:
            continue
        start = mem.q(desc + 8)
        if start >= PHYS_LIMIT:
            continue
        end = min(start + mem.q(desc + 24) * PAGE_SIZE, PHYS_LIMIT)
        for pfn in range(start >> PAGE_SHIFT, end >> PAGE_SHIFT):
            state.eligible.add(pfn)

    mm_pin_range(state, 0, 0x100000)
    mm_pin_range(state, state.boot['kernel'][0], state.boot['kernel'][1])
    mm_pin_range(state, boot_phys & ~(PAGE_SIZE - 1), boot_phys + BOOTINFO_SIZE)
    mm_pin_range(state, map_addr & ~(PAGE_SIZE - 1), map_addr + map_size)
    for start, size in extents:
        mm_pin_range(state, start, start + size)
    return mm_pin_tables(chk, mem, state, state.params['cr3'])


def run_fixture(chk, mem, params_addr, label):
    state = State()
    status = mm_bootmap_build(chk, mem, state, params_addr)
    free = sorted(state.eligible - state.pinned)
    return status, state, (free[0] if free else -1)


def check_ramdisk(chk, image, man):
    chk.start('Runtime RAM disk extent model')
    mem = Mem(image)
    params = man['ip_stride40']
    boot = mem.q(params + 16)
    mmap = mem.q(boot + 24)
    mib = 1 << 20
    # EfiLoaderData at [16,96) MiB. A disjoint descriptor ends at 4 GiB.
    mem.setq(boot + 32, 80)
    mem.setq(boot + 48, 2)
    for address, start, length in ((mmap, 16*mib, 80*mib), (mmap+40, PHYS_LIMIT-4096, 4096)):
        mem.write_bytes(address, struct.pack('<IIQQQQ', 2, 0, start, start, length//4096, 8))
    head = 40*mib
    tails = [n*mib for n in (76, 16, 32, 20, 28, 24, 80)]
    def disk(length, chunks, expected, label, split=True):
        flags = BOOTINFO_FLAG_MAP | BOOTINFO_FLAG_INITRAMFS
        mem.setq(boot + 16, flags | (BOOTINFO_FLAG_RAMDISK_SPLIT if split else 0))
        mem.setq(boot + 128, head)
        mem.setq(boot + 136, length)
        for i in range(7):
            mem.setq(boot + 152 + 8*i, chunks[i] if i < len(chunks) else 0)
        state = State()
        status = mm_bootmap_build(chk, mem, state, params, runtime_disk=True)
        chk.eq(status, expected, label)
        return state

    state = disk(64*mib, tails, OK, 'all seven tail slots in nonphysical order')
    chk.eq(len([p for p in state.pinned if p >= 16*mib//PAGE_SIZE]), 64*mib//PAGE_SIZE,
           'all head and tail pages explicitly pinned')
    state = disk(40*mib+512, [tails[0], PHYS_LIMIT-4096], OK, 'one-sector final extent')
    chk.ok(PFN_COUNT-1 in state.pinned, 'pin the last physical page for a short tail')
    chk.ok(80*mib//PAGE_SIZE not in state.pinned, 'leave pages past the first tail alone')
    disk(40*mib, tails[:1], OK, 'one full chunk needs no extra slot')
    disk(36*mib, [], EINVAL, 'split image needs a tail')
    disk(148*mib+512, tails, EINVAL, 'excess capacity')
    disk(64*mib+512, tails, EINVAL, 'large disk rejects old overlapping extents')
    disk(40*mib+1, tails[:2], EINVAL, 'short sector')
    disk(40*mib, tails[:2], EINVAL, 'unused reserved address')
    disk(40*mib, tails[:1], EINVAL, 'tail requires split flag', split=False)
    disk(48*mib, [], OK, 'contiguous image remains valid', split=False)
    disk(64*mib, tails[:-1], EINVAL, 'missing last address')
    disk(44*mib, [tails[0], tails[0]+4096], EINVAL, 'tail to tail overlap')
    disk(40*mib, [head-4096], EINVAL, 'tail to head overlap')
    disk(40*mib, [tails[0]+1], EINVAL, 'unaligned tail')
    disk(40*mib, [94*mib], EINVAL, 'tail crosses LoaderData end')
    disk(40*mib, [PHYS_LIMIT-4096], EINVAL, 'tail crosses physical limit')
    # Grow the LoaderData descriptor to [16,128) MiB. The head still
    # ends at 76 MiB and all seven 8 MiB tails are out of physical order.
    mem.setq(mmap+24, 112*mib//PAGE_SIZE)
    large = [n*mib for n in (76, 16, 32, 84, 24, 92, 100)]
    state = disk(92*mib, large, OK, 'all large tail slots in nonphysical order')
    chk.eq(len([p for p in state.pinned if p >= 16*mib//PAGE_SIZE]), 92*mib//PAGE_SIZE,
           'all pages pinned at the new maximum')
    state = disk(64*mib+512, large[:4], OK, 'one sector above legacy size')
    chk.ok((88*mib)//PAGE_SIZE in state.pinned, 'last sector of partial 8 MiB chunk')
    chk.ok((88*mib)//PAGE_SIZE+1 not in state.pinned, 'partial chunk does not overpin')
    disk(65*mib, large[:5], EINVAL, 'large disk unused tail slot')
    disk(92*mib, large[:-1], EINVAL, 'missing large tail')
    disk(92*mib, [], EINVAL, 'contiguous image crosses LoaderData end', split=False)
    head = 36*mib  # The contiguous image ends exactly at the 128 MiB boundary.
    disk(92*mib, [], OK, 'large contiguous image', split=False)
    mem.setq(mmap+24, 192*mib//PAGE_SIZE)
    extended = [n*mib for n in (120, 16, 72, 136, 104, 88, 152)]
    disk(92*mib+512, large, EINVAL, 'extended layout rejects overlapping 8 MiB tails')
    state = disk(92*mib+512, extended[:4], OK, 'one sector above 8 MiB layout')
    chk.ok(144*mib//PAGE_SIZE in state.pinned, 'first sector in final partial page')
    chk.ok(144*mib//PAGE_SIZE+1 not in state.pinned, 'partial extended tail does not overpin')
    state = disk(148*mib, extended, OK, 'all 16 MiB tail slots in nonphysical order')
    chk.eq(len([p for p in state.pinned if p >= 16*mib//PAGE_SIZE]), 148*mib//PAGE_SIZE,
           'all extended RAM disk pages explicitly pinned')
    disk(148*mib, extended[:-1], EINVAL, 'missing extended tail')
    disk(148*mib, [], OK, 'extended contiguous image', split=False)
    disk(148*mib+512, [], EINVAL, 'contiguous image exceeds limit', split=False)
    mem.setq(mmap+40, 7)
    disk(36*mib+512, [PHYS_LIMIT-4096], EINVAL, 'conventional memory is not LoaderData')


def check_fixtures(chk, mem, man):
    chk.start('BootInfo fixtures')
    chk.eq(BOOTINFO_FLAG_KNOWN,
           BOOTINFO_FLAG_MAP | BOOTINFO_FLAG_FRAMEBUFFER
           | BOOTINFO_FLAG_RSDP | BOOTINFO_FLAG_INITRAMFS | BOOTINFO_FLAG_EFI_RESET
           | BOOTINFO_FLAG_ABIT_BOARD | BOOTINFO_FLAG_RAMDISK_SPLIT,
           'the known flag mask covers exactly the declared features')
    chk.ok(GOP_PIXEL_FORMAT_MAX < GOP_PIXEL_BLT_ONLY,
           'the GOP format ceiling refuses BltOnly')
    count = mem.q(man['fx_count'])
    chk.eq(count, 46, 'the probe carries forty six fixtures')
    base = man['fx_table']
    for index in range(count):
        row = base + index * 16 * 8
        tag = mem.read_bytes(row, 8).decode('ascii', 'replace')
        params = mem.q(row + 8)
        want_status = signed(mem.q(row + 16))
        want_eligible = mem.q(row + 24)
        want_pinned = mem.q(row + 32)
        want_free = signed(mem.q(row + 40))
        want_seen = mem.q(row + 48)
        probes = []
        for k in range(3):
            probes.append((mem.q(row + 56 + k * 24),
                           mem.q(row + 64 + k * 24),
                           mem.q(row + 72 + k * 24)))
        status, state, first_free = run_fixture(chk, mem, params, tag)
        chk.eq(status, want_status, '%s status' % tag)
        chk.eq(len(state.eligible), want_eligible, '%s eligible count' % tag)
        chk.eq(state.pinned_count(), want_pinned, '%s pinned count' % tag)
        chk.eq(first_free, want_free, '%s first free PFN' % tag)
        chk.eq(len(state.table_seen), want_seen,
               '%s page table pages visited' % tag)
        for pfn, want_e, want_p in probes:
            if pfn == 0:
                continue                    # unused slot, PFN 0 is never probed
            chk.eq(1 if pfn in state.eligible else 0, want_e,
                   '%s probe PFN %#x eligible' % (tag, pfn))
            chk.eq(1 if state.is_pinned(pfn) else 0, want_p,
                   '%s probe PFN %#x pinned' % (tag, pfn))

    # The standalone MM probe has no RAM disk consumer. Even a recognized
    # split flag must not activate the reserved address in that configuration.
    params = man['ip_stride40']
    boot = mem.q(params + 16)
    flags = mem.q(boot + 16)
    for extra, tail in ((BOOTINFO_FLAG_RAMDISK_SPLIT, 0),
                        (BOOTINFO_FLAG_INITRAMFS | BOOTINFO_FLAG_RAMDISK_SPLIT, 0),
                        (0, 0x200000)):
        mem.setq(boot + 16, flags | extra)
        mem.setq(boot + 152, tail)
        status, _, _ = run_fixture(chk, mem, params, 'no-runtime')
        chk.eq(status, EINVAL, 'non-runtime split flag %#x, tail %#x' % (extra, tail))
    mem.setq(boot + 16, flags)
    mem.setq(boot + 152, 0)

    # the fixtures that share the low arena must all agree on its pin set
    state = State()
    mm_pin_range(state, 0xFFFFF000, PHYS_LIMIT + 0x1000)
    chk.eq(sorted(state.pinned), [PFN_COUNT - 1],
           'a range that ends on 4 GiB pins its last frame only')
    state = State()
    mm_pin_range(state, 0x00100000, 0x00101001)
    chk.eq(sorted(state.pinned), [0x100, 0x101],
           'a byte range pins every page it touches')
    state = State()
    mm_pin_range(state, 0x00100000, 0x00101000)
    chk.eq(sorted(state.pinned), [0x100],
           'a page aligned range pins its page only')
    chk.eq(man['fx_pml4'] % PAGE_SIZE, 0, 'the low arena is page aligned')
    chk.eq(man['fx_pdpt'] - man['fx_pml4'], PAGE_SIZE,
           'the low PDPT follows its PML4')
    chk.eq(man['fx_pd'] - man['fx_pdpt'], PAGE_SIZE,
           'the low PD follows its PDPT')
    chk.eq(man['fx_pt'] - man['fx_pd'], PAGE_SIZE,
           'the low PT follows its PD')
    chk.eq(man['fx2_base'], 0x140000, 'the high arena address')
    chk.eq(man['fx_ps_pml4'], 0x150000, 'the PS arena address')
    chk.eq(man['fx_4g_pml4'], 0x160000, 'the 4 GiB arena address')
    chk.eq(man['fx_high_boot'], 0x180000, 'the high BootInfo address')
    chk.eq(man['fx_high_map'], 0x181000, 'the high memory map address')
    chk.eq(man['fx_many_base'], 0x190000, 'the many table arena address')
    # the cycle in the high arena must be visible in the bytes
    pdpt_win = man['fx2_base'] + 0x4000
    chk.eq(mem.q(pdpt_win + 2 * 8), man['fx2_base'] + 3,
           'the window PDPT points back at its PML4')
    chk.eq(mem.q(pdpt_win) & PTE_US, PTE_US,
           'the window PDPT entry carries U/S')
    chk.eq(mem.q(man['fx2_base'] + 0x180 * 8) & PTE_US, PTE_US,
           'the window PML4 entry carries U/S')


# ------------------------------------------------------------------
# section 3: the page table walk, the query record, map and unmap
# ------------------------------------------------------------------
# The model below is a transcription of mm_vmm_resolve, vmm_query,
# vmm_map and vmm_unmap. It reads and writes the real fixture tables, so
# a mapping it makes is a mapping the kernel would make in the same bytes,
# and the expectations stored next to each case are still hand written.

def walk(mem, root, pa_mask, va):
    """Mirror of mm_vmm_resolve: returns (status, record)."""
    rec = {'slot': 0, 'page_size': 0, 'rw': 0, 'us': 0, 'nx': 0, 'pte': 0, 'pa': 0}
    # only canonical addresses can be walked
    if va >> 47 not in (0, 0x1FFFF):
        return EINVAL, rec
    rw, us, nx = 1, 1, 0
    base = root
    for shift in (39, 30, 21):
        slot = base + ((va >> shift) & 0x1FF) * 8
        entry = mem.q(slot)
        if not entry & PTE_P:
            return ENOENT, rec
        rw &= (entry >> 1) & 1
        us &= (entry >> 2) & 1
        nx |= (entry >> 63) & 1
        if entry & PTE_PS:
            if shift == 39:
                return EINVAL, rec          # reserved PS bit in the PML4
            size = 1 << shift
            # a large leaf keeps PA in bits 51:shift; bit 12 is PAT and
            # must be masked out together with the offset bits
            leaf_pa = (entry & pa_mask) & ~(size - 1) & MASK64
            rec.update(slot=slot, page_size=size, rw=rw, us=us, nx=nx,
                       pte=entry, pa=leaf_pa + (va & (size - 1)))
            return OK, rec
        base = entry & pa_mask
        if base >= PHYS_LIMIT:
            return ENOTSUP, rec             # table page outside the identity map
    slot = base + ((va >> 12) & 0x1FF) * 8
    entry = mem.q(slot)
    if not entry & PTE_P:
        return ENOENT, rec
    rw &= (entry >> 1) & 1
    us &= (entry >> 2) & 1
    nx |= (entry >> 63) & 1
    rec.update(slot=slot, page_size=PAGE_SIZE, rw=rw, us=us, nx=nx, pte=entry,
               pa=(entry & pa_mask) + (va & (PAGE_SIZE - 1)))
    return OK, rec


def query(mem, root, pa_mask, va):
    """Mirror of vmm_query: returns (status, 40 byte record fields)."""
    status, rec = walk(mem, root, pa_mask, va)
    empty = {'leaf': 0, 'pa': 0, 'page_size': 0, 'flags': 0, 'pte': 0}
    if status != OK:
        return status, empty                  # every failure zeroes the record
    flags = VQ_PRESENT
    if rec['rw']:
        flags |= VQ_RW
    if rec['us']:
        flags |= VQ_US
    if rec['nx']:
        flags |= VQ_NX
    return OK, {'leaf': rec['slot'], 'pa': rec['pa'],
                'page_size': rec['page_size'], 'flags': flags, 'pte': rec['pte']}


def check_query(chk, mem, man):
    chk.start('query')
    count = mem.q(man['qry_count'])
    chk.eq(count, 20, 'the probe carries twenty query cases')
    base = man['qry_table']
    root = man['fx2_base']
    negative = 0
    for index in range(count):
        row = base + index * 9 * 8
        tag = mem.read_bytes(row, 8).decode('ascii', 'replace')
        cr3 = mem.q(row + 8)
        va = mem.q(row + 16)
        want_status = signed(mem.q(row + 24))
        want_pa = mem.q(row + 32)
        want_leaf = mem.q(row + 40)
        want_size = mem.q(row + 48)
        want_flags = mem.q(row + 56)
        want_pte = mem.q(row + 64)
        status, got = query(mem, cr3, PA_MASK, va)
        chk.eq(status, want_status, '%s status' % tag)
        if want_status != OK:
            negative += 1
            chk.eq(got, {'leaf': 0, 'pa': 0, 'page_size': 0, 'flags': 0,
                         'pte': 0}, '%s zeroes the record on failure' % tag)
            continue
        chk.eq(got['pa'], want_pa, '%s physical address' % tag)
        chk.eq(got['leaf'], want_leaf, '%s leaf entry address' % tag)
        chk.eq(got['page_size'], want_size, '%s page size' % tag)
        chk.eq(got['flags'], want_flags, '%s path permissions' % tag)
        chk.eq(got['pte'], want_pte, '%s raw leaf entry' % tag)
    chk.ok(negative >= 8, 'the query set contains failing cases')

    # the walk must mask a large page leaf and keep the offset inside it
    status, rec = query(mem, root, PA_MASK, WINDOW_BASE + 0x2FFFFF)
    chk.eq(status, OK, 'the last byte of the 2 MiB leaf resolves')
    chk.eq(rec['pa'], 0x2FFFFF, 'the 2 MiB offset is kept, the leaf is masked')
    chk.eq(rec['page_size'], 0x200000, 'the 2 MiB leaf reports its size')
    status, rec = query(mem, root, PA_MASK, WINDOW_BASE + (2 << 30) - 1)
    chk.eq(rec['pa'], 0x7FFFFFFF, 'the last byte of the 1 GiB leaf')
    # and a 4 KiB leaf never reports a large page size
    status, rec = query(mem, root, PA_MASK, WINDOW_BASE + 0x2FFC)
    chk.eq(rec['page_size'], PAGE_SIZE, 'the 4 KiB leaf reports 0x1000')
    # the PAT bit of a large leaf is not part of the physical address
    status, rec = query(mem, root, PA_MASK, WINDOW_BASE + 0x400000 + 0x1234)
    chk.eq(status, OK, 'the 2 MiB PAT leaf resolves')
    chk.eq(rec['pa'], 0x401234, 'the 2 MiB PAT bit is masked out of the PA')
    status, rec = query(mem, root, PA_MASK, WINDOW_BASE + (3 << 30) + 0x5678)
    chk.eq(status, OK, 'the 1 GiB PAT leaf resolves')
    chk.eq(rec['pa'], 0x80005678, 'the 1 GiB PAT bit is masked out of the PA')
    # a non canonical address is refused before any table is read
    status, rec = query(mem, root, PA_MASK, 0x0000800000000000)
    chk.eq(status, EINVAL, 'a non canonical address is refused')
    chk.eq(rec, {'leaf': 0, 'pa': 0, 'page_size': 0, 'flags': 0, 'pte': 0},
           'and the record stays zeroed')
    # the physical address mask covers the full 52 bit width
    chk.eq(query(mem, root, PA_MASK, WINDOW_BASE + 0x2000)[1]['pa'],
           0x000FFFFFFFFFF000, 'a 52 bit leaf address is not truncated')
    # a narrower CPU width must clip that same leaf
    narrow = ((1 << 36) - 1) & ~(PAGE_SIZE - 1)
    chk.eq(query(mem, root, narrow, WINDOW_BASE + 0x2000)[1]['pa'],
           0x000FFFFFFFFFF000 & narrow,
           'a 36 bit pa mask trims the leaf address')


# ------------------------------------------------------------------
# section 4: physical allocator, mappings and unmappings
# ------------------------------------------------------------------
# The pool starts above the probe image, so the pages the model hands out
# never overwrite a fixture.

POOL_BASE = 0x260000
POOL_PAGES = 32


def pool_pfns(count, base=POOL_BASE):
    first = base >> PAGE_SHIFT
    return set(range(first, first + count))


class Pmm:
    """The three bitmaps of pmm.inc, as sets of page frame numbers."""

    def __init__(self, mem, pool, pinned=()):
        self.mem = mem
        self.eligible = set(pool)
        self.pinned = set(pinned)
        self.allocated = set()
        free = self.eligible - self.pinned
        self.next_hint = min(free) if free else 0
        self.fail = 0                          # mm_test_fail
        self.hits = 0                          # mm_test_fail_hits

    def next_free(self, start):
        def usable(pfn):
            return (pfn in self.eligible and pfn not in self.pinned
                    and pfn not in self.allocated)
        pfn = start
        while pfn < PFN_COUNT:
            if usable(pfn):
                return pfn
            pfn += 1
        pfn = 0
        while pfn < start:
            if usable(pfn):
                return pfn
            pfn += 1
        return -1

    def alloc_pfn(self):
        pfn = self.next_free(self.next_hint)
        if pfn < 0:
            return -1
        self.allocated.add(pfn)
        self.next_hint = 0 if pfn + 1 >= PFN_COUNT else pfn + 1
        return pfn

    def alloc_page(self):
        pfn = self.alloc_pfn()
        if pfn < 0:
            return None
        pa = pfn << PAGE_SHIFT
        self.mem.zero_page(pa)                 # mm_pfn_zero, identity map
        return pa

    def alloc_table(self):
        """mm_pmm_alloc_table: allocated, then pinned, and never handed out."""
        if self.fail:
            self.fail -= 1
            self.hits += 1
            if self.fail == 0:
                return None
        pfn = self.alloc_pfn()
        if pfn < 0:
            return None
        self.allocated.discard(pfn)
        self.pinned.add(pfn)
        pa = pfn << PAGE_SHIFT
        self.mem.zero_page(pa)
        return pa

    def drop_table(self, pa):
        pfn = pa >> PAGE_SHIFT
        if pfn in self.pinned and pfn not in self.allocated:
            self.pinned.discard(pfn)
            self.next_hint = min(self.next_hint, pfn)
            return OK
        return EIO

    def free(self, pa):
        if pa & (PAGE_SIZE - 1):
            return EINVAL
        pfn = pa >> PAGE_SHIFT
        if pfn >= PFN_COUNT:
            return EINVAL
        if pfn not in self.eligible:
            return EPERM
        if pfn in self.pinned:
            return EPERM
        if pfn not in self.allocated:
            return EALREADY
        self.allocated.discard(pfn)
        self.next_hint = min(self.next_hint, pfn)
        return OK

    def free_count(self):
        return len(self.eligible - self.pinned - self.allocated)

    def stats(self):
        """pmm_get_stats: six frozen qwords, eligible pages only.

        The counters must obey total = free + allocated + reserved, and
        the allocated set must stay inside the eligible set and outside
        the pinned set; any violation is reported as EIO.
        """
        free = self.eligible - self.pinned - self.allocated
        record = {
            'managed_limit': PHYS_LIMIT,
            'total': len(self.eligible),
            'free': len(free),
            'allocated': len(self.allocated),
            'reserved': len(self.eligible & self.pinned),
            'next_pfn': self.next_hint,
        }
        broken = (len(self.allocated - self.eligible)
                  or len(self.allocated & self.pinned)
                  or record['total'] != (record['free'] + record['allocated']
                                         + record['reserved']))
        return (EIO if broken else OK), record


def check_pmm(chk, mem, man):
    chk.start('pmm')
    pristine = mem.snapshot()

    # one bit per 4 KiB frame of the low 4 GiB, and the three bitmaps are
    # 128 KiB of really emitted zero bytes inside the data block
    chk.eq(BITMAP_BYTES * 8, PFN_COUNT, 'one bit per page frame')
    chk.eq(PFN_COUNT, PHYS_LIMIT >> PAGE_SHIFT,
           'the bitmap covers the low 4 GiB exactly')
    chk.eq(man['bitmap_pinned'] - man['bitmap_eligible'], 2 * BITMAP_BYTES,
           'the three bitmaps are contiguous')
    chk.ok(man['data_start'] - 0x1000 < man['bitmap_eligible'] < man['data_end'],
           'the bitmaps start inside the data block')

    # the head of the pool is pinned and must never be handed out; a dirty
    # free page comes back zeroed through the identity map
    dirty = bytes([0xA5]) * PAGE_SIZE
    mem.write_bytes(POOL_BASE, dirty)
    mem.write_bytes(POOL_BASE + PAGE_SIZE, dirty)
    pmm = Pmm(mem, pool_pfns(8), pinned=(POOL_BASE >> PAGE_SHIFT,))
    first = pmm.alloc_page()
    chk.eq(first, POOL_BASE + PAGE_SIZE, 'a pinned frame is skipped')
    chk.ok(mem.page_zeroed(first), 'the fresh page is zeroed')
    chk.eq(mem.read_bytes(POOL_BASE, PAGE_SIZE), dirty,
           'the pinned page keeps its bytes')

    # next fit: four frames in a row, then the hint
    seq = [pmm.alloc_page() for _ in range(3)]
    chk.eq(seq, [POOL_BASE + i * PAGE_SIZE for i in (2, 3, 4)],
           'next fit walks upwards')
    chk.eq(pmm.next_hint, (POOL_BASE >> PAGE_SHIFT) + 5,
           'the hint follows the last frame')
    chk.ok(all(p is not None and p < PHYS_LIMIT for p in seq),
           'every allocation stays below 4 GiB')

    # the scan wraps around the top of the frame space instead of failing
    pmm.next_hint = PFN_COUNT - 1
    chk.eq(pmm.alloc_page(), POOL_BASE + 5 * PAGE_SIZE,
           'the scan wraps around the top of the frame space')

    # release: alignment, range, eligibility, pinning and duplicates
    chk.eq(pmm.free(POOL_BASE + 4), EINVAL, 'an unaligned address is refused')
    chk.eq(pmm.free(0x00900000), EPERM, 'a frame outside the eligible set is refused')
    chk.eq(pmm.free(1 << 32), EINVAL, 'a frame at 4 GiB is refused')
    chk.eq(pmm.free(POOL_BASE), EPERM, 'a pinned frame is refused')
    last = seq[-1]
    chk.eq(pmm.free(last), OK, 'an allocated frame is released')
    chk.eq(pmm.free(last), EALREADY, 'a duplicate release is refused')
    chk.eq(pmm.alloc_page(), last, 'the released frame comes back first')
    chk.eq(pmm.free_count(), 2, 'two frames are still free')

    # an exhausted pool reports the empty frame instead of a bad one
    small = Pmm(mem, pool_pfns(3, POOL_BASE + 0x8000))
    got = [small.alloc_page() for _ in range(3)]
    chk.ok(all(p is not None for p in got), 'three frames come out')
    chk.eq(small.alloc_page(), None, 'the empty pool hands out nothing')
    chk.eq(small.free(got[1]), OK, 'a frame released after exhaustion is accepted')
    chk.eq(small.alloc_page(), got[1], 'and comes back on the next call')

    # the statistics record and the identity it has to satisfy
    status, rec = pmm.stats()
    chk.eq(status, OK, 'the record is consistent')
    chk.eq(rec['managed_limit'], PHYS_LIMIT, 'the managed limit is reported')
    chk.eq(rec['total'], 8, 'total covers the eligible frames only')
    chk.eq(rec['reserved'], 1, 'reserved counts the pinned eligible frames')
    chk.eq(rec['allocated'], len(pmm.allocated), 'allocated frames')
    chk.eq(rec['free'], pmm.free_count(), 'free frames')
    chk.eq(rec['next_pfn'], pmm.next_hint, 'the hint is reported')
    chk.eq(rec['total'], rec['free'] + rec['allocated'] + rec['reserved'],
           'total = free + allocated + reserved')

    # the same checks the assembly makes return EIO when they are broken
    pmm.allocated.add(0x90000)
    chk.eq(pmm.stats()[0], EIO, 'a frame outside the map is an error')
    pmm.allocated.discard(0x90000)
    pmm.pinned.add(min(pmm.allocated))
    chk.eq(pmm.stats()[0], EIO, 'an allocated and pinned frame is an error')
    pmm.pinned.discard(min(pmm.allocated))
    chk.eq(pmm.stats()[0], OK, 'and the record is clean again')

    # the dirty-page probe above wrote into the pool: give the later
    # sections back the pristine image, they build their roots from it
    mem.restore(pristine)


def map_flag_rule(flags):
    """The flag matrix of vmm_map_page, independent of the VA window:
    only RW/NX/US, never writable plus executable, and a user mapping is
    pure US (RO+X code) or US|RW|NX (data, stack), nothing else."""
    if flags & ~MAP_ALLOWED & MASK64:
        return EINVAL
    if flags & MAP_RW and not flags & MAP_NX:
        return EINVAL
    if flags & MAP_US and flags not in (MAP_US, MAP_US | MAP_RW | MAP_NX):
        return EINVAL
    return OK


def table_entry_flags(flags):
    """APP-v1: a freshly built intermediate entry carries P|RW plus the
    leaf US bit; existing entries are never rewritten."""
    return PTE_P | PTE_RW | (flags & PTE_US)


class Vmm:
    """vmm.inc on one root page: map, unmap and the accounting."""

    def __init__(self, mem, pmm, root):
        self.mem = mem
        self.pmm = pmm
        self.root = root
        self.ready = True
        self.pa_mask = PA_MASK
        self.window_base = WINDOW_BASE
        self.window_limit = WINDOW_LIMIT
        self.table_allocs = 0
        self.table_drops = 0

    def _drop(self, status, new):
        self.table_drops += len(new)
        for page in reversed(new):
            self.pmm.drop_table(page)
        return status

    def map(self, va, pa, flags):
        if not self.ready:
            return ENOTREADY
        if va < self.window_base or va >= self.window_limit:
            return EPERM
        # APP-v1: the public window never takes a user mapping, and the
        # window test runs before the alignment and flag checks
        if flags & MAP_US:
            return EPERM
        if va & (PAGE_SIZE - 1):
            return EINVAL
        if pa & (PAGE_SIZE - 1):
            return EINVAL
        status = map_flag_rule(flags)
        if status != OK:
            return status
        # ownership: handed out by the public allocator and not pinned
        pfn = pa >> PAGE_SHIFT
        if (pfn >= PFN_COUNT or pfn not in self.pmm.allocated
                or pfn in self.pmm.pinned):
            return EPERM
        if pa & ~self.pa_mask & MASK64:
            return EOVERFLOW
        base = self.root
        publish = 0
        new = []
        for shift in (39, 30, 21):
            slot = base + ((va >> shift) & 0x1FF) * 8
            entry = self.mem.q(slot)
            if not entry & PTE_P:
                page = self.pmm.alloc_table()
                if page is None:
                    return self._drop(ENOMEM, new)
                if new:
                    self.mem.setq(slot, page | table_entry_flags(flags))
                else:
                    publish = slot
                new.append(page)
                base = page
            else:
                if entry & PTE_PS:
                    return self._drop(ENOTSUP, new)   # a large page is in the way
                base = entry & self.pa_mask
                if base >= PHYS_LIMIT:
                    return self._drop(ENOTSUP, new)
        slot = base + ((va >> 12) & 0x1FF) * 8
        if self.mem.q(slot) & PTE_P:
            return self._drop(EEXIST, new)
        self.mem.setq(slot, pa | PTE_P | flags)
        if new:
            self.mem.setq(publish, new[0] | table_entry_flags(flags))
        self.table_allocs += len(new)
        return OK

    def map_user(self, va, pa, flags):
        """vmm_map_user_page: the frozen user domain mirror of map.

        The domain test replaces the window test, US is mandatory, the
        flag matrix / ownership / offline build / rollback are the same,
        and anchor 0 opens the shared PML4 slot US on success only.
        """
        if not self.ready:
            return ENOTREADY
        if va < USER_VA_BASE or va >= USER_VA_LIMIT:
            return EPERM
        if not flags & MAP_US:
            return EPERM
        if va & (PAGE_SIZE - 1):
            return EINVAL
        if pa & (PAGE_SIZE - 1):
            return EINVAL
        status = map_flag_rule(flags)
        if status != OK:
            return status
        pfn = pa >> PAGE_SHIFT
        if (pfn >= PFN_COUNT or pfn not in self.pmm.allocated
                or pfn in self.pmm.pinned):
            return EPERM
        if pa & ~self.pa_mask & MASK64:
            return EOVERFLOW
        base = self.root
        publish = 0
        new = []
        for shift in (39, 30, 21):
            slot = base + ((va >> shift) & 0x1FF) * 8
            entry = self.mem.q(slot)
            if not entry & PTE_P:
                page = self.pmm.alloc_table()
                if page is None:
                    return self._drop(ENOMEM, new)
                if new:
                    self.mem.setq(slot, page | table_entry_flags(flags))
                else:
                    publish = slot
                new.append(page)
                base = page
            else:
                if entry & PTE_PS:
                    return self._drop(ENOTSUP, new)
                base = entry & self.pa_mask
                if base >= PHYS_LIMIT:
                    return self._drop(ENOTSUP, new)
        slot = base + ((va >> 12) & 0x1FF) * 8
        if self.mem.q(slot) & PTE_P:
            return self._drop(EEXIST, new)
        self.mem.setq(slot, pa | PTE_P | flags)
        if new:
            self.mem.setq(publish, new[0] | table_entry_flags(flags))
        # anchor 0: the shared identity PML4 slot gains US, success only
        slot0 = self.root + ((va >> 39) & 0x1FF) * 8
        self.mem.setq(slot0, self.mem.q(slot0) | PTE_US)
        self.table_allocs += len(new)
        return OK

    def unmap(self, va):
        if not self.ready:
            return ENOTREADY, 0
        if va < self.window_base or va >= self.window_limit:
            return EPERM, 0
        if va & (PAGE_SIZE - 1):
            return EINVAL, 0
        status, rec = walk(self.mem, self.root, self.pa_mask, va)
        if status != OK:
            return status, 0
        if rec['page_size'] != PAGE_SIZE:
            return ENOTSUP, 0
        self.mem.setq(rec['slot'], 0)
        return OK, rec['pa']

    def unmap_user(self, va):
        """vmm_unmap_user_page (task 138 W3): tear the frozen user domain
        down. The domain test replaces the window test, the effective US
        must be set, and an emptied PT / PD is unlinked and handed back
        through drop_table (counted here, the helper does not count).
        The identity PDPT and PML4 are never reclaimed; anchor 0 stays."""
        if not self.ready:
            return ENOTREADY, 0
        if va < USER_VA_BASE or va >= USER_VA_LIMIT:
            return EPERM, 0
        if va & (PAGE_SIZE - 1):
            return EINVAL, 0
        status, rec = walk(self.mem, self.root, self.pa_mask, va)
        if status != OK:
            return status, 0
        if rec['page_size'] != PAGE_SIZE:
            return ENOTSUP, 0
        if rec['us'] != 1:
            return EPERM, 0
        self.mem.setq(rec['slot'], 0)
        pa = rec['pa']
        pt = rec['slot'] & ~(PAGE_SIZE - 1)
        if any(self.mem.q(pt + i * 8) for i in range(512)):
            return OK, pa                       # the PT keeps other leaves
        # locate the PD through PML4[slot] -> PDPT[index], identity VAs
        pml4 = self.mem.q(self.root + ((va >> 39) & 0x1FF) * 8) & self.pa_mask
        pdpt_slot = pml4 + ((va >> 30) & 0x1FF) * 8
        pd = self.mem.q(pdpt_slot) & self.pa_mask
        self.mem.setq(pd + ((va >> 21) & 0x1FF) * 8, 0)
        if self.pmm.drop_table(pt) != OK:
            return EIO, 0
        self.table_drops += 1
        if not any(self.mem.q(pd + i * 8) for i in range(512)):
            self.mem.setq(pdpt_slot, 0)         # the PDPT itself stays
            if self.pmm.drop_table(pd) != OK:
                return EIO, 0
            self.table_drops += 1
        return OK, pa

    def map_mmio(self, va, pa):
        """vmm_map_mmio: fixed PCD|RW|NX leaf, reverse ownership.

        An eligible page is conventional memory and belongs to pmm, so
        it is refused here; MMIO and reserved pages never appear in the
        eligible bitmap and pass. The heap range and the core test PML4
        slot are off limits, an existing leaf reports EALREADY.
        """
        if not self.ready:
            return ENOTREADY
        if va < self.window_base or va >= self.window_limit:
            return EPERM
        if va < HEAP_LIMIT:
            return EPERM
        if (va >> 39) & 0x1FF == CORE_TEST_SLOT:
            return EPERM
        if va & (PAGE_SIZE - 1):
            return EINVAL
        if pa & (PAGE_SIZE - 1):
            return EINVAL
        pfn = pa >> PAGE_SHIFT
        if pfn < PFN_COUNT and pfn in self.pmm.eligible:
            return EPERM
        if pa & ~self.pa_mask & MASK64:
            return EOVERFLOW
        base = self.root
        publish = 0
        new = []
        for shift in (39, 30, 21):
            slot = base + ((va >> shift) & 0x1FF) * 8
            entry = self.mem.q(slot)
            if not entry & PTE_P:
                page = self.pmm.alloc_table()
                if page is None:
                    return self._drop(ENOMEM, new)
                if new:
                    self.mem.setq(slot, page | PTE_P | PTE_RW)
                else:
                    publish = slot
                new.append(page)
                base = page
            else:
                if entry & PTE_PS:
                    return self._drop(ENOTSUP, new)
                base = entry & self.pa_mask
                if base >= PHYS_LIMIT:
                    return self._drop(ENOTSUP, new)
        slot = base + ((va >> 12) & 0x1FF) * 8
        if self.mem.q(slot) & PTE_P:
            return self._drop(EALREADY, new)
        self.mem.setq(slot, pa | PTE_P | MMIO_FLAGS)
        if new:
            self.mem.setq(publish, new[0] | PTE_P | PTE_RW)
        self.table_allocs += len(new)
        return OK


def image_q(img, man, slot):
    return struct.unpack_from('<Q', img, slot - man['org'])[0]


def new_machine(mem, root, pages=POOL_PAGES):
    pmm = Pmm(mem, pool_pfns(pages))
    return pmm, Vmm(mem, pmm, root)


def map_machine(mem, root):
    """A machine whose data page 0x900000 was handed out by the allocator.

    vmm_map_page only accepts physical pages the public allocator owns,
    so every mapping case starts with that page allocated; the table
    pages still come from the pool above the image.
    """
    pmm = Pmm(mem, pool_pfns(POOL_PAGES) | {0x900})
    pmm.next_hint = 0x900
    pmm.alloc_page()
    pmm.next_hint = POOL_BASE >> PAGE_SHIFT
    return pmm, Vmm(mem, pmm, root)


def check_map(chk, mem, man):
    chk.start('map')
    count = mem.q(man['map_count'])
    chk.eq(count, 29, 'the probe carries twenty nine map cases')
    base = man['map_table']
    root = man['fx2_base']
    pdpt = mem.q(root + 0x180 * 8) & PA_MASK
    pd = mem.q(pdpt) & PA_MASK
    # where the freshly built chain has to appear, per case
    boundaries = {
        'MP3TAB': ((root, 0x182), (root, 0x180)),
        'MP2TAB': ((pdpt, 5), (pdpt, 1)),
        'MP1TAB': ((pd, 3), (pd, 1)),
    }
    pristine = mem.snapshot()
    negative = 0
    for index in range(count):
        row = base + index * 9 * 8
        tag = mem.read_bytes(row, 8).decode('ascii', 'replace')
        va, pa = mem.q(row + 8), mem.q(row + 16)
        flags = mem.q(row + 24)
        want_status = signed(mem.q(row + 32))
        hook = mem.q(row + 40)
        want_tables = mem.q(row + 48)
        want_leaf = mem.q(row + 56)
        want_present = mem.q(row + 64)

        mem.restore(pristine)
        pmm, vmm = map_machine(mem, root)
        pmm.fail = hook
        was_status, was_rec = walk(mem, root, PA_MASK, va)
        before = bytes(mem.image)
        status = vmm.map(va, pa, flags)
        chk.eq(status, want_status, '%s status' % tag)
        chk.ok(vmm.table_allocs <= 3, '%s built at most three tables' % tag)
        chk.eq(vmm.table_allocs, want_tables, '%s new table pages' % tag)

        if want_present:
            chk.eq(mem.q(walk(mem, root, PA_MASK, va)[1]['slot']), want_leaf,
                   '%s leaf entry' % tag)
            status, rec = walk(mem, root, PA_MASK, va)
            chk.eq(status, OK, '%s leaf is reachable' % tag)
            chk.eq(rec['page_size'], PAGE_SIZE, '%s leaf is 4 KiB' % tag)
            chk.eq(rec['pa'], pa, '%s leaf maps the requested page' % tag)
            chk.eq(want_leaf & (PTE_US | PTE_G | PTE_PAT | PTE_PS | PTE_PWT
                                | PTE_PCD), 0, '%s never sets a reserved bit' % tag)
            chk.eq(want_leaf & PTE_RW != 0, flags & MAP_RW != 0,
                   '%s leaf takes the requested RW' % tag)
            chk.eq(want_leaf & PTE_NX != 0, flags & MAP_NX != 0,
                   '%s leaf takes the requested NX' % tag)
            # the new tables come from the pool and stay pinned
            chk.eq(len(pmm.pinned), want_tables,
                   '%s table pages were pinned' % tag)
            chk.eq(len(pmm.allocated), 1,
                   '%s only the data page stays allocated' % tag)
            chk.eq(pmm.free_count(), POOL_PAGES - want_tables,
                   '%s the pool lost exactly the new tables' % tag)
            if tag in boundaries:
                (parent, pindex), (neighbour, nindex) = boundaries[tag]
                entry = mem.q(parent + pindex * 8)
                chk.ok(entry & PTE_P, '%s published the table at index %#x'
                       % (tag, pindex))
                chk.eq(entry & (PTE_US | PTE_PS | PTE_NX), 0,
                       '%s table link is plain supervisor RW' % tag)
                chk.eq(pmm.pinned.__contains__((entry & PA_MASK) >> 12), 1,
                       '%s table link points at a pinned page' % tag)
                chk.eq(mem.q(neighbour + nindex * 8),
                       image_q(before, man, neighbour + nindex * 8),
                       '%s leaves the neighbouring slot alone' % tag)
        else:
            negative += 1
            # nothing at all was published into the existing tables
            chk.eq(bytes(mem.image), before,
                   '%s changes no byte of the existing tables' % tag)
            chk.eq(len(pmm.pinned), 0, '%s keeps no table page' % tag)
            chk.eq(len(pmm.allocated), 1, '%s keeps only the data page' % tag)
            chk.eq(pmm.free_count(), POOL_PAGES, '%s frees the whole pool' % tag)
            chk.eq(vmm.table_allocs, 0, '%s counts no published table' % tag)
            chk.eq(vmm.table_drops, max(0, pmm.hits - (1 if hook else 0)),
                   '%s dropped every table it built' % tag)
            status, rec = walk(mem, root, PA_MASK, va)
            # the refusal must leave the leaf exactly as it was: an address
            # that was already mapped stays mapped, one that was absent stays
            # absent, and no half built chain shows up
            chk.eq((status, rec['pte']), (was_status, was_rec['pte']),
                   '%s leaves the leaf entry untouched' % tag)
    chk.ok(negative >= 12, 'the map set contains failing cases')

    # the same address works once the hook is gone: no half built chain
    mem.restore(pristine)
    pmm, vmm = map_machine(mem, root)
    va = WINDOW_BASE + (2 << 39)
    pmm.fail = 2
    chk.eq(vmm.map(va, 0x900000, MAP_NX), ENOMEM, 'a hooked build fails')
    pmm.fail = 0
    chk.eq(vmm.map(va, 0x900000, MAP_NX), OK, 'the retry succeeds')
    chk.eq(vmm.table_allocs, 3, 'the retry builds the whole chain')
    chk.eq(len(pmm.pinned), 3, 'the retry pins the whole chain')
    chk.eq(walk(mem, root, PA_MASK, va)[1]['pa'], 0x900000,
           'the retried mapping is correct')

    # a pinned data page is refused even while it is marked allocated
    mem.restore(pristine)
    pmm, vmm = map_machine(mem, root)
    pmm.pinned.add(0x900)
    before = bytes(mem.image)
    chk.eq(vmm.map(WINDOW_BASE + 0x3000, 0x900000, MAP_NX), EPERM,
           'a pinned physical page cannot be mapped')
    chk.eq(bytes(mem.image), before, 'and the refusal writes nothing')
    chk.eq(vmm.table_allocs, 0, 'no table was built for the pinned page')


def check_map_us(chk, mem, man):
    """APP-v1 (task 113): the US flag matrix, the table US propagation
    rule and the public window refusal, against hand written expectations."""
    chk.start('map user flags')
    # the flag matrix, independent of the window: pure US and US|RW|NX
    # are the only legal user mixes, W^X still holds for every mapping
    matrix = (
        (0, OK, 'read only executable'),
        (MAP_RW, EINVAL, 'writable executable'),
        (MAP_NX, OK, 'read only non executable'),
        (MAP_RW | MAP_NX, OK, 'writable non executable'),
        (MAP_US, OK, 'user code'),
        (MAP_US | MAP_RW, EINVAL, 'user writable executable'),
        (MAP_US | MAP_NX, EINVAL, 'user non executable without RW'),
        (MAP_US | MAP_RW | MAP_NX, OK, 'user data'),
    )
    for flags, want, why in matrix:
        chk.eq(map_flag_rule(flags), want, 'flag rule: %s' % why)
    for bit, name in ((PTE_P, 'P'), (PTE_PWT, 'PWT'), (PTE_PCD, 'PCD'),
                      (PTE_PS, 'PS'), (PTE_G, 'G'), (PTE_PAT, 'PAT')):
        chk.eq(map_flag_rule(MAP_NX | bit), EINVAL,
               'flag rule refuses the %s bit' % name)
        chk.eq(map_flag_rule(MAP_US | bit), EINVAL,
               'flag rule refuses US plus %s' % name)

    # a fresh intermediate entry carries the leaf US, supervisor mappings
    # keep plain P|RW links
    for flags, want in ((0, PTE_P | PTE_RW),
                        (MAP_NX, PTE_P | PTE_RW),
                        (MAP_RW | MAP_NX, PTE_P | PTE_RW),
                        (MAP_US, PTE_P | PTE_RW | PTE_US),
                        (MAP_US | MAP_RW | MAP_NX, PTE_P | PTE_RW | PTE_US)):
        chk.eq(table_entry_flags(flags), want,
               'table link flags for %#x' % flags)

    # the window refusal dominates: every US mix, legal or not, is EPERM
    # inside the public window and writes nothing
    root = man['fx2_base']
    pristine = mem.snapshot()
    for flags in (MAP_US, MAP_US | MAP_RW, MAP_US | MAP_NX,
                  MAP_US | MAP_RW | MAP_NX, MAP_US | PTE_G):
        mem.restore(pristine)
        pmm, vmm = map_machine(mem, root)
        before = bytes(mem.image)
        chk.eq(vmm.map(WINDOW_BASE + 0x5000, 0x900000, flags), EPERM,
               'the window refuses US mix %#x' % flags)
        chk.eq(bytes(mem.image), before,
               'the US refusal %#x writes nothing' % flags)
        chk.eq(vmm.table_allocs, 0,
               'the US refusal %#x builds no table' % flags)

    # boot_protect keeps the supervisor matrix: no US mix is accepted
    boot = {'kernel_start': KERNEL_START, 'kernel_end': KERNEL_END}
    for flags in (MAP_US, MAP_US | MAP_RW, MAP_US | MAP_NX,
                  MAP_US | MAP_RW | MAP_NX):
        chk.eq(boot_protect(mem, boot, man['kern_pml4'], KERNEL_BASE, 1,
                            flags), EINVAL,
               'boot_protect refuses US mix %#x' % flags)
    mem.restore(pristine)


def path_us(mem, root, va):
    """The effective US of a VA: AND of the US bits along the whole path,
    exactly what the CPU requires for a Ring 3 access."""
    base = root
    us = 1
    for shift in (39, 30, 21, 12):
        entry = mem.q(base + ((va >> shift) & 0x1FF) * 8)
        if not entry & PTE_P:
            return 0
        us &= 1 if entry & PTE_US else 0
        if shift != 12:
            if entry & PTE_PS:
                return us
            base = entry & PA_MASK
    return us


def check_map_user(chk, mem, man):
    """FS-v1 M3 (task 133): vmm_map_user_page against the frozen domain,
    the mandatory US, the unchanged combination rules and the +3 budget."""
    chk.start('map user domain')
    # placement premises, the same math the kernel asserts at assembly
    # time, written out independently here
    chk.ok(USER_VA_BASE >= PHYS_LIMIT,
           'the user domain sits above the identity map')
    chk.eq(USER_VA_BASE % 0x200000, 0, 'the domain base is 2 MiB aligned')
    chk.eq(USER_VA_LIMIT % 0x200000, 0, 'the domain limit is 2 MiB aligned')
    chk.eq((USER_VA_BASE >> 39) & 0x1FF, 0,
           'the domain lives in PML4 slot 0')
    chk.eq((USER_VA_BASE >> 30) & 0x1FF, 4,
           'the domain uses PDPT index 4, clear of identity 0..3')
    chk.eq((USER_VA_LIMIT - 1) >> 30, USER_VA_BASE >> 30,
           'the domain fits one PDPT entry')
    chk.ok(WINDOW_BASE >= USER_VA_LIMIT,
           'the domain never overlaps the public window')
    chk.eq(USER_TABLE_BUDGET, 3,
           'the frozen budget is 1 PD + 2 PT, the identity PDPT is reused')

    count = mem.q(man['umap_count'])
    chk.eq(count, 19, 'the probe carries nineteen user map cases')
    base = man['umap_table']
    root = man['fx2_base']
    pdpt_low = mem.q(root) & PA_MASK
    pristine = mem.snapshot()
    negative = 0
    seen = set()
    for index in range(count):
        row = base + index * 9 * 8
        tag = mem.read_bytes(row, 8).decode('ascii', 'replace').rstrip('\x00')
        va, pa = mem.q(row + 8), mem.q(row + 16)
        flags = mem.q(row + 24)
        want_status = signed(mem.q(row + 32))
        hook = mem.q(row + 40)
        want_tables = mem.q(row + 48)
        want_leaf = mem.q(row + 56)
        want_present = mem.q(row + 64)
        seen.add(tag)

        mem.restore(pristine)
        pmm, vmm = map_machine(mem, root)
        pmm.fail = hook
        pre_tables = 0
        if tag in ('UP2ND', 'UPEXIST'):
            chk.eq(vmm.map_user(USER_CODE_BASE, 0x900000, MAP_US), OK,
                   '%s precondition map succeeds' % tag)
            pre_tables = vmm.table_allocs
        if tag == 'UPBIG1G':
            mem.setq(pdpt_low + 4 * 8,
                     0x40000000 | PTE_P | PTE_RW | PTE_PS)
        was_status, was_rec = walk(mem, root, PA_MASK, va)
        before = bytes(mem.image)
        status = vmm.map_user(va, pa, flags)
        chk.eq(status, want_status, '%s status' % tag)
        chk.eq(vmm.table_allocs, want_tables + pre_tables,
               '%s new table pages' % tag)

        if want_present:
            status, rec = walk(mem, root, PA_MASK, va)
            chk.eq(status, OK, '%s leaf is reachable' % tag)
            chk.eq(mem.q(rec['slot']), want_leaf, '%s leaf entry' % tag)
            chk.eq(rec['page_size'], PAGE_SIZE, '%s leaf is 4 KiB' % tag)
            chk.eq(rec['pa'], pa, '%s leaf maps the requested page' % tag)
            chk.eq(want_leaf & PTE_US != 0, True,
                   '%s leaf carries US' % tag)
            chk.eq(want_leaf & PTE_RW != 0, flags & MAP_RW != 0,
                   '%s leaf takes the requested RW' % tag)
            chk.eq(want_leaf & PTE_NX != 0, flags & MAP_NX != 0,
                   '%s leaf takes the requested NX' % tag)
            chk.eq(path_us(mem, root, va), 1,
                   '%s the whole path is user accessible' % tag)
            chk.ok(mem.q(root) & PTE_US,
                   '%s anchor 0 opened the shared PML4 slot' % tag)
            # the identity chain below the PML4 keeps its supervisor bytes
            for slot in range(4):
                chk.eq(mem.q(pdpt_low + slot * 8),
                       image_q(pristine[0], man, pdpt_low + slot * 8),
                       '%s identity PDPT slot %d untouched' % (tag, slot))
            chk.eq(len(pmm.pinned), want_tables + pre_tables,
                   '%s table pages were pinned' % tag)
            chk.eq(len(pmm.allocated), 1,
                   '%s only the data page stays allocated' % tag)
        else:
            negative += 1
            chk.eq(bytes(mem.image), before,
                   '%s changes no byte, anchor 0 included' % tag)
            chk.eq(len(pmm.pinned), pre_tables,
                   '%s keeps no new table page' % tag)
            chk.eq(vmm.table_drops, max(0, pmm.hits - (1 if hook else 0)),
                   '%s dropped every table it built' % tag)
            status, rec = walk(mem, root, PA_MASK, va)
            chk.eq((status, rec['pte']), (was_status, was_rec['pte']),
                   '%s leaves the leaf entry untouched' % tag)
    chk.ok(negative >= 12, 'the user map set contains failing cases')
    chk.ok({'UPCODE', 'UPDATA', 'UPSTACK', 'UPWLOW', 'UPWLIM', 'UPWIN',
            'UPNOUS', 'UPRWEX', 'UPVAAL', 'UPUNOWN', 'UPBIG1G'} <= seen,
           'the user map set covers every contract refusal')

    # the full fsprobe footprint: 4 code + 1 data + 4 stack leaf pages,
    # exactly +3 table pages, and the identity stays supervisor only
    mem.restore(pristine)
    pmm = Pmm(mem, pool_pfns(POOL_PAGES) | set(range(0x900, 0x909)))
    pmm.next_hint = 0x900
    for _ in range(9):
        pmm.alloc_page()
    pmm.next_hint = POOL_BASE >> PAGE_SHIFT
    vmm = Vmm(mem, pmm, root)
    footprint = ([(USER_CODE_BASE + i * PAGE_SIZE, MAP_US)
                  for i in range(4)]
                 + [(USER_DATA_BASE, MAP_US | MAP_RW | MAP_NX)]
                 + [(USER_VA_LIMIT - (4 - i) * PAGE_SIZE,
                     MAP_US | MAP_RW | MAP_NX) for i in range(4)])
    for i, (va, flags) in enumerate(footprint):
        chk.eq(vmm.map_user(va, 0x900000 + i * PAGE_SIZE, flags), OK,
               'footprint page %d maps' % i)
    chk.eq(vmm.table_allocs, USER_TABLE_BUDGET,
           'the whole footprint costs exactly the frozen +3 budget')
    chk.eq(len(pmm.pinned), USER_TABLE_BUDGET,
           'the budget pages stay pinned')
    chk.eq(vmm.table_drops, 0, 'the footprint build never rolls back')
    for i, (va, flags) in enumerate(footprint):
        status, rec = walk(mem, root, PA_MASK, va)
        chk.eq(status, OK, 'footprint page %d is reachable' % i)
        chk.eq(rec['pa'], 0x900000 + i * PAGE_SIZE,
               'footprint page %d maps its frame' % i)
        chk.eq(path_us(mem, root, va), 1,
               'footprint page %d is user accessible' % i)
    # anchor 0 widened the shared PML4 slot only: every identity level
    # below keeps its supervisor bytes, so low VAs stay supervisor only
    chk.ok(mem.q(root) & PTE_US, 'the shared PML4 slot carries US')
    for slot in range(4):
        chk.eq(mem.q(pdpt_low + slot * 8),
               struct.unpack_from('<Q', pristine[0],
                                  pdpt_low + slot * 8 - man['org'])[0],
               'identity PDPT slot %d keeps its bytes' % slot)
    chk.eq(path_us(mem, root, 0x100000), 0,
           'an identity VA stays supervisor only after anchor 0')

    # a hooked build succeeds on retry, a pinned data page is refused
    mem.restore(pristine)
    pmm, vmm = map_machine(mem, root)
    pmm.fail = 1
    chk.eq(vmm.map_user(USER_CODE_BASE, 0x900000, MAP_US), ENOMEM,
           'a hooked user build fails')
    pmm.fail = 0
    chk.eq(vmm.map_user(USER_CODE_BASE, 0x900000, MAP_US), OK,
           'the user retry succeeds')
    chk.eq(vmm.table_allocs, 2, 'the retry builds the PD and the PT')
    mem.restore(pristine)
    pmm, vmm = map_machine(mem, root)
    pmm.pinned.add(0x900)
    before = bytes(mem.image)
    chk.eq(vmm.map_user(USER_CODE_BASE, 0x900000, MAP_US), EPERM,
           'a pinned physical page cannot be a user page')
    chk.eq(bytes(mem.image), before, 'and the refusal writes nothing')
    mem.restore(pristine)


def check_unmap_user(chk, mem, man):
    """FS-v1 task 138 W3: vmm_unmap_user_page tears the frozen user domain
    down: leaf clear + invlpg, empty PT/PD reclaim through drop_table,
    the +3 budget returns to the baseline, the identity stays intact."""
    chk.start('unmap user domain')
    root = man['fx2_base']
    pdpt_low = mem.q(root) & PA_MASK
    pristine = mem.snapshot()
    footprint = ([(USER_CODE_BASE + i * PAGE_SIZE, MAP_US)
                  for i in range(4)]
                 + [(USER_DATA_BASE, MAP_US | MAP_RW | MAP_NX)]
                 + [(USER_VA_LIMIT - (4 - i) * PAGE_SIZE,
                     MAP_US | MAP_RW | MAP_NX) for i in range(4)])

    def build():
        pmm = Pmm(mem, pool_pfns(POOL_PAGES) | set(range(0x900, 0x909)))
        pmm.next_hint = 0x900
        for _ in range(9):
            pmm.alloc_page()
        pmm.next_hint = POOL_BASE >> PAGE_SHIFT
        vmm = Vmm(mem, pmm, root)
        for i, (va, flags) in enumerate(footprint):
            vmm.map_user(va, 0x900000 + i * PAGE_SIZE, flags)
        return pmm, vmm

    # the full fsprobe footprint comes back: 9 leaves, 3 tables, 9 frames
    mem.restore(pristine)
    pmm, vmm = build()
    chk.eq(vmm.table_allocs, USER_TABLE_BUDGET, 'the footprint costs +3')
    for i, (va, flags) in enumerate(footprint):
        status, pa = vmm.unmap_user(va)
        chk.eq(status, OK, 'teardown page %d unmaps' % i)
        chk.eq(pa, 0x900000 + i * PAGE_SIZE,
               'teardown page %d reports its frame in rdx' % i)
        chk.eq(walk(mem, root, PA_MASK, va)[0], ENOENT,
               'teardown page %d is gone' % i)
    chk.eq(vmm.table_allocs - vmm.table_drops, 0,
           'the net table count is back at the pre-map baseline')
    chk.eq(vmm.table_drops, USER_TABLE_BUDGET,
           'exactly the frozen +3 budget was reclaimed')
    chk.eq(len(pmm.pinned), 0, 'no table page stays pinned')
    chk.eq(mem.q(pdpt_low + 4 * 8), 0, 'the user PDPT slot is clear again')
    for va, _ in footprint:
        chk.eq(vmm.unmap_user(va), (ENOENT, 0),
               'a second unmap of the same VA reports ENOENT')
    chk.ok(mem.q(root) & PTE_US, 'anchor 0 US is one way and stays set')
    for slot in range(4):
        chk.eq(mem.q(pdpt_low + slot * 8),
               image_q(pristine[0], man, pdpt_low + slot * 8),
               'identity PDPT slot %d keeps its bytes' % slot)
    chk.eq(path_us(mem, root, 0x100000), 0,
           'the identity stays supervisor only after the teardown')
    for i in range(9):
        chk.eq(pmm.free(0x900000 + i * PAGE_SIZE), OK,
               'released frame %d goes back to the allocator' % i)
    chk.eq(pmm.free_count(), POOL_PAGES + 9,
           'every pool page is available again after the teardown')

    # a staged teardown keeps the shared tables alive until the last leaf
    mem.restore(pristine)
    pmm, vmm = build()
    for i in range(4):
        chk.eq(vmm.unmap_user(USER_CODE_BASE + i * PAGE_SIZE)[0], OK,
               'staged code page %d unmaps' % i)
    chk.eq(vmm.table_drops, 1, 'the emptied code PT is reclaimed')
    chk.ok(mem.q(pdpt_low + 4 * 8) != 0, 'the PD survives its other children')
    chk.eq(vmm.unmap_user(USER_DATA_BASE)[0], OK, 'staged data page unmaps')
    chk.eq(vmm.table_drops, 1, 'the shared data+stack PT stays')
    for i in range(3):
        va = USER_VA_LIMIT - (4 - i) * PAGE_SIZE
        chk.eq(vmm.unmap_user(va)[0], OK, 'staged stack page %d unmaps' % i)
        chk.eq(vmm.table_drops, 1, 'the stack PT keeps its last leaves')
    chk.eq(vmm.unmap_user(USER_VA_LIMIT - PAGE_SIZE)[0], OK,
           'the last stack page unmaps')
    chk.eq(vmm.table_drops, USER_TABLE_BUDGET,
           'the last leaf reclaims the stack PT and the PD together')
    chk.eq(mem.q(pdpt_low + 4 * 8), 0, 'the user PDPT slot ends clear')

    # refusals: domain, alignment, absence, supervisor leaf, large leaf
    mem.restore(pristine)
    pmm, vmm = map_machine(mem, root)
    vmm.ready = False
    chk.eq(vmm.unmap_user(USER_CODE_BASE), (ENOTREADY, 0),
           'an offline vmm refuses the user unmap')
    vmm.ready = True
    chk.eq(vmm.unmap_user(USER_VA_BASE - PAGE_SIZE), (EPERM, 0),
           'below the domain is refused')
    chk.eq(vmm.unmap_user(USER_VA_LIMIT), (EPERM, 0),
           'the domain limit is exclusive')
    chk.eq(vmm.unmap_user(WINDOW_BASE), (EPERM, 0),
           'the public window is not the user domain')
    chk.eq(vmm.unmap_user(USER_CODE_BASE + 8), (EINVAL, 0),
           'an unaligned VA is refused')
    chk.eq(vmm.unmap_user(USER_CODE_BASE), (ENOENT, 0),
           'an absent leaf reports ENOENT')
    chk.eq(vmm.map_user(USER_CODE_BASE, 0x900000, MAP_US), OK,
           'a user leaf maps for the supervisor test')
    status, rec = walk(mem, root, PA_MASK, USER_CODE_BASE)
    mem.setq(rec['slot'], mem.q(rec['slot']) & ~PTE_US)
    before = bytes(mem.image)
    chk.eq(vmm.unmap_user(USER_CODE_BASE), (EPERM, 0),
           'a supervisor leaf inside the domain is refused')
    chk.eq(bytes(mem.image), before, 'and the refusal writes nothing')
    mem.restore(pristine)
    pmm, vmm = map_machine(mem, root)
    mem.setq(pdpt_low + 4 * 8, 0x40000000 | PTE_P | PTE_RW | PTE_PS | PTE_US)
    before = bytes(mem.image)
    chk.eq(vmm.unmap_user(USER_CODE_BASE), (ENOTSUP, 0),
           'a 1 GiB leaf is never torn down')
    chk.eq(bytes(mem.image), before, 'the large leaf refusal writes nothing')

    # a failing table drop reports EIO with rdx = 0
    mem.restore(pristine)
    pmm, vmm = build()
    pt = walk(mem, root, PA_MASK, USER_CODE_BASE)[1]['slot'] & ~(PAGE_SIZE - 1)
    for i in range(3):
        vmm.unmap_user(USER_CODE_BASE + i * PAGE_SIZE)
    pmm.pinned.discard(pt >> PAGE_SHIFT)
    chk.eq(vmm.unmap_user(USER_CODE_BASE + 3 * PAGE_SIZE), (EIO, 0),
           'a failing PT drop reports EIO and no frame')
    mem.restore(pristine)


def check_map_mmio(chk, mem, man):
    chk.start('map mmio')
    # placement premises of the LAPIC window, the same constant math the
    # kernel asserts at assembly time, written out independently here
    chk.ok(WINDOW_BASE <= MMIO_LAPIC_VA < WINDOW_LIMIT,
           'the LAPIC VA stays inside the public window')
    chk.ok(MMIO_LAPIC_VA >= HEAP_LIMIT, 'the LAPIC VA sits above the heap')
    chk.eq(MMIO_LAPIC_VA % 0x200000, 0, 'the LAPIC VA is 2 MiB aligned')
    chk.eq((MMIO_LAPIC_VA >> 39) & 0x1FF, (WINDOW_BASE >> 39) & 0x1FF,
           'the LAPIC VA shares the window base PML4 slot 384')
    chk.eq(CORE_TEST_SLOT, 386, 'the core test slot is 386')
    chk.ok((MMIO_LAPIC_VA >> 39) & 0x1FF != CORE_TEST_SLOT,
           'the LAPIC VA never uses the core test slot')
    chk.eq(MMIO_FLAGS, PTE_PCD | PTE_RW | PTE_NX,
           'the MMIO flags are exactly PCD|RW|NX')

    # the framebuffer scenario: an address no memory map descriptor
    # covers has a zero eligible bit, the ownership check is negative
    # (refuse only eligible pages) and must let such an address pass
    fb_pfn = 0x80000000 >> PAGE_SHIFT
    word = mem.q(man['bitmap_eligible'] + (fb_pfn // 64) * 8)
    chk.eq((word >> (fb_pfn % 64)) & 1, 0,
           'a memmap absent address has no eligible bit')

    count = mem.q(man['mmio_count'])
    chk.eq(count, 19, 'the probe carries nineteen MMIO cases')
    base = man['mmio_table']
    root = man['fx2_base']
    pristine = mem.snapshot()
    negative = 0
    seen = set()
    for index in range(count):
        row = base + index * 8 * 8
        # dq string literals are zero padded to eight bytes
        tag = mem.read_bytes(row, 8).decode('ascii', 'replace').rstrip('\x00')
        va, pa = mem.q(row + 8), mem.q(row + 16)
        want_status = signed(mem.q(row + 24))
        hook = mem.q(row + 32)
        want_tables = mem.q(row + 40)
        want_leaf = mem.q(row + 48)
        want_present = mem.q(row + 56)
        seen.add(tag)

        mem.restore(pristine)
        pmm, vmm = new_machine(mem, root)
        pmm.fail = hook
        # two cases need a precondition above the heap: the heap refusal
        # runs before the leaf checks, and the fixture tables below the
        # heap limit must stay untouched for the other sections
        pre_tables = 0
        if tag == 'MMIODUP':
            chk.eq(vmm.map_mmio(va, pa), OK, 'MMIODUP first map succeeds')
            pre_tables = vmm.table_allocs
        if tag == 'MMIOBIG':
            pdpt = mem.q(root + 0x180 * 8) & PA_MASK
            pd = mem.q(pdpt) & PA_MASK
            mem.setq(pd + 9 * 8, 0x01200000 | PTE_P | PTE_RW | PTE_PS)
        was_status, was_rec = walk(mem, root, PA_MASK, va)
        before = bytes(mem.image)
        status = vmm.map_mmio(va, pa)
        chk.eq(status, want_status, '%s status' % tag)
        chk.eq(vmm.table_allocs, want_tables + pre_tables,
               '%s new table pages' % tag)

        if want_present:
            status, rec = walk(mem, root, PA_MASK, va)
            chk.eq(status, OK, '%s leaf is reachable' % tag)
            chk.eq(mem.q(rec['slot']), want_leaf, '%s leaf entry' % tag)
            chk.eq(rec['page_size'], PAGE_SIZE, '%s leaf is 4 KiB' % tag)
            chk.eq(rec['pa'], pa, '%s leaf maps the requested page' % tag)
            chk.eq(rec['pte'] & (PTE_P | PTE_RW | PTE_PCD | PTE_NX),
                   PTE_P | PTE_RW | PTE_PCD | PTE_NX,
                   '%s leaf is present, RW, PCD and NX' % tag)
            chk.eq(rec['pte'] & (PTE_US | PTE_G | PTE_PAT | PTE_PS | PTE_PWT),
                   0, '%s sets no other flag' % tag)
            chk.eq(want_leaf, pa | PTE_P | MMIO_FLAGS,
                   '%s hand written leaf carries the frozen flags' % tag)
            # the new tables come from the pool and stay pinned, no data
            # page is ever handed out: the MMIO frame is not pool memory
            chk.eq(len(pmm.pinned), want_tables,
                   '%s table pages were pinned' % tag)
            chk.eq(len(pmm.allocated), 0,
                   '%s allocates no data page' % tag)
            chk.eq(pmm.free_count(), POOL_PAGES - want_tables,
                   '%s the pool lost exactly the new tables' % tag)
        else:
            negative += 1
            chk.eq(bytes(mem.image), before,
                   '%s changes no byte of the existing tables' % tag)
            chk.eq(len(pmm.pinned), pre_tables,
                   '%s keeps no new table page' % tag)
            chk.eq(len(pmm.allocated), 0, '%s allocates no data page' % tag)
            chk.eq(pmm.free_count(), POOL_PAGES - pre_tables,
                   '%s frees the whole pool' % tag)
            chk.eq(vmm.table_allocs, pre_tables,
                   '%s counts no published table' % tag)
            chk.eq(vmm.table_drops, max(0, pmm.hits - (1 if hook else 0)),
                   '%s dropped every table it built' % tag)
            status, rec = walk(mem, root, PA_MASK, va)
            chk.eq((status, rec['pte']), (was_status, was_rec['pte']),
                   '%s leaves the leaf entry untouched' % tag)
    chk.ok(negative >= 12, 'the MMIO set contains failing cases')
    chk.ok({'MMIOOK', 'MMIOFB', 'MMIOELIG', 'MMIOWLOW', 'MMIOHEAP',
            'MMIOS386', 'MMIOVAAL', 'MMIOPAAL', 'MMIODUP'} <= seen,
           'the MMIO set covers every contract refusal')

    # a hooked build succeeds on retry and a second map reports EALREADY
    mem.restore(pristine)
    pmm, vmm = new_machine(mem, root)
    pmm.fail = 1
    chk.eq(vmm.map_mmio(MMIO_LAPIC_VA, 0xFEE00000), ENOMEM,
           'a hooked MMIO build fails')
    pmm.fail = 0
    chk.eq(vmm.map_mmio(MMIO_LAPIC_VA, 0xFEE00000), OK, 'the retry succeeds')
    chk.eq(vmm.table_allocs, 1, 'the retry builds exactly one PT')
    chk.eq(len(pmm.pinned), 1, 'the retry pins exactly one PT')
    chk.eq(walk(mem, root, PA_MASK, MMIO_LAPIC_VA)[1]['pa'], 0xFEE00000,
           'the retried mapping is correct')
    leaf_before = walk(mem, root, PA_MASK, MMIO_LAPIC_VA)[1]['pte']
    chk.eq(vmm.map_mmio(MMIO_LAPIC_VA, 0xFEE01000), EALREADY,
           'a second map of the same VA reports EALREADY')
    chk.eq(walk(mem, root, PA_MASK, MMIO_LAPIC_VA)[1]['pte'], leaf_before,
           'and the existing leaf keeps its bytes')
    mem.restore(pristine)


def check_unmap(chk, mem, man):
    chk.start('unmap')
    count = mem.q(man['unmap_count'])
    chk.eq(count, 6, 'the probe carries six unmap cases')
    base = man['unmap_table']
    root = man['fx2_base']
    pristine = mem.snapshot()
    negative = 0
    for index in range(count):
        row = base + index * 5 * 8
        tag = mem.read_bytes(row, 8).decode('ascii', 'replace')
        va = mem.q(row + 8)
        want_status = signed(mem.q(row + 16))
        want_cleared = mem.q(row + 24)
        want_pa = mem.q(row + 32)

        mem.restore(pristine)
        pmm, vmm = new_machine(mem, root)
        before = bytes(mem.image)
        status, rec = walk(mem, root, PA_MASK, va)
        slot = rec['slot']
        old = mem.q(slot)
        status, got_pa = vmm.unmap(va)
        chk.eq(status, want_status, '%s status' % tag)
        chk.eq(got_pa, want_pa, '%s reports the unmapped physical address' % tag)
        if want_status != OK:
            negative += 1
            chk.eq(bytes(mem.image), before, '%s changes nothing' % tag)
            continue
        chk.eq(mem.q(slot), 0, '%s clears the leaf' % tag)
        chk.ok(old & PTE_P, '%s had a mapped leaf before' % tag)
        # the leaf page and the tables stay: unmap only clears the entry
        chk.eq(len(pmm.pinned), 0, '%s pins nothing' % tag)
        chk.eq(len(pmm.allocated), 0, '%s frees no page' % tag)
        chk.eq(pmm.free_count(), POOL_PAGES, '%s leaves the pool alone' % tag)
        chk.eq(walk(mem, root, PA_MASK, va)[0], ENOENT, '%s is gone' % tag)
        # and the table that held it is still linked
        pdpt = mem.q(root + 0x180 * 8) & PA_MASK
        chk.ok(mem.q(pdpt) & PTE_P, '%s keeps the empty table chain' % tag)
    chk.ok(negative >= 4, 'the unmap set contains failing cases')


# ------------------------------------------------------------------
# section 5: the early bump heap
# ------------------------------------------------------------------

class Heap:
    """heap.inc: a bump pointer over lazily mapped RW/NX pages."""

    def __init__(self, vmm):
        self.vmm = vmm
        self.ready = False
        self.base, self.limit = HEAP_BASE, HEAP_LIMIT
        self.mapped = 0
        self.used = 0
        self.allocs = 0
        self.grows = 0

    def grow(self, need):
        rounded = (need + PAGE_SIZE - 1) & ~(PAGE_SIZE - 1)
        if self.mapped >= rounded:
            return OK
        keep = self.mapped
        page = keep
        added = []
        while page < rounded:
            pa = self.vmm.pmm.alloc_page()
            if pa is None:
                return self._rollback(added, keep)
            status = self.vmm.map(self.base + page, pa, MAP_RW | MAP_NX)
            if status != OK:
                self.vmm.pmm.free(pa)
                return self._rollback(added, keep)
            added.append((self.base + page, pa))
            page += PAGE_SIZE
        self.mapped = page
        self.grows += 1
        return OK

    def _rollback(self, added, keep):
        for va, pa in reversed(added):
            self.vmm.unmap(va)
            self.vmm.pmm.free(pa)
        self.mapped = keep
        return ENOMEM

    def init(self):
        if not self.vmm.ready:
            return ENOTREADY
        if self.ready:
            return EALREADY
        self.mapped = self.used = self.allocs = self.grows = 0
        status = self.grow(HEAP_INITIAL)
        if status != OK:
            return status
        self.ready = True
        return OK

    def alloc(self, size, align):
        if not self.ready:
            return ENOTREADY, 0
        if size == 0:
            return EINVAL, 0
        if align == 0:
            align = 16
        if align < 16 or align > PAGE_SIZE or align & (align - 1):
            return EINVAL, 0
        start = (self.used + align - 1) & ~(align - 1)
        end = start + size
        if end > HEAP_MAX:
            return ENOMEM, 0
        if end > self.mapped:
            status = self.grow(end)
            if status != OK:
                return status, 0
        self.used = end
        self.allocs += 1
        return OK, self.base + start

    def free(self, addr):
        return ENOTSUP

    def stats(self):
        # the frozen 32 byte record keeps absolute addresses only
        return {'base': self.base, 'brk': self.base + self.used,
                'mapped_end': self.base + self.mapped, 'limit': self.limit}


def heap_machine(mem, snapshot, pages=POOL_PAGES, root_pfn=0x260):
    """A fresh address space whose root is one zeroed page of the pool."""
    mem.restore(snapshot)
    root = root_pfn << PAGE_SHIFT
    pmm = Pmm(mem, pool_pfns(pages, root + PAGE_SIZE), pinned=(root_pfn,))
    vmm = Vmm(mem, pmm, root)
    return pmm, vmm, Heap(vmm)


def heap_pages(mem, vmm, heap, size=HEAP_INITIAL):
    """Physical address of every page of the mapped part of the heap."""
    out = []
    for page in range(0, size, PAGE_SIZE):
        status, rec = walk(mem, vmm.root, PA_MASK, heap.base + page)
        out.append(None if status else rec['pa'])
    return out


def check_heap(chk, mem, man):
    chk.start('heap')
    pristine = mem.snapshot()
    pmm, vmm, heap = heap_machine(mem, pristine)

    # a heap before its VMM is ready is refused, and free is not supported
    cold = Heap(Vmm(mem, pmm, vmm.root))
    cold.vmm.ready = False
    chk.eq(cold.init(), ENOTREADY, 'heap_init needs a ready VMM')
    chk.eq(heap.free(HEAP_BASE), ENOTSUP, 'heap_free is not supported')
    status, _ = heap.alloc(16, 16)
    chk.eq(status, ENOTREADY, 'alloc needs a ready heap')

    # init: 64 KiB mapped RW/NX through three fresh tables
    chk.eq(heap.init(), OK, 'heap_init succeeds')
    chk.eq(heap.init(), EALREADY, 'heap_init is not idempotent')
    stats = heap.stats()
    chk.eq(stats['base'], HEAP_BASE, 'heap base')
    chk.eq(stats['limit'], HEAP_LIMIT, 'heap limit')
    chk.eq(stats['mapped_end'], HEAP_BASE + HEAP_INITIAL,
           'the first mapping is 64 KiB')
    chk.eq(stats['brk'], HEAP_BASE, 'nothing is used yet')
    chk.eq(heap.allocs, 0, 'no allocation yet')
    chk.eq(heap.grows, 1, 'one growth so far')
    chk.eq(vmm.table_allocs, 3, 'the heap needed three tables')
    chk.eq(len(pmm.pinned), 4, 'three tables and the root are pinned')
    pages = heap_pages(mem, vmm, heap)
    chk.eq(len(set(pages)), 16, 'sixteen distinct data pages')
    chk.ok(all(p is not None for p in pages), 'every leaf is present')
    chk.ok(all(mem.page_zeroed(p) for p in pages), 'every page is zeroed')
    for page in range(0, HEAP_INITIAL, PAGE_SIZE):
        entry = walk(mem, vmm.root, PA_MASK, HEAP_BASE + page)[1]['pte']
        chk.eq(entry & (PTE_P | PTE_RW | PTE_NX), PTE_P | PTE_RW | PTE_NX,
               'heap leaf %#x is present, RW and NX' % page)
        chk.eq(entry & (PTE_US | PTE_PS), 0,
               'heap leaf %#x is supervisor and 4 KiB' % page)

    # every allowed alignment is honoured and the block comes back zeroed
    for align in (16, 32, 64, 128, 256, 512, 1024, 2048, 4096):
        status, addr = heap.alloc(32, align)
        chk.eq(status, OK, 'alloc with alignment %d' % align)
        chk.eq(addr % align, 0, 'the block respects alignment %d' % align)
        chk.ok(HEAP_BASE <= addr < HEAP_BASE + heap.mapped,
               'the block is inside the mapped part')
        chk.ok(mem.read_bytes(walk(mem, vmm.root, PA_MASK, addr)[1]['pa'],
                              32) == bytes(32), 'the block is zeroed')
    # alignment 0 selects the default alignment 16
    status, addr = heap.alloc(16, 0)
    chk.eq(status, OK, 'alignment 0 is accepted')
    chk.eq(addr % 16, 0, 'alignment 0 means 16')
    chk.eq(heap.used <= heap.mapped, True, 'used stays inside mapped')
    used_before, mapped_before = heap.used, heap.mapped
    allocs_before = heap.allocs

    # rejected arguments must not move the bump pointer
    for size, align, want in ((0, 16, EINVAL), (16, 8, EINVAL),
                              (16, 8192, EINVAL), (16, 24, EINVAL)):
        chk.eq(heap.alloc(size, align)[0], want,
               'alloc(%d, %d) is refused' % (size, align))
    chk.eq((heap.used, heap.mapped, heap.allocs),
           (used_before, mapped_before, allocs_before),
           'a refused allocation changes nothing')

    # a request above the 16 MiB window is refused without any growth
    chk.eq(heap.alloc(HEAP_MAX + 1, 16)[0], ENOMEM, 'above the window is refused')
    chk.eq(heap.alloc(HEAP_MAX - heap.used + 1, 16)[0], ENOMEM,
           'a request that ends past the window is refused')
    chk.eq((heap.used, heap.mapped), (used_before, mapped_before),
           'a refused request maps nothing')

    # growth maps on demand and keeps the statistics consistent
    need = heap.mapped - heap.used + 0x8000
    status, addr = heap.alloc(need, 16)
    chk.eq(status, OK, 'a request past the mapping grows the heap')
    chk.ok(heap.mapped >= heap.used, 'the heap grew far enough')
    chk.ok(heap.mapped <= HEAP_MAX, 'the heap stays inside its window')
    chk.ok(addr + need <= HEAP_BASE + heap.mapped, 'the block is fully mapped')
    chk.eq(heap.used, used_before + need, 'the bump pointer moved by the request')
    grown = heap.grows
    chk.eq(grown, 2, 'the growth counter advanced')

    # a growth that runs out of memory rolls every page back
    pmm2, vmm2, heap2 = heap_machine(mem, pristine, pages=3 + 16 + 5)
    chk.eq(heap2.init(), OK, 'a small pool still serves the first 64 KiB')
    used2, mapped2 = heap2.used, heap2.mapped
    free2 = pmm2.free_count()
    alloc2 = len(pmm2.allocated)
    chk.eq(free2, 5, 'five pages are left')
    chk.eq(heap2.alloc(mapped2 + 0x8000, 16)[0], ENOMEM,
           'growth fails when the allocator runs dry')
    chk.eq((heap2.used, heap2.mapped), (used2, mapped2),
           'the failed growth leaves the heap unchanged')
    chk.eq(pmm2.free_count(), free2, 'the failed growth frees every data page')
    chk.eq(len(pmm2.allocated), alloc2,
           'the failed growth keeps only the pages already in use')
    for page in range(mapped2, mapped2 + 0x8000, PAGE_SIZE):
        chk.eq(walk(mem, vmm2.root, PA_MASK, HEAP_BASE + page)[0], ENOENT,
               'page %#x was unmapped by the rollback' % page)
    chk.eq(heap2.alloc(5 * PAGE_SIZE, 16)[0], OK,
           'what fits still works after a rollback')

    # a growth whose page table allocation fails rolls back the same way
    pmm3, vmm3, heap3 = heap_machine(mem, pristine)
    pmm3.fail = 2
    chk.eq(heap3.init(), ENOMEM, 'a hooked init fails')
    chk.eq(heap3.ready, False, 'a failed init leaves the heap unready')
    chk.eq(heap3.mapped, 0, 'a failed init maps nothing')
    chk.eq(len(pmm3.pinned), 1, 'the first table page stays pinned')
    chk.eq(len(pmm3.allocated), 0, 'no data page stays allocated')
    chk.eq(walk(mem, vmm3.root, PA_MASK, HEAP_BASE)[0], ENOENT,
           'nothing is published after a failed init')
    pmm3.fail = 0
    chk.eq(heap3.init(), OK, 'the same heap initialises once the hook is gone')
    chk.eq(heap3.mapped, HEAP_INITIAL, 'and maps the first 64 KiB')
    chk.eq(heap3.grows, 1, 'one growth was counted')

    # task 65 regression: a growth inside an existing PT never reaches the
    # table allocator, so an armed hook cannot fail it -- the exact defect
    # the QEMU run exposed in the old selftest step 3
    pmm4, vmm4, heap4 = heap_machine(mem, pristine)
    chk.eq(heap4.init(), OK, 'the regression heap initialises')
    pmm4.fail = 1
    chk.eq(heap4.alloc(HEAP_INITIAL, 16)[0], OK,
           'a growth inside the first PT ignores the armed hook')
    chk.eq(pmm4.hits, 0, 'no hook hit without a table allocation')
    chk.eq(pmm4.fail, 1, 'the countdown is untouched')
    pmm4.fail = 0

    # the fixed selftest step 3: grow to the 2 MiB boundary, then inject
    pmm5, vmm5, heap5 = heap_machine(mem, pristine, pages=560)
    chk.eq(heap5.init(), OK, 'the boundary heap initialises')
    boundary = 0x200000
    status, _ = heap5.alloc(boundary - heap5.used, 16)
    chk.eq(status, OK, 'the heap reaches the 2 MiB boundary')
    chk.eq(heap5.mapped, boundary, 'mapped_end sits on the boundary')
    chk.eq(vmm5.table_allocs, 3, 'no new table was needed below the boundary')
    used5, mapped5 = heap5.used, heap5.mapped
    free5, pinned5 = pmm5.free_count(), len(pmm5.pinned)
    pmm5.fail = 1
    chk.eq(heap5.alloc(PAGE_SIZE, 16)[0], ENOMEM,
           'the hooked growth across the boundary fails')
    chk.eq(pmm5.hits, 1, 'the hook fired exactly once')
    chk.eq(pmm5.fail, 0, 'the countdown disarmed itself')
    chk.eq((heap5.used, heap5.mapped), (used5, mapped5),
           'brk and mapped_end are unchanged')
    chk.eq(pmm5.free_count(), free5, 'the data page came back')
    chk.eq(len(pmm5.pinned), pinned5, 'no table page was committed')
    chk.eq(walk(mem, vmm5.root, PA_MASK, HEAP_BASE + boundary)[0], ENOENT,
           'no leaf was published at the boundary')
    chk.eq(heap5.alloc(PAGE_SIZE, 16)[0], OK, 'the retry crosses the boundary')
    chk.eq(vmm5.table_allocs, 4, 'the retry built exactly one new PT')
    chk.eq(len(pmm5.pinned), pinned5 + 1, 'the new PT stays pinned')


# ------------------------------------------------------------------
# section 5: protecting the kernel image and the stack
# ------------------------------------------------------------------
# The probe maps KERNEL_BASE + n * 4 KiB onto 0x500000 + n * 4 KiB, so the
# pass has to walk the kernel range and normalise three leaves that start
# with three different permissions.

KERNEL_START = 0x00500000
KERNEL_END = 0x00503000
STACK_START = 0x00502000
STACK_END = 0x00503000


def protect_pass(mem, boot, root, va, count, flags, apply_it):
    """Mirror of mm_vmm_protect_pass over [va, va + count * 4 KiB)."""
    plan = []
    for index in range(count):
        cursor = va + index * PAGE_SIZE
        status, rec = walk(mem, root, PA_MASK, cursor)
        if status == ENOENT:
            return EINVAL, []                 # a hole in the range
        if status != OK:
            return status, []
        if rec['page_size'] != PAGE_SIZE:
            return ENOTSUP, []                # a large page cannot be split
        if rec['pa'] != boot['kernel_start'] + (cursor - KERNEL_BASE):
            return EIO, []                    # the leaf maps another frame
        entry = (rec['pte'] & ~PROTECT_ALLOWED & MASK64) | flags
        plan.append((rec['slot'], entry))
    if apply_it:
        for slot, entry in plan:
            mem.setq(slot, entry)
    return OK, plan


def boot_protect(mem, boot, root, va, count, flags):
    """vmm_boot_protect(RCX=va, RDX=count, R8=flags): validate the arguments,
    verify every page of the range, only then apply the whole plan."""
    if not boot.get('ready', True) or boot['kernel_end'] == 0:
        return ENOTREADY
    if count == 0 or va & (PAGE_SIZE - 1):
        return EINVAL
    # the protect path keeps the pre APP-v1 matrix: RW and NX only
    if flags & ~PROTECT_ALLOWED & MASK64:
        return EINVAL
    end = KERNEL_BASE + (boot['kernel_end'] - boot['kernel_start'])
    if va < KERNEL_BASE or va >= end:
        return EINVAL
    if count >> 52:
        return EINVAL
    if va + count * PAGE_SIZE > end:
        return EINVAL
    status, _ = protect_pass(mem, boot, root, va, count, flags, False)
    if status != OK:
        return status
    return protect_pass(mem, boot, root, va, count, flags, True)[0]


def check_protect(chk, mem, man):
    chk.start('boot protect')
    root = man['kern_pml4']
    pt = man['kern_pt']
    boot = {'kernel_start': KERNEL_START, 'kernel_end': KERNEL_END}
    pristine = mem.snapshot()

    # the arena really maps the kernel base and the stack page above it
    chk.eq(walk(mem, root, PA_MASK, KERNEL_BASE)[1]['pa'], KERNEL_START,
           'the arena maps the kernel base')
    chk.eq(walk(mem, root, PA_MASK, KERNEL_BASE + 0x2000)[1]['pa'], STACK_START,
           'and the stack page')

    # the verification pass builds the whole plan and writes nothing
    status, plan = protect_pass(mem, boot, root, KERNEL_BASE, 2, MAP_RW, False)
    chk.eq(status, OK, 'the kernel pages resolve')
    chk.eq([slot for slot, _ in plan], [pt, pt + 8],
           'the plan names the two kernel leaves')
    chk.eq([entry for _, entry in plan],
           [KERNEL_START | PTE_P | PTE_RW,
            KERNEL_START + 0x1000 | PTE_P | PTE_RW],
           'RW is set and NX is cleared on the kernel pages')
    chk.eq(mem.q(pt), 0x00500001, 'the verification pass writes nothing')
    chk.eq(mem.q(pt + 8), 0x8000000000501003, 'nor does it touch the second leaf')

    # two calls: the kernel pages become RW+executable, the stack RW+NX
    chk.eq(boot_protect(mem, boot, root, KERNEL_BASE, 2, MAP_RW), OK,
           'the kernel pages are protected')
    chk.eq(mem.q(pt), 0x00500003,
           'the read only kernel page becomes writable')
    chk.eq(mem.q(pt + 8), 0x00501003,
           'the non executable kernel page becomes executable')
    chk.eq(mem.q(pt + 16), 0x00502001,
           'the stack leaf is untouched by the kernel call')
    chk.eq(boot_protect(mem, boot, root, KERNEL_BASE + 0x2000, 1,
                        MAP_RW | MAP_NX), OK, 'the stack page is protected')
    chk.eq(mem.q(pt + 16), 0x8000000000502003,
           'the stack page becomes writable and non executable')
    after = bytes(mem.image)
    chk.eq(boot_protect(mem, boot, root, KERNEL_BASE, 2, MAP_RW), OK,
           'a second kernel pass is harmless')
    chk.eq(boot_protect(mem, boot, root, KERNEL_BASE + 0x2000, 1,
                        MAP_RW | MAP_NX), OK, 'so is a second stack pass')
    chk.eq(bytes(mem.image), after, 'and no further byte changes')

    # rejected arguments write nothing
    mem.restore(pristine)
    for va, count, flags, why in (
            (KERNEL_BASE, 0, MAP_RW, 'a zero page count'),
            (KERNEL_BASE + 8, 1, MAP_RW, 'an unaligned start'),
            (KERNEL_BASE, 1, PTE_US, 'flags outside the allowed set'),
            (KERNEL_BASE - PAGE_SIZE, 1, MAP_RW, 'a start below the kernel base'),
            (KERNEL_BASE + 0x3000, 1, MAP_RW, 'a start past the kernel range'),
            (KERNEL_BASE, 1 << 52, MAP_RW, 'a page count that overflows'),
            (KERNEL_BASE, 4, MAP_RW, 'a range that ends past the image')):
        chk.eq(boot_protect(mem, boot, root, va, count, flags), EINVAL,
               '%s is refused' % why)
    chk.eq(mem.q(pt), 0x00500001, 'the argument refusals leave the image alone')

    # all or nothing: page 1 is a hole, so page 0 must not be written
    mem.restore(pristine)
    mem.setq(pt + 8, 0)
    chk.eq(boot_protect(mem, boot, root, KERNEL_BASE, 3, MAP_RW), EINVAL,
           'a hole in the range is refused')
    chk.eq(mem.q(pt), 0x00500001, 'and not one earlier leaf was written')

    # bit 7 of a PT entry is PAT, not PS: it stays a 4 KiB leaf, and the
    # frame it names no longer matches, so the pass reports EIO
    mem.restore(pristine)
    mem.setq(pt + 16, 0x00200000 | PTE_P | PTE_RW | PTE_PS)
    chk.eq(boot_protect(mem, boot, root, KERNEL_BASE, 3, MAP_RW), EIO,
           'the PS bit of a PT entry is PAT, not a large page')
    chk.eq(mem.q(pt), 0x00500001, 'and nothing was written')

    # a real 2 MiB leaf in the PD cannot be split and stops the whole pass
    pdpt = mem.q(root + 511 * 8) & PA_MASK
    pd = mem.q(pdpt + 510 * 8) & PA_MASK
    mem.restore(pristine)
    mem.setq(pd, 0x00200000 | PTE_P | PTE_RW | PTE_PS)
    chk.eq(boot_protect(mem, boot, root, KERNEL_BASE, 3, MAP_RW), ENOTSUP,
           'a 2 MiB leaf in the range is refused')
    chk.eq(mem.q(pt), 0x00500001, 'and not one earlier leaf was written')

    mem.restore(pristine)
    mem.setq(pt + 8, 0x00600000 | PTE_P | PTE_RW)
    chk.eq(boot_protect(mem, boot, root, KERNEL_BASE, 3, MAP_RW), EIO,
           'a leaf that maps the wrong frame is refused')
    chk.eq(mem.q(pt), 0x00500001, 'and nothing was written')

    mem.restore(pristine)
    mem.setq(root + 511 * 8, 0)
    chk.eq(boot_protect(mem, boot, root, KERNEL_BASE, 3, MAP_RW), EINVAL,
           'an unmapped kernel range is refused')

    mem.restore(pristine)
    mem.setq(root + 511 * 8, 0x100000000 | PTE_P | PTE_RW)
    chk.eq(boot_protect(mem, boot, root, KERNEL_BASE, 3, MAP_RW), ENOTSUP,
           'a table page above 4 GiB is refused')

    mem.restore(pristine)
    chk.eq(boot_protect(mem, dict(boot, kernel_end=0), root,
                        KERNEL_BASE, 3, MAP_RW), ENOTREADY,
           'a boot without a kernel range is refused')
    chk.eq(boot_protect(mem, dict(boot, ready=False), root,
                        KERNEL_BASE, 3, MAP_RW), ENOTREADY,
           'a pass before vmm_init is refused')
    chk.eq(mem.q(pt), 0x00500001, 'the refusals leave the image alone')


# ------------------------------------------------------------------
# section 6: machine code assertions over the real function bodies
# ------------------------------------------------------------------
# The host model above proves the algorithms, but a mutation that guts a
# function body (a hook that always succeeds, a map that skips its work)
# would leave the model green. These assertions look at the emitted bytes
# of every function: the instruction sequences the contract demands and
# the call/rip-reference graph between the functions.

def function_bodies(man, img, org):
    """Slice every function body out of the image by manifest address."""
    funcs = sorted((man[name], name)
                   for name in PUBLIC_ENTRIES + INTERNAL_HELPERS)
    bodies = {}
    for index, (addr, name) in enumerate(funcs):
        end = funcs[index + 1][0] if index + 1 < len(funcs) else man['data_start']
        bodies[name] = (addr, img[addr - org:end - org])
    return bodies


def call_targets(addr, body, known):
    """Every E8 rel32 whose computed target is a known function address."""
    out = []
    for i in range(len(body) - 4):
        if body[i] == 0xE8:
            rel = struct.unpack_from('<i', body, i + 1)[0]
            target = addr + i + 5 + rel
            if target in known:
                out.append(target)
    return out


def has_rip_ref(addr, body, target):
    """A rip-relative disp32 inside the body that resolves to the target."""
    for i in range(len(body) - 3):
        disp = struct.unpack_from('<i', body, i)[0]
        if addr + i + 4 + disp == target:
            return True
    return False


def has_abs_ref(body, target):
    """An absolute disp32 equal to the target (fasmg uses it when it fits)."""
    return struct.pack('<I', target & 0xFFFFFFFF) in body


def has_ref_in_range(addr, body, lo, hi):
    """A rip-relative or absolute reference landing inside [lo, hi)."""
    for i in range(len(body) - 3):
        disp = struct.unpack_from('<i', body, i)[0]
        if lo <= addr + i + 4 + disp < hi:
            return True
        if lo <= (disp & MASK64) < hi:
            return True
    return False


def check_bodies(chk, man, img, org, label):
    chk.start('code bodies %s' % label)
    bodies = function_bodies(man, img, org)
    addr_of = {man[name]: name for name in bodies}
    known = set(addr_of)

    def calls(name):
        addr, body = bodies[name]
        return [addr_of[t] for t in call_targets(addr, body, known)]

    def rip(name, symbol):
        addr, body = bodies[name]
        return (has_rip_ref(addr, body, man[symbol])
                or has_abs_ref(body, man[symbol]))

    def rip_field(name, symbol, size):
        addr, body = bodies[name]
        return has_ref_in_range(addr, body, man[symbol], man[symbol] + size)

    # every body that calls another function must reserve the 32 byte
    # shadow space and realign RSP (mm_enter, or sub rsp,40 by hand)
    for name, (addr, body) in sorted(bodies.items()):
        if call_targets(addr, body, known):
            chk.ok(b'\x48\x83\xEC\x28' in body,
                   '%s reserves shadow space before its calls' % name)

    # the failure hook must branch on the decremented countdown, never
    # on the flags of the hits increment
    body = bodies['mm_pmm_hook'][1]
    chk.ok(b'\xFF\xC8' in body, 'the hook decrements the countdown (dec eax)')
    chk.ok(b'\x85\xC0' in body, 'the hook tests the countdown (test eax,eax)')
    chk.ok(b'\xB8\xFE\xFF\xFF\xFF' in body, 'the hook can return ENOMEM')
    chk.ok(rip('mm_pmm_hook', 'test_fail'), 'the hook reads the countdown')
    chk.ok(rip('mm_pmm_hook', 'test_fail_hits'), 'the hook counts the hits')
    # the hits increment clobbers flags, so the branch that follows the
    # decrement must be guarded by a fresh test eax,eax sitting right
    # before the conditional jump; this pins the fix of the task 58
    # flags-clobber defect statically, without executing the body.
    # the match is confined to a 24 byte window right after the dec: it
    # covers the countdown store-back (6), the hits increment (6) and the
    # test+branch (up to 7), so an unrelated 85 C0 75 byte run elsewhere
    # in the body (e.g. inside a displacement) cannot satisfy the check
    dec_at = body.find(b'\xFF\xC8')
    window = body[dec_at + 2:dec_at + 2 + 24] if dec_at >= 0 else b''
    retest = max(window.find(b'\x85\xC0\x75'),
                 window.find(b'\x85\xC0\x0F\x85'))
    chk.ok(dec_at >= 0 and retest >= 0,
           'the hook re-tests the countdown right before its branch')

    # vmm_map_page: ownership checks, offline build, rollback, invlpg
    chk.ok(b'\x41\x0F\x01\x3F' in bodies['vmm_map_page'][1],
           'map invalidates the leaf (invlpg [r15])')
    chk.ok('mm_pmm_alloc_table' in calls('vmm_map_page'),
           'map builds tables through the allocator')
    chk.ok('mm_pmm_drop_table' in calls('vmm_map_page'),
           'map rolls tables back through drop_table')
    chk.ok(rip('vmm_map_page', 'bitmap_allocated'),
           'map checks the allocated bitmap')
    chk.ok(rip('vmm_map_page', 'bitmap_pinned'), 'map checks the pinned bitmap')
    chk.ok(rip_field('vmm_map_page', 'vmm_state', VMM_STATE_SIZE),
           'map reads the vmm state')

    # APP-v1 (task 113): the window refuses US before the flag matrix,
    # the US combination rule only accepts pure US and US|RW|NX, and both
    # table build anchors fold the leaf US into the fresh entry
    body = bodies['vmm_map_page'][1]
    guard = body.find(b'\x49\xF7\xC5\x04\x00\x00\x00\x0F\x85')
    chk.ok(guard >= 0,
           'map tests the leaf US at the window (test r13,4 / jnz)')
    combo = body.find(b'\x48\xA9\x04\x00\x00\x00\x74')
    chk.ok(combo >= 0, 'map branches on the US bit (test rax,4 / jz)')
    chk.ok(b'\x48\xC7\xC1\x04\x00\x00\x00\x48\x39\xC8\x74' in body,
           'map accepts pure US (mov rcx,4 / cmp rax,rcx / je)')
    mix = body.find(b'\x48\xB9\x06\x00\x00\x00\x00\x00\x00\x80\x48\x39\xC8')
    chk.ok(mix >= 0 and (body[mix + 13] == 0x75
                         or body[mix + 13:mix + 15] == b'\x0F\x85'),
           'map accepts US|RW|NX and refuses every other US mix')
    chk.ok(guard >= 0 and combo >= 0 and guard < combo,
           'the window US refusal runs before the flag matrix')
    anchor = (b'\x48\x83\xC8\x03\x4C\x89\xE9\x48\x83\xE1\x04'
              b'\x48\x09\xC8\x48\x89\x06')
    chk.eq(body.count(anchor), 2,
           'both table anchors fold the leaf US into the fresh entry')
    chk.ok(b'\x4C\x89\xE9\x48\x83\xE1\x04' not in bodies['vmm_map_mmio'][1],
           'mmio table links never carry US')

    # FS-v1 M3 (task 133): vmm_map_user_page pins the frozen domain, the
    # mandatory US, the same offline build discipline and anchor 0
    body = bodies['vmm_map_user_page'][1]
    chk.ok(b'\x41\x0F\x01\x3F' in body,
           'user map invalidates the leaf (invlpg [r15])')
    chk.ok('mm_pmm_alloc_table' in calls('vmm_map_user_page'),
           'user map builds tables through the allocator')
    chk.ok('mm_pmm_drop_table' in calls('vmm_map_user_page'),
           'user map rolls tables back through drop_table')
    chk.ok(rip('vmm_map_user_page', 'bitmap_allocated'),
           'user map checks the allocated bitmap')
    chk.ok(rip('vmm_map_user_page', 'bitmap_pinned'),
           'user map checks the pinned bitmap')
    chk.ok(rip_field('vmm_map_user_page', 'vmm_state', VMM_STATE_SIZE),
           'user map reads the vmm state')
    chk.ok(b'\x48\xB8\x00\x00\x40\x00\x01\x00\x00\x00' in body,
           'user map pins the frozen domain base 0x100400000')
    chk.ok(b'\x48\xB8\x00\x00\x80\x00\x01\x00\x00\x00' in body,
           'user map pins the frozen domain limit 0x100800000')
    chk.ok(b'\x49\xF7\xC5\x04\x00\x00\x00\x0F\x84' in body,
           'user map requires US (test r13,4 / jz .permitted)')
    chk.eq(body.count(anchor), 2,
           'user map carries both table US anchors')
    # anchor 0: or qword [rbx+rax*8], 4 opens the shared PML4 slot
    chk.ok(b'\x48\x83\x0C\xC3\x04' in body,
           'user map anchor 0 opens the shared PML4 slot US')
    chk.ok(b'\x48\x83\x0C\xC3\x04' not in bodies['vmm_map_page'][1],
           'the window mapper never rewrites an existing PML4 entry')

    # FS-v1 task 138 W3: vmm_unmap_user_page pins the frozen domain, the
    # effective US requirement, the leaf clear + invlpg, the empty table
    # reclaim through drop_table (counted) and the CR3 flush
    addr, body = bodies['vmm_unmap_user_page']
    chk.ok(b'\x41\x0F\x01\x3C\x24' in body,
           'user unmap invalidates the leaf (invlpg [r12])')
    chk.ok('mm_vmm_resolve' in calls('vmm_unmap_user_page'),
           'user unmap resolves the leaf')
    chk.eq(calls('vmm_unmap_user_page').count('mm_pmm_drop_table'), 2,
           'user unmap reclaims the PT and the PD through drop_table')
    chk.ok('mm_pmm_alloc_table' not in calls('vmm_unmap_user_page'),
           'user unmap never builds a table')
    chk.ok(b'\x48\xB8\x00\x00\x40\x00\x01\x00\x00\x00' in body,
           'user unmap pins the frozen domain base 0x100400000')
    chk.ok(b'\x48\xB8\x00\x00\x80\x00\x01\x00\x00\x00' in body,
           'user unmap pins the frozen domain limit 0x100800000')
    chk.ok(b'\x48\x83\x7C\x24\x38\x01' in body,
           'user unmap requires the effective US (cmp qword [rsp+56],1)')
    chk.ok(b'\x48\xC7\x06\x00\x00\x00\x00' in body,
           'user unmap clears the leaf (mov qword [rsi],0)')
    chk.eq(body.count(b'\x81\xF9\x00\x02\x00\x00'), 2,
           'user unmap scans the PT and the PD for 512 empty entries')
    chk.ok(b'\x0F\x20\xD8' in body and b'\x0F\x22\xD8' in body,
           'user unmap reloads CR3 after an intermediate unlink')
    chk.ok(b'\x4C\x89\xEA' in body,
           'user unmap returns the released frame in rdx (mov rdx,r13)')
    chk.ok(b'\x31\xD2' in body, 'user unmap zeroes rdx on every failure')
    # both reclaimed tables increment the frozen table_drops field
    drops_at = man['vmm_state'] + 48
    incs = 0
    for i in range(len(body) - 3):
        if body[i:i + 3] == b'\x48\xFF\x05' and i + 7 <= len(body):
            disp = struct.unpack_from('<i', body, i + 3)[0]
            if addr + i + 7 + disp == drops_at:
                incs += 1
        if body[i:i + 4] == b'\x48\xFF\x04\x25' and i + 8 <= len(body):
            if struct.unpack_from('<I', body, i + 4)[0] == drops_at:
                incs += 1
    chk.eq(incs, 2, 'user unmap counts both reclaimed tables in table_drops')
    for pattern, what in ((b'\xB8\xFF\xFF\xFF\xFF', 'EINVAL'),
                          (b'\xB8\xFB\xFF\xFF\xFF', 'EPERM'),
                          (b'\xB8\xFA\xFF\xFF\xFF', 'ENOTSUP'),
                          (b'\xB8\xF9\xFF\xFF\xFF', 'ENOTREADY'),
                          (b'\xB8\xF7\xFF\xFF\xFF', 'EIO')):
        chk.ok(pattern in body, 'user unmap can return %s' % what)

    # vmm_map_mmio: the fixed PCD|RW|NX leaf, the reverse ownership check
    # against the eligible bitmap, the EALREADY leaf test, both alignment
    # checks, the heap limit and the core test slot compare, and the same
    # allocator/rollback discipline as vmm_map_page. These byte patterns
    # are what catches a stubbed or weakened body: the host model cannot
    # execute the assembly, so every contract clause is pinned here.
    body = bodies['vmm_map_mmio'][1]
    chk.ok(b'\x41\x0F\x01\x3F' in body,
           'mmio invalidates the leaf (invlpg [r15])')
    chk.ok('mm_pmm_alloc_table' in calls('vmm_map_mmio'),
           'mmio builds tables through the allocator')
    chk.ok('mm_pmm_drop_table' in calls('vmm_map_mmio'),
           'mmio rolls tables back through drop_table')
    chk.ok(rip('vmm_map_mmio', 'bitmap_eligible'),
           'mmio checks the eligible bitmap (reverse ownership)')
    chk.ok(rip_field('vmm_map_mmio', 'vmm_state', VMM_STATE_SIZE),
           'mmio reads the vmm state')
    for pattern, what in (
            (b'\x48\x83\xC8\x13', 'or rax, P|RW|PCD (0x13)'),
            (b'\x48\xB9\x00\x00\x00\x00\x00\x00\x00\x80', 'mov rcx, NX'),
            (b'\x48\x09\xC8', 'or rax, rcx folds NX into the leaf'),
            (b'\x48\x0F\xBA\x26\x00', 'bt [rsi], 0 tests the existing leaf'),
            (b'\x41\xBC\xF8\xFF\xFF\xFF', 'mov r12d, EALREADY'),
            (b'\x49\xF7\xC7\xFF\x0F\x00\x00', 'test r15, 0xFFF (VA alignment)'),
            (b'\x49\xF7\xC6\xFF\x0F\x00\x00', 'test r14, 0xFFF (PA alignment)'),
            (b'\x48\xB8\x00\x00\x00\x01\x00\xC0\xFF\xFF',
             'mov rax, MM_HEAP_LIMIT'),
            (b'\x3D\x82\x01\x00\x00', 'cmp eax, 386 (core test slot)'),
            (b'\x48\x0F\xA3\x1D', 'bt [eligible], rbx')):
        chk.ok(pattern in body, 'mmio %s' % what)

    # mm_bootmap_build: the flag mask rule and the conditional GOP block.
    # Every relaxed clause is pinned here in bytes: the unknown flag bit
    # refusal, the mandatory memory map bit, the framebuffer condition,
    # pitch >= width, the format ceiling and the 32bpp size budget.
    body = bodies['mm_bootmap_build'][1]
    for pattern, what in (
            (b'\x48\xC7\xC2' + BOOTINFO_FLAG_KNOWN.to_bytes(4, 'little')
             + b'\x48\xF7\xD2\x48\x85\xD0\x0F\x85',
             'mov rdx, KNOWN / not / test / jnz refuses unknown flag bits'),
            (b'\x48\xA9\x01\x00\x00\x00',
             'test rax, MEMORY_MAP makes the memory map mandatory'),
            (b'\x48\xA9\x40\x00\x00\x00\x0F\x85',
             'test rax, RAMDISK_SPLIT / jnz rejects split storage outside runtime'),
            (b'\x48\xA9\x02\x00\x00\x00\x75',
             'test rax, FRAMEBUFFER gates the GOP block'),
            (b'\x45\x39\xC2\x0F\x82',
             'cmp pitch, width / jb refuses a short pitch'),
            (b'\x8B\x57\x70\x48\x83\xFA\x02\x0F\x87',
             'mov edx, pixel_format / cmp 2 / ja refuses BltOnly'),
            (b'\x49\xF7\xE1', 'mul height forms the pixel count'),
            (b'\x48\xC7\xC1\x04\x00\x00\x00\x48\xF7\xE1',
             'mul 4 forms the 32bpp budget'),
            (b'\x48\x39\x47\x60\x0F\x82',
             'cmp framebuffer_size, budget / jb refuses a short buffer')):
        chk.ok(pattern in body, 'bootmap %s' % what)

    # unmap: resolve, clear the leaf, invlpg, report the physical address
    chk.ok(b'\x41\x0F\x01\x3C\x24' in bodies['vmm_unmap_page'][1],
           'unmap invalidates the leaf (invlpg [r12])')
    chk.ok('mm_vmm_resolve' in calls('vmm_unmap_page'),
           'unmap resolves the leaf')

    # vmm_init: the actual CR3, CPUID, EFER and the whole stack range
    body = bodies['vmm_init'][1]
    for pattern, what in ((b'\x0F\x20\xC0', 'reads the actual CR3'),
                          (b'\x0F\xA2', 'queries CPUID'),
                          (b'\x0F\x32', 'reads EFER (rdmsr)'),
                          (b'\x0F\x30', 'writes EFER (wrmsr)'),
                          (b'\x41\x0F\x01\x3E',
                           'invalidates every stack page (invlpg [r14])')):
        chk.ok(pattern in body, 'vmm_init %s' % what)
    chk.ok('mm_params_validate' in calls('vmm_init'),
           'vmm_init validates the parameters')
    chk.ok('mm_vmm_resolve' in calls('vmm_init'),
           'vmm_init walks the window slots')

    # the protect pass and its verify/apply call sites
    chk.ok(b'\x41\x0F\x01\x3E' in bodies['mm_vmm_protect_pass'][1],
           'the protect pass invalidates each applied leaf')
    chk.ok('mm_vmm_resolve' in calls('mm_vmm_protect_pass'),
           'the protect pass resolves every page')
    chk.eq(calls('vmm_boot_protect').count('mm_vmm_protect_pass'), 2,
           'boot_protect verifies then applies')

    # APP-v1: the protect path clears RW and NX only, never the US bit of
    # an existing leaf, and its argument matrix stays RW|NX (no US)
    chk.ok(b'\x48\xB9\x02\x00\x00\x00\x00\x00\x00\x80'
           b'\x48\xF7\xD1\x48\x21\xC8' in bodies['mm_vmm_protect_pass'][1],
           'the protect pass masks RW|NX, not the widened MM_MAP_ALLOWED')
    chk.ok(b'\x48\xBA\x02\x00\x00\x00\x00\x00\x00\x80'
           b'\x48\xF7\xD2\x48\x85\xD0' in bodies['vmm_boot_protect'][1],
           'boot_protect validates against RW|NX, a kernel leaf never takes US')
    chk.ok(b'\x48\xB9\x06\x00\x00\x00\x00\x00\x00\x80'
           not in bodies['mm_vmm_protect_pass'][1],
           'the protect pass never loads the widened allowed set')

    # free page: the three bitmaps and the frozen error codes
    for symbol in ('bitmap_eligible', 'bitmap_pinned', 'bitmap_allocated'):
        chk.ok(rip('pmm_free_page', symbol), 'pmm_free_page reads %s' % symbol)
    body = bodies['pmm_free_page'][1]
    for pattern, what in ((b'\xB8\xFF\xFF\xFF\xFF', 'EINVAL'),
                          (b'\xB8\xFB\xFF\xFF\xFF', 'EPERM'),
                          (b'\xB8\xF8\xFF\xFF\xFF', 'EALREADY')):
        chk.ok(pattern in body, 'pmm_free_page can return %s' % what)

    # the allocation path and the RDI saving zero helper
    chk.ok('mm_pfn_alloc' in calls('pmm_alloc_page'),
           'pmm_alloc_page allocates a frame')
    chk.ok('mm_pfn_zero' in calls('pmm_alloc_page'),
           'pmm_alloc_page zeroes the page')
    body = bodies['mm_pfn_zero'][1]
    chk.ok(b'\x57' in body and b'\x5F' in body,
           'mm_pfn_zero saves and restores RDI')
    for helper in ('mm_pmm_hook', 'mm_pfn_alloc', 'mm_pfn_zero'):
        chk.ok(helper in calls('mm_pmm_alloc_table'),
               'alloc_table calls %s' % helper)

    # heap: the default alignment and the growth/rollback call graph
    chk.ok(b'\x41\xBE\x10\x00\x00\x00' in bodies['heap_alloc'][1],
           'heap alignment 0 defaults to 16')
    for helper in ('pmm_alloc_page', 'vmm_map_page', 'vmm_unmap_page',
                   'pmm_free_page'):
        chk.ok(helper in calls('mm_heap_grow'), 'heap growth calls %s' % helper)
    chk.ok(rip('mm_heap_grow', 'heap_grows'), 'heap growth counts successes')

    # heap_selftest: the injection must cross a 2 MiB boundary so the
    # growth really reaches the table allocator (the task 65 defect was
    # an injection inside an existing PT, where the hook never fires)
    addr, body = bodies['heap_selftest']
    for helper in ('heap_alloc', 'heap_get_stats', 'heap_free'):
        chk.ok(helper in calls('heap_selftest'),
               'heap_selftest calls %s' % helper)
    round_up = body.find(b'\x48\x81\xC1\xFF\xFF\x1F\x00')  # add rcx, 0x1FFFFF
    align_dn = body.find(b'\x48\x81\xE1\x00\x00\xE0\xFF')  # and rcx, -0x200000
    chk.ok(round_up >= 0 and align_dn >= 0,
           'heap_selftest rounds the growth up to a 2 MiB boundary')
    # "mov dword [test_fail], imm32" is C7 05 disp32 imm32; the disp is
    # rip relative to the end of the whole ten byte instruction
    arm = disarm = -1
    for i in range(len(body) - 9):
        if body[i] == 0xC7 and body[i + 1] == 0x05:
            disp = struct.unpack_from('<i', body, i + 2)[0]
            if addr + i + 10 + disp == man['test_fail']:
                imm = struct.unpack_from('<I', body, i + 6)[0]
                if imm == 1 and arm < 0:
                    arm = i
                if imm == 0:
                    disarm = i
    chk.ok(arm >= 0, 'heap_selftest arms the hook with countdown 1')
    chk.ok(disarm >= 0, 'heap_selftest disarms the hook afterwards')
    chk.ok(arm >= 0 and disarm > arm,
           'the success-path disarm sits after the arm')
    chk.ok(align_dn >= 0 and arm >= 0 and align_dn < arm,
           'the boundary growth precedes the injection')
    chk.ok(b'\x83\xF8\xFE' in body,
           'heap_selftest expects ENOMEM from the failed growth')


# ------------------------------------------------------------------
# section 7: behavioural coverage lives in the QEMU integration stage
# ------------------------------------------------------------------
# The former in-process execution layer (ctypes mmap arena, relocation
# jump stubs, thunk calls under Rosetta / arch -x86_64, --exec-child)
# has been removed: running kernel machine code inside a host Python
# process turned every probe failure into a host crash report, and
# Rosetta itself is an uncontrollable black box. This script now runs
# end to end on native arm64 python3 and never executes machine code.
#
# The behavioural checks that layer used to carry -- the failure hook
# firing exactly on the N-th armed call, the stats field writes, the
# frozen refusal codes of the VMM/heap paths -- are covered here by the
# pure Python host model against the hand written fixture expectations
# (sections 3-5) and by the static machine code assertions (section 6);
# their end-to-end confirmation on real CPU semantics migrates to the
# QEMU integration run of task 60.


# ------------------------------------------------------------------
# section 8: negative fixtures, a weakened module must be caught
# ------------------------------------------------------------------
# Each fixture copies kernel/mm and tests/stage2-mm into a sandbox, applies
# one single site mutation to vmm.inc, api.inc or bootmap.inc and re-runs
# this checker against the sandbox. The host model transcribes the contract
# instead of executing the assembly, so the detection comes from the
# static byte assertions of section 6: every mutated clause is pinned
# there and must report FAIL.

FIXTURES = [
    # drop PCD from the fixed leaf flags
    ('mmio-pcd', 'kernel/mm/vmm.inc',
     'or      rax, MM_PTE_P or MM_PTE_RW or MM_PTE_PCD',
     'or      rax, MM_PTE_P or MM_PTE_RW'),
    # let eligible (conventional) pages through the reverse ownership check
    ('mmio-eligible', 'kernel/mm/vmm.inc',
     '        bt      qword [mm_bitmap_eligible], rbx\n'
     '        jc      .permitted\n'
     '.mmio_ok:',
     '.mmio_ok:'),
    # drop the existing leaf test, so a duplicate map overwrites the leaf
    ('mmio-ealready', 'kernel/mm/vmm.inc',
     '        bt      qword [rsi], 0\n'
     '        jc      .rollback_already\n',
     ''),
    # drop the VA alignment check (the anchor carries the mmio only slot
    # compare so the identical test inside vmm_map_page is never touched)
    ('mmio-align', 'kernel/mm/vmm.inc',
     '        cmp     eax, MM_CORE_TEST_SLOT\n'
     '        je      .permitted\n'
     '\n'
     '        ; both addresses page aligned\n'
     '        test    r15, MM_PAGE_SIZE-1\n'
     '        jnz     .invalid\n',
     '        cmp     eax, MM_CORE_TEST_SLOT\n'
     '        je      .permitted\n'
     '\n'
     '        ; both addresses page aligned\n'),
    # report the wrong status code for an existing leaf
    ('mmio-ealready-code', 'kernel/mm/vmm.inc',
     'mov     r12d, MM_EALREADY',
     'mov     r12d, MM_EEXIST'),
    # drop the unknown flag bit refusal from the bootmap mask rule
    ('bootmap-unknown', 'kernel/mm/bootmap.inc',
     '        not     rdx\n'
     '        test    rax, rdx\n'
     '        jnz     .invalid\n',
     '        not     rdx\n'
     '        test    rax, rdx\n'),
    # make the GOP zero check unconditional, rejecting a valid handover
    ('bootmap-fbcond', 'kernel/mm/bootmap.inc',
     '        test    rax, MM_BOOTINFO_FLAG_FRAMEBUFFER\n'
     '        jnz     .gop_present\n',
     '        test    rax, MM_BOOTINFO_FLAG_FRAMEBUFFER\n'),
    # drop the pitch >= width compare
    ('bootmap-pitch', 'kernel/mm/bootmap.inc',
     '        cmp     r10d, r8d\n'
     '        jb      .invalid                ; pitch must cover the width\n',
     ''),
    # raise the format ceiling so BltOnly slips through
    ('bootmap-format', 'kernel/mm/bootmap.inc',
     '        cmp     rdx, MM_GOP_PIXEL_FORMAT_MAX\n',
     '        cmp     rdx, MM_GOP_PIXEL_BLT_ONLY\n'),
    # drop the 32bpp size budget compare
    ('bootmap-size', 'kernel/mm/bootmap.inc',
     '        cmp     qword [rdi + MM_BOOTINFO.gop_framebuffer_size], rax\n'
     '        jb      .invalid\n',
     ''),
    # APP-v1 (task 113): open the public window to user mappings
    ('us-window-open', 'kernel/mm/vmm.inc',
     '        test    r13, MM_MAP_US\n'
     '        jnz     .permitted\n',
     ''),
    # drop the first US propagation anchor (the offline build link)
    ('us-anchor1-drop', 'kernel/mm/vmm.inc',
     '        ; APP-v1 anchor 1: a new intermediate entry carries the leaf US\n'
     '        mov     rcx, r13\n'
     '        and     rcx, MM_PTE_US\n'
     '        or      rax, rcx\n',
     ''),
    # drop the second US propagation anchor (the atomic publish)
    ('us-anchor2-drop', 'kernel/mm/vmm.inc',
     '        ; APP-v1 anchor 2: the publish entry carries the leaf US too\n'
     '        mov     rcx, r13\n'
     '        and     rcx, MM_PTE_US\n'
     '        or      rax, rcx\n',
     ''),
    # widen the legal user mix so US|RW slips through the combination
    # rule (the anchor carries the map_page only test/jz preamble so the
    # identical rule inside vmm_map_user_page is never touched)
    ('us-combo-drift', 'kernel/mm/vmm.inc',
     '        test    rax, MM_MAP_US\n'
     '        jz      .flags_ok\n'
     '        mov     rcx, MM_MAP_US\n'
     '        cmp     rax, rcx\n'
     '        je      .flags_ok\n'
     '        mov     rcx, MM_MAP_US or MM_MAP_RW or MM_MAP_NX\n',
     '        test    rax, MM_MAP_US\n'
     '        jz      .flags_ok\n'
     '        mov     rcx, MM_MAP_US\n'
     '        cmp     rax, rcx\n'
     '        je      .flags_ok\n'
     '        mov     rcx, MM_MAP_US or MM_MAP_RW\n'),
    # drop US from the allowed flag set in the contract constant
    ('us-allowed-drift', 'kernel/mm/api.inc',
     'MM_MAP_ALLOWED = MM_MAP_RW or MM_MAP_NX or MM_MAP_US',
     'MM_MAP_ALLOWED = MM_MAP_RW or MM_MAP_NX'),
    # let the protect pass clear the US bit of an existing leaf
    ('protect-mask-drift', 'kernel/mm/vmm.inc',
     '        mov     rcx, MM_MAP_RW or MM_MAP_NX\n',
     '        mov     rcx, MM_MAP_ALLOWED\n'),
    # let boot_protect accept US flags on a kernel leaf
    ('boot-protect-us-open', 'kernel/mm/vmm.inc',
     '        mov     rdx, MM_MAP_RW or MM_MAP_NX\n',
     '        mov     rdx, MM_MAP_ALLOWED\n'),
    # FS-v1 M3 (task 133): make US optional inside the user domain
    ('user-us-optional', 'kernel/mm/vmm.inc',
     '        test    r13, MM_MAP_US\n'
     '        jz      .permitted\n',
     ''),
    # drop anchor 0, so the shared PML4 slot stays supervisor and every
    # Ring 3 access to a freshly mapped user page would fault
    ('user-anchor0-drop', 'kernel/mm/vmm.inc',
     '        or      qword [rbx + rax*8], MM_PTE_US\n',
     ''),
    # widen the frozen domain limit to the public window limit (the
    # r15 compare keeps the anchor unique to vmm_map_user_page now that
    # vmm_unmap_user_page pins the same limit with r12)
    ('user-domain-drift', 'kernel/mm/vmm.inc',
     '        mov     rax, MM_USER_VA_LIMIT\n'
     '        mm_native_range_limit r15\n'
     '        cmp     r15, rax\n',
     '        mov     rax, MM_WINDOW_LIMIT\n'
     '        mm_native_range_limit r15\n'
     '        cmp     r15, rax\n'),
    # FS-v1 task 138 W3: drop the effective US requirement, so a
    # supervisor leaf planted inside the domain could be torn down
    ('unmap-user-us-drop', 'kernel/mm/vmm.inc',
     '        cmp     qword [rsp+32+24], 1      ; effective US must be set\n'
     '        jne     .permitted\n',
     ''),
    # drop the leaf invalidation of the user teardown
    ('unmap-user-invlpg-drop', 'kernel/mm/vmm.inc',
     '        invlpg  [r12]\n'
     '        mov     r13, qword [rsp+32+48]',
     '        mov     r13, qword [rsp+32+48]'),
    # keep the emptied PT pinned forever: the reclaim call disappears
    ('unmap-user-pt-drop-removed', 'kernel/mm/vmm.inc',
     '        mov     qword [rbx + rax*8], 0    ; unlink the empty PT\n'
     '        mov     rcx, r14\n'
     '        call    mm_pmm_drop_table\n',
     '        mov     qword [rbx + rax*8], 0    ; unlink the empty PT\n'
     '        mov     rcx, r14\n'),
    # widen the user teardown domain to the public window limit (the
    # r12 compare is unique to vmm_unmap_user_page)
    ('unmap-user-domain-drift', 'kernel/mm/vmm.inc',
     '        mov     rax, MM_USER_VA_LIMIT\n'
     '        mm_native_range_limit r12\n'
     '        cmp     r12, rax\n',
     '        mov     rax, MM_WINDOW_LIMIT\n'
     '        mm_native_range_limit r12\n'
     '        cmp     r12, rax\n'),
    # drop the CR3 flush after an intermediate unlink
    ('unmap-user-flush-drop', 'kernel/mm/vmm.inc',
     '        mov     rax, cr3\n'
     '        mov     cr3, rax\n',
     ''),
]


def run_fixtures(chk, root):
    chk.start('negative fixtures')
    checker = root / 'tests' / 'stage2-mm' / 'check.py'
    host = find_host()
    fdir = fasm2_dir()
    for name, rel, old, new in FIXTURES:
        with tempfile.TemporaryDirectory(prefix='stage2-mm-%s-' % name) as tmp:
            tree = Path(tmp)
            (tree / 'kernel').mkdir(parents=True)
            shutil.copytree(root / 'kernel' / 'mm', tree / 'kernel' / 'mm')
            shutil.copytree(root / 'tests' / 'stage2-mm',
                            tree / 'tests' / 'stage2-mm')
            target = tree / rel
            text = target.read_text(encoding='utf-8')
            if text.count(old) != 1:
                chk.ok(False, 'fixture %s: %d occurrences of the anchor'
                       % (name, text.count(old)))
                continue
            target.write_text(text.replace(old, new), encoding='utf-8')
            cmd = [sys.executable, str(checker), '--root', str(tree),
                   '--no-fixtures']
            env = dict(os.environ)
            env['FASMG'] = host
            env['FASM2_DIR'] = str(fdir)
            proc = subprocess.run(cmd, env=env, capture_output=True,
                                  text=True)
            output = (proc.stdout or '') + (proc.stderr or '')
            caught = (proc.returncode != 0 and 'FAIL' in output
                      and 'did not assemble' not in output)
            chk.ok(caught, 'fixture %s is caught (exit %d)'
                   % (name, proc.returncode))


# ------------------------------------------------------------------
# driver
# ------------------------------------------------------------------

def main(argv):
    global ROOT, TESTS, BUILD
    keep = '--keep' in argv
    verbose = '--verbose' in argv
    no_fixtures = '--no-fixtures' in argv
    if '--root' in argv:
        ROOT = Path(argv[argv.index('--root') + 1]).resolve()
        TESTS = ROOT / 'tests' / 'stage2-mm'
        BUILD = ROOT / 'build' / 'stage2-b'
    if '--out' in argv:
        BUILD = Path(argv[argv.index('--out') + 1]).resolve()
    chk = Checker()
    print('stage 2 memory management, independent layout tests')
    images = {}
    for org, label in ((0, 'flat'), (KERNEL_BASE, 'kernel base')):
        tag = 'flat' if org == 0 else 'kernel'
        img, text = assemble(org, tag)
        images[org] = img
        man = load_manifest(img)
        check_image(chk, man, img, org, label)
        check_bodies(chk, man, img, org, label)
        if verbose:
            print(text)
    man = load_manifest(images[0])
    check_contract(chk, man)
    mem = Mem(images[0])
    check_pmm(chk, mem, man)
    check_fixtures(chk, mem, man)
    check_ramdisk(chk, images[0], man)
    check_query(chk, mem, man)
    check_map(chk, mem, man)
    check_map_us(chk, mem, man)
    check_map_user(chk, mem, man)
    check_unmap_user(chk, mem, man)
    check_map_mmio(chk, mem, man)
    check_unmap(chk, mem, man)
    check_protect(chk, mem, man)
    check_heap(chk, mem, man)
    if not no_fixtures:
        run_fixtures(chk, ROOT)
    ok = chk.report()
    if not keep:
        for path in sorted(BUILD.glob('mmprobe-*')):
            path.unlink()
    print('layout tests %s' % ('PASSED' if ok else 'FAILED'))
    return 0 if ok else 1


if __name__ == '__main__':
    try:
        sys.exit(main(sys.argv[1:]))
    except SystemExit:
        raise
    except Exception:
        traceback.print_exc()
        sys.exit(2)
