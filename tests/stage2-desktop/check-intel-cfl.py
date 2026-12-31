#!/usr/bin/env python3
"""Exercise Coffee Lake DP via a simulated register file and a real 4K GOP."""
import argparse
import array
import io
import re
import struct
from contextlib import contextmanager
import os
from pathlib import Path
import runpy
import shutil
import subprocess
import tempfile
import time
from types import SimpleNamespace
import wave

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
nec = runpy.run_path(str(HERE / 'check-nec8-image.py'))
hw = nec['HW']
ROOT = hw['REPO']
DRIVER = 'drivers/video/intel-cfl.inc'
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))


def motion_fixture():
    """A flat panel changes iff one translated corner crosses a color boundary."""
    def panel(x, y):
        return (x // 1280, y // 512) if x < 2560 else (2, 0)

    cases = ['        dd 16,0,0,0']  # first paint learns the source
    for dx, dy in [(0, 8), (-5, -9), (0, 3), (-11, 5), (11, -5), (0, -40), (12, 94), (-16, 0)]:
        kept = copied = 0
        for y in range(0, 992, 8):
            if not 0 <= y + dy <= 992 - 8:
                continue
            for x in range(0, 3808, 16):
                if not 0 <= x + dx <= 3808 - 16:
                    continue
                color = panel(x, y)
                if all(panel(x + dx + a, y + dy + b) == color for a in (0, 15) for b in (0, 7)):
                    kept += 1
                else:
                    copied += 1
        cases.append(f'        dd {dx},{dy},{kept},{copied}')
    return (HERE/'motion-4k-fixture.inc').read_text().replace('; GENERATED_PANEL_MOTION', '\n'.join(cases))


def edid_fixtures():
    def block(*data):
        return bytes(data).ljust(127, b'\0') + bytes([-sum(data) & 255])

    def base(count):
        return block(0, *([255] * 6), 0, *([0] * 10), 1, 4, *([0] * 106), count)

    def emit(name, *blocks, extra=0):
        # The modeled EEPROM size is independent of base byte 126.
        return (f'        db {len(blocks) - 1 + extra}\n{name}:\n'
                + ''.join('        db ' + ','.join(map(str, b)) + '\n' for b in blocks))

    def displayid(version, payload, *, bad_sum=False):
        section = bytes([version, len(payload), 3, 0]) + payload
        assert len(payload) <= 121
        # Always fix the outer EDID checksum, even for a bad inner checksum.
        return block(0x70, *section, (-sum(section) + bad_sum) & 255)

    embedded = bytes([0x81, 0, 4, 0x23, 9, 4, 1])
    bad_sections = (
        displayid(0x20, embedded, bad_sum=True),
        displayid(0x30, embedded),                           # unknown version
        displayid(0x13, bytes([0x7f, 0, 4, 0x23, 9, 4, 1])),  # unrelated block
        displayid(0x20, bytes([0x81, 0, 4, 0x23, 9, 2, 1])),  # 44.1 kHz only
        displayid(0x20, embedded + bytes([0x81, 0])),        # partial header
        displayid(0x20, embedded + bytes([0x7f, 0, 1])),     # exceeds section
        displayid(0x13, embedded + bytes([0x81, 0, 1, 0x41])),  # CTA overrun
        displayid(0x20, bytes([0x81, 0, 3, 0x23, 9, 4, 1, 0, 0])),
        block(0x70, 0x20, 122, 3, 0, *embedded),            # no inner sum space
    )
    # End the last SAD exactly before the inner checksum at offset 126.
    full = bytes([0x7f, 0, 106]) + bytes(106) + bytes([0x81, 0, 2, 0x41, 16]) + embedded
    stereo = block(2, 3, 8, 0, 0x23, 9, 4, 1)
    corrupt = bytearray(stereo)
    corrupt[-1] ^= 1
    override = block(2, 3, 7, 0, 0xe2, 0x78, 3)
    broken = bytearray(override)
    broken[-1] ^= 1
    # Expected effective count, number of reads, PCM, physical EEPROM blocks.
    # An extra stereo block in the negative cases catches an over-read.
    overrides = (
        (3, 4, True, base(1), override, block(2, 3, 0), stereo),
        (1, 2, False, base(2), block(2, 3, 7, 0, 0xe2, 0x78, 1), stereo),
        (2, 3, True, base(2), block(2, 3, 7, 0, 0xe2, 0x78, 0), stereo),
        (1, 2, False, base(1), block(2, 2, 7, 0, 0xe2, 0x78, 2), stereo),
        (1, 2, False, base(1), block(2, 3, 6, 0, 0xe2, 0x78, 2), stereo),
        (1, 2, False, base(1), block(2, 3, 9, 0, 0x41, 16, 0xe2, 0x78, 2), stereo),
        (1, 2, False, base(1), block(2, 3, 8, 0, 0xe2, 0x78, 2, 0x41), stereo),
        (1, 2, False, base(1), block(2, 3, 10, 0, 0xe2, 0x78, 2, 0xe2, 0x78, 2), stereo),
        (1, 4, False, base(1), broken, stereo),
        (2, 3, False, base(2), block(2, 3, 0), override, stereo),
        (1, 2, False, base(1), displayid(0x20, bytes([0x81, 0, 3, 0xe2, 0x78, 2])), stereo),
    )
    override_data = 'fixture_overrides:\n' + ''.join(
        f'        db {last},{reads},{int(pcm)}\n' + emit(f'fixture_override_{i}', *blocks)
        for i, (last, reads, pcm, *blocks) in enumerate(overrides)
    ) + 'fixture_overrides_end:\n'
    return (
        emit('fixture_single', base(1), stereo)
        + emit('fixture_displayid13', base(1), displayid(0x13, embedded))
        + emit('fixture_displayid_bad', base(len(bad_sections)), *bad_sections)
        + emit('fixture_displayid20', base(2), bad_sections[0], displayid(0x20, full))
        + emit('fixture_empty', base(0))
        + emit('fixture_basic', base(1), block(2, 3, 0, 0x40))
        + emit('fixture_multi', base(7),
               block(0xf0, 2, 2, 2, 2, 2, 2),               # block map
               block(2, 3, 14, 0, 0x29, 8, 4, 1, 9, 2, 1, 9, 4, 2),
               corrupt,                                      # checksum failure
               block(2, 3, 9, 0x40, 0x23, 9, 4, 1, 0x42),  # overrun after LPCM
               block(2, 3, 9, 0, 0x24, 9, 4, 1, 0),         # partial second SAD
               block(2, 3, 13, 0, 0x41, 16, 0x26, 17, 4, 1, 15, 7, 7),
               stereo)
        + emit('fixture_invalid', base(5),
               block(2, 3, 128, 0x40), block(2, 3, 3, 0x40),
               block(2, 3, 8, 0, 0x23, 0x89, 4, 1),
               block(2, 3, 8, 0, 0x23, 9, 0x84, 1),
               block(2, 3, 8, 0, 0x23, 9, 4, 0x81))
        + override_data
        + emit('fixture_max', base(255), extra=255)
        + '        repeat 255\n        db 0x70, 126 dup 0, 0x90\n        end repeat\n'
    )


@contextmanager
def machine(art, output, disk):
    # Use the common USB-only launcher for both FIFO and socket monitors.
    launcher = hw['launcher']
    esp = launcher['make_esp'](str(art), str(output))
    shutil.copyfile(disk, Path(esp) / 'EFI/RAMDISK.IMG')
    cpu = 'max' if art.name == 'panel' else 'qemu64,+popcnt,-ssse3'
    cfg = SimpleNamespace(qemu='qemu-system-x86_64', cpu=cpu, mem=512,
                          smp=4, disk=None, desktop=True, display='none', hold_power=True, pcm_device='hda',
                          pcm_audio=f'wav,path={art / "stereo.wav"},out.frequency=48000')
    cmd = launcher['qemu_argv'](cfg, str(art), esp, machine='q35')
    cmd[cmd.index('virtio-vga,xres=2048,yres=1536')] = 'VGA,vgamem_mb=64,xres=3840,yres=2160'
    with (art / 'qemu.log').open('w') as log:
        proc = subprocess.Popen(cmd, cwd=art, stdout=log, stderr=subprocess.STDOUT)
        try:
            yield
        finally:
            hw['stop_qemu'](proc)


def check(work, bin_dir):
    driver = (ROOT / 'kernel' / DRIVER).read_text()
    audio_path = 'drivers/audio/hda-dp.inc'
    audio = (ROOT / 'kernel' / audio_path).read_text()
    hda_path = 'drivers/audio/hda.inc'
    hda = (ROOT / 'kernel' / hda_path).read_text()
    simulated = driver.replace('call    pci_cfg_read', 'call    fixture_cfl_cfg')
    cursor = 'drivers/video/intel-cfl-cursor.inc'
    wc = 'drivers/video/intel-cfl-wc.inc'
    ggtt = 'drivers/video/intel-cfl-ggtt.inc'
    flip = 'drivers/video/intel-cfl-flip.inc'
    blt = 'drivers/video/intel-cfl-blt.inc'
    memory = 'drivers/video/intel-cfl-blt-memory.inc'
    commands = 'drivers/video/intel-cfl-blt-commands.inc'
    # Observe the addresses of actual CPU flush instructions. The engine
    # model consumes each line once as it decodes the real BLT packets.
    mark = """
        mov     rcx,VIDEO_CANVAS_VA
        neg     rcx
        add     rcx,rax
        shr     rcx,6
        cmp     rcx,3840*2160/16
        jae     @f
        inc     byte [fixture_bcs_lines+rcx]
        jmp     .marked"""
    edits = [
        (commands, 'clflushopt [rax]', 'clflushopt [rax]' + mark + 'opt\n@@:\n        inc dword [fixture_bad_line]\n.markedopt:'),
        (commands, 'clflush [rax]', 'clflush [rax]' + mark + 'legacy\n@@:\n        inc dword [fixture_bad_line]\n.markedlegacy:'),
        (blt, 'call    bcs_publish_pixels', 'call    fixture_bcs_publish'),
        (memory, 'add     rdx,[mm_high_free]', '''add     rdx,[mm_high_free]
        cmp     byte [fixture_pair_low],0
        je      @f
        mov     edx,8192
@@:'''),
        (blt, 'call    bcs_pair_bind', 'call    fixture_pair_bind'),
        (memory, 'call    bcs_tables', 'call    fixture_padded_tables'),
        (memory, 'call    pci_cfg_read', 'mov     eax,6'),
        (memory, 'mov     r12,BCS_REG_BASE', """lea     r12,[fixture_bcs]
        mov     dword [r12+0x50e0],7
        mov     dword [r12+0x9c],0x200"""),
        (memory, 'call    vmm_map_mmio', 'xor     eax,eax'),
        (memory, 'call    vmm_unmap_page', 'xor     eax,eax'),
        (blt, 'mov     dword [rdi+0x1188],0x10001',
         'mov     dword [rdi+0x1188],0x10001\n        mov     dword [rdi+0x2044],1'),
        (blt, 'mov     dword [rdi+0x1188],0x10000',
         'mov     dword [rdi+0x1188],0x10000\n        mov     dword [rdi+0x2044],0'),
        (blt, 'call    bcs_bind\n        jc      .bad', 'call    fixture_bcs_bind\n        jc      .bad'),
        (blt, 'bcs_poll:\n        video_enter',
         'bcs_poll:\n        video_enter\n        call    fixture_bcs_poll'),
        ('drivers/video/gop-framebuffer.inc', 'video_gop_present:',
         (HERE/'compose-stripes-fixture.inc').read_text()
         + motion_fixture()
         + (HERE/'upload-4k-fixture.inc').read_text()
         + (HERE/'scale-4k-fixture.inc').read_text()
         + (HERE/'regions-4k-fixture.inc').read_text()
         + (HERE/'scaled-stripes-fixture.inc').read_text() + 'video_gop_present:'),
        # A loaded host can run the entire BSP in one timeslice before
        # scheduling the first AP. During the synthetic parity checks
        # only, let one offered lane claim real rows first. No fake
        # completions or helper counts, and no waiting in live frames.
        ('video/parallel.inc', '.out:\n        mov     eax,ebx', '''.out:
        test    ebx,ebx
        jz      .ready
        cmp     byte [fixture_check_parallel],0
        je      .ready
        mov     ecx,1000000
.wait_claim:
        cmp     [video_smp_cursor],r12d
        jne     .ready
        pause
        dec     ecx
        jnz     .wait_claim
.ready:
        mov     eax,ebx'''),
        ('drivers/video/gop-framebuffer.inc', '.seed:',
         '.seed:\n        sub     rsp,40\n        mov     byte [fixture_check_parallel],1\n        call    fixture_compose\n        call    fixture_scale_4k\n        call    fixture_reduce_4k\n        call    fixture_scaled\n        mov     byte [fixture_check_parallel],0\n        add     rsp,40'),
        (ggtt, 'call    pci_cfg_read', 'mov     eax,0x80'),
        (ggtt, 'mov     r14,CFL_GTT_VA', '''lea     r14,[fixture_gtt]
        cmp     qword [rsp+112],0x898000
        jne     @f
        lea     r14,[fixture_pointer_gtt]
@@:
        cmp     qword [rsp+112],0x8b0000
        jne     @f
        lea     r14,[fixture_pair_gtt]
@@:'''),
        (ggtt, 'mov     r15,CFL_TLB_VA', 'lea     r15,[fixture_tlb]'),
        (ggtt, 'lea     rdx,[r12+0x101000]\n        call    vmm_map_mmio', 'call    fixture_flip_map'),
        (ggtt, 'add     rdx,[rsp+112]\n        call    vmm_map_mmio', 'add     rdx,[rsp+112]\n        call    fixture_flip_map'),
        (ggtt, 'lea     rcx,[r14+rbx]\n        call    vmm_unmap_page', 'dec     dword [fixture_flip_maps]'),
        (ggtt, 'mov     rcx,r15\n        call    vmm_unmap_page', 'dec     dword [fixture_flip_maps]'),
        (ggtt, 'call    mm_vmm_resolve', 'call    fixture_flip_resolve'),
        (flip, 'call    cfl_flip_mirror', 'call    fixture_flip_mirror'),
        (flip, 'call    cfl_back_alloc', 'call    fixture_flip_alloc'),
        (flip, 'mov     rax,[video_gop_va]', 'mov     rax,[video_shadow_ptr]'),
        (flip, 'je      .ready\n        video_enter', 'je      .ready\n        video_enter\n        call    fixture_flip_vblank'),
        ('video/gop-update.inc', '        add     ecx, 32', '        add     ebx,32\n        add     ecx, 32'),
        ('video/frame-clock.inc', '        inc     qword [video_frame_count]', '''        inc     qword [video_frame_count]
        test    al,0x60
        jz      @f
        video_enter
        lea     rsi,[.compose_message]
        call    com1_puts
        video_leave
        jmp     @f
.compose_message db 13,10,'CFL-COMPOSE-AP',13,10,0
@@:'''),
        (wc, 'call    pci_cfg_read', 'call    fixture_cfl_cfg'),
        (wc, 'call    mm_vmm_resolve\n        test    eax,eax\n        jnz     .out\n        cmp     qword [rsp+40],CFL_WC_LARGE',
         'call    fixture_wc_resolve\n        test    eax,eax\n        jnz     .out\n        cmp     qword [rsp+40],CFL_WC_LARGE'),
        (wc, '.ok:\n        clc', '.ok:\n        lock inc dword [fixture_wc_cpus]\n        clc'),
        ('core/foundation.inc', 'call    cfl_wc_init', 'call    fixture_wc_boot'),
        (cursor, 'call    vmm_map_mmio', 'call    fixture_cursor_map'),
        (cursor, 'call    vmm_unmap_page', 'dec     dword [fixture_cursor_pages]'),
        (cursor, 'mov     r13,CFL_CURSOR_VA', 'lea     r13,[fixture_cursor_store]'),
        # Measure the actual comparison span, then check every logical
        # pixel against the shadow independently of the runtime statistics.
        # Count stores at the physical copy, separately from logical damage.
        ('video/gop-update.inc', '        mov     ecx, [rsp]\n        rep     movsd',
         '        mov     ecx, [rsp]\n        lock add [fixture_scaled_pixels],ecx\n        rep     movsd'),
        # The other destination is the final row itself. Count actual
        # bytes advanced, including the unaligned leading and trailing pixels.
        ('video/gop-update.inc', '.shuffled:', '''.shuffled:
        cmp     dword [rsp+4],1
        jne     @f
        mov     rax,rdi
        sub     rax,r11
        shr     rax,2
        lock add [fixture_direct_pixels],eax
        lock add [fixture_scaled_pixels],eax
@@:'''),
        ('video/gop-shuffle.inc', '.reduce_pairs:', '''        lea     eax,[rsi+4]
        sub     eax,ecx
        and     eax,-8
        lock add [fixture_reduce_columns],eax
.reduce_pairs:'''),
        # Fold per-stripe comparison counts only after each worker completes.
        ('video/gop-update.inc', '.narrow:', '.narrow:\n        mov     dword [rsp+36],0'),
        ('video/gop-update.inc', '.wide_find:', '.wide_find:\n        inc     dword [rsp+36]'),
        ('video/gop-update.inc', '.restore:', '''.restore:
        mov     edx,[rsp+36]
        lock add [fixture_scaled_vectors],edx'''),
        ('video/gop-update.inc', '.wide_double:', '''        mov     edx,r9d
        and     edx,-8
        lock add [fixture_double_columns],edx
.wide_double:'''),
        # Count actual vectorized columns once per run, before vertical reuse.
        ('video/gop-shuffle.inc', '.pairs:', '''        lea     eax,[rsi+4]
        sub     eax,ecx
        and     eax,-8
        lock add [fixture_wide_columns],eax
.pairs:'''),
        ('video/gop-shuffle.inc', 'jz      .vector', 'jz      .count_narrow'),
        ('video/gop-shuffle.inc', '.vector:', '''.count_narrow:
        mov     eax,esi
        sub     eax,ecx
        lock add [fixture_shuffle_pixels],eax
.vector:'''),
        ('video/gop-update.inc', 'video_gop_native:', """video_gop_native:
        mov     qword [fixture_compare_bytes],0"""),
        ('video/gop-update.inc', 'video_native_range:', """video_native_range:
        push    rbx
        xor     ebx,ebx"""),
        ('video/gop-update.inc', '        pop     r12', """        pop     r12
        lock add [fixture_compare_bytes],rbx
        pop     rbx"""),
        # One counter per worker. Count AVX2 even when a mixed pair
        # branches back to advance after its per-lane stores.
        # Charge actual streamed stores, including both peeled edges.
        ('video/gop-avx2.inc', '        vmovntdq [r8+rcx+off],ymm9',
         '        add     ebx,32\n        vmovntdq [r8+rcx+off],ymm9'),
        ('video/gop-avx2.inc', '        vmovntdq [r8+rcx],xmm9',
         '        add     ebx,16\n        vmovntdq [r8+rcx],xmm9'),
        ('video/gop-avx2.inc', 'advance:', 'advance:\n        add     ebx,32'),
        ('video/gop-update.inc', '        add     ecx,64', '        add     ebx,64\n        add     ecx,64'),
        ('video/gop-update.inc', '        add     ecx,32', """        add     ebx,32
        add     ecx,32"""),
        ('video/gop-update.inc', '.done:\n        video_leave', """.done:
        cmp     byte [video_scan_task],VIDEO_SCAN_NATIVE
        jne     .skip_trace
        cmp     byte [cfl_flip_copy],0
        je      .compare
        call    fixture_flip_pixels
        jmp     .skip_trace
.compare:
        cmp     byte [video_gop_present_kind],VIDEO_DIRTY_BANDS
        jne     .skip_trace
        mov     rsi,[video_canvas_ptr]
        mov     rdi,[video_shadow_ptr]
        mov     ecx,[video_canvas_stride]
        imul    ecx,[video_logical_height]
        shr     ecx,3
        repe    cmpsq
        jne     .stale
        cmp     dword [video_frame_helpers],0
        je      .serial
        lea     rsi,[.parallel_trace]
        call    com1_puts
        cmp     qword [video_frame_bytes],512*1024
        jb      .stale
.serial:
        mov     r14,[fixture_compare_bytes]
        cmp     [video_damage_bytes],r14d
        jne     .stale
        cmp     [video_frame_bytes],r14
        lea     rsi,[.ok_trace]
        je      .print_trace
.stale:
        lea     rsi,[.bad_trace]
.print_trace:
        call    com1_puts
        mov     eax,r14d
        call    com1_puthex
        jmp     .skip_trace
.parallel_trace db 13,10,'CFL-PARALLEL',13,10,0
.ok_trace db 13,10,'CFL-DAMAGE ',0
.bad_trace db 13,10,'CFL-STALE ',0
.skip_trace:
        video_leave"""),
        # Model a final motion report coalesced with the release. The
        # previous visible position is (+96,+64). No intermediate paint
        # can occur before the production release handler runs.
        ('app/window.inc', 'call    app_window_drag_finish', '''cmp     qword [app_drag_saved],0
        je      @f
        cmp     byte [fixture_pair_tries],0
        jne     @f
        sub     ecx,96
        sub     edx,64
@@:
        call    app_window_drag_finish'''),
        # Substitute a parked test root only for the first resolver call.
        # Keep the normal walker, alias translation and fault handling.
        ('app/block-reserve.inc', '        mov     rdi,rdx\n        call    mm_vmm_resolve\n        cmp     eax,MM_ENOENT',
         '        mov     rdi,rdx\n        call    fixture_upload_resolve\n        cmp     eax,MM_ENOENT'),
        ('app/app.inc', '        mov     rcx,[rdx+rax*8]\n        test    cl,MM_PTE_P',
         '        inc     dword [fixture_upload_leaves]\n        mov     rcx,[rdx+rax*8]\n        test    cl,MM_PTE_P'),
        ('app/window-upload.inc', '        add     r11d,r13d',
         '        add     r11d,r13d\n        inc     dword [fixture_upload_reports]'),
        ('app/window-upload.inc', '        call    video_join',
         '        call    video_join\n        mov     [fixture_upload_helpers],r8d'),
        ('app/window-upload.inc', '        rep     movsq',
         '        lock inc dword [fixture_upload_dense]\n        lock add dword [fixture_upload_bytes],960\n        rep     movsq'),
        ('app/window-upload-avx2.inc', '        vmovdqu ymm0,[rdx+r9]',
         '        lock inc dword [fixture_upload_wide]\n        vmovdqu ymm0,[rdx+r9]'),
        ('app/window-upload-avx2.inc', '        vmovdqu [rdi+r9],ymm0',
         '        lock add dword [fixture_upload_bytes],64\n        vmovdqu [rdi+r9],ymm0'),
        ('app/window-upload.inc', '        movdqu  [rdi+r9],xmm0',
         '        lock add dword [fixture_upload_bytes],64\n        movdqu  [rdi+r9],xmm0'),
        ('app/window-upload.inc', '        rep     movsb\n        pop     rdi',
         '        lock add [fixture_upload_bytes],ecx\n        rep     movsb\n        pop     rdi'),
        ('app/window-upload.inc', '        rep     movsb\n        xor     eax,eax',
         '        lock add [fixture_upload_bytes],ecx\n        rep     movsb\n        xor     eax,eax'),
        ('app/window-tiles.inc', '        call    video_dispatch', """        mov     dword [fixture_compose_work],eax
        call    video_dispatch
        mov     dword [fixture_compose_work+4],eax"""),
        ('app/window.inc', '        call    app_motion_end', """        call    app_motion_end
        video_enter
        lea     rsi,[.budget_text]
        call    com1_puts
        mov     rax,[fixture_compose_work]
        call    com1_puthex
        video_leave
        jmp     @f
.budget_text db 13,10,'CFL-DRAG-WORK ',0
@@:"""),
        ('app/window-tiles.inc', '.extend_copy:\n        shl     eax,4',
         '.extend_copy:\n        lock add [fixture_motion_direct],eax\n        shl     eax,4'),
        ('app/window-tiles.inc', '.canvas:\n        lea     r8,[rsi+rbx*4]',
         '.canvas:\n        lock inc dword [fixture_compared]\n        lea     r8,[rsi+rbx*4]'),
        ('app/window-tiles.inc', '        je      .canvas                 ; one match proves nothing',
         '        je      .canvas\n        lock inc dword [fixture_motion_probes]'),
        ('app/window-damage.inc', 'app_client_span:', '''app_client_span:
        mov     eax,r8d
        sub     eax,r10d
        imul    eax,r9d
        add     [fixture_replay_pixels],eax'''),
        ('app/window-replay.inc', '.ok:\n        mov     byte [app_replaying],0', """.ok:
        cmp     qword [app_replay_grab],0
        je      @f
        lea     rsi,[.replay]
        call    com1_puts
        mov     eax,[video_damage_bytes]
        call    com1_puthex
        jmp     @f
.replay db 13,10,'CFL-REPLAY ',0
@@:
        mov     byte [app_replaying],0"""),
        ('app/window-drag.inc', 'app_drag_strip:', """app_drag_strip:
        mov     eax,r8d
        imul    eax,r9d
        shl     eax,2
        add     [fixture_drag_bytes],rax"""),
        ('app/window.inc', 'call    app_overlay_trim', """call    app_overlay_trim
        cmp     byte [app_overlay_changed],APP_OVERLAY
        jne     @f
        cmp     byte [video_gpu_dirty],VIDEO_DIRTY_BANDS
        jne     @f
        lea     rsi,[.popup_trace]
        call    com1_puts
        mov     eax,[video_damage_bytes]
        call    com1_puthex
        jmp     @f
.popup_trace db 13,10,'CFL-OVERLAY ',0
@@:"""),
        ('app/window.inc', 'call    app_drag_scroll', """mov     qword [fixture_drag_bytes],0
        call    app_drag_scroll
        jc      .full
        cmp     dword [app_drag_moved],APP_DRAG_FINAL
        jne     @f
        lea     rsi,[.last_test]
        call    com1_puts
@@:
        lea     rsi,[.drag_test]
        call    com1_puts
        mov     rax,[fixture_drag_bytes]
        call    com1_puthex
        jmp     .drag_ready
.last_test db 13,10,'CFL-DRAG-FINAL',13,10,0
.drag_test db 13,10,'CFL-DRAG-RECT ',0
.drag_ready:
        clc"""),
        (audio_path, audio, audio.replace('[irq_tick_count]', '[fixture_time]').replace(
            'mov     r14,HDA_MMIO', '''mov     r14,HDA_MMIO
        cmp     byte [fixture_in_test],0
        je      @f
        lea     r14,[fixture_regs]
@@:''')),
        (DRIVER, driver, simulated),
        (DRIVER, 'mov     r15, [mm_boot_state + MM_BOOT_STATE.bootinfo_phys]',
         'lea     r15, [fixture_vbt_boot]'),
        (DRIVER, 'add     rax,[irq_tick_count]', 'add     rax,[fixture_time]'),
        (DRIVER, 'call    vmm_map_mmio', 'call    fixture_cfl_map'),
        (DRIVER, 'call    vmm_unmap_page', 'dec     dword [fixture_mapped]'),
        (DRIVER, 'call    cfl_match_pipe', 'lea     r14, [fixture_regs]\n        call    cfl_match_pipe'),
        (DRIVER, 'mov     [rsi], r13d', 'call    fixture_cfl_aux'),
        ('drivers/video/intel-cfl-link.inc', 'mov     r15, [irq_tick_count]',
         'mov     r15, [fixture_time]'),
        ('drivers/video/intel-cfl-link.inc', 'mov     rax, [irq_tick_count]\n        cmp',
         'mov     rax, [fixture_time]\n        cmp'),
        ('drivers/video/intel-cfl-link.inc', 'mov     [rdi + CFL_TP], eax\n        mov     eax, [rdi + CFL_TP]\n        mov     ebp, 16',
         'mov     [rdi + CFL_TP], eax\n        or      dword [rdi], 0x80\n        mov     ebp, 16'),
        # Use RAM for WALLCLK and W1C only during early register tests.
        # Afterwards drive QEMU's HDA DMA with the unmodified VMODE binary.
        (hda_path, hda, hda.replace('mov     rax,HDA_MMIO', '''mov     rax,HDA_MMIO
        cmp     byte [fixture_in_test],0
        je      @f
        lea     rax,[fixture_regs]
@@:''')),
        # During the late-display case substitute only the hardware scan
        # between the production HDA cache lookup and its completion.
        (hda_path, '        jnz     .cached', '''        jnz     .cached
        cmp     byte [fixture_cnp_replay],0
        je      @f
        inc     byte [fixture_cnp_replay]
        call    hda_select_codec
        mov     r15d,1
        test    eax,eax
        cmovnz  r15d,eax
        jmp     .finish
@@:'''),
        (hda_path, 'mov     byte [rdx+3],1ch', '''mov     byte [rdx+3],1ch
        cmp     byte [fixture_in_test],0
        je      @f
        mov     byte [rdx+3],0
        mov     byte [fixture_hda_reads],0
@@:'''),
        # Model the stream handshakes in the BAR, not the driver's
        # decisions. The live QEMU controller bypasses these callbacks.
        *((hda_path, f'mov     ecx,HDA_WAIT\n.{phase}:\n        test    byte [rdx]',
           f'mov     ecx,HDA_WAIT\n        call    fixture_hda_reset\n.{phase}:\n        test    byte [rdx]')
          for phase in ('stop', 'assert', 'release')),
        (hda_path, '.running:\n        mov     eax,[rdx]',
         '.running:\n        call    fixture_hda_run\n        mov     eax,[rdx]'),
        ('drivers/audio/volume.inc', 'call    app_copy_from_user', 'call    fixture_dp_copy'),
        # cfl_init runs before desktop_start_timer. Check the delay request
        # in the codec model without relying on the inactive LAPIC timer.
        ('drivers/audio/hda-output.inc', 'jmp     pcm_io_delay', 'jmp     fixture_dp_settle'),
        ('drivers/audio/hda-codec.inc', 'hda_verb:', '''hda_verb:
        cmp     byte [fixture_in_test],0
        jne     fixture_dp_verb'''),
        (DRIVER, 'cfl_init:', (HERE / 'intel-dp-route-fixture.inc').read_text()
         + (HERE / 'intel-ddc-fixture.inc').read_text() + '\n'
         + (HERE / 'intel-dp-audio-fixture.inc').read_text()
         + (HERE / 'intel-dp-pcm-fixture.inc').read_text()
         + (HERE / 'intel-dp-wake-fixture.inc').read_text()
         + (HERE / 'intel-cursor-fixture.inc').read_text()
         + (HERE / 'intel-wc-fixture.inc').read_text()
         + (HERE / 'intel-flip-fixture.inc').read_text()
         + (HERE / 'intel-pitch-fixture.inc').read_text() + '\n'
         + (HERE / 'intel-blt-fixture.inc').read_text()
         + (HERE / 'intel-vbt-fixture.inc').read_text()
         + (HERE / 'intel-aux-fixture.inc').read_text()
         + (HERE / 'intel-cfl-rebind-fixture.inc').read_text()
         + (HERE / 'intel-cfl-discovery-fixture.inc').read_text()
         + (HERE / 'intel-cfl-fixture.inc').read_text() + '\ncfl_init:'),
        ('video/data.inc', 'cfl_active:             db 0', '''cfl_active:             db 0
align 8
fixture_upload_active db 0
fixture_upload_fault db 0
align 8
fixture_upload_root dq 0
fixture_upload_leaves dd 0
align 4
fixture_scaled_pixels dd 0
fixture_reduce_columns dd 0
fixture_direct_pixels dd 0
fixture_double_columns dd 0
fixture_wide_columns dd 0
fixture_scaled_vectors dd 0
fixture_shuffle_pixels dd 0
fixture_upload_reports dd 0
fixture_upload_helpers dd 0
fixture_upload_dense dd 0
fixture_upload_count dd 0
fixture_upload_bytes dd 0
fixture_upload_wide dd 0
align 4096
fixture_opregion rb 12288
fixture_upload_source rb 2*4096
fixture_upload_pml4 rq 512
fixture_upload_pdpt rq 512
fixture_upload_pd rq 512
fixture_upload_pt rq 16*512
fixture_compare_bytes dq 0
fixture_drag_bytes dq 0
fixture_compose_work dq 0
fixture_flip_maps dd 0
fixture_flip_bad_leaf db 0
fixture_flip_delay db 0
fixture_flip_tries db 0
fixture_pair_tries db 0
fixture_pair_low db 0
fixture_mirror_seen db 0
align 4096
fixture_pointer_gtt: rb 4096
fixture_pair_gtt: rb 69632
fixture_gtt: rb 69632
fixture_tlb: rb 4096
fixture_bcs: rb 6*4096
fixture_trial rb 80*32*4
fixture_bcs_lines rb 3840*2160/16
fixture_bad_line dd 0
fixture_scale_checked db 0
fixture_check_parallel db 0
fixture_scale_task rb window_tid-window_mode+8
align 4
fixture_replay_pixels dd 0
fixture_compared dd 0
fixture_motion_direct dd 0
fixture_motion_probes dd 0
fixture_draw_frame db CPU_FRAME_SIZE dup 0
align 16
fixture_scale_source rd 257*153
fixture_compose_width dd 0
fixture_compose_rows rq 733*VIDEO_SPANS
fixture_wc_cpus dd 0
fixture_wc_fail db 0
fixture_in_test db 0
fixture_vbt_boot rb sizeof.K64BOOTINFO
fixture_vbt_desc rb 40
fixture_asls dd 0
fixture_aux_seen db 0
fixture_aux_bad db 0
fixture_aux_header dd 0
fixture_aux_status dd 0
fixture_aux_errors db 0
fixture_requests db 0
fixture_controls:
fixture_vendor db 0x10
fixture_index db 0x22
fixture_ctl db 0x45
fixture_xmit db 0xc0
fixture_mux db 0
fixture_tag db 0x52
fixture_format dw 0x4011
fixture_channels db 5
fixture_digital db 0xa1
fixture_slots db 0x70,0x60,0x50,0x40,0x30,0x20,0x10,0
fixture_packet db 1,2,3,4,5,6,7,8,9,10,11,12,13,14
fixture_original rb 32
fixture_fail_verb dd 0
fixture_fail_skip db 0
fixture_fail_mode db 0
fixture_hits db 0
fixture_fixed db 0
fixture_bind_writes dd 0
fixture_settled db 0
fixture_bad_format db 0
fixture_dp_wcap dd 0x40060d
fixture_dp_cvt_wcap dd 0x611
fixture_dp_amp_caps dd 0x80000f07
fixture_dp_gain dw 0x8582
fixture_dp_fault db 0
fixture_dp_sets db 0
fixture_dp_last_set dd 0
fixture_dp_power dq 0
fixture_dp_power_order dd 0
fixture_dp_power_fault db 0
fixture_power_reads dd 0
fixture_power_nid db 0
fixture_power_reply dd 0
fixture_analog_fail db 0
fixture_analog_tag db 0
fixture_copies dd 0
fixture_sample dd 0x76541234
fixture_pin db 5
fixture_cvt db 2
fixture_sel db 1
fixture_ddc_address dd 0
fixture_ddc_payload dd 0
fixture_ddc_stops dd 0
fixture_ddc_wait db 0
fixture_ddc_issued db 0
fixture_ddc_queries db 0
fixture_ddc_zero db 0
fixture_ddc_delay_read db 0
fixture_ddc_compact db 0
fixture_mot db 0
fixture_segment db 0
fixture_nack db 0
fixture_segments dd 0
fixture_aborts dd 0
fixture_reads dd 0
fixture_short dd -1
fixture_cap db 16
fixture_slice db 0
fixture_abort_expected db 0
fixture_truncate dd -1
fixture_overrun dd -1
fixture_dpcd_partial db 0
fixture_offset dd 0
fixture_data dq fixture_single
''' + edid_fixtures() + '''
fixture_link_reply dd 0x00148400
fixture_igd dd 0x3e928086
fixture_map_calls dd 0
fixture_mapped dd 0
fixture_cursor_pages dd 0
fixture_cursor_fail dd -1
fixture_cursor_store rb 16384
fixture_fail_at dd 0
fixture_lock dd 0
align 4096
fixture_time dq 0
fixture_error dd 0
fixture_writes dd 0
fixture_reject db 0
fixture_pattern db 0
fixture_regs rb 0xc5000'''),
        ('desktop/desktop.inc', 'call    cfl_init', 'call    fixture_cfl'),
        ('drivers/video/gop-framebuffer.inc', '        jmp     video_gop_present\n.out:',
         '        cmp     byte [fixture_in_test], 0\n        je      video_gop_present\n.out:'),
    ]
    output = hw['fixture_kernel'](work, bin_dir, edits)
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", '-iK64_GOP_4K = 1',
                    ROOT / 'kernel/boot/bootx64.asm', output / 'BOOTX64.EFI'],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {f'/PROGRAMS/{p}.BIN': files[f'/PROGRAMS/{p}.BIN']
                for p in ('LAUNCHER', 'TERM', 'HWPROBE', 'VMODE')}
    # Exercise the standard 4K font selection on the hardware report.
    # The second boot below also covers a volume with no optional fonts.
    uhd = {p: f for p, f in files.items() if p.startswith('/FONTS/UHD/')}
    assert {'/FONTS/UHD/UI8.A4', '/FONTS/UHD/UI16.A4'} <= uhd.keys()
    manifest.update(uhd)
    auto = work / 'autorun.dat'
    auto.write_text('/PROGRAMS/TERM.BIN "--exec /programs/hwprobe.bin --audio" 0\n')
    manifest['/SETTINGS/AUTORUN.DAT'] = auto
    disk = work / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work / 'guest'
    serial = art / 'serial.log'
    report = nec['report_probe']([
        (0, 'HWPROBE  CPU 4/4 online'),
        (1, 'Output   3840x2160  32bpp BGRX  pitch 15360 B  GOP  DP-B 60.000Hz'),
        # The mirror test ends on a newly adopted, never retrained link.
        (2, 'Desktop  3840x2160  32bpp BGRX  pitch 15360 B  540MHz x4 OK VMODE F8'),
        (4, 'HDA codec 1AF4:0012 CAD=0 OUT=03 HP=00 LINE=00 AUTO=00 DP 48k stereo'),
    ], native=True, coverage=True)
    with machine(art, output, disk):
        def probe(ppm):
            log = serial.read_bytes() if serial.exists() else b''
            if b'MOTION-4K-FAIL' in log:
                raise ValueError(log[log.index(b'MOTION-4K-FAIL'):][:140])
            if b'CFL-REGISTERS-FAIL' in log:
                raise ValueError(log[log.index(b'CFL-REGISTERS-FAIL'):][:140])
            ready = (b'CFL-REGISTERS-OK', b'CFL-DISCOVERY-OK', b'CFL-SOURCE-OK', b'CFL-FRAMING-OK',
                     b'CFL-VBT-OK', b'CFL-AUX-OK', b'CFL-DDC-OK', b'CFL-DP-RECHECK-OK',
                     b'CNP-LATE-AUDIO-OK', b'CNP-STREAM-OK')
            return all(marker in log for marker in ready) and report(ppm)
        hw['wait_frame'](art, 'report', probe)
    for path in uhd:
        del manifest[path]
    auto.write_text('/PROGRAMS/VMODE.BIN "" 0\n')
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    panel = nec['viewport_probe']([
        (138, 'Intel DP-B   Pipe A   8 bpc   AUX C', '326684', 'f0f0f0'),
        (164, 'Refresh: 60.000 Hz', '121212', 'f0f0f0'),
        (190, 'Link: 540 MHz x4', '121212', 'f0f0f0'),
        (216, 'Link matched and locked', '326684', 'f0f0f0'),
        (242, 'Frame counter: 0', '121212', 'f0f0f0'),
        (268, 'F7 DP audio: off', '121212', 'f0f0f0'),
    ], [(196, 132)], native=True)
    art = work / 'panel'
    with machine(art, output, disk):
        # The physical Intel codec is unavailable in QEMU. Seed just the
        # ready indication for VMODE, then verify the stereo DMA output.
        ready = nec['viewport_probe']([
            (268, 'F7 DP audio: stereo 48 kHz', '326684', 'f0f0f0'),
        ], [(196, 132)], native=True)
        hw['wait_frame'](art, 'vmode', ready)
        hw['monitor'](art, 'sendkey f8 40')
        done = nec['viewport_probe']([
            (293, 'F8  Repeat left / right test', '121212', 'e2e4e8'),
        ], [(204, 132)], native=True)
        hw['wait_frame'](art, 'played', done)
        hw['monitor'](art, 'sendkey f7 40')
        hw['wait_frame'](art, 'disabled', panel)
        # The modeled codec exists only during the register tests. The
        # live VM has no physical CNP HDA, so F7 must report and recover.
        hw['monitor'](art, 'sendkey f7 40')
        unavailable = nec['viewport_probe']([
            (268, 'F7 DP audio: HDA unavailable', 'b63a47', 'f0f0f0'),
        ], [(196, 132)], native=True)
        hw['wait_frame'](art, 'audio-unavailable', unavailable)
        hw['monitor'](art, 'sendkey f7 40')
        hw['wait_frame'](art, 'audio-off', panel)
        inset_label = nec['viewport_probe']([(16, 'View: Inset panel', '326684', 'f0f0f0')],
                                            [(516, 132)], native=True)

        wc_label = nec['viewport_probe']([(256, 'Framebuffer: PAT WC', '326684', 'f0f0f0')],
                                         [(516, 132)], native=True)

        def inset(ppm):
            if not (panel(ppm) and inset_label(ppm) and wc_label(ppm)):
                return False
            _, _, rgb = hw['runtime']['parse_ppm'](ppm)
            def pixel(x, y):
                at = (3840*y+x)*3
                return rgb[at:at+3].hex()
            return (pixel(192, 2024) == '505f7e' and pixel(224, 2037) == '006400'
                    and pixel(3647, 2051) == '505f7e' and pixel(1620, 2052) != '000000'
                    and pixel(1620, 2159) != '000000' and pixel(0, 2024) != '000000')

        fit = nec['viewport_probe']([(16, 'View: Fit', '326684', 'f0f0f0')],
                                    [(516, 132)], native=True)

        def taskbar(ppm, safe=False):
            w, h, rgb = hw['runtime']['parse_ppm'](ppm)
            if (w, h) != (3840, 2160):
                return False
            def pixel(x, y):
                at = (w*y + x)*3
                return rgb[at:at+3].hex()
            if safe:
                return (pixel(192, 2027) == '505f7e' and pixel(221, 2039) == '006400'
                        and pixel(1620, 2051) == '586786' and pixel(1620, 2052) == '000000'
                        and pixel(1620, 2159) == '000000')
            return (pixel(0, 2132) == '505f7e' and pixel(32, 2145) == '006400'
                    and pixel(3839, 2159) == '505f7e')

        def native(ppm):
            return panel(ppm) and fit(ppm) and taskbar(ppm)

        hw['wait_frame'](art, 'edge-boot', native)
        # Bottom clipping must not inset the sides, resample the picture
        # or leave the pointer stranded below the accessible work area.
        def move_axis(delta, horizontal=False):
            while delta:
                step = max(-120, min(120, delta))
                hw['monitor'](art, f'mouse_move {step} 0' if horizontal else f'mouse_move 0 {step}')
                time.sleep(.08)
                delta -= step
        def bottom(height, tip):
            def check(ppm):
                if not panel(ppm):
                    return False
                rgb = hw['runtime']['parse_ppm'](ppm)[2]
                def pixel(x, y):
                    at = (3840*y+x)*3
                    return rgb[at:at+3].hex()
                return (pixel(0, height-28) == '505f7e' and pixel(32, height-15) == '006400'
                        and pixel(3839, height-1) == '505f7e' and pixel(1620, 2159) != '000000'
                        and pixel(517, tip) == '000000' and pixel(518, tip-2) == 'ffffff'
                        and pixel(523, tip-14) == 'ffffff' and pixel(524, tip-16) == '000000')
            return check
        move_axis(2159 - 387)
        hw['wait_frame'](art, 'last-row-arrow', bottom(2160, 2159))
        def corner(ppm):
            rgb = hw['runtime']['parse_ppm'](ppm)[2]
            def sample(dx, dy):
                i = (3840*(2159-dy) + 3839-dx)*3
                return rgb[i:i+3].hex()
            return (sample(0, 0) == '000000' and sample(1, 2) == 'ffffff'
                    and sample(6, 14) == 'ffffff' and sample(7, 16) == '000000')
        move_axis(3839 - 517, True)
        hw['wait_frame'](art, 'bottom-right-arrow', corner)
        move_axis(517 - 3839, True)
        hw['wait_frame'](art, 'corner-erased', bottom(2160, 2159))
        for key, height, tip in [('pgup', 2128, 2127), ('up', 2127, 2126),
                                 ('down', 2128, 2126), ('pgdn', 2160, 2126)]:
            hw['monitor'](art, f'sendkey {key} 40')
            # Restoring the full height makes the stationary arrow upright again.
            hw['wait_frame'](art, 'edge-'+key, bottom(height, tip) if key != 'pgdn' else native)
        move_axis(2071 - 2126)
        hw['monitor'](art, 'sendkey end 40')
        hw['wait_frame'](art, 'calibrated', bottom(2072, 2071))
        move_axis(120)
        hw['monitor'](art, 'sendkey end 40')
        time.sleep(.2)
        hw['wait_frame'](art, 'clamped', bottom(2072, 2071))
        move_axis(387 - 2071)
        hw['monitor'](art, 'sendkey home 40')
        hw['wait_frame'](art, 'reset-bottom', native)
        print('PASS full-width taskbar, visible last-row arrow, keyboard steps, End, USB clamp and Home')
        # Toggle to the legacy canvas and back. The same glyphs must
        # match both the scaled viewport and the native 1:1 coordinates.
        link_line = [(138, 'Intel DP-B   Pipe A   8 bpc   AUX C', '326684', 'f0f0f0')]
        hw['monitor'](art, 'sendkey f6 40')
        hw['wait_frame'](art, 'fit', nec['viewport_probe'](link_line, [(196, 132)]))
        hw['monitor'](art, 'sendkey f6 40')
        hw['wait_frame'](art, 'native', native)
        hw['monitor'](art, 'sendkey f9 40')
        hw['wait_frame'](art, 'safe', lambda ppm: taskbar(ppm, safe=True))
        hw['monitor'](art, 'sendkey f9 40')
        hw['wait_frame'](art, 'fit-again', native)
        print('PASS VMODE F9, 4K launcher and bottom edge at native size and inside Safe Area')
        print('PASS native 3840x2160 Coffee Lake desktop and F6 round trip', flush=True)
        # Grab the title using the USB mouse and verify both directions
        # while the button is held. A full repaint must not mask a failure
        # to use the saved rectangle. Compare the vacated area to its
        # pre-drag pixels after the window returns.
        def send(cmd):
            hw['monitor'](art, cmd)
            time.sleep(.25)
        for step in ('mouse_move -100 -100', 'mouse_move -100 -100', 'mouse_move 0 -70'):
            send(step)
        before = hw['capture'](art, name='before-drag.ppm')
        replay_at = (art / 'serial.log').stat().st_size
        send('mouse_button 1')
        send('mouse_move 96 64')
        hw['wait_frame'](art, 'moving', nec['viewport_probe'](link_line, [(292, 196)], native=True))
        send('mouse_move -96 -64')
        hw['wait_frame'](art, 'returned', panel)
        # Explicit small moves cannot be hidden by USB report coalescing.
        # Check both directions before the variable-speed burst.
        send('mouse_move 4 2')
        hw['wait_frame'](art, 'small', nec['viewport_probe'](link_line, [(200, 134)], native=True))
        send('mouse_move -4 -2')
        hw['wait_frame'](art, 'small-return', panel)
        # Feed a burst without waiting for a repaint after each report.
        # Intermediate frames may be dropped. The two endpoints must
        # still land on the exact pixels while the grab remains live.
        burst_at = (art / 'serial.log').stat().st_size
        for sign, endpoint in [(1, (292, 180)), (-1, (196, 132))]:
            for _ in range(24):
                hw['monitor'](art, f'mouse_move {4*sign} {2*sign}')
                time.sleep(.012)
            hw['wait_frame'](art, f'burst-{sign}', nec['viewport_probe'](
                link_line, [endpoint], native=True))
        burst_end = (art / 'serial.log').stat().st_size
        send('mouse_move 96 64')
        hw['wait_frame'](art, 'pre-release', nec['viewport_probe'](link_line, [(292, 196)], native=True))
        send('mouse_button 0')
        hw['wait_frame'](art, 'release-endpoint', panel)
        send('mouse_move -96 -64')
        after = hw['capture'](art, name='released.ppm')
        trace = (art/'serial.log').read_bytes()
        assert trace[burst_end:].count(b'CFL-DRAG-FINAL') == 1, trace[-1000:]
        replay = re.findall(rb'CFL-REPLAY 0x([0-9A-F]{16})', trace[replay_at:burst_at])
        assert replay and 0 < int(replay[0], 16) < 2*1024*1024, trace[replay_at:burst_at]
        print('PASS 4K title capture without wallpaper repaint, damage bytes', int(replay[0], 16))
        burst = trace[burst_at:burst_end].count(b'CFL-DRAG-RECT')
        assert 2 <= burst <= 48, burst
        print('PASS 48 USB motion reports, both 4K endpoints, saved drag updates', burst)
        traffic = [int(n, 16) for n in re.findall(rb'CFL-DRAG-RECT 0x([0-9A-F]{16})', trace)]
        assert 8*(570*366 - 474*302) in traffic, traffic
        assert b'COMPOSE-STRIPES-OK' in trace and b'COMPOSE-STRIPES-FAIL' not in trace, trace[-700:]
        # A cold or large client must actually use an AP. Do not demand
        # an IPI from an already cached small translation. Inspect the
        # exact budget passed to video_dispatch and its real offer count.
        def budgets(data):
            return [(int(bg, 16), int(work, 16), int(offers, 16))
                    for bg, offers, work in re.findall(
                        rb'CFL-DRAG-RECT 0x([0-9A-F]{16})\s+CFL-DRAG-WORK 0x([0-9A-F]{8})([0-9A-F]{8})', data)]
        samples = budgets(trace[replay_at:])
        assert len(samples) == len(traffic), (samples, traffic)
        cold, reverse, right, left = budgets(trace[replay_at:burst_at])
        assert cold[1] == 570*342*4 and max(cold[2], reverse[2]) == 1, (cold, reverse)
        large_frames = trace[replay_at:burst_at].split(b'CFL-DRAG-RECT ')[1:3]
        assert any(b'CFL-COMPOSE-AP' in frame for frame in large_frames), large_frames
        for bg, work, offers in samples:
            assert 0 < work <= cold[1] and offers <= work // (512*1024), (bg, work, offers)
        for bg, work, offers in (right, left):
            assert bg == 8*(570*366-566*364) and work < 512*1024 and not offers, (bg, work, offers)
        assert len(budgets(trace[burst_at:burst_end])) == burst, samples
        print('PASS serial/SMP composition, large-drag AP, cold and 4x2 client work bytes',
              cold[1], right[1], left[1], 'burst offers', sum(t[2] for t in budgets(trace[burst_at:burst_end])))
        assert b'UPLOAD-4K-OK-AVX2' in trace and b'UPLOAD-4K-FAIL' not in trace, trace[-700:]
        print('PASS 4K AVX2/SSE2 BLIT, 518400 unchanged groups on AVX2, SMP and serial, 16 walks + 8084 adjacent PTE checks, repeat 0 stores, two changes 128 bytes, no partial fault and 32400 dense runs, one full report and five gapped reports')
        assert b'MOTION-4K-OK' in trace and b'MOTION-4K-FAIL' not in trace, trace[-700:]
        band = [int(n, 16) for n in re.findall(rb'MOTION-BAND 0x([0-9A-F]{16})', trace)]
        assert band == [6732, 363, 7093, 363], band
        print('PASS 3072x256 live band update, repaint, stationary edit and reversal comparisons', band)
        print('PASS 3817x997 motion, 29875 cold vs 363 warm, first reversal 728, 9 panel translations, live edits, edges and helper budget')
        print('PASS mixed diagonal shifts +5/+3 and -7/-5, 29511 and 29151 source mismatches, '
              '364 and 724 canvas comparisons, repeated shift reuses all 29512 decisions')
        print('PASS textured drag reuses 29512 copy decisions, 29387 on new aligned shifts both ways, '
              'same first pixel, relearned colors across shifts and edges')
        assert b'REGIONS-4K-OK' in trace and b'REGIONS-4K-FAIL' not in trace, trace[-700:]
        print('PASS 4K sparse regions, two pixels sample 365 vs 7462320, clipped text, crossed lines and overflow')
        assert b'REPLAY-4K-OK' in trace, trace[-700:]
        print('PASS 4K retained client, 31369 vs 8081520 sampled pixels, overlapping exposures, matte, title and source damage')
        assert b'SCALE-4K-OK' in trace and b'SCALE-4K-FAIL' not in trace, trace[-700:]
        print('PASS 4K maximized SMP matches full fit, one source pixel, 13x13 target, 832 damage bytes')
        if b'SCALED-STRIPES-FAIL' in trace:
            raise AssertionError(trace.split(b'SCALED-STRIPES-FAIL')[0][-200:])
        assert b'SCALED-STRIPES-OK' in trace, trace[-700:]
        assert b'SHUFFLE-ROWS-OK' in trace, trace[-700:]
        assert b'REDUCE-4K-OK' in trace and b'REDUCE-4K-FAIL' not in trace, trace[-1000:]
        print('PASS 3840x2160 Safe Area, 6718464 direct AVX2 pixels, zero staged copies, full output and shadow parity')
        assert b'FRACTIONAL-AVX2-OK' in trace, trace[-700:]
        print('PASS 3840 BGRX and 2880 RGBX column maps, 1382400 and 1032192 AVX2 columns')
        assert b'SCALED-AVX2-OK' in trace, trace[-700:]
        print('PASS scaled AVX2 and fallback, 98304 clean comparisons, 737280 duplicated columns per format, 2:1 and fractional reduction, YMM9/YMM10')
        print('PASS SSSE3 and scalar parity, edge clamps, padded pitch, XMM preservation and 737280 vector pixels per 2x pass')
        assert b'NATIVE-MASKS-OK' in trace, trace[-700:]
        assert b'RGBX-MASKS-OK' in trace, trace[-700:]
        assert b'SSE2-AVX2-MASKS-OK' in trace, trace[-700:]
        print('PASS padded native BGRX and RGBX, 65536 masks per format on SSE2 and AVX2, pair guards, 32-byte tails and streaming')
        print('PASS scaled SMP BGRX enlargement, RGBX reduction, odd width, sparse/full parity and padding')
        print('PASS separated edges at 2x write 49152 of 12582912 output bytes, repeat writes zero')
        assert b'CFL-PARALLEL' in trace, trace[-700:]
        print('PASS 4K parallel partial frames', trace.count(b'CFL-PARALLEL'), 'drag background bytes', min(traffic), max(traffic))
        assert b'CFL-STALE' not in trace, trace[-700:]
        spans = [int(n, 16) for n in re.findall(rb'CFL-DAMAGE 0x([0-9A-F]{16})', trace)]
        assert any(0 < n <= 16384 for n in spans), spans
        # An exact four-pixel by two-pixel step used to submit at least
        # the whole 570x366 client and title. Check the span traffic of
        # those steps which did not get combined with another report.
        def measured(source):
            return [(int(m, 16), int(n, 16)) for m, n in re.findall(
                rb'CFL-DRAG-RECT 0x([0-9A-F]{16})\s+CFL-DRAG-WORK 0x[0-9A-F]{16}\s+(?:CFL-PARALLEL\s+)?CFL-DAMAGE 0x([0-9A-F]{16})', source)]
        final = measured(trace[burst_end:].split(b'CFL-DRAG-FINAL', 1)[1])
        assert final and final[0][0] == 8*(570*366 - 474*302) and 0 < final[0][1] <= 680*430*4, final
        moves = measured(trace)
        large = [n for m, n in moves if m == 8*(570*366-474*302)]
        assert large and all(0 < n <= 680*430*4 for n in large), moves
        small = [n for m, n in moves if m == 8*(570*366-566*364)]
        if small:
            assert max(small) < 570*366*4, small
        print('PASS 4K damage bytes, (96,64)', large, '(4,2)', (min(small), max(small)) if small else 'coalesced')
        print('PASS 4K comparison counters and full shadow parity', len(spans), min(spans), max(spans))
        crop = hw['runtime']['crop']
        assert crop(before, 760, 200, 75, 280) == crop(after, 760, 200, 75, 280)
        print('PASS 4K USB title drag, saved rectangle and restoration after release')
        # VMODE reads the BSP ring via the real display syscall. A fallback
        # string alone must not satisfy the data-row assertion.
        send('sendkey f11 40')
        hw['wait_frame'](art, 'frame-timing', nec['viewport_probe']([
            (14, 'GOP frame timing', '326684', 'f0f0f0'),
            (46, 'Budget 16.7 ms', '121212', 'f0f0f0'),
            (108, 'Composition', '121212', 'f0f0f0'),
            (160, 'Drag sample to submit', '121212', 'f0f0f0'),
            (258, 'Deferred ', '121212', 'f0f0f0'),
            (310, 'Space: sample', '121212', 'f0f0f0'),
        ], [(196, 132)], native=True))
        send('sendkey esc 40')
        hw['wait_frame'](art, 'timing-back', panel)
        print('PASS VMODE frame timing snapshot and USB keyboard return')

        def flip_label(name, label, bg='e2e4e8'):
            hw['wait_frame'](art, name, nec['viewport_probe'](
                [(188, 'F12  '+label, '121212', bg)], [(524, 132)], native=True))

        flip_label('flip-idle', 'Try page flips')
        send('sendkey f12 40')
        flip_label('flip-on', 'Flip live / Off', 'daeefa')
        def copy_label(name, label, color='326684'):
            hw['wait_frame'](art, name, nec['viewport_probe'](
                [(210, label, color, 'f0f0f0')], [(516, 132)], native=True))

        copy_label('blt-idle', 'B  Try GPU copy')
        send('sendkey b 40')
        # One occupied PTE must allow the single private target to run.
        copy_label('blt-single', 'B  GPU copy live / Off')
        send('sendkey b 40')
        copy_label('blt-single-off', 'B  Try GPU copy')
        send('sendkey b 40')
        copy_label('blt-live', 'B  Dual GPU copy / Off')
        dual_start = (art / 'serial.log').stat().st_size
        # The small updates from VMODE labels alone may now be below
        # the offload threshold. Drive real large displacements through
        # both buffers with a title grab and verify each endpoint.
        send('mouse_button 1')
        for i, (dx, dy, endpoint) in enumerate(((96, 64, (292, 196)), (96, 64, (388, 260)),
                                                 (-96, -64, (292, 196)), (-96, -64, (196, 132)))):
            send(f'mouse_move {dx} {dy}')
            hw['wait_frame'](art, f'dual-drag-{i}', nec['viewport_probe'](
                link_line, [endpoint], native=True))
        send('mouse_button 0')
        for dx, dy in ((26, 10), (33, 10), (-41, -18), (-18, -2)):
            send(f'mouse_move {dx} {dy}')
        send('sendkey f11 40')
        hw['wait_frame'](art, 'timing-latch', nec['viewport_probe']([
            (212, 'Submit to flip observed', '121212', 'f0f0f0'),
        ], [(196, 132)], native=True))
        send('sendkey tab 40')
        hw['wait_frame'](art, 'timing-paths', nec['viewport_probe']([
            (46, 'Confirmed / submitted', '121212', 'f0f0f0'),
            (160, 'CPU drag sample to flip', '121212', 'f0f0f0'),
            (186, 'GPU drag sample to flip', '121212', 'f0f0f0'),
            (212, 'Drag flip interval', '121212', 'f0f0f0'),
            (266, 'Last drag   Reuse ', '326684', 'f0f0f0'),
        ], [(196, 132)], native=True))
        send('sendkey tab 40')
        hw['wait_frame'](art, 'timing-uploads', nec['viewport_probe']([
            (46, 'Calls ', '121212', 'f0f0f0'),
            (80, 'Window uploads', '326684', 'daeefa'),
            (108, 'Page validation', '121212', 'f0f0f0'),
            (134, 'Compare and copy', '121212', 'f0f0f0'),
            (160, 'Damage tracking', '121212', 'f0f0f0'),
            (212, 'Write to next submit', '121212', 'f0f0f0'),
            (242, 'Input ', '121212', 'f0f0f0'),
        ], [(196, 132)], native=True))
        send('sendkey tab 40')
        hw['wait_frame'](art, 'timing-summary', nec['viewport_probe']([
            (108, 'Composition', '121212', 'f0f0f0'),
        ], [(196, 132)], native=True))
        print('PASS VMODE upload snapshot, stage timings, bandwidth and three-page cycle')
        send('sendkey esc 40')
        flip_label('flip-more', 'Flip live / Off', 'daeefa')
        dual = (art / 'serial.log').read_bytes()[dual_start:]
        assert b'BCS-SPARSE-A' in dual and b'BCS-SPARSE-B' in dual, dual[-1500:]
        send('sendkey b 40')
        copy_label('blt-off', 'B  Try GPU copy')
        send('sendkey b 40')
        copy_label('blt-corrupt', 'GPU copy unavailable', 'b63a47')
        flip_label('flip-after-corruption', 'Flip live / Off', 'daeefa')
        send('sendkey f12 40')
        flip_label('flip-off', 'Try page flips')
        send('sendkey f12 40')
        flip_label('flip-timeout', 'Flip unavailable')
        send('sendkey f12 40')
        flip_label('flip-retry', 'Flip live / Off', 'daeefa')
        send('sendkey b 40')
        copy_label('blt-stalled', 'GPU copy unavailable', 'b63a47')
        flip_label('flip-quarantined', 'Flip unavailable')
        send('sendkey f12 40')
        flip_label('flip-still-quarantined', 'Flip unavailable')
        trace = (art / 'serial.log').read_bytes()
        assert b'CURSOR-PRIVATE-OK' in trace
        print('PASS private cursor GGTT, collision, rollback, delayed GPU, edge and ownership checks')
        assert b'BCS-PAGES-OK' in trace and b'BCS-FAIL' not in trace, trace[-1200:]
        assert b'BCS-PITCH-OK' in trace
        assert b'BCS-FULL-OK' in trace
        assert b'BCS-SERIAL' in trace and b'BCS-PARALLEL' in trace, trace[-1500:]
        print('PASS exact cache-line coverage, serial fallback and parallel GPU source publication')
        for token in (b'BCS-SINGLE-OK', b'BCS-PAIR-OK', b'BCS-MIRROR-OK'):
            assert trace.count(token) == 1, (token, trace[-1800:])
        assert b'BCS-ROOT-A' in trace and b'BCS-ROOT-B' in trace
        print('PASS single fallback, both private roots, disjoint destinations, stalled return and quarantine')
        assert trace.count(b'BCS-CONFLICT-OK') == 1
        assert trace.count(b'BCS-CORRUPT') == 1
        assert trace.count(b'BCS-STALLED') == 1
        print('PASS Gen9 BCS mappings, independent row pitches, trial canaries, ring, commands, deferred completion and timeout quarantine',
              trace.count(b'BCS-FULL-OK'), 'full', trace.count(b'BCS-SPARSE-A'), 'sparse A', trace.count(b'BCS-SPARSE-B'), 'sparse B')
        assert b'CFL-GGTT-OK' in trace and b'CFL-GGTT-FAIL' not in trace
        for marker in (b'CFL-FLIP-FAIL', b'CFL-STALE'):
            at = trace.find(marker)
            assert at == -1, trace[max(0,at-350):at+350]
        assert trace.count(b'CFL-FLIP-FULL') >= 2
        assert trace.count(b'CFL-FLIP-BANDS') >= 3
        assert trace.count(b'CFL-LATCH') >= 5
        print('PASS 8100 GGTT mappings, conflict, rollback, live flip parity, timeout, latches',
              trace.count(b'CFL-LATCH'), 'partial', trace.count(b'CFL-FLIP-BANDS'))
        send('sendkey f10 40')
        hw['wait_frame'](art, 'inset', inset)
        # Move to the lower left, then back to the relocated launcher.
        # The wallpaper must reach the edge without remapping USB input.
        for _ in range(18):
            hw['monitor'](art, 'mouse_move -120 120')
            time.sleep(.055)
        before_menu = hw['capture'](art, name='before-menu.ppm')
        menu_at = (art/'serial.log').stat().st_size
        for step in ('mouse_move 112 -61', 'mouse_move 112 -61', 'mouse_button 1', 'mouse_button 0'):
            send(step)
        hw['wait_frame'](art, 'inset-menu', lambda ppm:
                         crop(ppm, 197, 2010, 1, 1) == bytes.fromhex('bcb5aa'))
        print('PASS optional F10 inset taskbar, full bleed and USB menu hit')
        send('mouse_move 0 -44')
        send('sendkey esc 40')
        # The fallback cursor is painted on the canvas. Move it out of
        # the whole former menu, including the hovered row, before comparing.
        send('mouse_move 0 44')

        def restored(ppm):
            return crop(ppm, 197, 1607, 199, 417) == crop(before_menu, 197, 1607, 199, 417)
        hw['wait_frame'](art, 'menu-dismissed', restored)
        menu_trace = (art/'serial.log').read_bytes()[menu_at:]
        overlay = [int(v, 16) for v in re.findall(rb'CFL-OVERLAY 0x([0-9A-F]{16})', menu_trace)]
        assert sum(199*417*4 <= n < 1024*1024 for n in overlay) >= 3, menu_trace[-1500:]
        assert b'CFL-STALE' not in menu_trace
        print('PASS 4K menu open, hover and dismissal, restored background, damage bytes', overlay)
    # On monitor shutdown QEMU may leave the RIFF length fields unset.
    payload = bytearray((art / 'stereo.wav').read_bytes())
    if payload[:8] == b'RIFF\0\0\0\0' and payload[36:44] == b'data\0\0\0\0':
        struct.pack_into('<I', payload, 4, len(payload)-8)
        struct.pack_into('<I', payload, 40, len(payload)-44)
    with wave.open(io.BytesIO(payload), 'rb') as capture:
        assert (capture.getnchannels(), capture.getframerate(), capture.getsampwidth()) == (2, 48000, 2)
        raw = array.array('h', capture.readframes(capture.getnframes()))
    end = -1
    for side in range(2):
        samples = raw[side::2]
        # System gain applies before DMA. Measure duration relative to
        # the captured peak, independently of the gain curve.
        peak = max(map(abs, samples), default=0)
        assert peak >= 100, (side, peak)
        active = [i for i, value in enumerate(samples) if abs(value) > peak // 16]
        assert len(active) > 13500 and active[0] > end, (side, len(active), active[:1], end)
        end = active[-1]
        crossings = [i for i in range(active[0], end) if samples[i] <= 0 < samples[i+1]]
        assert sum(63 <= b-a <= 65 for a, b in zip(crossings, crossings[1:])) >= 220
    print('PASS F8 guest PCM via QEMU HDA, left then right at 750 Hz')
    print('PASS 3E91 deferred boot discovery, late PLL lock, missing device, full retry budget and MMIO rollback')
    print('PASS CNP early codec discovery, cached failure, power loss and one late DP-only probe')
    print('PASS DP framing changes in both orders, live PCM reattach, analog stream preservation and no training writes')
    print('PASS DP source rate change, read-only adoption, audio eligibility, loss of PLL lock and recovery')
    print('PASS simulated Coffee Lake DP, four-core PAT WC and framebuffer aliases, hardware cursor resources, latch and rollback, fallback, AUX, hotplug, HPD-high retraining backoff, multi-block EDID, '
          'DDC segments, 1..15 byte replies, partial STOP, malformed replies, malformed CTA, HF-EEODB counts, DisplayID 1.3/2.0 audio, retries, bounded DP recheck with live DMA, HDA mirror, '
          'DP route, PCM IEC coding type, format, full packet restore, '
          'InfoFrame transmit loss and recovery, '
          'Intel vendor enable recovery, AFG, pin and converter D0 checks and DMA restart, '
          'amp reprogramming, live mute detection and restore, lost responses, '
          'analog priority, DP-only PCM, '
          'HPD-high sleep/wake, live scanout stall and wrap, retry deadlines, link-rate rebind, '
          'first sample, disconnect, capture rejection, rollback and route changes, '
          'frame pacing and 4K HWPROBE and VMODE pixels')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--work-dir', type=Path, default=Path('/tmp'))
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-cfl.', dir=args.work_dir.resolve()) as tmp:
        check(Path(tmp), args.bin_dir.resolve())
