"""Additional application origins checked against upstream build inputs.

Each payload maps to (upstream entry, upstream language, K64 language,
native translation unit, compiled include). Languages describe application
logic. Startup, ABI wrappers and library internals are outside that scope.

programs/cmm paths are relative to the KolibriOS root, including its cmm_apps
submodule (reviewed at 86b0211da77c99ebba3a104d6df2085241bcca3e).
The K64 C-- build list and filename exceptions live in tools/gen-cmm-apps.py.

The distribution supplies only executables or data for KosChess, Knight,
fNav, ImgF, md2View, Speech and VMode. A library source alone also cannot
establish the language of a K64-only client like DLLINFO, RAWROT or TTFVIEW.
"""

COMPILED_ORIGINS = {
    # C-- programs from the examples, template and misc Tup rules
    'build/user-cmm_array/cmm_array.bin': (
        'programs/cmm/examples/array.c', 'C--', 'C--',
        'user/cmm_array/array.c', 'user/cmm_array/core.inc'),
    'build/user-cmm_collections/cmm_collections.bin': (
        'programs/cmm/examples/collections.c', 'C--', 'C--',
        'user/cmm_collections/collections.c', 'user/cmm_collections/core.inc'),
    'build/user-cmm_console/cmm_console.bin': (
        'programs/cmm/examples/console.c', 'C--', 'C--',
        'user/cmm_console/console.c', 'user/cmm_console/core.inc'),
    'build/user-cmm_info/cmm_info.bin': (
        'programs/cmm/examples/info.c', 'C--', 'C--',
        'user/cmm_info/info.c', 'user/cmm_info/core.inc'),
    'build/user-cmm_math/cmm_math.bin': (
        'programs/cmm/examples/math.c', 'C--', 'C--',
        'user/cmm_math/math.c', 'user/cmm_math/core.inc'),
    # The C-- menu example has a separate target from the system menu.
    'build/user-cmm_menu/cmm_menu.bin': (
        'programs/cmm/examples/menu.c', 'C--', 'C--',
        'user/cmm_menu/menu.c', 'user/cmm_menu/core.inc'),
    'build/user-cmm_rgb/cmm_rgb.bin': (
        'programs/cmm/examples/rgb.c', 'C--', 'C--',
        'user/cmm_rgb/rgb.c', 'user/cmm_rgb/core.inc'),
    'build/user-cmm_timers/cmm_timers.bin': (
        'programs/cmm/examples/timers.c', 'C--', 'C--',
        'user/cmm_timers/timers.c', 'user/cmm_timers/core.inc'),
    'build/user-cmm_window/cmm_window.bin': (
        'programs/cmm/examples/window.c', 'C--', 'C--',
        'user/cmm_window/window.c', 'user/cmm_window/core.inc'),
    'build/user-cmm_template/cmm_template.bin': (
        'programs/cmm/template/t.c', 'C--', 'C--',
        'user/cmm_template/t.c', 'user/cmm_template/core.inc'),
    # NOTIFY here is the C-- example. The resident @NOTIFY is separate.
    'build/user-cmm_notify/cmm_notify.bin': (
        'programs/cmm/misc/notify.c', 'C--', 'C--',
        'user/cmm_notify/notify.c', 'user/cmm_notify/core.inc'),
    'build/user-acpi_install/acpi_install.bin': (
        'programs/cmm/misc/acpi_install.c', 'C--', 'C--',
        'user/acpi_install/acpi_install.cmm', 'user/acpi_install/core.inc'),
    'build/user-nextinst/nextinst.bin': (
        'programs/cmm/misc/install.c', 'C--', 'C--',
        'user/nextinst/nextinst.cmm', 'user/nextinst/core.inc'),
    # This is the C-- branch. The FASM 2.0 branch installs at /SYS/DEVELOP/PIPET.
    'build/user-pipet/pipet.bin': (
        'programs/cmm/misc/pipet.c', 'C--', 'C--',
        'user/pipet/pipet.c', 'user/pipet/core.inc'),

    # C-- programs with individual Tup rules
    'build/user-dicty/dicty.bin': (
        'programs/cmm/dicty/dicty.c', 'C--', 'C--',
        'user/dicty/dicty.cmm', 'user/dicty/core.inc'),
    # DLCMM is the additional build of the downloader, independent of DL.BIN.
    'build/user-dl/dlcmm.bin': (
        'programs/cmm/downloader/dl.c', 'C--', 'C--',
        'user/dl/dlcmm.c', 'user/dl/dlcmm.inc'),
    'build/user-drvinst/drvinst.bin': (
        'programs/cmm/drvinst/drvinst.c', 'C--', 'C--',
        'user/drvinst/drvinst.cmm', 'user/drvinst/core.inc'),
    'build/user-imgedit/imgedit.bin': (
        'programs/cmm/imgedit/imgedit.c', 'C--', 'C--',
        'user/imgedit/imgedit.c', 'user/imgedit/core.inc'),
    # FindNumbers.c-- also supplies the original NUMBERS target.
    'build/user-findnumbers/findnumbers.bin': (
        'programs/games/FindNumbers/FindNumbers.c--', 'C--', 'C--',
        'user/findnumbers/findnumbers.cmm', 'user/findnumbers/core.inc'),

    # C-- experiments built by per-directory .bat or .sh scripts
    'build/user-allocdemo/allocdemo.bin': (
        'programs/cmm/experimental/allocation/mallocFreeRealloc.c', 'C--', 'C--',
        'user/allocdemo/allocdemo.cmm', 'user/allocdemo/core.inc'),
    'build/user-armdemo/armdemo.bin': (
        'programs/cmm/experimental/ARM/emul.c', 'C--', 'C--',
        'user/armdemo/armdemo.cmm', 'user/armdemo/core.inc'),
    'build/user-brainfuck/brainfuck.bin': (
        'programs/cmm/experimental/BrainFuck/brainfuck.c', 'C--', 'C--',
        'user/brainfuck/brainfuck.cmm', 'user/brainfuck/core.inc'),
    # The KERNEL experiment tests call 81. K64 checks its unsupported status.
    'build/user-kernprobe/kernprobe.bin': (
        'programs/cmm/experimental/KERNEL/kernel.c', 'C--', 'C--',
        'user/kernprobe/kernprobe.cmm', 'user/kernprobe/core.inc'),
    'build/user-lisp/lisp.bin': (
        'programs/cmm/experimental/lisp/lisp.c', 'C--', 'C--',
        'user/lisp/lisp.cmm', 'user/lisp/core.inc'),
    'build/user-liza/liza.bin': (
        'programs/cmm/experimental/liza/liza.c', 'C--', 'C--',
        'user/liza/liza.cmm', 'user/liza/core.inc'),
    # translate.py lowers example.py and dectohex.py into examples.cmm.
    # pyexample.cmm includes that unit and ports the static C-- runtime.
    'build/user-pyexample/pyexample.bin': (
        'programs/cmm/experimental/python/examples/example.py', 'Python/C--', 'Python/C--',
        'user/pyexample/pyexample.cmm', 'user/pyexample/core.inc'),

    # C and C++ applications and SDK samples
    'build/user-proc-lib/dialog.bin': (
        'programs/develop/ktcc/libc.obj/samples/clayer/dialog.c', 'C', 'C',
        'user/proc_lib/dialog.c', 'user/proc_lib/dialog.inc'),
    # The three Set buttons come from the BCC32 C sample. UASM has a sibling demo.
    'build/user-inputbox/inputbox.bin': (
        'programs/develop/libraries/InputBox/Examples/bcc/test(InputBox)BCC.c', 'C', 'C',
        'user/inputbox/client.c', 'user/inputbox/client.inc'),
    # GBLIB, Console15, MCities and Piton link asm_code.o for startup.
    # The original application code is in the GCC compilation units.
    'build/user-gblib/gblib.bin': (
        'programs/develop/libraries/gblib/example/example.c', 'C', 'C',
        'user/gblib/client.c', 'user/gblib/client.inc'),
    'build/user-qs/qs.bin': (
        'programs/develop/libraries/qs/example/example.c', 'C', 'C',
        'user/qs/qs.c', 'user/qs/core.inc'),
    # Use the newlib main() variant. The Menuet SDK copy has app_main().
    'build/user-testbitmap/testbitmap.bin': (
        'contrib/sdk/sources/SDL-1.2.2_newlib/test/testbitmap.c', 'C', 'C',
        'user/testbitmap/testbitmap.c', 'user/testbitmap/core.inc'),
    'build/user-console15/console15.bin': (
        'programs/games/console15/c_code.c', 'C', 'C',
        'user/console15/console15.c', 'user/console15/core.inc'),
    'build/user-mcities/mcities.bin': (
        'programs/games/mcities/mcities.c', 'C', 'C',
        'user/mcities/mcities.c', 'user/mcities/core.inc'),
    'build/user-sstartrek/sstartrek.bin': (
        'programs/games/sstartrek/en/sst.c', 'C', 'C',
        'user/sstartrek/sstartrek.c', 'user/sstartrek/core.inc'),
    'build/user-whowtbam/whowtbam.bin': (
        'programs/games/whowtbam/wwtbam.cpp', 'C++', 'C++',
        'user/whowtbam/quiz.cpp', 'user/whowtbam/core.inc'),
    'build/user-fplay/fplay.bin': (
        'contrib/media/fplay/fplay.c', 'C', 'C',
        'user/fplay/fplay.c', 'user/fplay/core.inc'),
    # The KPM Makefile also builds collection.cpp and TinyXML. The K64
    # frontend implements the package operations in kpm.c.
    'build/user-kpm/kpm.bin': (
        'contrib/other/kpm/kpm.c', 'C/C++', 'C',
        'user/kpm/kpm.c', 'user/kpm/kpm.inc'),
    # The entry and event loops are compiled C. Check the source snapshots
    # and startup transfers separately from the BCC example of RasterWorks.
    'build/user-rasterworks/rasterworks.bin': (
        'programs/develop/ktcc/libc.obj/samples/clayer/rasterworks.c', 'C', 'C',
        'user/rasterworks/rasterworks.c', 'user/rasterworks/rasterworks.inc'),
    'build/user-piton/piton.bin': (
        'programs/games/piton/c_code.c', 'C', 'C',
        'user/piton/piton.c', 'user/piton/core.inc'),
    'build/user-playnote/playnote.bin': (
        'programs/media/Beat/PlayNote/PlayNote.c', 'C', 'C',
        'user/playnote/playnote.c', 'user/playnote/client.inc'),

    # Zig and assembly applications with native C--, C or C++ implementations
    # build.zig selects src/main.zig and imports zuxn. K64 includes cpu.inc.c.
    'build/user-uxn/uxn.bin': (
        'programs/emulator/uxn/src/main.zig', 'Zig', 'C',
        'user/uxn/uxn.c', 'user/uxn/core.inc'),
    # SPForth builds meforth.ASM including amain.asm and the dictionary image.
    # K64 implements the interpreter in forth.cmm included from meforth.cmm.
    'build/user-meforth/meforth.bin': (
        'programs/develop/SPForth/meforth.ASM', 'ASM', 'C--',
        'user/meforth/meforth.cmm', 'user/meforth/core.inc'),
    'build/user-kol_f_edit/kol_f_edit.bin': (
        'programs/develop/kol_f_edit/kol_f_edit.asm', 'ASM', 'C--',
        'user/kol_f_edit/kol_f_edit.cmm', 'user/kol_f_edit/core.inc'),
    'build/user-format/format.bin': (
        'programs/system/format/format.asm', 'ASM', 'C--',
        'user/format/format.cmm', 'user/format/core.inc'),
    'build/user-mfar/mfar.bin': (
        'programs/other/outdated/mfar/mfar.asm', 'ASM', 'C--',
        'user/mfar/mfar.cmm', 'user/mfar/core.inc'),
    'build/user-rb/rb.bin': (
        'programs/other/outdated/rb/rb.asm', 'ASM', 'C--',
        'user/rb/rb.cmm', 'user/rb/core.inc'),
    'build/user-arcanoid/arcanoid.bin': (
        'programs/games/arcanoid/arcanoid.asm', 'ASM', 'C--',
        'user/arcanoid/arcanoid.cmm', 'user/arcanoid/core.inc'),
    'build/user-nupogodi/nupogodi.bin': (
        'programs/games/nu_pogodi/nu_pogod.asm', 'ASM', 'C--',
        'user/nupogodi/nupogodi.cmm', 'user/nupogodi/core.inc'),
    'build/user-fontslib/font_ex.bin': (
        'programs/develop/libraries/fontslib/font_ex.asm', 'ASM', 'C++',
        'user/fontslib/font_ex.cpp', 'user/fontslib/font_ex.inc'),
    # The timing loop is still assembly and calls hartley16 in the C unit.
    'build/user-fht4a/fht4a.bin': (
        'programs/other/fft/FHT4A.asm', 'ASM', 'ASM/C',
        'user/fht4a/transform.c', 'user/fht4a/core.inc'),

    # Assembly SDK examples and library clients
    'build/user-array0/array0.bin': (
        'programs/develop/libraries/TinyGL/asm_fork/examples/test_array0.asm', 'ASM', 'C',
        'user/array0/array0.c', 'user/array0/core.inc'),
    # tools/gen-tinygl.py compiles glu-demo.c with DEMO set to 0.
    'build/user-glu0/glu0.bin': (
        'programs/develop/libraries/TinyGL/asm_fork/examples/test_glu0.asm', 'ASM', 'C',
        'user/tinygl/glu-demo.c', 'user/glu0/core.inc'),
    # The combined BUF2D client defaults to e0 and also ports e1 through e8.
    'build/user-buf2d/buf2d.bin': (
        'programs/develop/libraries/buf2d/examples/e0_dr_lines.asm', 'ASM', 'C',
        'user/buf2d/examples.c', 'user/buf2d/examples.inc'),
    'build/user-exif/exif.bin': (
        'programs/develop/libraries/exif/examples/viev_exif.asm', 'ASM', 'C',
        'user/exif/exif.c', 'user/exif/core.inc'),
    'build/user-nnp/nnp_points.bin': (
        'programs/develop/libraries/nnp/examples/nnp_points.asm', 'ASM', 'C',
        'user/nnp/points.c', 'user/nnp/core.inc'),
    # The GET wrapper sets PLAIN_GET before including the downloader.
    'build/user-httpdeflate/httpdeflate.bin': (
        'programs/develop/libraries/http/examples/deflate.asm', 'ASM', 'C',
        'user/httpdeflate/download.c', 'user/httpdeflate/core.inc'),
    'build/user-httpdeflate/httpdl.bin': (
        'programs/develop/libraries/http/examples/get.asm', 'ASM', 'C',
        'user/httpdeflate/download.c', 'user/httpdeflate/core.inc'),
    'build/user-httppost/httppost.bin': (
        'programs/develop/libraries/http/examples/post.asm', 'ASM', 'C',
        'user/httppost/post.c', 'user/httppost/core.inc'),
    # The interactive network library example has its own nslookup.asm.
    # programs/network/nslookup is a different target.
    'build/user-network/lookup.bin': (
        'programs/develop/libraries/network/examples/nslookup.asm', 'ASM', 'C',
        'user/network/lookup.c', 'user/network/lookup.inc'),
    'build/user-msgbox/use_mb.bin': (
        'programs/demos/use_mb/use_mb.asm', 'ASM', 'C',
        'user/msgbox/client.c', 'user/msgbox/client.inc'),
    # The three entry stubs pass distinct case_id values to demo_main.
    'build/user-pixlib/demo1.bin': (
        'programs/develop/sdk/pixlib/demo1.asm', 'ASM', 'C',
        'user/pixlib/demo.c', 'user/pixlib/demo.inc'),
    'build/user-pixlib/demo2.bin': (
        'programs/develop/sdk/pixlib/demo2.asm', 'ASM', 'C',
        'user/pixlib/demo.c', 'user/pixlib/demo.inc'),
    'build/user-pixlib/demo3.bin': (
        'programs/develop/sdk/pixlib/demo3.asm', 'ASM', 'C',
        'user/pixlib/demo.c', 'user/pixlib/demo.inc'),
    # The FASM mini title and Jump2Pattern controls identify these variants.
    'build/user-ufmod/ufmini.bin': (
        'programs/develop/libraries/ufmod/Fasm/mini.asm', 'ASM', 'C',
        'user/ufmod/examples.c', 'user/ufmod/examples.inc'),
    'build/user-ufmod/ufmod.bin': (
        'programs/develop/libraries/ufmod/Fasm/jmp2pat.asm', 'ASM', 'C',
        'user/ufmod/examples.c', 'user/ufmod/examples.inc'),

    # Assembly demos, games, system and media tools
    'build/user-3detx60b/3detx60b.bin': (
        'programs/demos/3detx60b/3DETX60B.ASM', 'ASM', 'C',
        'user/3detx60b/engine.c', 'user/3detx60b/core.inc'),
    'build/user-archer/archer.bin': (
        'programs/other/outdated/archer/@RCHER.ASM', 'ASM', 'C',
        'user/archer/archer.c', 'user/archer/archer.inc'),
    # ATAKA and ATTACK share the original 300x200 shield game and one payload.
    'build/user-ataka/ataka.bin': (
        'programs/games/attack/attack.asm', 'ASM', 'C',
        'user/ataka/ataka.c', 'user/ataka/core.inc'),
    'build/user-bgitest/bgitest.bin': (
        'programs/other/outdated/bgitest/bgitest.asm', 'ASM', 'C',
        'user/bgitest/bgitest.c', 'user/bgitest/bgitest.inc'),
    # The daemon and the two clients have separate clip_main implementations.
    'build/user-clip/clip.bin': (
        'programs/other/outdated/clip/@clip.ASM', 'ASM', 'C',
        'user/clip/daemon.c', 'user/clip/daemon.inc'),
    'build/user-clip/cliptest.bin': (
        'programs/other/outdated/clip/cliptest.ASM', 'ASM', 'C',
        'user/clip/cliptest.c', 'user/clip/cliptest.inc'),
    'build/user-clip/test2.bin': (
        'programs/other/outdated/clip/test2.asm', 'ASM', 'C',
        'user/clip/test2.c', 'user/clip/test2.inc'),
    'build/user-cnc-control/cnc_control.bin': (
        'programs/other/cnc_control/cnc_control.asm', 'ASM', 'C',
        'user/cnc_control/cnc_control.c', 'user/cnc_control/core.inc'),
    'build/user-copyr/copyr.bin': (
        'programs/fs/copyr/copyr.asm', 'ASM', 'C',
        'user/copyr/copyr.c', 'user/copyr/core.inc'),
    'build/user-eliza/eliza.bin': (
        'programs/games/eliza/eliza.asm', 'ASM', 'C',
        'user/eliza/eliza.c', 'user/eliza/core.inc'),
    'build/user-fliplayer/fliplayer.bin': (
        'programs/media/fliplayer/fliplayer.asm', 'ASM', 'C',
        'user/fliplayer/fliplayer.c', 'user/fliplayer/core.inc'),
    'build/user-hunter/hunter.bin': (
        'programs/games/hunter/hunter.asm', 'ASM', 'C',
        'user/hunter/hunter.c', 'user/hunter/core.inc'),
    'build/user-launch/launch.bin': (
        'programs/system/launch/launch.asm', 'ASM', 'C',
        'user/launch/launch.c', 'user/launch/core.inc'),
    'build/user-log_el/log_el.bin': (
        'programs/media/log_el/log_el.asm', 'ASM', 'C',
        'user/log_el/log_el.c', 'user/log_el/core.inc'),
    'build/user-paint/paint.bin': (
        'programs/media/paint/PAINT.ASM', 'ASM', 'C',
        'user/paint/paint.c', 'user/paint/core.inc'),
    'build/user-pic4/pic4.bin': (
        'programs/media/pic4/pic4.asm', 'ASM', 'C',
        'user/pic4/pic4.c', 'user/pic4/core.inc'),
    'build/user-planet_v/planet_v.bin': (
        'programs/other/planet_v/planet_v.asm', 'ASM', 'C',
        'user/planet_v/planet.c', 'user/planet_v/core.inc'),
    'build/user-prmk/prmk.bin': (
        'programs/emulator/PrMK/PrMK.asm', 'ASM', 'C',
        'user/prmk/prmk.c', 'user/prmk/core.inc'),
    'build/user-sb/sb.bin': (
        'programs/other/outdated/sb/sb.asm', 'ASM', 'C',
        'user/sb/player.c', 'user/sb/player.inc'),
    'build/user-sysxtree/sysxtree.bin': (
        'programs/other/outdated/sysxtree/sysxtree.asm', 'ASM', 'C',
        'user/sysxtree/sysxtree.c', 'user/sysxtree/sysxtree.inc'),
    'build/user-te_syntax/te_syntax.bin': (
        'programs/other/t_edit_synt/te_syntax.asm', 'ASM', 'C',
        'user/te_syntax/editor.c', 'user/te_syntax/core.inc'),
    'build/user-tracert/tracert.bin': (
        'programs/network/tracert/tracert.asm', 'ASM', 'C',
        'user/tracert/tracert.c', 'user/tracert/core.inc'),
    'build/user-vox_creator/vox_creator.bin': (
        'programs/media/voxel_editor/utilites/vox_creator.asm', 'ASM', 'C',
        'user/vox_creator/vox_creator.c', 'user/vox_creator/core.inc'),
    'build/user-vox_mover/vox_mover.bin': (
        'programs/media/voxel_editor/utilites/vox_mover.asm', 'ASM', 'C',
        'user/vox_mover/vox_mover.c', 'user/vox_mover/core.inc'),
    'build/user-vox_tgl/vox_tgl.bin': (
        'programs/media/voxel_editor/utilites/vox_tgl.asm', 'ASM', 'C',
        'user/vox_tgl/vox_tgl.c', 'user/vox_tgl/core.inc'),
}
