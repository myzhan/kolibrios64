#!/usr/bin/env python3
"""Exercise native XD Pascal SysV calls in both directions across a K64LIB02 boundary."""
import argparse
import os
from pathlib import Path
import runpy
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE / 'check-setup.py'))
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
NATIVE = '/KOLIBRIOS/DEVELOP/XDPASCAL/NATIVE/'

PROBE = b"""program NativeABI;
uses KolibriOS;
type
  TPing = function: Integer stdcall;
  TAddress = function(var A: Integer; B, C, D, E, F, G: Integer;
                      var P: Pointer): Pointer cdecl;
  TMix = function(A: Integer; S0: Single; Alias: Pointer; D1: Double;
                  var Target: Integer; S2: Single; C: Integer; D3: Double;
                  D: Integer; S4: Single; E: Integer; D5: Double;
                  F: Integer; S6: Single; D7, D8: Double; var Value: Double;
                  S9: Single; Last: Pointer): Double cdecl;
  TSum = function(A, B, C, D, E, F, G, H, I: Single; Tail: Integer): Single stdcall;
  TStore = procedure(var Target: Integer; Value: Integer;
                     Factor: Single; Offset: Double) cdecl;
  TStep = function(A: Integer; Scale: Single; Bias: Double;
                   var Value: Integer): Double stdcall;
  TApply = function(Callback: TStep; var Value: Integer): Double cdecl;
  TUpdate = procedure(var A: Integer; B: Integer) stdcall;
var
  Lib, P, Q: Pointer;
  Ping: TPing;
  Address: TAddress;
  Mix: TMix;
  Sum: TSum;
  Store: TStore;
  Step: TStep;
  Apply: TApply;
  Update: TUpdate;
  N, I, CallbackCount: Integer;
  S: Single;
  D, X: Double;

function Bind(Name: PAnsiChar): Pointer;
begin
  Result := GetProcAddress(Lib, Name);
  if Result = nil then Halt(2);
end;

function PascalStep(A: Integer; Scale: Single; Bias: Double;
                    var Value: Integer): Double stdcall;
begin
  Inc(CallbackCount);
  Value := Value + A;
  Result := Value * Scale + Bias;
end;

procedure PascalUpdate(var A: Integer; B: Integer) stdcall;
begin
  A := A * 10 + B;
end;

procedure PascalStore(var Target: Integer; Value: Integer;
                      Factor: Single; Offset: Double) cdecl;
begin
  Target := Trunc(Value * Factor + Offset);
end;

function PascalAddress(var A: Integer; B, C, D, E, F, G: Integer;
                       var P: Pointer): Pointer cdecl;
begin
  A := B + C*10 + D*100 + E*1000 + F*10000 + G*100000;
  P := @A;
  Result := P;
end;

function PascalSum(A, B, C, D, E, F, G, H, I: Single; Tail: Integer): Single stdcall;
begin
  Result := A + B - C + D - E + F - G + H - I + Tail;
end;

function PascalMix(A: Integer; S0: Single; Alias: Pointer; D1: Double;
                   var Target: Integer; S2: Single; C: Integer; D3: Double;
                   D: Integer; S4: Single; E: Integer; D5: Double;
                   F: Integer; S6: Single; D7, D8: Double; var Value: Double;
                   S9: Single; Last: Pointer): Double cdecl;
begin
  if (Alias <> @Target) or (Last <> @Value) then Halt(21);
  if (A <> -101) or (C <> 4004) or (D <> 5005) or (E <> -6006) or
     (F <> 7007) then Halt(22);
  if (S0 <> 1.5) or (S2 <> -3.75) or (S4 <> 5.25) or
     (S6 <> 7.5) or (S9 <> -10.25) then Halt(23);
  if (D1 <> -2.25) or (D3 <> 0.125) or (D5 <> 6.625) or
     (D7 <> -8.875) or (D8 <> 16777217.5) then Halt(24);
  Target := Target + 9;
  Value := D8 + D1;
  Result := Value + D3;
end;

begin
  Lib := LoadLibrary('/LIB/ABI.K64');
  if Lib = nil then Halt(1);
  Ping := Bind('abi_ping');
  Address := Bind('abi_address');
  Mix := Bind('abi_mixed');
  Sum := Bind('abi_single');
  Store := Bind('abi_store');
  Apply := Bind('abi_callback');
  if Ping() <> -101 then Halt(3);
  N := 13;
  P := nil;
  Q := Address(N, 2, -3, 4, 5, 6, -7, P);
  if (Q <> @N) or (P <> @N) then Halt(4);
  Store(N, -7, 1.5, 0.25);
  if N <> -10 then Halt(5);
  WriteLn('Module pointer and var OK');

  N := 5;
  for I := 1 to 128 do
  begin
    D := 0;
    X := Mix(Ping(), 1.5, @N, -2.25, N, -3.75, 4004, 0.125, 5005, 5.25,
             -6006, 6.625, 7007, 7.5, -8.875, 16777217.5, D, -10.25, @D);
    if N <> 5 + I*9 then Halt(6);
    if D <> 16777215.25 then Halt(7);
    if X <> 16777215.375 then Halt(8);
    S := Sum(1.5, 2, 3, 4, 5, 6, 7, 8, 9, 12345);
    if S <> -2.5 then Halt(9);
    if Ping() + Ping() <> -202 then Halt(10);
  end;
  WriteLn('Mixed GP SSE spills OK');

  N := 20;
  X := PascalStep(-7, 1.5, 0.125, N);
  if (X <> 19.625) or (N <> 13) then Halt(11);
  Step := @PascalStep;
  N := 20;
  X := Step(-7, 1.5, 0.125, N);
  if (X <> 19.625) or (N <> 13) then Halt(12);
  PascalUpdate(N, 1);
  Update := @PascalUpdate;
  Update(N, 2);
  if N <> 1312 then Halt(13);
  PascalStore(N, 10, 2.25, 0.75);
  if N <> 23 then Halt(14);
  Store := @PascalStore;
  Store(N, 5, -1.25, 0.125);
  if N <> -6 then Halt(15);
  WriteLn('Pascal scalar calls OK');

  P := nil;
  Q := PascalAddress(N, 1, 2, 3, 4, 5, 6, P);
  if (N <> 654321) or (P <> @N) or (Q <> @N) then Halt(16);
  P := nil;
  Address := @PascalAddress;
  Q := Address(N, 6, 5, 4, 3, 2, 1, P);
  if (N <> 123456) or (P <> @N) or (Q <> @N) then Halt(17);
  S := PascalSum(1.5, 2, 3, 4, 5, 6, 7, 8, 9, 7);
  if S <> 4.5 then Halt(18);
  Sum := @PascalSum;
  S := Sum(1.5, 2, 3, 4, 5, 6, 7, 8, 9, -7);
  if S <> -9.5 then Halt(19);
  D := 0;
  X := PascalMix(Ping(), 1.5, @N, -2.25, N, -3.75, 4004, 0.125, 5005, 5.25,
                 -6006, 6.625, 7007, 7.5, -8.875, 16777217.5, D, -10.25, @D);
  if (N <> 123465) or (D <> 16777215.25) or (X <> 16777215.375) then Halt(25);
  Mix := @PascalMix;
  D := 0;
  X := Mix(Ping(), 1.5, @N, -2.25, N, -3.75, 4004, 0.125, 5005, 5.25,
           -6006, 6.625, 7007, 7.5, -8.875, 16777217.5, D, -10.25, @D);
  if (N <> 123474) or (D <> 16777215.25) or (X <> 16777215.375) then Halt(26);
  WriteLn('Pascal stack calls OK');

  N := 20;
  CallbackCount := 0;
  X := Apply(@PascalStep, N);
  if CallbackCount <> 1 then Halt(27);
  if (X <> 17.375) or (N <> 13) then Halt(20);
  WriteLn('Module callback OK');
end.
"""


def check(work, bin_dir):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    module = work / 'abi.k64'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / 'xdpk-abi.asm', module],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    assert module.read_bytes()[:8] == b'K64LIB02'
    source = work / 'probe.pas'
    source.write_bytes(PROBE)
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN')}
    manifest['/X.KEX'] = files[NATIVE+'X64.KEX']
    for name in ('SYSTEM.PAS', 'KOLIBRIOS.PAS', 'STARTUP.BIN'):
        manifest['/UNITS/'+name] = files[NATIVE+'UNITS/'+name]
    manifest['/LIB/ABI.K64'] = module
    manifest['/A.PAS'] = source
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work / 'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](art, disk)
        for options in ('', '-segments '):
            run('term --exec /x.kex '+options+'/a.pas')
            line('Complete. Code size:')
            line('[Program exited] Status 0')
            ui.key('esc')
            volume = ktcc['Fat32'](disk.read_bytes(), long_names=True)
            code = volume.read('/A.KEX')
            stub = volume.read('/UNITS/STARTUP.BIN')
            if options:
                assert code[8]==48 and code[64:2048]==stub[64:]
            else:
                assert code[:24] == stub[:24] and code[40:2048] == stub[40:]
            run('term --exec /a.kex')
            for stage in ('Module pointer and var', 'Mixed GP SSE spills', 'Pascal scalar calls',
                          'Pascal stack calls', 'Module callback'):
                line(stage+' OK')
                print('PASS', stage, flush=True)
            line('[Program exited] Status 0')
            ui.key('esc')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-xabi.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
