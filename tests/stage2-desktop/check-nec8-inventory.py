#!/usr/bin/env python3
"""Validate the read-only NEC8 inventory using a synthetic Linux tree."""
import json
from pathlib import Path
import runpy
import subprocess
import sys
import tempfile
from unittest.mock import patch


TOOL = Path(__file__).resolve().parents[2] / 'tools/nec8-inventory.py'
inventory = runpy.run_path(str(TOOL))


def attributes(path, **values):
    path.mkdir(parents=True, exist_ok=True)
    for key, value in values.items():
        if isinstance(value, bytes):
            (path / key).write_bytes(value)
        else:
            (path / key).write_text(str(value) + '\n')


def checksum(block):
    block[127] = (-sum(block[:127])) & 255
    return bytes(block)


def monitor():
    base = bytearray(128)
    base[:8] = bytes.fromhex('00ffffffffffff00')
    base[12:16] = b'ABCD'
    base[18:20] = bytes((1, 4))
    base[24] = 2
    # 594 MHz, 3840+560 by 2160+90, 60 Hz progressive.
    base[54:56] = (59400).to_bytes(2, 'little')
    base[56:62] = bytes((0, 48, 0xf2, 112, 90, 0x80))
    base[72:90] = b'\0\0\0\xff\0RAWEDIDSECRET'
    base[126] = 1
    extension = bytearray(128)
    extension[:3] = bytes((2, 3, 4))
    return checksum(base) + checksum(extension)


def fixture(root):
    sysfs = root / 'sys'
    attributes(sysfs / 'class/dmi/id', sys_vendor='Fixture', product_name='Example NEC8',
               board_name='TEST-BOARD', board_version='Not specified', bios_version='1.23',
               bios_date='04/09/2020', product_serial='SECRET', board_serial='SECRET',
               product_uuid='SECRET', board_asset_tag='SECRET', product_version='aa:bb:cc:dd:ee:ff')
    attributes(root / 'proc/sys/kernel', hostname='SECRET')
    attributes(root / 'proc', cpuinfo='\n\n'.join(
        f'processor : {i}\nvendor_id : GenuineIntel\ncpu family : 6\nmodel : 158\n'
        f'model name : Intel(R) Core(TM) i3-9100T CPU @ 3.10GHz\nstepping : 11\nphysical id : 0\n'
        f'core id : {i}\nSerial : SECRET' for i in range(4)))
    gpu = sysfs / 'bus/pci/devices/0000:00:02.0'
    attributes(gpu, vendor='0x8086', device='0x3e91', subsystem_vendor='0x1234',
               subsystem_device='0xabcd', revision='0x03', **{'class': '0x030000'})
    (gpu / 'driver').symlink_to('../../../drivers/i915')
    attributes(gpu / 'net/eth0', address='aa:bb:cc:dd:ee:ff')
    controller = sysfs / 'bus/pci/devices/0000:00:14.0'
    attributes(controller, vendor='0x8086', device='0xa36d', **{'class': '0x0c0330'})
    (controller / 'driver').symlink_to('../../../drivers/xhci_hcd')
    usb = sysfs / 'bus/usb/devices'
    attributes(usb / 'usb1', idVendor='1d6b', idProduct='0002', speed='480')
    mouse = controller / 'usb1/1-2/1-2.3'
    attributes(mouse, idVendor='046D', idProduct='C077', speed='1.5',
               serial='SECRET', product='SECRET')
    (usb / '1-2.3').symlink_to(mouse)
    iface = usb / '1-2.3:1.0'
    attributes(iface, bInterfaceClass='03', bInterfaceSubClass='01', bInterfaceProtocol='02')
    (iface / 'driver').symlink_to('../../../drivers/usbhid')
    attributes(sysfs / 'bus/hdaudio/devices/hdaudioC0D0', vendor_id='0x10ec0256',
               subsystem_id='0x12345678')
    attributes(root / 'proc/asound/card0', **{
        'codec#0': 'Codec: Realtek ALC256\nVendor Id: 0x10ec0256\nRevision Id: 0x100002\nSerial: SECRET',
        'codec#2': 'Codec: Intel HDMI\nVendor Id: 0x8086280b'})
    drm = sysfs / 'class/drm'
    port = gpu / 'drm/card0/card0-DP-1'
    attributes(port, status='connected', enabled='enabled', edid=monitor(),
               modes='3840x2160\n1920x1080\n1920x1080\nSECRET')
    attributes(drm / 'card0-DP-2', status='disconnected', enabled='disabled', edid=b'')
    attributes(drm / 'card1-DP-1-2', status='unknown', edid=monitor()[:-1])
    (drm / 'card0-DP-1').symlink_to(port)


def offline(root):
    command = [sys.executable, '-B', str(TOOL), '--root', str(root), '--xrandr']
    output = subprocess.check_output(command).decode()
    for private in ('SECRET', 'aa:bb:cc:dd:ee:ff', str(root), '/sys/', '/proc/', 'serial',
                    'hostname', 'product_uuid', monitor().hex()):
        assert private not in output, private
    return json.loads(output)


def check_report(root):
    empty = offline(root)
    for field in ('pci', 'usb', 'hda_codecs', 'displayport', 'cpu'):
        assert empty[field] is None, field
    assert all(v is None for v in empty['smbios'].values())
    fixture(root)
    data = offline(root)
    assert data['source'] == 'offline' and data['xrandr'] == dict(status='offline', outputs=None)
    dmi = data['smbios']
    assert dmi['product_name'] == 'Example NEC8' and dmi['board_name'] == 'TEST-BOARD'
    assert dmi['bios_version'] == '1.23' and dmi['bios_date'] == '04/09/2020'
    assert dmi['board_version'] is None and dmi['product_version'] is None
    cpu = data['cpu']
    assert 'i3-9100T' in cpu['model_name'] and cpu['physical_cores'] == cpu['logical_processors'] == 4
    gpu, xhci = data['pci']
    assert gpu == dict(bdf='0000:00:02.0', vendor='8086', device='3e91', class_code='030000',
                       subsystem_vendor='1234', subsystem_device='abcd', revision='03', driver='i915')
    assert xhci['driver'] == 'xhci_hcd' and xhci['subsystem_device'] is None
    mouse, hub = data['usb']
    assert mouse['controller_pci'] == xhci['bdf'] and mouse['port'] == '1-2.3'
    assert mouse['vid'] == '046d' and mouse['pid'] == 'c077' and mouse['speed_mbps'] == 1.5
    assert mouse['interfaces'] == [dict(interface='1.0', driver='usbhid', class_code='03',
                                        subclass='01', protocol='02')]
    assert hub['root_hub'] and hub['speed_mbps'] == 480
    analog, hdmi = data['hda_codecs']
    assert analog['name'] == 'Realtek ALC256' and analog['vendor_id'] == '10ec0256'
    assert analog['subsystem_id'] == '12345678' and analog['revision_id'] == '00100002'
    assert hdmi['address'] == 2 and hdmi['vendor_id'] == '8086280b'
    dp, unused, unknown = data['displayport']
    assert dp['connected'] and dp['enabled'] and dp['controller_pci'] == gpu['bdf']
    assert dp['advertised_modes'] == ['1920x1080', '3840x2160']
    assert dp['edid']['valid'] and dp['edid']['checksum_valid'] == [True, True]
    assert dp['edid']['preferred_timing'] == dict(width=3840, height=2160, pixel_clock_khz=594000,
        htotal=4400, vtotal=2250, frame_hz=60, refresh_hz=60, interlaced=False)
    assert unused['connected'] is False and unused['edid'] is None
    assert unknown['connected'] is None and unknown['enabled'] is None
    assert not unknown['edid']['valid'] and unknown['edid']['preferred_timing'] is None


def check_edid():
    parse = inventory['edid_info']
    for index in (0, 54, 200):
        bad = bytearray(monitor())
        bad[index] ^= 1
        info = parse(bad)
        assert not info['valid'] and not info['checksum_valid'][index // 128]
        assert info['preferred_timing'] is None
    base = bytearray(monitor()[:128])
    base[126] = 0
    base[24] = 0
    info = parse(checksum(base))
    assert info['valid'] and info['preferred_timing'] is None
    base[24] = 2
    base[54:56] = b'\0\0'
    assert parse(checksum(base))['preferred_timing'] is None


def check_xrandr():
    # A 4K panel can have a lower current resolution. Only '*' signals use.
    sample = b'''Screen 0: minimum 320 x 200, current 1920 x 1080
DP-1 connected primary 1920x1080+0+0 (normal left inverted right)
   3840x2160     60.00 +  30.00
   1920x1080     60.00   59.94*
DP-2 disconnected
SECRET connected
   800x600       60.00*+
DP-1-2 connected
   1280x720      60.00+
'''
    query = inventory['xrandr']
    with patch('subprocess.run') as run, patch.dict('os.environ', {'DISPLAY': 'example:10'}):
        assert query()['status'] == 'no_local_display'
        run.assert_not_called()
        with patch.dict('os.environ', {'DISPLAY': ':0'}):
            run.return_value.stdout = sample
            result = query()
            assert run.call_args[0][0] == ['/usr/bin/xrandr', '--current']
            assert result['status'] == 'queried'
            assert result['outputs'] == [
                dict(output='DP-1', current_mode=dict(width=1920, height=1080,
                                                      refresh_hz=59.94, interlaced=False)),
                dict(output='DP-1-2', current_mode=None)]
            run.side_effect = OSError('SECRET')
            assert query() == dict(status='unavailable', outputs=None)


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(prefix='nec8-inventory-') as tmp:
        check_report(Path(tmp))
    check_edid()
    check_xrandr()
    print('PASS offline NEC8 Linux inventory, privacy, DP EDID validation and optional X modes')
