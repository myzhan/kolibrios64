/* QuickTime and ISO BMFF demultiplexer for self-contained movies. */
enum { MOV_MEDIA_BOXES = 32, MOV_CACHE_BYTES = 2048, AVC_CONFIG_LIMIT = 32768, AAC_PACKET_LIMIT = 8192, AAC_MAX_CHANNELS = 8 };

struct mov_box { uint64_t data, end; unsigned type; };
struct mov_media {
    struct mov_box metadata, data[MOV_MEDIA_BOXES];
    uint64_t first_fragment;
    unsigned count, timescale;
};
struct mov_table {
    uint64_t start;
    unsigned count, stride, first, cached;
    unsigned char *data;
};

static unsigned char mov_caches[4][MOV_CACHE_BYTES];
static unsigned char avc_config[AVC_CONFIG_LIMIT];
static unsigned char avc_sync[AVI_FRAMES/8];
static unsigned avc_config_size, avc_nal_bytes;
static unsigned char aac_config[64];
static unsigned aac_config_size;

static unsigned be16(const unsigned char *data) {
    return (unsigned)data[0]<<8 | data[1];
}

static uint32_t be32(const unsigned char *data) {
    return (uint32_t)be16(data)<<16 | be16(data+2);
}

static uint64_t be64(const unsigned char *data) {
    return (uint64_t)be32(data)<<32 | be32(data+4);
}

static int mov_box_at(int fd, uint64_t at, uint64_t limit, struct mov_box *box) {
    unsigned char header[16];
    unsigned header_size = 8;
    if (at > limit || limit-at < 8 || !read_at(fd, at, header, 8)) return 0;
    uint64_t size = be32(header);
    if (size == 1) {
        header_size = 16;
        if (limit-at < 16 || !read_at(fd, at+8, header+8, 8)) return 0;
        size = be64(header+8);
    } else if (!size) size = limit-at;
    if (size < header_size || size > limit-at) return 0;
    *box = (struct mov_box){at+header_size, at+size, le32(header+4)};
    return 1;
}

static int mov_child(int fd, const struct mov_box *parent, unsigned type, struct mov_box *child) {
    for (uint64_t at = parent->data; at < parent->end; at = child->end) {
        if (!mov_box_at(fd, at, parent->end, child)) return 0;
        if (child->type == type) return 1;
    }
    return 0;
}

static int mov_read(int fd, const struct mov_box *box, unsigned offset, void *out, unsigned bytes) {
    return (uint64_t)offset+bytes <= box->end-box->data && read_at(fd, box->data+offset, out, bytes);
}

static unsigned mov_timescale(int fd, const struct mov_box *box) {
    unsigned char header[24];
    if (!mov_read(fd, box, 0, header, 16) || header[0] > 1) return 0;
    if (header[0] == 1 && !mov_read(fd, box, 16, header+16, 8)) return 0;
    unsigned rate = be32(header+(header[0] ? 20 : 12));
    return rate <= 1000000000 ? rate : 0;
}

static int mov_table_init(int fd, const struct mov_box *box, struct mov_table *table,
                          unsigned skip, unsigned stride, unsigned cache) {
    unsigned char header[8];
    if (!mov_read(fd, box, 0, header, sizeof header) || be32(header)) return 0;
    unsigned count = be32(header+4);
    if (box->end-box->data < skip || count > (box->end-box->data-skip)/stride) return 0;
    *table = (struct mov_table){.start = box->data+skip, .count = count, .stride = stride,
                               .data = mov_caches[cache]};
    return count != 0;
}

static const unsigned char *mov_table_at(int fd, struct mov_table *table, unsigned index) {
    if (index >= table->count) return NULL;
    if (index < table->first || index-table->first >= table->cached) {
        unsigned capacity = MOV_CACHE_BYTES/table->stride, remaining = table->count-index;
        table->first = index;
        table->cached = remaining < capacity ? remaining : capacity;
        if (!read_at(fd, table->start+(uint64_t)index*table->stride, table->data,
                     table->cached*table->stride)) {
            table->cached = 0;
            return NULL;
        }
    }
    return table->data+(index-table->first)*table->stride;
}

struct mov_sample_sizes {
    struct mov_table table;
    unsigned count, fixed, bits;
};

static int mov_sample_sizes_init(int fd, const struct mov_box *samples,
                                 struct mov_sample_sizes *sizes) {
    struct mov_box box;
    unsigned char header[12];
    int compact = !mov_child(fd, samples, FOURCC('s','t','s','z'), &box);
    if ((compact && !mov_child(fd, samples, FOURCC('s','t','z','2'), &box)) ||
        !mov_read(fd, &box, 0, header, sizeof header) || be32(header)) return 0;
    unsigned count = be32(header+8), field = be32(header+4);
    unsigned bits = compact ? field : 32;
    if (compact && bits != 4 && bits != 8 && bits != 16) return 0;
    unsigned fixed = compact ? 0 : field;
    uint64_t bytes = ((uint64_t)count*bits+7)/8;
    if (!fixed && bytes > box.end-box.data-sizeof header) return 0;
    *sizes = (struct mov_sample_sizes){
        .count = count, .fixed = fixed, .bits = bits,
        .table = {.start = box.data+sizeof header, .count = bits == 4 ? bytes : count,
                  .stride = bits == 4 ? 1 : bits/8, .data = mov_caches[2]}
    };
    return 1;
}

static int mov_sample_size(int fd, struct mov_sample_sizes *sizes, unsigned index,
                           unsigned *size) {
    if (sizes->fixed) {
        *size = sizes->fixed;
        return 1;
    }
    unsigned bits = sizes->bits;
    const unsigned char *entry = mov_table_at(fd, &sizes->table, bits == 4 ? index/2 : index);
    if (!entry) return 0;
    switch (bits) {
    case 4: *size = index & 1 ? *entry & 15 : *entry >> 4; break;
    case 8: *size = *entry; break;
    case 16: *size = be16(entry); break;
    default: *size = be32(entry); break;
    }
    return 1;
}

static int mov_contains(const struct mov_media *file, uint64_t offset, uint64_t size) {
    for (unsigned i = 0; i < file->count; ++i) {
        const struct mov_box *data = &file->data[i];
        if (offset >= data->data && offset <= data->end && size <= data->end-offset) return 1;
    }
    return 0;
}

static int mov_local_media(int fd, const struct mov_box *info) {
    struct mov_box references, table, entry;
    unsigned char header[8];
    if (!mov_child(fd, info, FOURCC('d','i','n','f'), &references)) return 1;
    if (!mov_child(fd, &references, FOURCC('d','r','e','f'), &table) ||
        !mov_read(fd, &table, 0, header, sizeof header) || be32(header) || !be32(header+4) ||
        !mov_box_at(fd, table.data+8, table.end, &entry) ||
        !mov_read(fd, &entry, 0, header, 4)) return 0;
    return (entry.type == FOURCC('u','r','l',' ') || entry.type == FOURCC('a','l','i','s')) &&
           be32(header) == 1;
}

/* MPEG-4 Systems descriptors use one to four big-endian size octets. */
static const unsigned char *mov_descriptor(const unsigned char *at, const unsigned char **end,
                                           unsigned tag) {
    if (at == *end || *at++ != tag) return NULL;
    unsigned bytes = 0;
    for (unsigned i = 0; i < 4 && at < *end; ++i) {
        unsigned octet = *at++;
        bytes = bytes<<7 | (octet & 127);
        if (!(octet & 128)) {
            if (bytes > (size_t)(*end-at)) return NULL;
            *end = at+bytes;
            return at;
        }
    }
    return NULL;
}

struct aac_bits {
    const unsigned char *data;
    unsigned next, end;
};

static unsigned aac_bits_read(struct aac_bits *bits, unsigned count) {
    if (count > bits->end-bits->next) return UINT32_MAX;
    unsigned value = 0;
    while (count--) {
        unsigned bit = bits->next++;
        value = value*2 + (bits->data[bit/8] >> (7-bit%8) & 1);
    }
    return value;
}

static unsigned aac_frequency(struct aac_bits *bits) {
    static const unsigned rates[] = {96000, 88200, 64000, 48000, 44100, 32000,
                                     24000, 22050, 16000, 12000, 11025, 8000, 7350};
    unsigned index = aac_bits_read(bits, 4);
    return index < sizeof rates/sizeof *rates ? rates[index] : 0;
}

static int aac_bits_skip(struct aac_bits *bits, unsigned count) {
    if (count > bits->end-bits->next) return 0;
    bits->next += count;
    return 1;
}

/* A Program Config Element may describe a layout outside the numbered set. */
static unsigned aac_program_channels(struct aac_bits *bits, unsigned core_rate) {
    if (!aac_bits_skip(bits, 4) || aac_bits_read(bits, 2) != 1 ||
        aac_frequency(bits) != core_rate) return 0;
    unsigned front = aac_bits_read(bits, 4), side = aac_bits_read(bits, 4);
    unsigned back = aac_bits_read(bits, 4), lfe = aac_bits_read(bits, 2);
    unsigned assoc = aac_bits_read(bits, 3), coupling = aac_bits_read(bits, 4);
    if (coupling == UINT32_MAX) return 0;
    for (unsigned i = 0; i < 3; ++i) {
        unsigned present = aac_bits_read(bits, 1);
        if (present > 1 || (present && !aac_bits_skip(bits, i == 2 ? 3 : 4))) return 0;
    }
    unsigned channels = lfe;
    for (unsigned i = 0; i < front+side+back; ++i) {
        unsigned pair = aac_bits_read(bits, 1);
        if (pair > 1 || !aac_bits_skip(bits, 4)) return 0;
        channels += 1+pair;
    }
    if (!aac_bits_skip(bits, 4*(lfe+assoc)+5*coupling) ||
        !aac_bits_skip(bits, (8-bits->next%8)%8)) return 0;
    unsigned comment = aac_bits_read(bits, 8);
    if (comment > 255 || !aac_bits_skip(bits, comment*8)) return 0;
    return channels;
}

static int mov_aac_config(const unsigned char *data, unsigned bytes, struct avi *movie) {
    struct aac_bits bits = {data, 0, bytes*8};
    unsigned type = aac_bits_read(&bits, 5);
    unsigned core_rate = aac_frequency(&bits);
    unsigned configuration = aac_bits_read(&bits, 4);
    if (!core_rate || configuration > 7) return 0;

    unsigned output_rate = core_rate;
    unsigned ps = type == 29, explicit_sbr = type == 5 || ps;
    if (explicit_sbr) {
        output_rate = aac_frequency(&bits);
        type = aac_bits_read(&bits, 5);
    }
    if (type != 2) return 0;
    unsigned ga_flags = aac_bits_read(&bits, 3);
    if (ga_flags & 3) return 0; /* Independent GASpecificConfig. */
    unsigned frame_samples = ga_flags & 4 ? 960 : 1024;
    unsigned channels = configuration;
    if (!configuration) channels = aac_program_channels(&bits, core_rate);
    if (configuration == 7) channels = 8;
    if (!channels || channels > AAC_MAX_CHANNELS) return 0;

    if (!explicit_sbr && bits.end-bits.next >= 11 && aac_bits_read(&bits, 11) == 0x2b7) {
        unsigned ext_type = aac_bits_read(&bits, 5);
        if (ext_type != 5 && ext_type != 29) return 0;
        unsigned sbr = aac_bits_read(&bits, 1);
        if (sbr > 1) return 0;
        if (sbr) {
            output_rate = aac_frequency(&bits);
            ps = ext_type == 29;
            if (bits.end-bits.next >= 12 && aac_bits_read(&bits, 11) == 0x548)
                ps = aac_bits_read(&bits, 1);
        }
    }
    if ((output_rate != core_rate && output_rate != core_rate*2) || (ps && channels != 1)) return 0;
    movie->audio_codec = AUDIO_AAC;
    movie->audio_rate = output_rate;
    movie->audio_core_channels = channels;
    movie->audio_channels = ps || channels > 1 ? 2 : 1;
    movie->audio_frame_samples = frame_samples*(output_rate/core_rate);
    movie->audio_bits = 16;
    aac_config_size = bytes;
    memcpy(aac_config, data, bytes);
    return 1;
}

static int mov_aac(int fd, struct mov_box entry, struct avi *movie, unsigned version) {
    struct mov_box esds, wave;
    unsigned skip = version ? 44 : 28;
    if (entry.end-entry.data < skip) return 0;
    entry.data += skip;
    if (!mov_child(fd, &entry, FOURCC('e','s','d','s'), &esds) &&
        (!mov_child(fd, &entry, FOURCC('w','a','v','e'), &wave) ||
         !mov_child(fd, &wave, FOURCC('e','s','d','s'), &esds))) return 0;
    unsigned char bytes[1024];
    uint64_t size = esds.end-esds.data;
    if (size < 4 || size > sizeof bytes ||
        !mov_read(fd, &esds, 0, bytes, size) || be32(bytes)) return 0;

    const unsigned char *end = bytes+size;
    const unsigned char *at = mov_descriptor(bytes+4, &end, 3);
    if (!at || end-at < 3) return 0;
    unsigned flags = at[2];
    at += 3;
    if (flags & 0x80) {
        if (end-at < 2) return 0;
        at += 2;
    }
    if (flags & 0x40) {
        if (at == end || end-at-1 < *at) return 0;
        at += 1+*at;
    }
    if (flags & 0x20) {
        if (end-at < 2) return 0;
        at += 2;
    }
    at = mov_descriptor(at, &end, 4);
    if (!at || end-at < 13 || at[0] != 0x40 || at[1]>>2 != 5) return 0;
    at = mov_descriptor(at+13, &end, 5);
    if (!at || end-at < 2 || (size_t)(end-at) > sizeof aac_config) return 0;

    return mov_aac_config(at, end-at, movie);
}

static int mov_description(int fd, const struct mov_box *container, struct avi *movie, int video) {
    unsigned char header[8], data[78];
    struct mov_box entry;
    if (!mov_read(fd, container, 0, header, sizeof header) || be32(header) || be32(header+4) != 1 ||
        !mov_box_at(fd, container->data+8, container->end, &entry) ||
        !mov_read(fd, &entry, 0, data, video ? sizeof data : 28) || be16(data+6) != 1) return 0;
    if (!video) {
        unsigned version = be16(data+8), rate = be32(data+24)>>16;
        unsigned channels = be16(data+16), bits = be16(data+18);
        if (version > 1) return 0;
        if (entry.type == FOURCC('m','p','4','a')) return mov_aac(fd, entry, movie, version);
        if ((channels != 1 && channels != 2) || rate < 8000 || rate > 96000) return 0;
        if (entry.type == FOURCC('.','m','p','3') || entry.type == FOURCC('m','p','3',' ')) {
            movie->audio_codec = AUDIO_MP3;
            movie->audio_stride = 1;
        } else if (entry.type == FOURCC('a','l','a','w') || entry.type == FOURCC('u','l','a','w')) {
            // QuickTime may report the decoded sample width in this field.
            if (bits != 8 && bits != 16) return 0;
            movie->audio_codec = entry.type == FOURCC('a','l','a','w') ? AUDIO_ALAW : AUDIO_MULAW;
            movie->audio_stride = channels;
            bits = 8;
        } else {
            movie->audio_codec = AUDIO_PCM;
            if (entry.type == FOURCC('r','a','w',' ') && bits == 8)
                movie->audio_stride = channels;
            else if ((entry.type == FOURCC('s','o','w','t') || entry.type == FOURCC('t','w','o','s')) &&
                     bits == 16) {
                movie->audio_stride = channels*2;
                movie->audio_big_endian = entry.type == FOURCC('t','w','o','s');
            } else return 0;
        }
        movie->audio_rate = rate;
        movie->audio_channels = channels;
        movie->audio_bits = bits;
        return 1;
    }
    unsigned width = be16(data+24), height = be16(data+26);
    if (!width || width > 2048 || !height || height > 2048) return 0;
    movie->width = width;
    movie->height = height;
    movie->top_down = 1;
    switch (entry.type) {
    case FOURCC('a','v','c','1'): {
        struct mov_box config;
        entry.data += sizeof data;
        if (!mov_child(fd, &entry, FOURCC('a','v','c','C'), &config)) return 0;
        uint64_t length = config.end-config.data;
        if (length < 7 || length > sizeof avc_config ||
            !mov_read(fd, &config, 0, avc_config, length) ||
            avc_config[0] != 1 || avc_config[1] != 66 || (avc_config[4] & 3) == 2) return 0;
        avc_config_size = length;
        avc_nal_bytes = (avc_config[4] & 3)+1;
        movie->video_codec = VIDEO_AVC;
        return 1;
    }
    case FOURCC('j','p','e','g'):
    case FOURCC('M','J','P','G'):
        movie->video_codec = VIDEO_MJPEG;
        return 1;
    case FOURCC('r','a','w',' '): {
        unsigned bits = be16(data+74);
        if (bits != 24 && bits != 32) return 0;
        movie->video_codec = VIDEO_RGB;
        movie->rgb_order = 1;
        movie->bytes_per_pixel = bits/8;
        movie->stride = width*movie->bytes_per_pixel;
        break;
    }
    case FOURCC('2','v','u','y'):
        if (width & 1) return 0;
        movie->video_codec = VIDEO_UYVY;
        movie->stride = width*2;
        break;
    default:
        return 0;
    }
    movie->packet_min = movie->stride*height;
    return 1;
}

/* Accept normal-speed, single-segment edits. An audio edit may skip priming. */
static int mov_edit(int fd, const struct mov_box *track, uint64_t *duration, uint64_t *start) {
    struct mov_box edits, list;
    unsigned char data[28];
    *duration = *start = 0;
    if (!mov_child(fd, track, FOURCC('e','d','t','s'), &edits)) return 1;
    if (!mov_child(fd, &edits, FOURCC('e','l','s','t'), &list) ||
        !mov_read(fd, &list, 0, data, 8) || data[0] > 1 || be32(data+4) != 1) return 0;
    unsigned wide = data[0];
    if (!mov_read(fd, &list, 8, data+8, wide ? 20 : 12)) return 0;
    *duration = wide ? be64(data+8) : be32(data+8);
    *start = wide ? be64(data+16) : be32(data+12);
    return *duration <= UINT32_MAX && *start <= INT32_MAX &&
           be32(data+(wide ? 24 : 16)) == 0x10000;
}

static int mov_index(int fd, const struct mov_media *file, const struct mov_box *samples,
                     struct mov_sample_sizes *sizes, struct avi *movie, int video,
                     unsigned media_rate) {
    struct mov_box box;
    struct mov_table offsets, runs, times = {0};
    unsigned wide = mov_child(fd, samples, FOURCC('c','o','6','4'), &box);
    if ((!wide && !mov_child(fd, samples, FOURCC('s','t','c','o'), &box)) ||
        !mov_table_init(fd, &box, &offsets, 8, wide ? 8 : 4, 0) ||
        !mov_child(fd, samples, FOURCC('s','t','s','c'), &box) ||
        !mov_table_init(fd, &box, &runs, 8, 12, 1)) return 0;
    unsigned fixed = sizes->fixed, count = sizes->count;
    int aac = !video && movie->audio_codec == AUDIO_AAC;
    uint64_t aac_ticks = 0;
    if (aac) {
        uint64_t scaled = (uint64_t)movie->audio_frame_samples*media_rate;
        if (count > AVI_AUDIO_PACKETS || scaled % movie->audio_rate) return 0;
        aac_ticks = scaled/movie->audio_rate;
    }
    if (!count || (video && count > AVI_FRAMES) || (!video && offsets.count > AVI_AUDIO_PACKETS)) return 0;
    if ((video || aac) && (!mov_child(fd, samples, FOURCC('s','t','t','s'), &box) ||
                          !mov_table_init(fd, &box, &times, 8, 8, 3))) return 0;
    if (video && mov_child(fd, samples, FOURCC('c','t','t','s'), &box)) return 0;

    unsigned sample = 0, run = 0, next_first = 1, per_chunk = 0;
    unsigned time_run = 0, ticks = 0, timing_left = 0;
    uint64_t time = 0;
    for (unsigned chunk = 1; chunk <= offsets.count; ++chunk) {
        if (chunk == next_first) {
            const unsigned char *record = mov_table_at(fd, &runs, run++);
            if (!record || be32(record) != chunk || be32(record+8) != 1) return 0;
            per_chunk = be32(record+4);
            if (!per_chunk) return 0;
            next_first = 0;
            if (run < runs.count) {
                record = mov_table_at(fd, &runs, run);
                if (!record) return 0;
                next_first = be32(record);
                if (next_first <= chunk || next_first > offsets.count) return 0;
            }
        }
        if (per_chunk > count-sample) return 0;
        const unsigned char *off = mov_table_at(fd, &offsets, chunk-1);
        if (!off) return 0;
        uint64_t at = wide ? be64(off) : be32(off);
        if (!video && !aac) {
            uint64_t bytes = (uint64_t)fixed*per_chunk;
            if (!fixed) for (unsigned i = 0; i < per_chunk; ++i) {
                unsigned size;
                if (!mov_sample_size(fd, sizes, sample+i, &size)) return 0;
                bytes += size;
            }
            if (!bytes || bytes > UINT32_MAX || bytes % movie->audio_stride ||
                !mov_contains(file, at, bytes)) return 0;
            movie->audio[movie->audio_count++] =
                (struct avi_audio_packet){at, movie->audio_units, bytes};
            movie->audio_units += bytes/movie->audio_stride;
            sample += per_chunk;
            continue;
        }
        for (unsigned i = 0; i < per_chunk; ++i) {
            unsigned bytes;
            if (!mov_sample_size(fd, sizes, sample, &bytes)) return 0;
            if (!bytes || bytes > (aac ? AAC_PACKET_LIMIT : AVI_PACKET_LIMIT) || (video && bytes < movie->packet_min) ||
                !mov_contains(file, at, bytes) || (video && time > UINT32_MAX)) return 0;
            if (!timing_left) {
                const unsigned char *entry = mov_table_at(fd, &times, time_run++);
                if (!entry) return 0;
                timing_left = be32(entry);
                ticks = be32(entry+4);
                if (!timing_left || !ticks || timing_left > count-sample) return 0;
            }
            if (aac) {
                if (ticks != aac_ticks && (sample+1 != count || ticks > aac_ticks)) return 0;
                movie->audio[sample] = (struct avi_audio_packet){at, (uint64_t)sample*movie->audio_frame_samples, bytes};
            } else movie->frames[sample] = (struct avi_frame){at, bytes, time};
            ++sample;
            at += bytes;
            time += ticks;
            --timing_left;
        }
    }
    if (sample != count || ((video || aac) && (timing_left || time_run != times.count))) return 0;
    if (aac) {
        movie->audio_count = count;
        unsigned tail_ticks = ticks;
        movie->audio_units = (uint64_t)(count-1)*movie->audio_frame_samples +
                             (uint64_t)tail_ticks*movie->audio_rate/media_rate;
    }
    if (video) { movie->count = count; movie->duration = time; }
    return 1;
}

static int mov_sync_samples(int fd, const struct mov_box *samples, unsigned count) {
    struct mov_box box;
    if (!mov_child(fd, samples, FOURCC('s','t','s','s'), &box)) {
        memset(avc_sync, 0xff, (count+7)/8);
        return 1;
    }
    struct mov_table table;
    if (!mov_table_init(fd, &box, &table, 8, 4, 0) || table.count > count) return 0;
    memset(avc_sync, 0, (count+7)/8);
    unsigned previous = 0;
    for (unsigned i = 0; i < table.count; ++i) {
        const unsigned char *record = mov_table_at(fd, &table, i);
        if (!record) return 0;
        unsigned sample = be32(record);
        if (sample <= previous || sample > count || (!i && sample != 1)) return 0;
        previous = sample--;
        avc_sync[sample/8] |= 1u << (sample%8);
    }
    return 1;
}

struct mov_track {
    uint64_t edit_duration, edit_start, next_time;
    unsigned id, rate;
};

static unsigned mov_track_id(int fd, const struct mov_box *track) {
    struct mov_box header;
    unsigned char version[4], id[4];
    if (!mov_child(fd, track, FOURCC('t','k','h','d'), &header) ||
        !mov_read(fd, &header, 0, version, sizeof version) || version[0] > 1 ||
        !mov_read(fd, &header, version[0] ? 20 : 12, id, sizeof id)) return 0;
    return be32(id);
}

static int mov_track(int fd, const struct mov_media *file, const struct mov_box *track,
                     struct avi *movie, struct mov_track *timing, int video) {
    struct mov_box media, handler, header, info, samples, description;
    struct mov_sample_sizes sizes;
    unsigned char type[4];
    if (!mov_child(fd, track, FOURCC('m','d','i','a'), &media) ||
        !mov_child(fd, &media, FOURCC('h','d','l','r'), &handler) ||
        !mov_read(fd, &handler, 8, type, sizeof type) ||
        le32(type) != (video ? FOURCC('v','i','d','e') : FOURCC('s','o','u','n')) ||
        !mov_child(fd, &media, FOURCC('m','d','h','d'), &header) ||
        !mov_child(fd, &media, FOURCC('m','i','n','f'), &info) ||
        !mov_local_media(fd, &info) ||
        !mov_child(fd, &info, FOURCC('s','t','b','l'), &samples) ||
        !mov_child(fd, &samples, FOURCC('s','t','s','d'), &description) ||
        !mov_sample_sizes_init(fd, &samples, &sizes)) return 0;
    *timing = (struct mov_track){.rate = mov_timescale(fd, &header)};
    if (!timing->rate || !mov_edit(fd, track, &timing->edit_duration, &timing->edit_start) ||
        (video && timing->edit_start) || !mov_description(fd, &description, movie, video)) return 0;
    if (video) movie->rate = timing->rate;
    if (file->first_fragment) {
        timing->id = mov_track_id(fd, track);
        if (!timing->id) return 0;
        if (!sizes.count) return 1;
    }
    if (!mov_index(fd, file, &samples, &sizes, movie, video, timing->rate)) return 0;
    if (video && movie->video_codec == VIDEO_AVC &&
        !mov_sync_samples(fd, &samples, movie->count)) return 0;
    if (video) timing->next_time = movie->duration;
    else if (file->first_fragment) {
        if (movie->audio_codec == AUDIO_MP3 || movie->audio_units > UINT64_MAX/timing->rate) return 0;
        timing->next_time = movie->audio_units*timing->rate/movie->audio_rate;
    }
    return 1;
}

static void mov_apply_edit(const struct mov_media *file, const struct mov_track *timing,
                           struct avi *movie, int video) {
    if (video) {
        if (timing->edit_duration) {
            uint64_t end = timing->edit_duration*timing->rate/file->timescale;
            if (end && end < movie->duration) movie->duration = end;
            while (movie->count > 1 && movie->frames[movie->count-1].time >= movie->duration)
                --movie->count;
        }
    } else if (timing->rate) {
        movie->audio_trim = timing->edit_start*movie->audio_rate/timing->rate;
        movie->audio_edit_samples = timing->edit_duration*movie->audio_rate/file->timescale;
    }
}

static int mov_find_track(int fd, const struct mov_media *file, struct avi *movie,
                          struct mov_track *timing, int video) {
    for (uint64_t at = file->metadata.data; at < file->metadata.end;) {
        struct mov_box track;
        if (!mov_box_at(fd, at, file->metadata.end, &track)) return 0;
        if (track.type == FOURCC('t','r','a','k')) {
            struct avi candidate = *movie;
            struct mov_track track_timing;
            if (mov_track(fd, file, &track, &candidate, &track_timing, video)) {
                *movie = candidate;
                *timing = track_timing;
                return 1;
            }
        }
        at = track.end;
    }
    return 0;
}

#include "mov-fragments.c"

static int load_mov(int fd, uint64_t size, struct avi *movie) {
    struct mov_media file = {0};
    unsigned excess_media = 0;
    for (uint64_t at = 0; at < size;) {
        struct mov_box box;
        if (!mov_box_at(fd, at, size, &box)) return 0;
        if (box.type == FOURCC('m','o','o','v')) {
            if (file.metadata.end) return 0;
            file.metadata = box;
        }
        if (!file.first_fragment) {
            if (box.type == FOURCC('m','o','o','f')) {
                if (!file.metadata.end) return 0;
                file.first_fragment = at;
            }
            if (box.type == FOURCC('m','d','a','t')) {
                if (file.count == MOV_MEDIA_BOXES) excess_media = 1;
                else file.data[file.count++] = box;
            }
        }
        at = box.end;
    }
    struct mov_box clock;
    struct mov_track video = {0}, audio = {0};
    if (excess_media || (!file.count && !file.first_fragment) || !file.metadata.end ||
        !mov_child(fd, &file.metadata, FOURCC('m','v','h','d'), &clock) ||
        !(file.timescale = mov_timescale(fd, &clock)) ||
        !mov_find_track(fd, &file, movie, &video, 1)) return 0;
    mov_find_track(fd, &file, movie, &audio, 0);
    if (file.first_fragment && !mov_fragment_index(fd, size, &file, movie, &video, &audio)) return 0;
    if (!movie->count) return 0;
    mov_apply_edit(&file, &video, movie, 1);
    mov_apply_edit(&file, &audio, movie, 0);
    return 1;
}
