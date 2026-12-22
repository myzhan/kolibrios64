#include "../lib/obj/http.h"
#include "../lib/fs.h"

_http http=0;
http_handoff handoff;
char field[64];
char extra[]="X-Cmm: test\n";
char form[]="a=b&c=d";

void drain() {
    do {
        http.receive();
        if (http.receive_result) WaitEventTimeout(1);
    } while (http.receive_result);
}

void main() {
    load_dll(libHTTP, #http_lib_init,1);
    if (http.adopt("0",handoff) || http.adopt("4x",handoff) ||
        http.adopt("9223372036854775808",handoff) || http.transfer) return;
    if (!http.get("http://10.0.2.2:PORT/chunk.bin")) return;
    if (http.adopt("2",handoff)) return;
    drain();
    if (http.status_code!=200 || !(http.flags & HTTP_GOT_ALL_DATA) || !(http.flags & FLAG_CHUNKED)) return;
    if (CreateFile(http.content_received,http.content_pointer,"/CHUNK.BIN")) return;
    if (!http.stop() || http.stop()) return;
    if (!http.get("http://10.0.2.2:PORT/short.bin")) return;
    drain();
    if (http.flags & HTTP_GOT_ALL_DATA) return;
    if (http.content_length!=1234 || http.content_received!=10) return;
    http.hfree();
    if (!http.get("http://10.0.2.2:PORT/dir/jump.bin")) return;
    drain();
    if (http.status_code!=302 || !http.header_field("location", #field, sizeof(field))) return;
    if (!streq(#field,"../raw.bin?one")) return;
    http.stop();
    if (!http.get("http://10.0.2.2:PORT/missing")) return;
    drain();
    if (http.status_code!=404 || !(http.flags & HTTP_GOT_ALL_DATA)) return;
    http.stop();
    if (!http.get("http://10.0.2.2:PORT/invalid.bin")) return;
    drain();
    if (!(http.flags & FLAG_INVALID_HEADER) || (http.flags & HTTP_GOT_ALL_DATA)) return;
    http.stop();
    if (!http.get("http://10.0.2.2:PORT/cancel.bin")) return;
    while (http.receive_result && !http.content_received) {
        http.receive();
        WaitEventTimeout(1);
    }
    if (!http.receive_result || !(http.flags & FLAG_CONNECTED)) return;
    http.receive(true);
    if (http.receive_result || http.delivered() || !(http.flags & FLAG_TRANSFER_FAILED)) return;
    if (!http.stop()) return;
    if (http.transfer || http.content_pointer || (http.flags & FLAG_CONNECTED)) return;
    http.headers=#extra;
    if (!http.post("http://10.0.2.2:PORT/form",#form,7)) return;
    drain();
    if (http.status_code!=200 || !(http.flags & HTTP_GOT_ALL_DATA)) return;
    if (http.content_received!=7 || !streq(http.content_pointer,"a=b&c=d")) return;
    if (CreateFile(7,http.content_pointer,"/FORM.BIN")) return;
    http.stop();
}
