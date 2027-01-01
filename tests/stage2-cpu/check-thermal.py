#!/usr/bin/env python3
"""Exercise AMD and Intel temperature drivers with UEFI register fixtures."""
import os
from pathlib import Path
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
FORK = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
HOST = os.environ.get('FASMG', FORK / 'build/fasm2-bootstrap/fasmg-macos-x64')


def main():
    with tempfile.TemporaryDirectory(prefix='k64-thermals-') as tmp:
        esp = Path(tmp)
        boot = esp / 'EFI' / 'BOOT'
        boot.mkdir(parents=True)
        subprocess.run([HOST, "-iInclude 'fasm2.inc'", Path(__file__).with_name('thermal.asm'),
                        boot / 'BOOTX64.EFI'], env={**os.environ, 'INCLUDE': str(FORK / 'include')},
                       check=True)
        result = subprocess.run(['qemu-system-x86_64', '-accel', 'tcg', '-m', '128',
                                 '-cpu', 'qemu64,family=23,model=1,model-id=AMD Ryzen 7 1700X',
                                 '-bios', ROOT / 'OVMF.fd', '-drive', f'format=raw,file=fat:rw:{esp}',
                                 '-device', 'isa-debug-exit,iobase=0xf4,iosize=4', '-display', 'none',
                                 '-serial', 'none', '-monitor', 'none', '-nic', 'none', '-no-reboot'],
                                timeout=30)
        if result.returncode != 67:
            raise SystemExit(f'Thermal fixture exited with status {result.returncode}')
        print('PASS K10 direct PCI, family 15h indexed access, Zen SMN, range and absent devices; Intel DTS validity, TjMax and missing MSRs')
        print('PASS AMD/Hygon root selection, redundant and incomplete groups, node 1 limits and hysteresis, Ryzen Tdie offset, signed CCD readings and absent CCDs')
        print('PASS compiled C k10temp service, 13 output fields, default and explicit nodes, invalid 64-bit lengths and missing hardware')
        print('PASS IT87 signed temperature, ADC voltage, 8- and 16-bit tachometers, IT8712F/IT8716F fan4/5 enable masks, revision limits and disabled monitor')
        print('PASS Winbond legacy and extended banks, fractional temperatures, fan mux and vendor checks')
        print('PASS SMBIOS 2/3 validation and uGuru sensor reads, timeout and recovery')


if __name__ == '__main__':
    main()
