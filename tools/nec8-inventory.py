#!/usr/bin/env python3
"""Print a read-only Linux hardware inventory for NEC8 bring-up as JSON.

Run under a Linux live system as an ordinary user. Null means unknown or
unavailable. EDID describes advertised timings. Only the optional xrandr
section reports the current X server modes, independently of DRM connector IDs.
"""
import argparse
import json
import os
from pathlib import Path
import re
import subprocess


BDF = r'[0-9a-fA-F]{4}:[0-9a-fA-F]{2}:[0-9a-fA-F]{2}\.[0-7]'
USB = r'(?:usb\d+|\d+-\d+(?:\.\d+)*)'


def read(path, limit=256):
    try:
        with path.open('rb') as f:
            return f.read(limit)
    except OSError:
        return b''


def text(path):
    return read(path).decode('utf-8', 'replace').strip()


def entries(path, pattern):
    try:
        return sorted(p for p in path.iterdir() if re.fullmatch(pattern, p.name))
    except OSError:
        return None


def label(value):
    """Filter placeholder firmware strings and unexpected identifiers."""
    value = ' '.join(value.split())
    if value.lower() in ('', 'none', 'unknown', 'default string', 'not specified', 'n/a',
                         'system product name', 'system version', 'base board product name',
                         'to be filled by o.e.m.', 'to be filled by oem'):
        return None
    if len(value) > 128 or re.search(
            r'[/\\]|\S@\S|(?:[0-9a-f]{2}[:-]){5}[0-9a-f]{2}|\b[0-9a-f]{12,}\b|\bserial\b',
            value, re.I):
        return None
    return value


def number(value):
    return int(value) if re.fullmatch(r'[0-9]{1,10}', value) else None


def hex_id(value, digits=4):
    match = re.fullmatch(r'(?:0[xX])?([0-9a-fA-F]{1,' + str(digits) + '})', value)
    return match[1].lower().zfill(digits) if match else None


def link_parts(path):
    try:
        return Path(os.readlink(path)).parts
    except OSError:
        return ()


def driver(device):
    parts = link_parts(device / 'driver')
    if parts and re.fullmatch(r'[a-zA-Z0-9_.+-]{1,64}', parts[-1]):
        return label(parts[-1])
    return None


def controller(path):
    return next((s.lower() for s in reversed(link_parts(path)) if re.fullmatch(BDF, s)), None)


def dmi(sys):
    base = sys / 'class/dmi/id'
    if not base.is_dir():
        base = sys / 'devices/virtual/dmi/id'
    fields = ('sys_vendor', 'product_name', 'product_version', 'board_vendor', 'board_name',
              'board_version', 'bios_vendor', 'bios_version')
    result = {name: label(text(base / name)) for name in fields}
    date = text(base / 'bios_date')
    result['bios_date'] = date if re.fullmatch(r'\d{2}/\d{2}/\d{4}|\d{4}-\d{2}-\d{2}', date) else None
    return result


def cpu(proc):
    data = read(proc / 'cpuinfo', 4 << 20).decode('ascii', 'replace')
    records = []
    cores = set()
    for block in re.split(r'\n\s*\n', data):
        fields = {}
        for line in block.splitlines():
            key, _, value = line.partition(':')
            if key.strip() in ('processor', 'vendor_id', 'model name', 'cpu family', 'model',
                               'stepping', 'core id', 'physical id'):
                fields[key.strip()] = value.strip()
        if number(fields.get('processor', '')) is not None:
            records.append(fields)
            pair = tuple(number(fields.get(k, '')) for k in ('physical id', 'core id'))
            cores.add(pair)
    if not records:
        return None
    first = records[0]
    return dict(vendor=label(first.get('vendor_id', '')), model_name=label(first.get('model name', '')),
                family=number(first.get('cpu family', '')), model=number(first.get('model', '')),
                stepping=number(first.get('stepping', '')), logical_processors=len(records),
                physical_cores=len(cores) if all(None not in pair for pair in cores) else None)


def pci(sys):
    devices = entries(sys / 'bus/pci/devices', BDF)
    if devices is None:
        return None
    result = []
    for p in devices:
        record = {key: hex_id(text(p / key)) for key in
                  ('vendor', 'device', 'subsystem_vendor', 'subsystem_device')}
        record.update(bdf=p.name.lower(), class_code=hex_id(text(p / 'class'), 6),
                      revision=hex_id(text(p / 'revision'), 2), driver=driver(p))
        result.append(record)
    return result


def usb(sys):
    devices = entries(sys / 'bus/usb/devices', USB + r'(?::\d+\.\d+)?')
    if devices is None:
        return None
    interfaces = {}
    for p in devices:
        dev, sep, iface = p.name.partition(':')
        if sep:
            interfaces.setdefault(dev, []).append(dict(
                interface=iface, driver=driver(p), class_code=hex_id(text(p / 'bInterfaceClass'), 2),
                subclass=hex_id(text(p / 'bInterfaceSubClass'), 2),
                protocol=hex_id(text(p / 'bInterfaceProtocol'), 2)))
    result = []
    for p in devices:
        if ':' in p.name:
            continue
        speed = text(p / 'speed')
        result.append(dict(port=p.name, root_hub=p.name.startswith('usb'), controller_pci=controller(p),
                           vid=hex_id(text(p / 'idVendor')), pid=hex_id(text(p / 'idProduct')),
                           speed_mbps=float(speed) if re.fullmatch(r'\d{1,6}(?:\.\d+)?', speed) else None,
                           driver=driver(p), interfaces=interfaces.get(p.name, [])))
    return result


def codecs(sys, proc):
    hda = entries(sys / 'bus/hdaudio/devices', r'hdaudioC\d+D\d+')
    cards = entries(proc / 'asound', r'card\d+')
    result = {}
    for card in cards or []:
        for path in entries(card, r'codec#\d+') or []:
            key = (int(card.name[4:]), int(path.name[6:]))
            fields = {}
            for line in read(path, 1024).decode('ascii', 'replace').splitlines():
                name, _, value = line.partition(':')
                if name in ('Codec', 'Vendor Id', 'Subsystem Id', 'Revision Id'):
                    fields[name] = value.strip()
            result[key] = dict(name=label(fields.get('Codec', '')), driver=None,
                               vendor_id=hex_id(fields.get('Vendor Id', ''), 8),
                               subsystem_id=hex_id(fields.get('Subsystem Id', ''), 8),
                               revision_id=hex_id(fields.get('Revision Id', ''), 8))
    for p in hda or []:
        key = tuple(map(int, re.findall(r'\d+', p.name)))
        record = result.setdefault(key, {})
        for field in ('vendor_id', 'subsystem_id', 'revision_id'):
            record[field] = hex_id(text(p / field), 8) or record.get(field)
        record['name'] = record.get('name') or label(text(p / 'vendor_name') + ' ' + text(p / 'chip_name'))
        record['driver'] = driver(p)
    if not result and hda is None and cards is None:
        return None
    return [dict(card=k[0], address=k[1], **result[k]) for k in sorted(result)]


def preferred_timing(edid):
    # EDID 1.x feature bit 1 marks the first detailed timing as preferred.
    if edid[18] != 1 or not edid[24] & 2:
        return None
    d = edid[54:72]
    clock = int.from_bytes(d[:2], 'little') * 10
    width = d[2] | (d[4] >> 4) << 8
    hblank = d[3] | (d[4] & 15) << 8
    height = d[5] | (d[7] >> 4) << 8
    vblank = d[6] | (d[7] & 15) << 8
    if not all((clock, width, height, hblank, vblank)):
        return None
    interlaced = bool(d[17] & 128)
    htotal, vtotal = width + hblank, height + vblank
    if interlaced:
        height *= 2
        vtotal = 2 * vtotal + 1
    hz = clock * 1000 / (htotal * vtotal)
    return dict(width=width, height=height, interlaced=interlaced, pixel_clock_khz=clock,
                htotal=htotal, vtotal=vtotal, frame_hz=round(hz, 3),
                refresh_hz=round(hz * (2 if interlaced else 1), 3))


def edid_info(data):
    if not data:
        return None
    header = data.startswith(b'\x00\xff\xff\xff\xff\xff\xff\x00')
    expected = 1 + data[126] if len(data) >= 128 else None
    checks = [sum(data[i:i+128]) % 256 == 0 for i in range(0, len(data)-127, 128)]
    valid = header and expected is not None and len(data) == expected * 128 and all(checks)
    return dict(valid=valid, header_valid=header, expected_blocks=expected,
                checksum_valid=checks, preferred_timing=preferred_timing(data) if valid else None)


def displayport(sys):
    ports = entries(sys / 'class/drm', r'card\d+-(?:eDP|DP)-\d+(?:-\d+)*')
    if ports is None:
        return None
    result = []
    for p in ports:
        state = text(p / 'status')
        modes = read(p / 'modes', 16384).decode('ascii', 'replace').splitlines()
        result.append(dict(connector=p.name, controller_pci=controller(p),
                           connected={'connected': True, 'disconnected': False}.get(state),
                           enabled={'enabled': True, 'disabled': False}.get(text(p / 'enabled')),
                           advertised_modes=sorted({m for m in modes if re.fullmatch(r'\d+x\d+i?', m)}) or None,
                           edid=edid_info(read(p / 'edid', 256 * 128 + 1))))
    return result


def parse_xrandr(output):
    # The '*' marks the current rate, '+' alone is only a preference.
    outputs = []
    current = None
    for line in output.splitlines():
        if not line.startswith((' ', '\t')):
            current = None
            port = re.match(r'((?:DP|DisplayPort|eDP|HDMI(?:-A)?|DVI(?:-[DI])?|VGA|XWAYLAND)'
                            r'-?\d+(?:-\d+)*) connected\b', line)
            if port:
                current = dict(output=port[1], current_mode=None)
                outputs.append(current)
        elif current is not None:
            mode = re.match(r'\s+(\d+)x(\d+)(i?)\s+', line)
            rate = re.search(r'\s(\d+(?:\.\d+)?)\*\+?(?:\s|$)', line)
            if mode and rate:
                current['current_mode'] = dict(width=int(mode[1]), height=int(mode[2]),
                                               interlaced=bool(mode[3]), refresh_hz=float(rate[1]))
    return outputs


def xrandr():
    # Never use a remote X display or request output reconfiguration.
    if not re.fullmatch(r':\d+(?:\.\d+)?', os.environ.get('DISPLAY', '')):
        return dict(status='no_local_display', outputs=None)
    try:
        run = subprocess.run(['/usr/bin/xrandr', '--current'], timeout=5, check=True,
                             stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                             stderr=subprocess.DEVNULL, env=dict(os.environ, LC_ALL='C'))
    except (OSError, subprocess.SubprocessError):
        return dict(status='unavailable', outputs=None)
    return dict(status='queried', outputs=parse_xrandr(run.stdout.decode('ascii', 'replace')))


def inventory(root, query=False):
    sys, proc = root / 'sys', root / 'proc'
    live = root == Path('/')
    return dict(source='linux' if live else 'offline', smbios=dmi(sys), cpu=cpu(proc),
                pci=pci(sys), usb=usb(sys), hda_codecs=codecs(sys, proc),
                displayport=displayport(sys),
                xrandr=xrandr() if live and query else
                dict(status='offline' if not live else 'not_requested', outputs=None))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', type=Path, default=Path('/'),
                        help='offline directory containing sys and proc trees')
    parser.add_argument('--xrandr', action='store_true',
                        help='also query the local X server with xrandr --current')
    args = parser.parse_args()
    print(json.dumps(inventory(args.root, args.xrandr), indent=2, sort_keys=True))
