/* Decode the SDK's generated sequential, random access and embedded pages. */
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <jbig2.h>
#include <jbig2_image.h>

#define CHECK(expr) do { if (!(expr)) { printf("JBIG2 check failed at %d\n", __LINE__); return 1; } } while (0)

static int report(void *data, const char *message, Jbig2Severity level, int32_t segment)
{
    int *errors = data;
    if (level == JBIG2_SEVERITY_FATAL) {
        ++*errors;
        printf("JBIG2 fatal %d: %s\n", segment, message);
    }
    return 0;
}

/* Intentionally split file headers, segment headers and region data. */
static int feed(Jbig2Ctx *ctx, const char *path)
{
    unsigned char bytes[17];
    size_t length, step = 1;
    FILE *in = fopen(path,"rb");
    if (!in) return -1;
    while ((length = fread(bytes,1,step,in)) != 0) {
        if (jbig2_data_in(ctx,bytes,length)) {
            fclose(in);
            return -1;
        }
        step = step % sizeof(bytes) + 1;
    }
    int ok = !ferror(in);
    return fclose(in) || !ok ? -1 : 0;
}

int main(int argc, char **argv)
{
    if (argc != 4 && argc != 5) return 2;
    FILE *out = fopen(argv[3],"rb");
    if (out) { fclose(out); return 2; }
    int errors = 0, count = 0;
    Jbig2GlobalCtx *globals = NULL;
    if (argc == 5) {
        Jbig2Ctx *global = jbig2_ctx_new(NULL,JBIG2_OPTIONS_EMBEDDED,NULL,report,&errors);
        CHECK(global && !feed(global,argv[4]));
        globals = jbig2_make_global_ctx(global);
        CHECK(globals);
    }
    Jbig2Ctx *ctx = jbig2_ctx_new(NULL,globals ? JBIG2_OPTIONS_EMBEDDED : 0,globals,report,&errors);
    CHECK(ctx && !feed(ctx,argv[1]));
    if (globals) CHECK(!jbig2_complete_page(ctx));
    Jbig2Segment *metadata = jbig2_find_segment(ctx,0);
    CHECK(metadata && metadata->flags == 62 && metadata->result);
    FILE *ref = fopen(argv[2],"rb");
    CHECK(ref);
    out = fopen(argv[3],"wb");
    CHECK(out);
    Jbig2Image *image;
    while ((image = jbig2_page_out(ctx))) {
        Jbig2Image *expected = jbig2_image_read_pbm(ctx,ref);
        CHECK(expected && image->stride == 5 && image->width == 37 && image->height == 29);
        CHECK(expected->width == image->width && expected->height == image->height);
        for (int y = 0; y < image->height; ++y)
            for (int x = 0; x < image->width; ++x)
                CHECK(jbig2_image_get_pixel(image,x,y) == jbig2_image_get_pixel(expected,x,y));
        CHECK(!jbig2_image_write_pbm(image,out));
        jbig2_image_release(ctx,expected);
        CHECK(!jbig2_release_page(ctx,image));
        ++count;
    }
    CHECK(count && !errors && fgetc(ref) == EOF);
    CHECK(!fclose(ref) && !fclose(out));
    jbig2_ctx_free(ctx);
    if (globals) jbig2_global_ctx_free(globals);
    printf("JBIG2 verified %d pages, 37x29 pixels\n",count);
    return 0;
}
