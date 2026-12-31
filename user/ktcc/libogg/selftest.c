/* KTCC Ogg framing example using synthetic data, without a media codec.
   Build with: tcc selftest.c -logg -o /sample
   Run /sample write /data.ogg followed by /sample read /data.ogg. */
#include <ogg/ogg.h>
#include <stdio.h>
#include <string.h>

typedef char check_types[sizeof(ogg_int64_t)==8 && sizeof(ogg_uint32_t)==4 &&
                         sizeof(long)==8 && sizeof(void *)==8 ? 1 : -1];
#define CHECK(expr) do { if (!(expr)) { \
    fprintf(stderr,"Ogg check failed at line %d\n",__LINE__); return 1; \
} } while (0)
#define POSITION 0x12345600000000LL
enum { SERIAL=0x24681357, LARGE=70000, PACKETS=5, PAGES=5 };
static const int lengths[PACKETS]={17,0,255,LARGE,37};
static const ogg_int64_t positions[PACKETS]={0,-1,POSITION+255,POSITION+70255,POSITION+70292};
static const ogg_int64_t page_end[PAGES]={0,POSITION+255,-1,POSITION+70255,POSITION+70292};
static const int completed[PAGES]={1,2,0,1,1};

static unsigned char payload(int packet, int index)
{
    return (unsigned char)(packet*33+index*73+(index>>6));
}

static int bitpacking(void)
{
    oggpack_buffer bits,reader;
    oggpack_writeinit(&bits);
    CHECK(!oggpack_writecheck(&bits));
    oggpack_write(&bits,5,3);
    oggpack_write(&bits,0x1d,5);
    oggpack_write(&bits,0x89abcdefUL,32);
    CHECK(oggpack_bits(&bits)==40 && oggpack_get_buffer(&bits)[0]==0xed);
    oggpack_readinit(&reader,oggpack_get_buffer(&bits),5);
    CHECK(oggpack_look(&reader,3)==5 && oggpack_read(&reader,3)==5);
    CHECK(oggpack_read(&reader,5)==0x1d && oggpack_read(&reader,32)==0x89abcdefUL);
    CHECK(oggpack_read1(&reader)==-1);
    oggpack_writeclear(&bits);
    oggpackB_writeinit(&bits);
    CHECK(!oggpackB_writecheck(&bits));
    oggpackB_write(&bits,5,3);
    oggpackB_write(&bits,0x1d,5);
    CHECK(oggpackB_bytes(&bits)==1 && oggpackB_get_buffer(&bits)[0]==0xbd);
    oggpackB_readinit(&reader,oggpackB_get_buffer(&bits),1);
    CHECK(oggpackB_read(&reader,3)==5 && oggpackB_read(&reader,5)==0x1d);
    oggpackB_writeclear(&bits);
    return 0;
}

static int encode(FILE *out)
{
    static unsigned char data[LARGE];
    ogg_stream_state stream;
    ogg_page page;
    CHECK(!ogg_stream_init(&stream,SERIAL));
    int pages=0;
    for (int i=0;i<PACKETS;++i) {
        for (int j=0;j<lengths[i];++j) data[j]=payload(i,j);
        if (i==3) {
            /* Submit one large packet as three non-page-aligned pieces. */
            ogg_iovec_t vectors[]={{data,17},{data+17,33212},{data+33229,LARGE-33229}};
            CHECK(!ogg_stream_iovecin(&stream,vectors,3,0,positions[i]));
        } else {
            ogg_packet packet={0};
            packet.packet=data;
            packet.bytes=lengths[i];
            packet.granulepos=positions[i];
            packet.e_o_s=i==PACKETS-1;
            CHECK(!ogg_stream_packetin(&stream,&packet));
        }
        /* Coalesce the empty packet and the 255-byte packet. Explicitly
           flush the continuation of the 70000-byte packet before EOS. */
        if (i==1) continue;
        while (ogg_stream_pageout(&stream,&page) || ogg_stream_flush(&stream,&page)) {
            CHECK(pages<PAGES && ogg_page_pageno(&page)==pages);
            CHECK(ogg_page_granulepos(&page)==page_end[pages]);
            CHECK(fwrite(page.header,1,page.header_len,out)==page.header_len);
            CHECK(fwrite(page.body,1,page.body_len,out)==page.body_len);
            ++pages;
        }
    }
    CHECK(pages==PAGES && ogg_stream_eos(&stream));
    CHECK(!ogg_stream_clear(&stream));
    puts("Ogg wrote 5 pages");
    return 0;
}

static int decode(FILE *in, int recover)
{
    ogg_stream_state stream;
    ogg_sync_state sync;
    ogg_page page;
    ogg_packet packet;
    int pages=0,packets=0,errors=0,gaps=0;
    CHECK(!ogg_sync_init(&sync) && !ogg_stream_init(&stream,SERIAL));
    for (;;) {
        int status=ogg_sync_pageout(&sync,&page);
        if (status<0) {
            CHECK(recover && pages==2 && !errors);
            ++errors;
            ++pages;
            continue;
        }
        if (!status) {
            /* Read the first header piecemeal, then use irregular chunks. */
            int chunk=pages ? 997 : 7;
            char *buffer=ogg_sync_buffer(&sync,chunk);
            CHECK(buffer);
            size_t n=fread(buffer,1,chunk,in);
            if (!n) break;
            CHECK(!ogg_sync_wrote(&sync,n));
            continue;
        }
        CHECK(pages<PAGES && ogg_page_version(&page)==0);
        CHECK(ogg_page_serialno(&page)==SERIAL && ogg_page_pageno(&page)==pages);
        CHECK(!!ogg_page_continued(&page)==(pages==3));
        CHECK(!!ogg_page_bos(&page)==(pages==0) && !!ogg_page_eos(&page)==(pages==4));
        CHECK(ogg_page_granulepos(&page)==page_end[pages]);
        CHECK(ogg_page_packets(&page)==completed[pages]);
        CHECK(!ogg_stream_pagein(&stream,&page));
        ++pages;
        while ((status=ogg_stream_packetpeek(&stream,&packet))!=0) {
            if (status<0) {
                CHECK(recover && errors && !gaps && packets==3);
                ++gaps;
                ++packets;
                continue;
            }
            CHECK(packets<PACKETS && packet.packetno==packets);
            CHECK(ogg_stream_packetout(&stream,&packet)==1 && packet.packetno==packets);
            CHECK(!!packet.b_o_s==(packets==0) && !!packet.e_o_s==(packets==4));
            CHECK(packet.granulepos==positions[packets] && packet.bytes==lengths[packets]);
            for (int j=0;j<packet.bytes;++j) CHECK(packet.packet[j]==payload(packets,j));
            ++packets;
        }
    }
    CHECK(!ferror(in) && packets==PACKETS && pages==PAGES && ogg_stream_eos(&stream));
    CHECK(sync.fill==sync.returned && gaps==recover && errors==recover);
    CHECK(!ogg_sync_clear(&sync) && !ogg_stream_clear(&stream));
    puts(recover ? "Ogg CRC gap, recovered EOS" : "Ogg read 5 packets, 64-bit positions");
    return 0;
}

int main(int argc, char **argv)
{
    if (argc!=3 || (strcmp(argv[1],"read") && strcmp(argv[1],"write") && strcmp(argv[1],"recover"))) {
        fprintf(stderr,"usage: selftest write|read|recover filename\n");
        return 2;
    }
    if (bitpacking()) return 1;
    int writing=!strcmp(argv[1],"write");
    FILE *file=fopen(argv[2],writing ? "wbx" : "rb");
    if (!file) return 2;
    int rc=writing ? encode(file) : decode(file,!strcmp(argv[1],"recover"));
    return fclose(file) ? 1 : rc;
}
