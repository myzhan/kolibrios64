/* Seekable Layer III elementary stream carried in AVI audio chunks. */
#define MINIMP3_ONLY_MP3
#define MINIMP3_NO_SIMD
#define MINIMP3_IMPLEMENTATION
#include "minimp3.h"

enum { MP3_INDEX_LIMIT = 262144, MP3_CACHE_BYTES = 16384, MP3_PREROLL = 12 };

static struct avi_frame *mp3_index;
static unsigned mp3_count, mp3_samples, mp3_next;
static uint64_t mp3_cached_at;
static unsigned mp3_cached_bytes;
static unsigned char mp3_cache[MP3_CACHE_BYTES];
static int16_t mp3_decoded[MINIMP3_MAX_SAMPLES_PER_FRAME];
static mp3dec_t mp3_decoder;

static const unsigned char *mp3_view(uint64_t at, unsigned bytes) {
    if (at > movie.audio_units || bytes > movie.audio_units-at) return NULL;
    if (at >= mp3_cached_at && at-mp3_cached_at + bytes <= mp3_cached_bytes)
        return mp3_cache+(at-mp3_cached_at);
    uint64_t available = movie.audio_units-at;
    mp3_cached_bytes = available < sizeof mp3_cache ? available : sizeof mp3_cache;
    mp3_cached_at = at;
    if (!read_audio_units(fd, &movie, at, mp3_cached_bytes, mp3_cache)) {
        mp3_cached_bytes = 0;
        return NULL;
    }
    return mp3_cache;
}

static int mp3_prepare(void) {
    mp3_count = mp3_samples = mp3_cached_bytes = 0;
    long base = k64_image_resize(AVI_INDEX_BYTES + MP3_INDEX_LIMIT*sizeof *mp3_index);
    if (base < 0) return 0;
    mp3_index = (struct avi_frame *)(base+AVI_INDEX_BYTES);
    uint64_t at = 0;
    const unsigned char *tag = mp3_view(0, 10);
    if (tag && tag[0] == 'I' && tag[1] == 'D' && tag[2] == '3') {
        if ((tag[6] | tag[7] | tag[8] | tag[9]) & 0x80) return 0;
        at = 10 + (tag[6]<<21 | tag[7]<<14 | tag[8]<<7 | tag[9]);
        if (tag[3] == 4 && (tag[5] & 0x10)) at += 10;
    }
    while (at < movie.audio_units) {
        const unsigned char *header = mp3_view(at, 4);
        if (!header) return 0;
        if (movie.audio_units-at == 128 && header[0] == 'T' && header[1] == 'A' &&
            header[2] == 'G') break;
        if (!hdr_valid(header) || HDR_GET_LAYER(header) != 1 || HDR_IS_FREE_FORMAT(header) ||
            hdr_sample_rate_hz(header) != movie.audio_rate ||
            (HDR_IS_MONO(header) ? 1u : 2u) != movie.audio_channels) return 0;
        unsigned samples = hdr_frame_samples(header);
        unsigned bytes = hdr_frame_bytes(header, 0) + hdr_padding(header);
        if (bytes <= 4 || bytes > movie.audio_units-at || mp3_count == MP3_INDEX_LIMIT ||
            (mp3_samples && samples != mp3_samples)) return 0;
        mp3_samples = samples;
        mp3_index[mp3_count++] = (struct avi_frame){.offset = at, .size = bytes};
        at += bytes;
    }
    if (!mp3_count) return 0;
    movie.audio_bits = 16;
    media_bytes = AVI_INDEX_BYTES + MP3_INDEX_LIMIT*sizeof *mp3_index;
    return 1;
}

static void mp3_reset(void) {
    mp3_next = 0;
    mp3dec_init(&mp3_decoder);
}

/* Decode a short preroll before a discontinuity to rebuild the bit reservoir
 * and synthesis state. Consecutive reads reuse the last decoded frame. */
static int mp3_render(unsigned index) {
    if (index >= mp3_count) return 0;
    if (mp3_next == index+1) return 1;
    if (mp3_next > index || index-mp3_next > MP3_PREROLL) {
        mp3dec_init(&mp3_decoder);
        mp3_next = index > MP3_PREROLL ? index-MP3_PREROLL : 0;
    }
    while (mp3_next <= index) {
        const struct avi_frame *entry = &mp3_index[mp3_next++];
        const unsigned char *data = mp3_view(entry->offset, entry->size);
        if (!data) { mp3_reset(); return 0; }
        mp3dec_frame_info_t info;
        int decoded = mp3dec_decode_frame(&mp3_decoder, data, entry->size, mp3_decoded, &info);
        if (decoded != (int)mp3_samples)
            memset(mp3_decoded, 0, mp3_samples*movie.audio_channels*sizeof *mp3_decoded);
    }
    return 1;
}

static int mp3_read(uint64_t sample, unsigned frames, void *output) {
    if (!mp3_samples || sample+frames > (uint64_t)mp3_count*mp3_samples) return 0;
    unsigned char *out = output;
    unsigned stride = movie.audio_channels*sizeof *mp3_decoded;
    while (frames) {
        unsigned index = sample/mp3_samples, within = sample%mp3_samples;
        if (!mp3_render(index)) return 0;
        unsigned count = min(frames, mp3_samples-within);
        memcpy(out, mp3_decoded+within*movie.audio_channels, count*stride);
        out += count*stride;
        sample += count;
        frames -= count;
    }
    return 1;
}
