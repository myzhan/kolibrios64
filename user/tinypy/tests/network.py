import socket
a = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
b = socket.socket(socket.AF_INET, socket.SOCK_DGRAM, socket.IPPROTO_UDP)
a.bind('0.0.0.0', 32761)
b.bind('', 32762)
if a.wait(0) or a.recv(64) != None:
    raise 'unexpected packet'
for bad in ('', '1.2.3', '1..2.3', '127.0.0.1.', '256.1.2.3', '127.0.0.1.1'):
    try:
        a.sendto('bad', bad, 32762)
    except:
        continue
    raise 'accepted bad IPv4'
data = 'a' + chr(0) + 'b'
if a.sendto(data, '127.0.0.1', 32762) != 3:
    raise 'short datagram'
if not b.wait(50):
    raise 'UDP readiness'
first = b.recv(64)
b.connect('127.0.0.1', 32761)
b.send('xyz')
if a.recv(64) != 'xyz' or first != data:
    raise 'UDP payload mismatch'
a.close()
a.close()
b.close()
print('UDP loopback OK')
s = socket.socket()
s.bind('0.0.0.0', 32763)
s.listen(2)
if s.accept() != None:
    raise 'unexpected client'
c = socket.socket()
c.connect('127.0.0.1', 32763)
if not c.wait(200,1) or c.status() != 1:
    raise 'TCP connect'
if not s.wait(200):
    raise 'TCP listen'
peer = s.accept()
if peer == None or c.status() != 1:
    raise 'TCP handshake'
if c.send(data) != 3:
    raise 'TCP send'
if not peer.wait(200):
    raise 'TCP data timeout'
reply = peer.recv(64)
if reply != data:
    raise 'TCP receive'
peer.close()
c.close()
s.close()
print('TCP loopback OK')
