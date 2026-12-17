"""Run after the octet transfers in check-network.py with TFTPC still open."""
import struct


def check_netascii(keys, expect, packet, reply, ack, disk, fat):
    def request(op):
        data = struct.pack('!H', op) + b'fixture.bin\0netascii\0'
        return packet(69, lambda payload: payload == data)[0]

    def check_file():
        assert fat(disk.read_bytes()).read('/TRANSFER.BIN') == local

    # Both kinds of escape straddle DATA packets. The final empty
    # packet is mandatory because the wire text fills exactly 3 blocks.
    blocks = (b'A' * 511 + b'\r', b'\n' + b'B' * 510 + b'\r',
              b'\0' + b'C' * 509 + b'\r\n', b'')
    local = b'A' * 511 + b'\n' + b'B' * 510 + b'\r' + b'C' * 509 + b'\n'
    keys('f6', 'ret')
    client = request(1)
    for n in (1, 1, 2, 3, 4):
        reply(41004, client, 3, n, blocks[n - 1])
        ack(41004, n)
    expect('netascii-download', 216, 433, 'Transfer complete.')
    check_file()

    keys('f5', 'ret')
    client = request(2)
    reply(41005, client, 4, 0)
    for n, block in enumerate(blocks, 1):
        wanted = struct.pack('!HH', 3, n) + block
        packet(41005, lambda data: data == wanted)
        if n == 2:  # force retransmission after the encoder read ahead
            packet(41005, lambda data: data == wanted)
        reply(41005, client, 4, n)
    expect('netascii-upload', 216, 433, 'Transfer complete.')

    # A trailing CR followed by a zero-length final packet is invalid.
    # The first block has already been staged. Preserve the existing file.
    keys('f5', 'ret')
    client = request(1)
    reply(41006, client, 3, 1, blocks[0])
    ack(41006, 1)
    reply(41006, client, 3, 2)
    expect('netascii-invalid', 216, 433, 'Invalid NetASCII line ending.')
    check_file()
    print('PASS: TFTP NetASCII download, upload, split CR escapes, retry, final empty block and rollback')
