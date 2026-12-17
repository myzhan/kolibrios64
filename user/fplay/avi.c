/* RIFF AVI demultiplexing for the native Fplay frontend. */
enum {
    AVI_FRAMES = 131072,
    AVI_PACKET_LIMIT = 8 * 1024 * 1024,
    AVI_VIDEO_INDEX_BYTES = 16 * AVI_FRAMES,
    AVI_AUDIO_PACKETS = 131072,
    AVI_INDEX_BYTES = AVI_VIDEO_INDEX_BYTES + 24 * AVI_AUDIO_PACKETS
};
enum { VIDEO_MJPEG, VIDEO_RGB, VIDEO_YUY2, VIDEO_UYVY, VIDEO_I420, VIDEO_YV12, VIDEO_NV12, VIDEO_AVC };
enum { AUDIO_PCM = 1, AUDIO_ALAW = 6, AUDIO_MULAW = 7, AUDIO_MP3 = 0x55, AUDIO_AAC = 0x100 };

static int audio_g711(unsigned codec) {
    return codec == AUDIO_ALAW || codec == AUDIO_MULAW;
}

#define FOURCC(a,b,c,d) ((unsigned)(a) | (unsigned)(b)<<8 | (unsigned)(c)<<16 | (unsigned)(d)<<24)

struct avi_frame {
    uint64_t offset;
    uint32_t size, time;
};

struct avi_audio_packet {
    uint64_t offset, first;
    uint32_t size;
};

struct avi {
    unsigned stream, rate, scale, width, height, stride, bytes_per_pixel, video_codec, packet_min;
    unsigned top_down, rgb_order, count;
    uint64_t duration;
    struct avi_frame *frames;
    unsigned audio_stream, audio_rate, audio_channels, audio_bits, audio_stride, audio_count, audio_codec;
    unsigned audio_big_endian, audio_frame_samples, audio_core_channels;
    uint64_t audio_units, audio_trim, audio_edit_samples;
    struct avi_audio_packet *audio;
};

_Static_assert(sizeof(struct avi_frame)*AVI_FRAMES == AVI_VIDEO_INDEX_BYTES, "video index layout");
_Static_assert(sizeof(struct avi_audio_packet) == 24, "audio index layout");

struct chunk {
    uint64_t data, end, next;
    unsigned tag, size;
};

static unsigned le32(const unsigned char *data) {
    return FOURCC(data[0], data[1], data[2], data[3]);
}

static unsigned le16(const unsigned char *data) {
    return (unsigned)data[0] | (unsigned)data[1]<<8;
}

static int read_at(int fd, uint64_t offset, void *buffer, unsigned bytes) {
    unsigned char *out = buffer;
    if (OS(SYS_SEEK, fd, offset, 0, 0) != (long)offset) return 0;
    while (bytes) {
        unsigned chunk = bytes > 65536 ? 65536 : bytes;
        long done = OS(SYS_READ, fd, out, chunk, 0);
        if (done <= 0) return 0;
        bytes -= done;
        out += done;
    }
    return 1;
}

/* Indexed units are interleaved PCM sample frames or individual MP3 bytes. */
static int read_audio_units(int fd, const struct avi *avi, uint64_t unit, unsigned count, void *output) {
    if (unit > avi->audio_units || count > avi->audio_units-unit) return 0;
    unsigned lo = 0, hi = avi->audio_count;
    while (lo+1 < hi) {
        unsigned mid = (lo+hi)/2;
        if (avi->audio[mid].first <= unit) lo = mid;
        else hi = mid;
    }
    unsigned char *out = output;
    while (count && lo < avi->audio_count) {
        const struct avi_audio_packet *packet = &avi->audio[lo++];
        uint64_t offset = (unit-packet->first)*avi->audio_stride;
        if (offset >= packet->size) return 0;
        unsigned avail = (packet->size-offset)/avi->audio_stride;
        unsigned part = count < avail ? count : avail;
        unsigned bytes = part*avi->audio_stride;
        if (!read_at(fd, packet->offset+offset, out, bytes)) return 0;
        count -= part;
        unit += part;
        out += bytes;
    }
    return count == 0;
}

static int next_chunk(int fd, uint64_t position, uint64_t limit, struct chunk *chunk) {
    unsigned char header[8];
    if (position > limit || limit - position < sizeof header ||
        !read_at(fd, position, header, sizeof header)) return 0;
    chunk->tag = le32(header);
    chunk->size = le32(header + 4);
    chunk->data = position + 8;
    chunk->end = chunk->data + chunk->size;
    chunk->next = chunk->end + (chunk->size & 1);
    return chunk->next <= limit;
}

static unsigned list_type(int fd, const struct chunk *chunk) {
    unsigned char tag[4];
    return chunk->size >= 4 && read_at(fd, chunk->data, tag, 4) ? le32(tag) : 0;
}

static void avi_stream(int fd, const struct chunk *list, unsigned index, struct avi *avi) {
    unsigned char header[48], format[40];
    int has_header = 0, has_format = 0;
    for (uint64_t pos = list->data + 4; pos < list->end;) {
        struct chunk entry;
        if (!next_chunk(fd, pos, list->end, &entry)) return;
        if (entry.tag == FOURCC('s','t','r','h') && entry.size >= sizeof header)
            has_header = read_at(fd, entry.data, header, sizeof header);
        if (entry.tag == FOURCC('s','t','r','f') && entry.size >= 16) {
            has_format = entry.size < sizeof format ? entry.size : sizeof format;
            if (!read_at(fd, entry.data, format, has_format)) has_format = 0;
        }
        pos = entry.next;
    }
    if (!has_header || !has_format) return;
    if (!avi->audio_rate && le32(header) == FOURCC('a','u','d','s') && !le32(header + 28)) {
        unsigned codec = le16(format);
        unsigned channels = le16(format + 2), rate = le32(format + 4);
        unsigned align = le16(format + 12), bits = le16(format + 14);
        int pcm = codec == AUDIO_PCM && (bits == 8 || bits == 16) && align == channels*(bits/8);
        int g711 = audio_g711(codec) && bits == 8 && align == channels;
        if ((channels == 1 || channels == 2) && rate >= 8000 && rate <= 96000 &&
            (pcm || g711 || codec == AUDIO_MP3)) {
            avi->audio_stream = index;
            avi->audio_channels = channels;
            avi->audio_rate = rate;
            avi->audio_codec = codec;
            avi->audio_stride = codec == AUDIO_MP3 ? 1 : align;
            avi->audio_bits = bits;
        }
        return;
    }
    if (avi->rate || has_format < (int)sizeof format || le32(header) != FOURCC('v','i','d','s') ||
        le32(format) < sizeof format || le16(format + 12) != 1) return;
    int32_t width = le32(format + 4), height = le32(format + 8);
    if (width <= 0 || width > 2048 || height < -2048 || height == 0 || height > 2048)
        return;
    unsigned codec, bytes = 0, stride = 0, minimum = 0;
    unsigned rows = height < 0 ? -height : height;
    unsigned compression = le32(format + 16);
    switch (compression) {
    case 0: {
        unsigned depth = le16(format + 14);
        if (depth != 24 && depth != 32) return;
        codec = VIDEO_RGB;
        bytes = depth / 8;
        stride = ((unsigned)width * bytes + 3) & ~3u;
        minimum = stride*rows;
        break;
    }
    case FOURCC('M','J','P','G'):
    case FOURCC('m','j','p','g'):
    case FOURCC('J','P','E','G'):
        codec = VIDEO_MJPEG;
        break;
    case FOURCC('Y','U','Y','2'):
    case FOURCC('U','Y','V','Y'):
        if (width & 1) return;
        codec = compression == FOURCC('Y','U','Y','2') ? VIDEO_YUY2 : VIDEO_UYVY;
        stride = width*2;
        minimum = stride*rows;
        break;
    case FOURCC('I','4','2','0'):
    case FOURCC('I','Y','U','V'):
    case FOURCC('Y','V','1','2'):
    case FOURCC('N','V','1','2'):
        if ((width | rows) & 1) return;
        codec = compression == FOURCC('N','V','1','2') ? VIDEO_NV12 :
                compression == FOURCC('Y','V','1','2') ? VIDEO_YV12 : VIDEO_I420;
        stride = width;
        minimum = stride*rows*3/2;
        break;
    default:
        return;
    }
    unsigned scale = le32(header + 20), rate = le32(header + 24);
    if (!scale || !rate || rate > 1000000000 || scale > 1000000000) return;
    avi->stream = index;
    avi->scale = scale;
    avi->rate = rate;
    avi->width = width;
    avi->height = rows;
    avi->top_down = codec != VIDEO_RGB || height < 0;
    avi->bytes_per_pixel = bytes;
    avi->video_codec = codec;
    avi->stride = stride;
    avi->packet_min = minimum;
}

static int avi_headers(int fd, const struct chunk *list, struct avi *avi) {
    unsigned stream = 0;
    for (uint64_t pos = list->data + 4; pos < list->end;) {
        struct chunk entry;
        if (!next_chunk(fd, pos, list->end, &entry)) return 0;
        if (entry.tag == FOURCC('L','I','S','T') && list_type(fd, &entry) == FOURCC('s','t','r','l')) {
            if (stream >= 100) return 0;
            avi_stream(fd, &entry, stream++, avi);
        }
        pos = entry.next;
    }
    return avi->rate != 0;
}

static int avi_index(int fd, const struct chunk *list, struct avi *avi, unsigned depth) {
    unsigned stream = FOURCC('0' + avi->stream/10, '0' + avi->stream%10, 0, 0);
    unsigned id_box = stream | FOURCC(0, 0, 'd', 'b');
    unsigned id_compressed = stream | FOURCC(0, 0, 'd', 'c');
    unsigned audio = FOURCC('0' + avi->audio_stream/10, '0' + avi->audio_stream%10, 'w', 'b');
    if (depth > 4) return 0;
    for (uint64_t pos = list->data + 4; pos < list->end;) {
        struct chunk entry;
        if (!next_chunk(fd, pos, list->end, &entry)) return 0;
        if (entry.tag == FOURCC('L','I','S','T') && list_type(fd, &entry) == FOURCC('r','e','c',' ')) {
            if (!avi_index(fd, &entry, avi, depth + 1)) return 0;
        } else if ((entry.tag == id_box || entry.tag == id_compressed) && entry.size) {
            if (avi->count == AVI_FRAMES || entry.size > AVI_PACKET_LIMIT ||
                entry.size < avi->packet_min) return 0;
            avi->frames[avi->count++] = (struct avi_frame){.offset = entry.data, .size = entry.size};
        } else if (avi->audio_rate && entry.tag == audio && entry.size) {
            if (avi->audio_count == AVI_AUDIO_PACKETS || entry.size % avi->audio_stride) return 0;
            avi->audio[avi->audio_count++] = (struct avi_audio_packet){
                entry.data, avi->audio_units, entry.size
            };
            avi->audio_units += entry.size / avi->audio_stride;
        }
        pos = entry.next;
    }
    return 1;
}

static int load_avi(int fd, uint64_t size, struct avi *avi) {
    for (uint64_t pos = 0; pos < size;) {
        struct chunk riff;
        if (!next_chunk(fd, pos, size, &riff) || riff.tag != FOURCC('R','I','F','F') ||
            list_type(fd, &riff) != (pos ? FOURCC('A','V','I','X') : FOURCC('A','V','I',' '))) return 0;
        for (uint64_t offset = riff.data + 4; offset < riff.end;) {
            struct chunk entry;
            if (!next_chunk(fd, offset, riff.end, &entry)) return 0;
            if (entry.tag == FOURCC('L','I','S','T')) {
                unsigned type = list_type(fd, &entry);
                if (!avi->rate && type == FOURCC('h','d','r','l') && !avi_headers(fd, &entry, avi))
                    return 0;
                if (type == FOURCC('m','o','v','i') && (!avi->rate || !avi_index(fd, &entry, avi, 0)))
                    return 0;
            }
            offset = entry.next;
        }
        pos = riff.next;
    }
    return avi->count != 0;
}
