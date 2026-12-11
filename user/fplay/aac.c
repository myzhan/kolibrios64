/* Decode ISO BMFF AAC access units to the system PCM channel layout. */
#include "faad2/neaacdec.h"

extern void *fplay_aac_decode(NeAACDecHandle, NeAACDecFrameInfo *, unsigned char *, unsigned long);

enum { AAC_HEAP_BYTES = 2*1024*1024, AAC_PREROLL = 2, HE_AAC_PREROLL = 24 };
struct aac_block {
    _Alignas(16) size_t bytes;
    int used;
};

static unsigned char *aac_heap;
static unsigned char aac_packet[AAC_PACKET_LIMIT];
static NeAACDecHandle aac_handle;
static const int16_t *aac_pcm;
static unsigned aac_next, aac_decoded_channels;
static unsigned aac_mix[AAC_MAX_CHANNELS][2], aac_mix_scale;

static int aac_set_mix(const NeAACDecFrameInfo *info) {
    enum { DIRECT = 1024, MINUS_3_DB = 724, MINUS_6_DB = 512 };
    static const unsigned weights[][2] = {
        [FRONT_CHANNEL_CENTER] = {MINUS_3_DB, MINUS_3_DB},
        [FRONT_CHANNEL_LEFT] = {DIRECT, 0},
        [FRONT_CHANNEL_RIGHT] = {0, DIRECT},
        [SIDE_CHANNEL_LEFT] = {MINUS_3_DB, 0},
        [SIDE_CHANNEL_RIGHT] = {0, MINUS_3_DB},
        [BACK_CHANNEL_LEFT] = {MINUS_3_DB, 0},
        [BACK_CHANNEL_RIGHT] = {0, MINUS_3_DB},
        [BACK_CHANNEL_CENTER] = {MINUS_6_DB, MINUS_6_DB},
        [LFE_CHANNEL] = {0, 0},
    };
    unsigned left = 0, right = 0;
    for (unsigned i = 0; i < info->channels; ++i) {
        unsigned position = info->channel_position[i];
        if (!position || position >= sizeof weights/sizeof *weights) return 0;
        left += aac_mix[i][0] = weights[position][0];
        right += aac_mix[i][1] = weights[position][1];
    }
    aac_mix_scale = left > right ? left : right;
    if (aac_mix_scale < DIRECT) aac_mix_scale = DIRECT;
    return left || right;
}

void *fplay_aac_alloc(size_t size) {
    if (size > AAC_HEAP_BYTES-sizeof(struct aac_block)) return NULL;
    size = (size+15) & ~(size_t)15;
    if (!size) size = 16;
    for (unsigned char *at = aac_heap; at < aac_heap+AAC_HEAP_BYTES;) {
        struct aac_block *block = (struct aac_block *)at;
        if (!block->used) {
            unsigned char *next = at+sizeof *block+block->bytes;
            while (next < aac_heap+AAC_HEAP_BYTES) {
                struct aac_block *following = (struct aac_block *)next;
                if (following->used) break;
                block->bytes += sizeof *following+following->bytes;
                next = at+sizeof *block+block->bytes;
            }
            if (size <= block->bytes) {
                if (block->bytes >= size+sizeof *block+16) {
                    struct aac_block *tail = (struct aac_block *)(at+sizeof *block+size);
                    *tail = (struct aac_block){.bytes = block->bytes-size-sizeof *block};
                    block->bytes = size;
                }
                block->used = 1;
                return block+1;
            }
        }
        at += sizeof *block+block->bytes;
    }
    return NULL;
}

void fplay_aac_free(void *pointer) {
    if (pointer) ((struct aac_block *)pointer-1)->used = 0;
}

int abs(int value) {
    return value < 0 ? -value : value;
}

/* SBR sorts small frequency and limiter band tables. */
void qsort(void *base, size_t count, size_t size, int (*compare)(const void *, const void *)) {
    unsigned char *data = base;
    for (size_t i = 1; i < count; ++i) {
        unsigned char *right = data+i*size;
        for (size_t j = i; j && compare(right-size, right) > 0; --j, right -= size) {
            for (size_t byte = 0; byte < size; ++byte) {
                unsigned char value = right[byte];
                right[byte] = (right-size)[byte];
                (right-size)[byte] = value;
            }
        }
    }
}

static int aac_restart(unsigned first) {
    *(struct aac_block *)aac_heap = (struct aac_block){.bytes = AAC_HEAP_BYTES-sizeof(struct aac_block)};
    aac_handle = NeAACDecOpen();
    aac_next = first;
    aac_pcm = NULL;
    unsigned long rate;
    unsigned char channels;
    if (!aac_handle) return 0;
    NeAACDecGetCurrentConfiguration(aac_handle)->dontUpSampleImplicitSBR = 1;
    if (NeAACDecInit2(aac_handle, aac_config, aac_config_size, &rate, &channels) ||
        rate != movie.audio_rate || channels != movie.audio_core_channels) return 0;
    /* The container edit controls priming. Keep the first access unit on the
       media timeline even though FAAD normally hides its samples. */
    NeAACDecPostSeekReset(aac_handle, 1);
    return 1;
}

static int aac_prepare(void) {
    long base = k64_image_resize(AVI_INDEX_BYTES+AAC_HEAP_BYTES);
    if (base < 0) return 0;
    aac_heap = (unsigned char *)base+AVI_INDEX_BYTES;
    media_bytes = AVI_INDEX_BYTES+AAC_HEAP_BYTES;
    return aac_restart(0);
}

static void aac_reset(void) {
    aac_pcm = NULL;
    aac_next = UINT32_MAX;
}

static int aac_render(unsigned index) {
    if (index >= movie.audio_count) return 0;
    if (aac_pcm && aac_next == index+1) return 1;
    unsigned preroll = movie.audio_frame_samples > 1024 ? HE_AAC_PREROLL : AAC_PREROLL;
    if (aac_next > index || index-aac_next > preroll) {
        unsigned first = index > preroll ? index-preroll : 0;
        if (!aac_restart(first)) return 0;
    }
    while (aac_next <= index) {
        const struct avi_audio_packet *packet = &movie.audio[aac_next++];
        if (!read_at(fd, packet->offset, aac_packet, packet->size)) return 0;
        NeAACDecFrameInfo info;
        aac_pcm = fplay_aac_decode(aac_handle, &info, aac_packet, packet->size);
        if (!aac_pcm || info.error || info.bytesconsumed != packet->size ||
            (info.channels != movie.audio_channels && info.channels != movie.audio_core_channels) ||
            info.samplerate != movie.audio_rate ||
            info.samples != movie.audio_frame_samples*info.channels) return 0;
        aac_decoded_channels = info.channels;
        if (aac_decoded_channels > 2 && !aac_set_mix(&info)) return 0;
    }
    return 1;
}

static int aac_read(uint64_t sample, unsigned frames, void *output) {
    if (sample > movie.audio_units || frames > movie.audio_units-sample) return 0;
    int16_t *out = output;
    while (frames) {
        unsigned length = movie.audio_frame_samples;
        unsigned index = sample/length, within = sample%length;
        if (!aac_render(index)) return 0;
        unsigned count = min(frames, length-within);
        unsigned channels = movie.audio_channels;
        const int16_t *source = aac_pcm+within*aac_decoded_channels;
        if (aac_decoded_channels == channels) {
            memcpy(out, source, count*channels*sizeof *out);
        } else if (aac_decoded_channels > 2) {
            for (unsigned i = 0; i < count; ++i) {
                int left = 0, right = 0;
                for (unsigned channel = 0; channel < aac_decoded_channels; ++channel) {
                    left += source[channel]*(int)aac_mix[channel][0];
                    right += source[channel]*(int)aac_mix[channel][1];
                }
                out[i*2] = left/(int)aac_mix_scale;
                out[i*2+1] = right/(int)aac_mix_scale;
                source += aac_decoded_channels;
            }
        } else {
            /* PS can omit parameters immediately after a discontinuity. */
            for (unsigned i = 0; i < count; ++i)
                out[i*2] = out[i*2+1] = source[i];
        }
        out += count*channels;
        sample += count;
        frames -= count;
    }
    return 1;
}
