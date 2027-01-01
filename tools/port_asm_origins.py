"""Reviewed origins of additional assembly clients outside PROGRAM-PATHS.

Each key selects one installed payload, including variant builds and examples.
The value is the case-sensitive path in the original KolibriOS source tree.
These mappings describe provenance only.

ACPINFO is a K64 reporting client based on the C/ASM acpinfo driver.
HWPROBE, SKIN and UPTIME have no confirmed standalone upstream counterpart.
In particular, the shell's cmd_uptime.c and Timer's stopwatch are separate.
"""

ASM_ORIGINS = {
    # Development examples and tools
    'build/user-asciivju/asciivju.bin': 'programs/develop/asciivju/asciivju.asm',
    # The checkbox, editbox and optionbox programs include their controls.
    # The corresponding box_lib files are component sources.
    'build/user-checkbox/checkbox.bin': 'programs/develop/examples/checkbox/checkbox.asm',
    'build/user-clipboard/clip_get.bin': 'programs/develop/examples/clipboard/clip_get.asm',
    'build/user-clipboard/clip_put.bin': 'programs/develop/examples/clipboard/clip_put.asm',
    'build/user-cpuspeed/cpuspeed.bin': 'programs/develop/examples/cpuspeed/cpuspeed.asm',
    'build/user-editbox/editbox.bin': 'programs/develop/examples/editbox/editbox.asm',
    # The English first-program greeting distinguishes EXAMPLE from the Go,
    # Free Pascal and CLINK examples.
    'build/user-example/example.bin': 'programs/develop/examples/example/example.asm',
    'build/user-example2/example2.bin': 'programs/develop/examples/example2/example2.asm',
    'build/user-example3/example3.bin': 'programs/develop/examples/example3/example3.asm',
    'build/user-fastcall/fastcall.bin': 'programs/develop/fast_call_test/test.ASM',
    # The client imports func1/func2 through forwarder.dll. The two DLLs have
    # separate assembler sources in the same directory.
    'build/user-forward/forward.bin': 'programs/develop/examples/pe_forwarded_export/main.asm',
    'build/user-ipc/ipc.bin': 'programs/develop/examples/ipc/ipc.asm',
    'build/user-ir/ir.bin': 'programs/develop/examples/ir/ir.asm',
    'build/user-keyascii/keyascii.bin': 'programs/develop/keyascii/keyascii.asm',
    # The keyboard matrix test has its own FASM target beside E80.
    'build/user-keyzxtst/keyzxtst.bin': 'programs/emulator/e80/utils/keyZXtst/keyZXtst.asm',
    'build/user-latency/latency.bin': 'programs/testing/latency/latency.asm',
    'build/user-loggroups/loggroups.bin': 'programs/develop/examples/loggroups/loggroups.asm',
    'build/user-numcalc/numcalc.bin': 'programs/develop/examples/numcalc/@numcalc.asm',
    'build/user-optionbox/optionbox.bin': 'programs/develop/examples/radiobutton/optionbox.asm',
    'build/user-rtdata/rtdata.bin': 'programs/develop/examples/rtdata/rtdata.asm',
    'build/user-str_double/str_double.bin': 'programs/develop/str_double/str_double.asm',
    # The localized window template is separate from BCC32's template.cpp.
    'build/user-template/template.bin': 'programs/develop/examples/template/template.asm',

    # Library clients and companion programs
    # UNICODE demonstrates code point and grapheme counts in the console.
    'build/user-libunicode/unicode.bin': 'programs/develop/libraries/libunicode/examples/console.asm',
    # The upstream demo is an assembly usage example for ftoa/atof/random.
    # K64 adds a runnable console entry.
    'build/user-utils/utils.bin': 'programs/develop/libraries/utils/example/demo.asm',
    # The rotating logo client uses vectors.asm as a library.
    'build/user-vectors/vectors.bin': 'programs/develop/libraries/vector/example_logo.asm',
    # HELLO asks about noon and PARAM displays the CMD command line. These
    # are the CMD examples, distinct from SDK hello and outdated/param.
    'build/user-hello/hello.bin': 'programs/other/outdated/cmd/examples/HELLO.ASM',
    'build/user-param/param.bin': 'programs/other/outdated/cmd/examples/PARAM.ASM',
    # MIN uses syscall 18.23 to minimize all windows.
    'build/user-min/min.bin': 'programs/other/ha/extra/MIN.ASM',
    # The marquee controller is a separate executable from @notify.
    'build/user-notify/test_ctrl.bin': 'programs/system/notify3/test_ctrl.asm',
    # SERVICES.ASM builds drv_view. Both K64 install names share one payload.
    'build/user-services/services.bin': 'programs/other/drv_view/SERVICES.ASM',
    # The touchpad configuration client lives in the driver directory.
    'build/user-tpreload/tpreload.bin': 'drivers/i2chid/tpreload.asm',

    # Demos, games and media
    'build/user-3dspiral/3dspiral.bin': 'programs/demos/3dspiral/3dspiral.asm',
    'build/user-3dtcub10/3dtcub10.bin': 'programs/demos/3dtcub10/3DTCUB10.ASM',
    'build/user-fire/fire.bin': 'programs/demos/fire/fire.asm',
    'build/user-fire2/fire2.bin': 'programs/demos/fire2/fire2.asm',
    # The 0.6 fisheye raycaster is separate from Free3D 0.4.
    'build/user-free3d/free3d.bin': 'programs/demos/free3d/free3d.asm',
    # The Life Screen demo is distinct from life2.cpp.
    'build/user-life/life.bin': 'programs/demos/life/life.asm',
    'build/user-newfract/newfract.bin': 'programs/demos/newton_fractal/newfract.asm',
    # PlasmaEffect uses JWasm and a linker script. K64 names its image effect.bin.
    'build/user-plasma/effect.bin': 'programs/demos/PlasmaEffect/PlasmaEffect.asm',
    'build/user-screenruler/screenruler.bin': 'programs/demos/ScreenRuler/ScreenRuler.asm',
    'build/user-transp/transp.bin': 'programs/demos/transp/transp.asm',
    'build/user-bnc/bnc.bin': 'programs/games/bnc/bnc.asm',
    'build/user-kox/kox.bin': 'programs/games/kox/kox.asm',
    'build/user-lights/lights.bin': 'programs/games/lights/lights.asm',
    'build/user-cdp/cdp.bin': 'programs/other/outdated/cdp/cdp.asm',
    'build/user-infinity_mixer/infinity_mixer.bin': 'programs/media/infinity_mixer/infinity_mixer.ASM',
    'build/user-midiplay/midiplay.bin': 'programs/media/midiplay/midiplay.asm',
    # The SB16 application is separate from the Infinity mixer and its driver.
    'build/user-mixer/mixer.bin': 'programs/other/outdated/mixer/mixer.asm',
    'build/user-scrv/scrv.bin': 'programs/media/scrv/scrv.asm',

    # System and network utilities
    'build/user-beep/beep.bin': 'programs/system/beep/beep.asm',
    'build/user-bi/bi.bin': 'programs/system/battery/bi.asm',
    'build/user-cd_tray/cd_tray.bin': 'programs/system/cd_tray/CD_tray.ASM',
    'build/user-deskcfg/deskcfg.bin': 'programs/system/deskcfg/deskcfg.asm',
    # The v3.11 manager predates the separate icon_new target.
    'build/user-icon/icon.bin': 'programs/system/icon/icon.asm',
    'build/user-keybi/keybi.bin': 'programs/system/keybi/keybi.asm',
    'build/user-refrscrn/refrscrn.bin': 'programs/system/refrscrn/refrscrn.asm',
    # The ordinary Run dialog and RunOD have distinct build targets.
    'build/user-run/run.bin': 'programs/system/run/run.asm',
    # The native extended view shares its Thread Info origin with TINFO classic.
    'build/user-tinfo/tinfo.bin': 'programs/system/tinfo/tinfo.asm',
    'build/user-virtdisk/virtdisk.bin': 'programs/system/virtdisk/virtdisk.asm',
    # NSINSTALL selects installer mode in the native netsurf.asm. The original
    # Tupfile builds the installer and launcher separately.
    'build/user-nsinstall/nsinstall.bin': 'programs/network/netsurf/nsinstall.asm',
    'build/user-pppoe/pppoe.bin': 'programs/network/pppoe/pppoe.asm',
    'build/user-socketdbg/socketdbg.bin': 'programs/network/socketdbg/socketdbg.asm',
    # K64 selects TCP or UDP in socket-server-demo.inc for the port 23 examples.
    'build/user-tcpserv/tcpserv.bin': 'programs/network/tcpserv/tcpserv.asm',
    'build/user-udpserv/udpserv.bin': 'programs/network/udpserv/udpserv.asm',

    # Other utilities and archived applications
    'build/user-ft232cc/ft232cc.bin': 'programs/other/ft232cc/ft232cc.asm',
    'build/user-luhna/luhna.bin': 'programs/other/luhna/luhna.asm',
    'build/user-personal/personal.bin': 'programs/other/personal/personal.asm',
    'build/user-rainbow/rainbow.bin': 'programs/other/rainbow/rainbow.asm',
    'build/user-copy2/copy2.bin': 'programs/other/outdated/copy2/copy2.asm',
    'build/user-dictionary/dictionary.bin': 'programs/other/outdated/dictionary/dictionary.ASM',
    'build/user-gifview/gifview.bin': 'programs/other/outdated/gifview/gifview.asm',
    'build/user-jpegview/jpegview.bin': 'programs/other/outdated/jpegview/jpegview.asm',
    # loops.inc adapts the MHC compression loops directly from the assembly.
    'build/user-mhc/mhc.bin': 'programs/other/outdated/mhc/mhc.asm',
    'build/user-mv/mv.bin': 'programs/other/outdated/mv/mv.asm',
    # RDInfo uses NASM for the original flat binary.
    'build/user-rdinfo/rdinfo.bin': 'programs/other/outdated/RDInfo/RDInfo.asm',
    'build/user-slovarik/slovarik.bin': 'programs/other/outdated/slovarik/SLOVARIK.ASM',
}
