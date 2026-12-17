/* Convert movie fragments into the same local sample indexes as the MOV tables. */
enum {
    MOV_FRAGMENT_TRACKS = 32,
    TFHD_BASE = 1, TFHD_DESCRIPTION = 2, TFHD_DURATION = 8, TFHD_SIZE = 16,
    TFHD_FLAGS = 32, TFHD_EMPTY = 0x10000, TFHD_MOOF = 0x20000,
    TRUN_OFFSET = 1, TRUN_FIRST_FLAGS = 4, TRUN_DURATION = 0x100,
    TRUN_SIZE = 0x200, TRUN_FLAGS = 0x400, TRUN_COMPOSITION = 0x800
};

struct mov_defaults {
    unsigned id, description, duration, size, flags;
};

struct mov_fragment {
    struct mov_defaults defaults;
    uint64_t base, data_end, time;
    unsigned empty;
};

static unsigned mov_trex(int fd, const struct mov_box *movie, struct mov_defaults *tracks) {
    struct mov_box extends;
    if (!mov_child(fd, movie, FOURCC('m','v','e','x'), &extends)) return 0;
    unsigned count = 0;
    for (uint64_t at = extends.data; at < extends.end;) {
        struct mov_box box;
        if (!mov_box_at(fd, at, extends.end, &box)) return 0;
        if (box.type == FOURCC('t','r','e','x')) {
            unsigned char data[24];
            if (count == MOV_FRAGMENT_TRACKS || !mov_read(fd, &box, 0, data, sizeof data) ||
                be32(data) || !be32(data+4) || !be32(data+8)) return 0;
            unsigned id = be32(data+4);
            for (unsigned i = 0; i < count; ++i)
                if (tracks[i].id == id) return 0;
            tracks[count++] = (struct mov_defaults){id, be32(data+8), be32(data+12),
                                                   be32(data+16), be32(data+20)};
        }
        at = box.end;
    }
    return count;
}

static int mov_tfhd(int fd, const struct mov_box *box, uint64_t moof, uint64_t previous_end,
                    const struct mov_defaults *tracks, unsigned count, struct mov_fragment *run) {
    unsigned char data[32];
    if (!mov_read(fd, box, 0, data, 8)) return 0;
    unsigned flags = be32(data), id = be32(data+4);
    if (flags & ~(TFHD_BASE|TFHD_DESCRIPTION|TFHD_DURATION|TFHD_SIZE|TFHD_FLAGS|TFHD_EMPTY|TFHD_MOOF))
        return 0;
    if ((flags & TFHD_BASE) && (flags & TFHD_MOOF)) return 0;
    unsigned index = 0;
    while (index < count && tracks[index].id != id) ++index;
    if (index == count) return 0;
    *run = (struct mov_fragment){.defaults = tracks[index], .empty = flags & TFHD_EMPTY,
                                 .base = flags & TFHD_MOOF ? moof : previous_end};
    unsigned extra = 8*(!!(flags & TFHD_BASE)) +
        4*(!!(flags & TFHD_DESCRIPTION)+!!(flags & TFHD_DURATION)+!!(flags & TFHD_SIZE)+!!(flags & TFHD_FLAGS));
    if (!mov_read(fd, box, 8, data, extra)) return 0;
    const unsigned char *at = data;
    if (flags & TFHD_BASE) { run->base = be64(at); at += 8; }
    if (flags & TFHD_DESCRIPTION) { run->defaults.description = be32(at); at += 4; }
    if (flags & TFHD_DURATION) { run->defaults.duration = be32(at); at += 4; }
    if (flags & TFHD_SIZE) { run->defaults.size = be32(at); at += 4; }
    if (flags & TFHD_FLAGS) run->defaults.flags = be32(at);
    run->data_end = run->base;
    return run->defaults.description != 0;
}

static int mov_tfdt(int fd, const struct mov_box *box, uint64_t *time) {
    unsigned char data[12];
    if (!mov_read(fd, box, 0, data, 8) || be32(data) > 0x01000000 ||
        (be32(data) & 0xffffff)) return 0;
    if (data[0] == 1 && !mov_read(fd, box, 8, data+8, 4)) return 0;
    *time = data[0] ? be64(data+4) : be32(data+4);
    return 1;
}

static int mov_add_fragment_sample(struct avi *movie, const struct mov_track *track, int video,
                                   const struct mov_fragment *run, uint64_t offset,
                                   unsigned size, unsigned duration, unsigned flags) {
    if (!duration) return 0;
    if (video) {
        if (movie->count == AVI_FRAMES || run->time > UINT32_MAX ||
            size > AVI_PACKET_LIMIT || size < movie->packet_min) return 0;
        unsigned index = movie->count++;
        if (movie->video_codec == VIDEO_AVC) {
            unsigned sync = !(flags & 0x10000) && (flags>>24 & 3) != 1;
            if (!sync && !index) return 0;
            unsigned bit = 1u << (index%8);
            avc_sync[index/8] = (avc_sync[index/8] & ~bit) | (sync ? bit : 0);
        }
        movie->frames[index] = (struct avi_frame){offset, size, run->time};
        movie->duration = run->time+duration;
        return 1;
    }
    uint64_t units;
    if (movie->audio_codec == AUDIO_AAC) {
        uint64_t scaled = (uint64_t)movie->audio_frame_samples*track->rate;
        uint64_t step = scaled/movie->audio_rate;
        if (size > AAC_PACKET_LIMIT || scaled % movie->audio_rate ||
            run->time != (uint64_t)movie->audio_count*step || duration > step) return 0;
        units = (uint64_t)duration*movie->audio_rate/track->rate;
    } else {
        units = size/movie->audio_stride;
        if (size % movie->audio_stride ||
            ((movie->audio_codec == AUDIO_PCM || audio_g711(movie->audio_codec)) &&
             units*track->rate != (uint64_t)duration*movie->audio_rate))
            return 0;
        /* PCM and elementary MP3 may share an index entry across adjacent samples. */
        if (movie->audio_count) {
            struct avi_audio_packet *previous = &movie->audio[movie->audio_count-1];
            if (offset == previous->offset+previous->size && size <= UINT32_MAX-previous->size) {
                previous->size += size;
                movie->audio_units += units;
                return 1;
            }
        }
    }
    if (!units || movie->audio_count == AVI_AUDIO_PACKETS) return 0;
    movie->audio[movie->audio_count++] = (struct avi_audio_packet){offset, movie->audio_units, size};
    movie->audio_units += units;
    return 1;
}

static int mov_trun(int fd, const struct mov_box *box, const struct mov_media *file,
                    struct mov_fragment *run, const struct mov_track *track,
                    struct avi *movie, int video) {
    unsigned char data[8];
    if (!mov_read(fd, box, 0, data, sizeof data) || data[0] > 1) return 0;
    unsigned flags = be32(data) & 0xffffff, count = be32(data+4);
    if (flags & ~(TRUN_OFFSET|TRUN_FIRST_FLAGS|TRUN_DURATION|TRUN_SIZE|TRUN_FLAGS|TRUN_COMPOSITION) ||
        ((flags & TRUN_FIRST_FLAGS) && (flags & TRUN_FLAGS)) ||
        count > AVI_FRAMES || (count && run->empty)) return 0;
    unsigned header = 8, first_flags = run->defaults.flags;
    uint64_t offset = run->data_end;
    if (flags & TRUN_OFFSET) {
        if (!mov_read(fd, box, header, data, 4)) return 0;
        int64_t delta = (int32_t)be32(data);
        if ((delta < 0 && run->base < (uint64_t)-delta) ||
            (delta >= 0 && run->base > UINT64_MAX-(uint64_t)delta)) return 0;
        offset = run->base+delta;
        header += 4;
    }
    if (flags & TRUN_FIRST_FLAGS) {
        if (!mov_read(fd, box, header, data, 4)) return 0;
        first_flags = be32(data);
        header += 4;
    }
    unsigned stride = 4*(!!(flags & TRUN_DURATION)+!!(flags & TRUN_SIZE)+
                         !!(flags & TRUN_FLAGS)+!!(flags & TRUN_COMPOSITION));
    if (box->end-box->data < header || (uint64_t)count*stride > box->end-box->data-header)
        return 0;
    struct mov_table records = {.start = box->data+header, .count = count,
                                 .stride = stride, .data = mov_caches[0]};
    for (unsigned i = 0; i < count; ++i) {
        const unsigned char *entry = stride ? mov_table_at(fd, &records, i) : NULL;
        if (stride && !entry) return 0;
        unsigned duration = run->defaults.duration, size = run->defaults.size;
        unsigned sample_flags = i ? run->defaults.flags : first_flags;
        if (flags & TRUN_DURATION) { duration = be32(entry); entry += 4; }
        if (flags & TRUN_SIZE) { size = be32(entry); entry += 4; }
        if (flags & TRUN_FLAGS) { sample_flags = be32(entry); entry += 4; }
        if (track && (flags & TRUN_COMPOSITION) && be32(entry)) return 0;
        if (!size || !mov_contains(file, offset, size) || run->time > UINT64_MAX-duration) return 0;
        if (track && !mov_add_fragment_sample(movie, track, video, run, offset, size,
                                               duration, sample_flags)) return 0;
        offset += size;
        run->time += duration;
    }
    run->data_end = offset;
    return 1;
}

static int mov_moof(int fd, const struct mov_box *moof, uint64_t start, const struct mov_media *file,
                     const struct mov_defaults *defaults, unsigned tracks, struct avi *movie,
                     struct mov_track *video, struct mov_track *audio) {
    uint64_t previous_end = start;
    for (uint64_t at = moof->data; at < moof->end;) {
        struct mov_box traf, head, time;
        if (!mov_box_at(fd, at, moof->end, &traf)) return 0;
        at = traf.end;
        if (traf.type != FOURCC('t','r','a','f')) continue;
        struct mov_fragment run;
        if (!mov_child(fd, &traf, FOURCC('t','f','h','d'), &head) ||
            !mov_tfhd(fd, &head, start, previous_end, defaults, tracks, &run)) return 0;
        int is_video = run.defaults.id == video->id;
        struct mov_track *track = is_video ? video : run.defaults.id == audio->id ? audio : NULL;
        if (track) {
            if (run.defaults.description != 1 || mov_child(fd, &traf, FOURCC('s','e','n','c'), &time))
                return 0;
            run.time = track->next_time;
            if (mov_child(fd, &traf, FOURCC('t','f','d','t'), &time) &&
                (!mov_tfdt(fd, &time, &run.time) || run.time != track->next_time)) return 0;
        }
        for (uint64_t child = traf.data; child < traf.end;) {
            struct mov_box box;
            if (!mov_box_at(fd, child, traf.end, &box)) return 0;
            if (box.type == FOURCC('t','r','u','n') &&
                !mov_trun(fd, &box, file, &run, track, movie, is_video)) return 0;
            child = box.end;
        }
        previous_end = run.data_end;
        if (track) track->next_time = run.time;
    }
    return 1;
}

static int mov_fragment_index(int fd, uint64_t size, struct mov_media *file, struct avi *movie,
                              struct mov_track *video, struct mov_track *audio) {
    struct mov_defaults defaults[MOV_FRAGMENT_TRACKS];
    unsigned tracks = mov_trex(fd, &file->metadata, defaults);
    if (!tracks || (audio->id && audio->id == video->id)) return 0;
    for (uint64_t at = file->first_fragment; at < size;) {
        struct mov_box moof;
        if (!mov_box_at(fd, at, size, &moof) || moof.type != FOURCC('m','o','o','f')) return 0;
        file->count = 0;
        uint64_t next = moof.end;
        while (next < size) {
            struct mov_box box;
            if (!mov_box_at(fd, next, size, &box)) return 0;
            if (box.type == FOURCC('m','o','o','f')) break;
            if (box.type == FOURCC('m','d','a','t')) {
                if (file->count == MOV_MEDIA_BOXES) return 0;
                file->data[file->count++] = box;
            }
            next = box.end;
        }
        if (!mov_moof(fd, &moof, at, file, defaults, tracks, movie, video, audio)) return 0;
        at = next;
    }
    return 1;
}
