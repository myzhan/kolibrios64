#define URL_SIZE 4000
enum { FLAG_HTTP11=1, FLAG_GOT_HEADER=2, FLAG_GOT_ALL_DATA=4, HTTP_GOT_ALL_DATA=4,
       FLAG_CONTENT_LENGTH=8, FLAG_CHUNKED=16, FLAG_CONNECTED=32,
       FLAG_INVALID_HEADER=65536, FLAG_NO_RAM=131072, FLAG_SOCKET_ERROR=262144,
       FLAG_TIMEOUT_ERROR=524288, FLAG_TRANSFER_FAILED=1048576 };
using HttpState=NativeHttp::K64HttpState;
using http_handoff=NativeHttp::K64HttpHandoff;
static_assert(sizeof(http_handoff)==4100);
static_assert(__builtin_offsetof(HttpState,lines)==4136);
static struct {
    long handle;
    decltype(&NativeHttp::prepare) prepare;
    decltype(&NativeHttp::adopt) adopt;
    decltype(&NativeHttp::start) start;
    decltype(&NativeHttp::receive) receive;
    decltype(&NativeHttp::stop) stop;
    decltype(&NativeHttp::response_target) target;
} cmm_http;
static void cmm_load_http(int) {
    if (cmm_http.handle) return;
    long h=cmm_call(10,23,(addr)"/LIB/HTTP.K64",0,0);
    if (h<0) ExitProcess();
    if (!cmm_import(h,"prepare",cmm_http.prepare) || !cmm_import(h,"start",cmm_http.start) ||
        !cmm_import(h,"receive",cmm_http.receive) || !cmm_import(h,"stop",cmm_http.stop)) {
        cmm_call(10,25,h,0,0);
        ExitProcess();
    }
    cmm_http.handle=h;
}
static bool cmm_field(const char *line,const char *name) {
    while (*name && *line && *line!=':') {
        byte a=(byte)*line++,b=(byte)*name++;
        if (a>='A' && a<='Z') a+=32;
        if (b>='A' && b<='Z') b+=32;
        if (a!=b) return false;
    }
    return !*name && *line==':';
}
struct _http {
    addr cur_url,transfer;
    dword content_length,content_received,status_code,receive_result;
    addr content_pointer,headers;
    dword flags,allocated;
    bool build(HttpState *s,const byte *body,dword n,bool post) {
        char *p=s->request;
        dword end=s->length-2; // retain Connection: close and its CRLF
        if (post) {
            if (end>=s->capacity) return false;
            for (dword i=end;i>3;--i) p[i]=p[i-1];
            ++end;
            p[0]='P'; p[1]='O'; p[2]='S'; p[3]='T';
        }
        auto append=[&](char c) {
            if (end>=s->capacity) return false;
            p[end++]=c;
            return true;
        };
        const char *extra=headers ? (const char *)headers : "Accept-Language: en\n";
        while (*extra) {
            if (cmm_field(extra,"Host") || cmm_field(extra,"Connection") ||
                cmm_field(extra,"Content-Length") || cmm_field(extra,"Transfer-Encoding")) return false;
            bool colon=false;
            const char *start=extra;
            while (*extra && *extra!='\n' && *extra!='\r') {
                if (*extra==':' && extra!=start) colon=true;
                if ((!colon && (byte)*extra<=32) || !append(*extra++)) return false;
            }
            if (!colon || !append('\r') || !append('\n')) return false;
            if (*extra=='\r') ++extra;
            if (*extra=='\n') ++extra;
        }
        if (post) {
            const char *field="Content-Type: application/x-www-form-urlencoded\r\nContent-Length: ";
            while (*field) if (!append(*field++)) return false;
            if (n>s->capacity || (n && !body)) return false;
            const char *length=itoa((int)n);
            while (*length) if (!append(*length++)) return false;
            if (!append('\r') || !append('\n')) return false;
        }
        if (!append('\r') || !append('\n') || n>s->capacity-end) return false;
        for (dword i=0;i<n;i++) p[end++]=(char)body[i];
        s->length=end;
        return true;
    }
    addr begin(addr url,const byte *body,dword n,bool post) {
        cmm_load_http(1);
        if (transfer) stop();
        cur_url=url;
        flags=content_length=content_received=status_code=receive_result=allocated=0;
        content_pointer=0;
        if (!url) return 0;
        HttpState *s=(HttpState *)cmm_try_allocate(sizeof(HttpState));
        if (!s) { flags=FLAG_NO_RAM; return 0; }
        if (cmm_http.prepare(s,(const char *)url)<0) {
            cmm_release(s);
            return 0;
        }
        transfer=(addr)s;
        if (!build(s,body,n,post) || cmm_http.start(s)<0) {
            stop();
            return 0;
        }
        receive_result=1;
        return transfer;
    }
    // Taking over an endpoint must never close a different live transfer.
    template<class P> addr adopt(P reader,http_handoff &info) {
        if (transfer || !reader) return 0;
        cmm_load_http(1);
        flags=content_length=content_received=status_code=receive_result=allocated=0;
        content_pointer=cur_url=0;
        if (!cmm_http.adopt && !cmm_import(cmm_http.handle,"adopt",cmm_http.adopt)) return 0;
        HttpState *s=(HttpState *)cmm_try_allocate(sizeof(HttpState));
        if (!s) { flags=FLAG_NO_RAM; return 0; }
        if (cmm_http.adopt(s,(const char *)reader,&info)<0) {
            cmm_release(s);
            return 0;
        }
        cur_url=(addr)info.url;
        receive_result=1;
        return transfer=(addr)s;
    }
    template<class P> addr get(P url) { return begin((addr)url,nullptr,0,false); }
    template<class P,class B> addr post(P url,B body,dword n) {
        return begin((addr)url,(const byte *)body,n,true);
    }
    void hfree() {
        if (!transfer) return;
        cmm_http.stop((HttpState *)transfer);
        cmm_release((void *)transfer);
        cmm_release((void *)content_pointer);
        flags&=~FLAG_CONNECTED;
        transfer=content_pointer=0;
        allocated=receive_result=0;
    }
    bool stop() {
        if (!transfer) return false;
        hfree();
        return true;
    }
    const char *target() {
        if (!transfer) return nullptr;
        if (!cmm_http.target && !cmm_import(cmm_http.handle,"response_target",cmm_http.target)) return nullptr;
        return cmm_http.target((HttpState *)transfer);
    }
    // In streaming mode each span is borrowed only until the next receive.
    void receive(bool stream=false) {
        if (!transfer || !receive_result) return;
        HttpState *s=(HttpState *)transfer;
        // Once bytes have arrived the two storage models cannot be mixed.
        if (content_received && stream==bool(allocated)) {
            s->delivered=0;
            flags=(flags&~FLAG_GOT_ALL_DATA)|FLAG_TRANSFER_FAILED;
            receive_result=0;
            return;
        }
        int result=cmm_http.receive(s);
        flags=s->flags;
        status_code=s->status;
        content_length=(dword)s->expected;
        receive_result=result>0;
        if (result<0) { flags=FLAG_TRANSFER_FAILED|(flags&~FLAG_GOT_ALL_DATA); return; }
        if (stream) {
            if (s->delivered>0xffffffffu-content_received) {
                flags=(flags&~FLAG_GOT_ALL_DATA)|FLAG_TRANSFER_FAILED;
                receive_result=0;
                return;
            }
            content_received+=s->delivered;
            return;
        }
        qword need=(qword)content_received+s->delivered+1;
        if (need>allocated && (s->delivered || !result)) {
            dword cap=4096;
            while (cap<need && cap<32*1024*1024) cap*=2;
            byte *p=cap>=need ? (byte *)cmm_try_allocate(cap) : nullptr;
            if (!p) {
                flags=(flags&~FLAG_GOT_ALL_DATA)|FLAG_NO_RAM|FLAG_TRANSFER_FAILED;
                receive_result=0;
                return;
            }
            for (dword i=0;i<content_received;i++) p[i]=((byte *)content_pointer)[i];
            cmm_release((void *)content_pointer);
            content_pointer=(addr)p;
            allocated=cap;
        }
        byte *dst=(byte *)content_pointer;
        for (dword i=0;i<s->delivered;i++) dst[content_received++]=s->span[i];
        if (dst) dst[content_received]=0;
    }
    addr span() const { return transfer ? (addr)((HttpState *)transfer)->span : 0; }
    dword delivered() const { return transfer ? ((HttpState *)transfer)->delivered : 0; }
    template<class P> addr header_field(P name,addr dst,dword capacity) const {
        if (!transfer || !name || !dst || !capacity) return 0;
        HttpState *s=(HttpState *)transfer;
        char *out=(char *)dst;
        *out=0;
        for (dword i=0;i<s->fields;) {
            const char *p=s->lines+i;
            i+=cmm_length(p)+1;
            if (!cmm_field(p,(const char *)name)) continue;
            while (*p++!=':') {}
            while (*p==' ' || *p=='\t') ++p;
            while (*p && capacity>1) { *out++=*p++; --capacity; }
            *out=0;
            return dst;
        }
        return 0;
    }
};
