/* Reproducible JP2/J2K fixtures for the OpenJPEG 1.4 memory API. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openjpeg.h>

#define CHECK(expr) do { if (!(expr)) { printf("OpenJPEG check failed at %d\n", __LINE__); return 1; } } while (0)
enum { WIDTH = 79, HEIGHT = 53 };
static opj_cparameters_t enc;
static opj_dparameters_t dec;
static unsigned char input[65536];
static int gray, irreversible;
static OPJ_CODEC_FORMAT format;

static int pixel(int i, int c)
{
    int x = i % WIDTH, y = i / WIDTH;
    if (gray) return ((x * 73 + y * 135 + (x ^ y)) & 4095) - 2048;
    if (irreversible) return (c * 35 + x + y * 2);
    return (x * 11 + y * 7 + c * (x * 3 - y * 5) + (x ^ y)) & 255;
}

static int encode(const char *path)
{
    opj_image_cmptparm_t components[3];
    int count = gray ? 1 : 3;
    FILE *out = fopen(path, "rb");
    if (out) { fclose(out); return 2; }
    memset(components, 0, sizeof(components));
    for (int c = 0; c < count; c++) {
        components[c].dx = components[c].dy = 1;
        components[c].w = WIDTH;
        components[c].h = HEIGHT;
        components[c].prec = components[c].bpp = gray ? 12 : 8;
        components[c].sgnd = gray;
    }
    opj_image_t *image = opj_image_create(count, components, gray ? CLRSPC_GRAY : CLRSPC_SRGB);
    CHECK(image);
    image->x1 = WIDTH;
    image->y1 = HEIGHT;
    for (int c = 0; c < count; c++)
        for (int i = 0; i < WIDTH * HEIGHT; i++)
            image->comps[c].data[i] = pixel(i, c);
    opj_set_default_encoder_parameters(&enc);
    enc.tcp_numlayers = 1;
    enc.cp_disto_alloc = 1;
    enc.tcp_mct = !gray;
    enc.irreversible = irreversible;
    enc.numresolution = 4;
    if (format == CODEC_JP2) {
        enc.tile_size_on = 1;
        enc.cp_tdx = 40;
        enc.cp_tdy = 32;
    }
    opj_cinfo_t *codec = opj_create_compress(format);
    CHECK(codec);
    opj_setup_encoder(codec, &enc, image);
    opj_cio_t *stream = opj_cio_open((opj_common_ptr)codec, NULL, 0);
    CHECK(stream && opj_encode(codec, stream, image, NULL));
    int n = cio_tell(stream);
    CHECK(n > 0 && n <= stream->length);
    out = fopen(path, "wb");
    CHECK(out && fwrite(stream->buffer, 1, n, out) == (size_t)n && !fclose(out));
    opj_cio_close(stream);
    opj_destroy_compress(codec);
    opj_image_destroy(image);
    puts("OpenJPEG encoded 79x53");
    return 0;
}

static int decode(const char *path)
{
    FILE *in = fopen(path, "rb");
    CHECK(in);
    size_t length = fread(input, 1, sizeof(input), in);
    CHECK(length > 16 && length < sizeof(input) && !fclose(in));
    opj_dinfo_t *codec = opj_create_decompress(format);
    CHECK(codec);
    opj_set_default_decoder_parameters(&dec);
    opj_setup_decoder(codec, &dec);
    opj_cio_t *stream = opj_cio_open((opj_common_ptr)codec, input, (int)length);
    CHECK(stream);
    opj_image_t *image = opj_decode(codec, stream);
    CHECK(image && image->x0 == 0 && image->y0 == 0);
    CHECK(image->x1 == WIDTH && image->y1 == HEIGHT);
    CHECK(image->numcomps == (gray ? 1 : 3));
    if (format == CODEC_JP2) CHECK(image->color_space == CLRSPC_SRGB);
    for (int c = 0; c < image->numcomps; c++) {
        opj_image_comp_t *comp = &image->comps[c];
        CHECK(comp->w == WIDTH && comp->h == HEIGHT && comp->data);
        CHECK(comp->sgnd == gray && comp->prec == (gray ? 12 : 8));
        int error = 0;
        for (int i = 0; i < WIDTH * HEIGHT; i++) {
            int delta = abs(comp->data[i] - pixel(i, c));
            CHECK(delta <= (irreversible ? 8 : 0));
            error += delta * delta;
        }
        CHECK(error <= WIDTH * HEIGHT * 4);
    }
    opj_image_destroy(image);
    opj_cio_close(stream);
    opj_destroy_decompress(codec);
    puts("OpenJPEG verified 79x53");
    return 0;
}

int main(int argc, char **argv)
{
    if (argc != 4) return 2;
    CHECK(!strcmp(opj_version(), "1.4.0"));
    gray = !strcmp(argv[2], "gray");
    irreversible = !strcmp(argv[2], "lossy");
    if (!gray && !irreversible && strcmp(argv[2], "rgb")) return 2;
    format = gray || irreversible ? CODEC_J2K : CODEC_JP2;
    if (!strcmp(argv[1], "write")) return encode(argv[3]);
    if (!strcmp(argv[1], "read")) return decode(argv[3]);
    return 2;
}
