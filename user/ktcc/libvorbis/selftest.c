/* Synthetic, non-musical PCM for cross-testing libvorbis and libvorbisfile. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ogg/ogg.h>
#include <vorbis/vorbisenc.h>
#include <vorbis/vorbisfile.h>

#define CHECK(x) do { if (!(x)) { printf("Vorbis check failed at %d\n", __LINE__); return 1; } } while (0)
enum { RATE = 8000, COUNT = 5033, OFFSET = 1301 };

static float sample(int n)
{
    unsigned x = (unsigned)n + 123;
    x ^= x << 13;
    x *= 2654435761u;
    x ^= x >> 15;
    return ((int)(x & 65535u) - 32768) / 131072.0f;
}

static int page(FILE *f, ogg_page *p)
{
    return fwrite(p->header, 1, p->header_len, f) == (size_t)p->header_len &&
           fwrite(p->body, 1, p->body_len, f) == (size_t)p->body_len;
}

static int encode(const char *path)
{
    vorbis_info vi;
    vorbis_dsp_state vd;
    vorbis_block vb;
    vorbis_comment vc;
    ogg_stream_state os;
    ogg_page pg;
    ogg_packet ident, comments, setup, packet;
    int pos = 0, end = 0;
    FILE *out = fopen(path, "rb");
    if (out) { fclose(out); return 2; }
    vorbis_info_init(&vi);
    CHECK(!vorbis_encode_init_vbr(&vi, 1, RATE, 0.4f));
    vorbis_comment_init(&vc);
    vorbis_comment_add_tag(&vc, "TEST", "K64 synthetic");
    CHECK(!vorbis_analysis_init(&vd, &vi));
    CHECK(!vorbis_block_init(&vd, &vb));
    CHECK(!ogg_stream_init(&os, 0x694521));
    CHECK(!vorbis_analysis_headerout(&vd, &vc, &ident, &comments, &setup));
    CHECK(!ogg_stream_packetin(&os, &ident));
    CHECK(!ogg_stream_packetin(&os, &comments));
    CHECK(!ogg_stream_packetin(&os, &setup));
    out = fopen(path, "wb");
    CHECK(out);
    while (ogg_stream_flush(&os, &pg)) CHECK(page(out, &pg));
    for (;;) {
        int len = COUNT - pos;
        if (len > 211) len = 211;
        if (len) {
            float **pcm = vorbis_analysis_buffer(&vd, len);
            CHECK(pcm);
            for (int i = 0; i < len; ++i) pcm[0][i] = sample(pos++);
        }
        CHECK(!vorbis_analysis_wrote(&vd, len));
        while (vorbis_analysis_blockout(&vd, &vb) == 1) {
            CHECK(!vorbis_analysis(&vb, NULL));
            CHECK(!vorbis_bitrate_addblock(&vb));
            while (vorbis_bitrate_flushpacket(&vd, &packet) == 1) {
                CHECK(!ogg_stream_packetin(&os, &packet));
                while (ogg_stream_pageout(&os, &pg)) {
                    CHECK(!end && page(out, &pg));
                    if (ogg_page_eos(&pg)) {
                        CHECK(ogg_page_granulepos(&pg) == COUNT);
                        end = 1;
                    }
                }
            }
        }
        if (!len) break;
    }
    CHECK(end && !fclose(out));
    ogg_stream_clear(&os);
    vorbis_block_clear(&vb);
    vorbis_dsp_clear(&vd);
    vorbis_comment_clear(&vc);
    vorbis_info_clear(&vi);
    puts("Vorbis wrote 5033 frames");
    return 0;
}

static int decode(const char *path)
{
    OggVorbis_File vf;
    int pos = 0, link = -1;
    float saved = 0;
    double energy = 0, error = 0;
    char buf[64];
    CHECK(!ov_fopen(path, &vf));
    CHECK(ov_seekable(&vf) && ov_streams(&vf) == 1);
    CHECK(ov_serialnumber(&vf, 0) == 0x694521);
    vorbis_info *info = ov_info(&vf, 0);
    CHECK(info && info->rate == RATE && info->channels == 1);
    CHECK(ov_pcm_total(&vf, -1) == COUNT);
    char *tag = vorbis_comment_query(ov_comment(&vf, 0), "test", 0);
    CHECK(tag && !strcmp(tag, "K64 synthetic"));
    for (;;) {
        float **pcm = NULL;
        long n = ov_read_float(&vf, &pcm, 127, &link);
        if (!n) break;
        CHECK(n > 0 && n <= 127 && link == 0 && pcm && pos + n <= COUNT);
        for (int i = 0; i < n; ++i) {
            double wanted = sample(pos), diff = wanted - pcm[0][i];
            energy += wanted * wanted;
            error += diff * diff;
            if (pos == OFFSET) saved = pcm[0][i];
            ++pos;
        }
    }
    CHECK(pos == COUNT && ov_pcm_tell(&vf) == COUNT && error < energy * 0.6);
    CHECK(!ov_pcm_seek(&vf, OFFSET) && ov_pcm_tell(&vf) == OFFSET);
    long bytes = ov_read(&vf, buf, sizeof(buf), 0, 2, 1, &link);
    CHECK(bytes >= 2 && ov_pcm_tell(&vf) == OFFSET + bytes / 2);
    int value = (unsigned char)buf[0] + ((unsigned char)buf[1] << 8);
    if (value > 32767) value -= 65536;
    CHECK(abs(value - (int)(saved * 32768)) <= 2);
    CHECK(!ov_clear(&vf));
    puts("Vorbis read 5033 frames, tag and exact seek");
    return 0;
}

int main(int argc, char **argv)
{
    if (argc != 3) return 2;
    if (!strcmp(argv[1], "write")) return encode(argv[2]);
    if (!strcmp(argv[1], "read")) return decode(argv[2]);
    return 2;
}
