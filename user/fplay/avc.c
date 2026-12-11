/* H.264 Baseline playback for length-prefixed AVC samples in MP4/MOV. */
#include "h264bsd/h264bsd_decoder.h"

enum { AVC_HEAP_LIMIT = 64*1024*1024, AVC_HEAP_GRANULARITY = 65536 };

struct avc_block {
    struct avc_block *next;
    size_t capacity;
};

static struct {
    storage_t decoder;
    struct avc_block *available;
    unsigned char *base, *packet;
    const unsigned char *planes;
    size_t packet_end, used, mapped;
    unsigned stride, rows, left, top;
    unsigned next;
} avc;

void *fplay_avc_alloc(size_t bytes) {
    if (bytes > AVC_HEAP_LIMIT) return NULL;
    bytes = (bytes+15) & ~(size_t)15;
    if (!bytes) bytes = 16;
    struct avc_block **link = &avc.available;
    struct avc_block *block;
    while ((block = *link)) {
        if (block->capacity >= bytes) {
            *link = block->next;
            return block+1;
        }
        link = &block->next;
    }
    size_t end = avc.used+sizeof *block+bytes;
    if (end > AVC_HEAP_LIMIT) return NULL;
    if (end > avc.mapped) {
        size_t mapped = (end+AVC_HEAP_GRANULARITY-1) & ~(size_t)(AVC_HEAP_GRANULARITY-1);
        if (k64_image_resize(mapped) < 0) return NULL;
        avc.mapped = mapped;
    }
    block = (struct avc_block *)(avc.base+avc.used);
    avc.used = end;
    block->capacity = bytes;
    return block+1;
}

void fplay_avc_free(void *address) {
    if (!address) return;
    struct avc_block *block = (struct avc_block *)address-1;
    block->next = avc.available;
    avc.available = block;
}

static int avc_dimensions(void) {
    unsigned cropped, width, height;
    avc.stride = h264bsdPicWidth(&avc.decoder)*16;
    avc.rows = h264bsdPicHeight(&avc.decoder)*16;
    h264bsdCroppingParams(&avc.decoder, &cropped, &avc.left, &width, &avc.top, &height);
    if (!cropped) { width = avc.stride; height = avc.rows; }
    return width == movie.width && height == movie.height &&
           avc.left+width <= avc.stride && avc.top+height <= avc.rows;
}

static int avc_decode_nal(unsigned char *nal, unsigned size, unsigned index) {
    unsigned consumed;
    if (!size || !(nal[0] & 31)) return 0;
    for (unsigned retry = 0; retry < 3; ++retry) {
        unsigned state = h264bsdDecode(&avc.decoder, nal, size, index, &consumed);
        switch (state) {
        case H264BSD_HDRS_RDY:
            if (!avc_dimensions()) return 0;
            break;
        case H264BSD_PIC_RDY: {
            unsigned idr, id, damaged;
            const unsigned char *planes = h264bsdNextOutputPicture(&avc.decoder, &id, &idr, &damaged);
            if (!planes || id != index) return 0;
            avc.planes = planes;
            break;
        }
        case H264BSD_RDY:
            break;
        default:
            return 0;
        }
        if (consumed) return consumed == size;
    }
    return 0;
}

static int avc_restart(unsigned index) {
    /* All decoder allocations belong to this arena. Drop the old DPB and
       parameter sets together so a seek cannot retain references to them. */
    avc.available = NULL;
    avc.used = avc.packet_end;
    avc.next = index;
    avc.planes = NULL;
    if (h264bsdInit(&avc.decoder, 1) != 0) return 0;
    unsigned char *config = avc.packet;
    memcpy(config, avc_config, avc_config_size);
    unsigned at = 6, count = config[5] & 31;
    for (unsigned kind = 7; kind <= 8; ++kind) {
        if (kind == 8) {
            if (at >= avc_config_size) return 0;
            count = config[at++];
        }
        if (!count) return 0;
        for (unsigned i = 0; i < count; ++i) {
            if (avc_config_size-at < 2) return 0;
            unsigned size = be16(config+at);
            at += 2;
            if (!size || size > avc_config_size-at || (config[at] & 31) != kind ||
                !avc_decode_nal(config+at, size, index)) return 0;
            at += size;
        }
    }
    return 1;
}

static int avc_picture(unsigned target) {
    if (!avc.base) {
        unsigned capacity = avc_config_size;
        for (unsigned i = 0; i < movie.count; ++i)
            if (movie.frames[i].size > capacity) capacity = movie.frames[i].size;
        avc.packet_end = (media_bytes+capacity+15) & ~(size_t)15;
        long base = k64_image_resize(avc.packet_end);
        if (base < 0) return 0;
        avc.base = (unsigned char *)base;
        avc.packet = avc.base+media_bytes;
        avc.mapped = avc.packet_end;
    }
    if (avc.planes && avc.next == target+1) return 1;
    unsigned sync = target;
    unsigned first = avc.planes && avc.next <= target ? avc.next : 0;
    while (sync > first && !(avc_sync[sync/8] & (1u << (sync%8)))) --sync;
    if ((!avc.planes || avc.next > target || sync > avc.next) && !avc_restart(sync)) return 0;
    for (; avc.next <= target; ++avc.next) {
        const struct avi_frame *sample = &movie.frames[avc.next];
        if (!read_at(fd, sample->offset, avc.packet, sample->size)) return 0;
        avc.planes = NULL;
        for (unsigned at = 0; at < sample->size;) {
            if (sample->size-at < avc_nal_bytes) return 0;
            unsigned bytes = 0;
            for (unsigned i = 0; i < avc_nal_bytes; ++i) bytes = bytes<<8 | avc.packet[at++];
            if (bytes > sample->size-at ||
                !avc_decode_nal(avc.packet+at, bytes, avc.next)) return 0;
            at += bytes;
        }
        if (!avc.planes) return 0;
    }
    return 1;
}

static void avc_render_row(unsigned row, unsigned *output, unsigned width) {
    row += avc.top;
    unsigned plane = avc.stride*avc.rows;
    const unsigned char *y = avc.planes+row*avc.stride+avc.left;
    const unsigned char *u = avc.planes+plane+(row/2)*(avc.stride/2)+avc.left/2;
    const unsigned char *v = u+plane/4;
    for (unsigned x = 0; x < width; ++x) {
        unsigned col = source_columns[x];
        output[x] = yuv_rgb(y[col], u[col/2], v[col/2]);
    }
}
