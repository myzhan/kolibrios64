#!/usr/bin/env python3
"""Run desktop application checks against one build, with a fresh temporary VM per case."""
import argparse
import os
from fixture_manifest import snapshot_manifest
from concurrent.futures import ThreadPoolExecutor
from contextlib import ExitStack
from pathlib import Path
import runpy
import shutil
import subprocess
import sys
import struct
import tempfile
import time
from types import SimpleNamespace

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
launcher = runpy.run_path(str(ROOT / 'tools/run-qemu-debug.py'))
CASES = ('easyshot', 'pipet', 'binary-tools', 'event-apps', 'copy2', 'numcalc', 'personal', 'utilities', 'calendar-ru', 'classic', 'clipboard', 'passwordgen', 'passwordgen-no-rng', 'tinybasic', 'tinypad', 'associations', 'table', 'tmpdisk', 'virtdisk', 'indexed-demos', 'polygon-demos', 'newfract', 'qjulia', 'life', 'life2', 'life3', 'cslide', 'transp', 'latency', '3dspiral', 'orbit-demos', 'buddhabrot', 'example', 'kiv-png', 'kiv-jpeg', 'zsea', 'reshare', 'kfm',
         'playnote-hda', 'playnote-hda-ich9', 'playnote-es1370', 'virtdisk-iso', 'atapi-ide', 'atapi-mixed', 'atapi-tray', 'notify', 'scrv', 'fliplayer',
         'board', 'labyrinth', 'screensaver', 'zeroline', 'genfiles', 'madmouse', 'lod', 'fspeed', 'piano', 'midamp', 'fifteen', 'marble', 'heliothryx', 'arkanoid', 'invaders', 'lasertank', 'bomber', 'tanks', 'rforces', 'fara', 'arcanii', 'almaz', 'megamaze', 'phenix', 'dungeons', 'dgen', 'ktcc', 'ktcc-streams', 'cmm-compiler', 'cmm-containers', 'cmm-graphics', 'cmm-pipet', 'cmm-helpers', 'clipview', 'marble-save', 'games', 'games-custom', 'flood', 'gears',
         'shell-poweroff', 'shell-reboot', 'unz',
         'view3ds', 'view3ds-asc', 'view3ds-stl', 'view3ds-multi', 'view3ds-bad', 'view3ds-files', 'mine', 'pong', 'gomoku', 'clicks', 'sudoku', 'poweroff', 'reboot', 'rdsave', 'rdsave-no-image', 'lights', 'numbers', 'numbers-ru', 'foxhunt', 'mblocks', 'the_bus', '2048', 'rtfread', 'rsquare', 'pipes', 'msquare', 'fb2read', 'fb2-config', 'graph', 'httpget', 'cedit', 'dl', 'webview', 'snake', 'tetris', 'flpybird', 'sw', 'mousecfg', 'mousecfg-serial', 'dino', 'usb-wheel', 'telnet', 'vncc', 'ircc', 'ftpc', 'reversi', 'xonix', 'kosilka', 'kosilka-pack', 'kpack', 'c4', 'animage', 'iconedit', 'imgf', 'img-transform', 'unrtf', 'man2html', 'mgb', 'copyr', 'files-batch', 'unimg', 'fasm', 'appplus', 'appplus-choose', 'appplus-volume', 'donkey', 'notes', 'playnote', 'playnote-sb16', 'playnote-sb16-alt', 'beat', 'lines', 'ataka', 'freecell', 'soko', 'solitare', 'codemaster', '21days', 'checkers', 'fridge', 'klavisha', 'thashview', '3dsheart', 'textures1', 'md2view', 'blocks', 'voxel', 'paint', 'pic4', 'log-el', 'vox-tgl', 'vox-mover', 'vox-creator', 'cnc-editor', 'fnav', 'dicty', 'guide', 'info3ds', 'info3ds-user', 'tinygl', 'glu', 'cubeline', 'nsider', 'colorref', 'asciivju')


def run_case(name, qemu, cpus, boot_drive, base_disk, source_esp, manifest):
    # Keep parallel cases from overwriting each other's screen.ppm.gz.
    # Never mutate the process environment shared by the worker threads.
    env = os.environ.copy()
    if env.get('K64_TEST_FAILURE_DIR'):
        env['K64_TEST_FAILURE_DIR'] = str(Path(env['K64_TEST_FAILURE_DIR']) / name)

    def run_script(script, *args, manifest=None):
        child = dict(env, K64_TEST_DESKTOP_MANIFEST=str(manifest)) if manifest else env
        subprocess.run([sys.executable, HERE / ('check-'+script+'.py'), *args],
                       cwd=ROOT, check=True, env=child)

    with tempfile.TemporaryDirectory(prefix='kolibri-'+name+'-') as tmp, ExitStack() as services:
        art = Path(tmp)
        disk = art / 'disk.img'
        script = {'games-custom':'games','appplus-choose':'appplus'}.get(name,name)
        if name.startswith('playnote-'):
            script = 'playnote'
        model = name.removeprefix('view3ds-') if name.startswith('view3ds-') else 'house'
        if name in ('rdsave','appplus-volume'):
            builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
            files = {}
            if name == 'appplus-volume':
                files['/KOLIBRIOS/media/zsea/zsea'] = builder['load_manifest'](manifest)['/PROGRAMS/EXAMPLE.BIN']
            else:
                # First boot creates a Docky record on the live volume. Seed a
                # valid one so every sector can be compared with the source.
                dock = art/'dock.cfg'
                dock.write_bytes(struct.pack('<4sIII40x128s128s', b'KDK1', 0, 0, 1,
                                              b'/PROGRAMS/RUN.BIN', b'').ljust(4752, b'\0'))
                source = builder['load_manifest'](manifest)
                source['/SETTINGS/DOCKY64.CFG'] = dock
                base_disk = art/'source.img'
                base_disk.write_bytes(builder['build_image'](manifest=source)[0])
            # RDsave exports the complete current boot disk, including free sectors.
            reserve = base_disk.stat().st_size + (1<<20) if name == 'rdsave' else 0
            disk.write_bytes(builder['build_image'](manifest=files, include_roms=False,
                                                     data_reserve_bytes=reserve)[0])
            esp = Path(shutil.copytree(source_esp,art/'esp'))
            if name == 'appplus-volume':
                run_script('appplus', esp/'EFI/RAMDISK.IMG', '--prepare', manifest=manifest)
            else:
                shutil.copyfile(base_disk, esp/'EFI/RAMDISK.IMG')
            boot_drive = launcher['esp_drive'](str(esp)) + ',snapshot=on'
            shutil.rmtree(esp)
        elif name in ('calendar-ru', 'numbers-ru'):
            builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
            files = builder['load_manifest'](manifest)
            ini = next(k for k in files if k.upper()=='/SETTINGS/SYSTEM.INI')
            settings = art/'system.ini'
            settings.write_bytes(b'[system]\nlanguage=ru\n'+Path(files[ini]).read_bytes())
            files[ini] = settings
            disk.write_bytes(builder['build_image'](manifest=files)[0])
        elif name == 'dl':
            fixture = runpy.run_path(str(HERE/'check-dl.py'))['proxy_fixture']
            services.enter_context(fixture(disk, manifest))
        elif name in ('ktcc-streams','cmm-pipet'):
            builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
            files = builder['load_manifest'](manifest)
            if name=='ktcc-streams':
                files['/STREAMS.C'] = HERE/'ktcc-streams.c'
            else:
                files['/CLIP.C'] = HERE/'cmm-clipboard.c'
            disk.write_bytes(builder['build_image'](manifest=files)[0])
        elif name=='cmm-helpers':
            run_script('cmm-compiler', disk, '--prepare', manifest=manifest)
        elif name=='kosilka-pack':
            run_script('kosilka',disk,'--prepare',manifest=manifest)
        elif name == 'virtdisk-iso':
            run_script('virtdisk', disk, '--prepare', '--iso', manifest=manifest)
        elif name == 'webview':
            fixture = runpy.run_path(str(HERE/'check-webview.py'))['converter_fixture']
            converter_port = str(services.enter_context(fixture()))
            run_script(script, disk, '--prepare', '--converter-port', converter_port, manifest=manifest)
        elif name in ('binary-tools', 'unz', 'kiv-png', 'kiv-jpeg', 'zsea', 'kfm', 'fnav', 'dicty', 'scrv', 'fliplayer', 'md2view', 'vox-tgl', 'vox-mover', 'vox-creator'):
            run_script(script, disk, '--prepare', manifest=manifest)
        elif name.startswith('atapi-'):
            run_script('atapi', art, disk, '--prepare', manifest=manifest)
        elif name.startswith('view3ds-'):
            run_script('view3ds', disk, model, '--prepare',manifest=manifest)
        elif name == 'fb2-config':
            run_script('fb2read', disk, '--prepare', '--configured', manifest=manifest)
        elif script == 'appplus':
            flags = ('--choose',) if name == 'appplus-choose' else ()
            run_script('appplus', disk, '--prepare', *flags, manifest=manifest)
        elif script == 'playnote' or name in ('copy2', 'virtdisk', 'table', 'associations', 'board', 'screensaver', 'zeroline', 'genfiles', 'madmouse', 'lod', 'fspeed', 'life2', 'life3', 'transp', 'games-custom', 'sudoku', '2048', 'rtfread', 'fb2read', 'graph', 'cedit', 'snake', 'kpack', 'animage', 'iconedit', 'imgf', 'img-transform', 'unrtf', 'man2html', 'mgb', 'copyr', 'files-batch', 'unimg', 'midamp', 'fasm', 'tinybasic'):
            flag = '--prepare-custom' if name == 'games-custom' else '--prepare'
            run_script(script, disk, flag,manifest=manifest)
        else:
            shutil.copyfile(base_disk, disk)
        opts = SimpleNamespace(qemu=qemu, cpu='qemu64,+popcnt', smp=cpus, mem=128, disk=str(disk),
                               desktop=True, display='none', hold_power=True, rtc_base='2026-02-11T12:00:00')
        if name in ('utilities','calendar-ru'):
            opts.rtc_base = '2024-02-29T12:34:00'
        if name == 'passwordgen':
            opts.cpu += ',+rdrand'
        # Exercise RAM-disk export on the same 128 MiB guest as the desktop.
        if name == 'appplus-volume':
            opts.mem = 256
        if name in ('httpget', 'dl', 'webview', 'telnet', 'vncc', 'ircc', 'ftpc'):
            opts.network = True
        if name in ('piano','midamp','donkey','ataka'):
            opts.speaker_audio = 'wav,path='+str(art / 'notes.wav')
        if name == 'playnote-hda':
            opts.pcm_device = 'hda'
            opts.pcm_audio = 'wav,path='+str(art/'notes.wav')+',out.frequency=48000'
        argv = launcher['qemu_argv'](opts, str(art), None, boot_drive=boot_drive)
        if name in ('numcalc', 'midamp', 'madmouse', 'webview', 'fnav'):
            argv.extend(('-qmp', f'unix:{art / "qmp.sock"},server=on,wait=off'))
        if name == 'madmouse':
            argv.extend(('-device', 'qemu-xhci,id=usb', '-device', 'usb-tablet,bus=usb.0'))
        if name.startswith('atapi-'):
            argv.extend(('-drive', f'if=none,id=opticalide,file={art / "ide.iso"},format=raw,media=cdrom,readonly=on',
                         '-device', 'ide-cd,drive=opticalide,bus=ide.1,unit=0'))
        if name in ('atapi-mixed', 'atapi-tray'):
            argv.extend(('-device', 'ich9-ahci,id=opticalsata',
                         '-drive', 'if=none,id=emptytray,media=cdrom,readonly=on',
                         '-device', 'ide-cd,drive=emptytray,bus=opticalsata.0',
                         '-drive', f'if=none,id=opticaldisc,file={art / "sata.iso"},format=raw,media=cdrom,readonly=on',
                         '-device', 'ide-cd,drive=opticaldisc,bus=opticalsata.1'))
        test_audio = name != 'playnote-hda' and (script == 'playnote' or name in ('beat','dicty','marble','heliothryx','bomber'))
        if test_audio:
            argv.extend(('-audiodev', 'wav,id=pcm,path='+str(art/'notes.wav')+',out.frequency=48000'))
        if name == 'playnote-hda-ich9':
            argv.extend(('-device', 'ich9-intel-hda,id=hda',
                         '-device', 'hda-micro,cad=2,bus=hda.0,audiodev=pcm'))
        elif test_audio:
            audio_device = {
                'playnote-es1370': 'ES1370',
                'playnote-sb16': 'sb16',
                'playnote-sb16-alt': 'sb16,iobase=0x240,dma16=6,irq=7',
            }.get(name, 'AC97')
            argv.extend(('-device', audio_device+',audiodev=pcm'))
            if name == 'playnote-sb16-alt':
                argv.extend(('-device', 'intel-hda'))  # no codec: fall back to SB16
        if name == 'usb-wheel':
            machine = 'q35' if cpus > 255 else 'pc'
            argv.extend(('-machine', f'{machine},i8042=off', '-device', 'qemu-xhci,id=usb',
                         '-device','usb-kbd,bus=usb.0','-device','usb-mouse,bus=usb.0'))
        if name == 'mousecfg-serial':
            argv.extend(('-serial','msmouse'))
        if name in ('reboot','shell-reboot','mousecfg'):
            argv.remove('-no-reboot')
        if name in ('mine', 'foxhunt'):
            argv.append('-snapshot')   # compare both outcomes from one randomly generated field
        with (art/'qemu.log').open('w') as log:
            proc = subprocess.Popen(argv, stdout=log, stderr=subprocess.STDOUT)
            try:
                deadline = time.monotonic()+60
                serial = art/'serial.log'
                while time.monotonic() < deadline:
                    if proc.poll() is not None:
                        raise RuntimeError((art/'qemu.log').read_text(errors='replace'))
                    if serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text(errors='replace'):
                        break
                    time.sleep(.1)
                else:
                    raise RuntimeError('boot timed out')
                if name.startswith('view3ds'):
                    run_script('view3ds', art, model)
                elif name in ('voxel','log-el','vox-tgl', 'vox-mover', 'vox-creator','cnc-editor'):
                    run_script(name,art,disk)
                elif name in ('info3ds','info3ds-user'):
                    run_script('info3ds',art,name,disk)
                elif name in ('numbers', 'numbers-ru', 'foxhunt'):
                    run_script('grid-games', art, name)
                elif name in ('lights', 'mblocks', 'the_bus'):
                    run_script('logic-games', art, name)
                elif name in ('rdsave', 'rdsave-no-image'):
                    run_script('rdsave', art, disk, *([base_disk] if name == 'rdsave' else []))
                elif name in ('poweroff', 'reboot'):
                    run_script('power', art, name)
                elif name in ('shell-poweroff', 'shell-reboot'):
                    run_script('power', art, name.removeprefix('shell-'), '--shell')
                elif name.startswith('passwordgen'):
                    run_script('passwordgen', art, *(['--no-rng'] if name.endswith('-no-rng') else []))
                elif name=='calendar-ru':
                    run_script('utilities',art,'--russian')
                elif name=='kosilka-pack':
                    run_script('kosilka',art,'--pack')
                elif script == 'playnote':
                    run_script(script, art, '--capture', art / 'notes.wav')
                elif name == 'webview':
                    run_script(script, art, '--converter-port', converter_port)
                elif name == 'usb-wheel':
                    run_script('webview',art,'--wheel-only')
                elif name in ('mousecfg','mousecfg-serial'):
                    run_script('mousecfg',art,disk,*(['--serial'] if name.endswith('-serial') else []))
                elif name in ('board', 'kiv-png', 'unz'):
                    run_script(script, disk, '--art-dir', art)
                elif name=='binary-tools':
                    run_script(script, disk, '--art-dir', art)
                elif name=='ktcc-streams':
                    run_script('ktcc', art, '--streams')
                elif name in ('cmm-containers','cmm-graphics', 'cmm-pipet','cmm-helpers'):
                    run_script('cmm-compiler', art, '--'+name.split('-')[1])
                elif name == 'virtdisk-iso':
                    run_script('virtdisk', art, disk, '--iso')
                elif name.startswith('atapi-'):
                    extra_args = {'atapi-mixed': ('--mixed',), 'atapi-tray': ('--tray',)}
                    run_script('atapi', art, disk, *extra_args.get(name, ()))
                elif name in ('dgen', 'copy2', 'kfm', 'fnav', 'genfiles', 'madmouse', 'lod', 'fspeed', 'life2', 'life3', 'nsider', 'thashview', 'notes', 'classic', 'tinypad', 'associations', 'table', 'virtdisk', 'sudoku', '2048', 'httpget', 'cedit', 'dl', 'snake', 'ftpc', 'kpack', 'animage', 'iconedit', 'imgf', 'img-transform', 'unrtf', 'man2html', 'mgb', 'copyr', 'files-batch', 'unimg', 'midamp', 'fasm', 'tinybasic', 'fliplayer', 'arkanoid', 'fara'):
                    run_script(script, art, disk)
                elif name == 'appplus-volume':
                    run_script('appplus',art,'--volume')
                elif name == 'appplus-choose':
                    run_script(script, art, '--choose')
                elif name == 'marble-save':
                    run_script('marble', art, disk, '--save')
                elif name == 'fb2-config':
                    run_script('fb2read', art, '--configured')
                elif name == 'games-custom':
                    run_script(script, art, '--custom')
                else:
                    run_script(script, art)
            finally:
                if proc.poll() is None:
                    proc.terminate()
                    try:
                        proc.wait(timeout=10)
                    except subprocess.TimeoutExpired:
                        proc.kill()
                        proc.wait()
        if script == 'playnote' or name in ('piano','midamp','donkey','ataka','beat','dicty','marble','heliothryx','bomber'):
            audio_flags = ('--resampled',) if name.startswith('playnote-sb16') or name == 'playnote-es1370' else ()
            try:
                run_script(script, '--audio', art/'notes.wav', *audio_flags)
            except subprocess.CalledProcessError:
                failure_dir = env.get('K64_TEST_FAILURE_DIR')
                if failure_dir and (art/'notes.wav').exists():
                    evidence = Path(failure_dir)
                    evidence.mkdir(parents=True, exist_ok=True)
                    shutil.copyfile(art/'notes.wav', evidence/(name+'.wav'))
                raise


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('cases', nargs='*', metavar='CASE', help=', '.join(CASES))
    ap.add_argument('--jobs', type=int, default=2)
    ap.add_argument('--cpus', type=int, default=1, metavar='CPUS')
    ap.add_argument('--qemu', default='qemu-system-x86_64')
    ap.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = ap.parse_args()
    if args.cpus < 1:
        ap.error('--cpus must be positive')
    names = args.cases or CASES
    unknown = set(names)-set(CASES)
    if unknown or args.jobs < 1:
        ap.error('use listed case names and a positive --jobs')
    failed = []
    with tempfile.TemporaryDirectory(prefix='kolibri-app-checks-') as tmp:
        esp = launcher['make_esp'](tmp, str(args.bin_dir.resolve()))
        # Each VM gets a private copy-on-write EFI overlay; kernel bytes are shared.
        boot_drive = launcher['esp_drive'](esp) + ',snapshot=on'
        base_disk = Path(tmp) / 'desktop.img'
        shutil.copyfile(ROOT / 'build/fs-v1/disk-desktop.img', base_disk)
        manifest=snapshot_manifest(base_disk,Path(tmp)/'fixtures',ROOT)
        with ThreadPoolExecutor(max_workers=args.jobs) as pool:
            work = [(name, pool.submit(run_case, name, args.qemu, args.cpus, boot_drive, base_disk, esp, manifest))
                    for name in names]
            for name, result in work:
                try:
                    result.result()
                except (subprocess.SubprocessError, OSError, RuntimeError) as exc:
                    failed.append(name)
                    print(f'FAIL {name}: {exc}', file=sys.stderr, flush=True)
    print(f'{len(names)-len(failed)}/{len(names)} application checks passed', flush=True)
    return bool(failed)


if __name__ == '__main__':
    sys.exit(main())
