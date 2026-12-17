/* Stream PCM packets from AVI through the native 48 kHz output queue. */
enum { PCM_RATE = 48000, PCM_BLOCK = 960, PCM_WRITE = 61, PCM_PENDING = 62, PCM_STOP = 81 };

static uint64_t audio_next, audio_base, audio_limit;
static unsigned audio_failed, volume;
static unsigned mute;
static unsigned char audio_input[8192];
static int16_t audio_output[PCM_BLOCK*2];

static int audio_sample(const unsigned char *in, unsigned bytes) {
    switch (movie.audio_codec) {
    case AUDIO_ALAW: {
        unsigned code = *in ^ 0x55;
        unsigned segment = code >> 4 & 7;
        int value = ((code & 15) << 4) + 8;
        if (segment) value = (value+256) << (segment-1);
        return code & 128 ? value : -value;
    }
    case AUDIO_MULAW: {
        unsigned code = *in ^ 0xff;
        int value = (((code & 15)*8+132) << (code >> 4 & 7))-132;
        return code & 128 ? -value : value;
    }
    default:
        return bytes == 2 ? (int16_t)(movie.audio_big_endian ? be16(in) : le16(in)) :
                            ((int)*in-128)*256;
    }
}

static uint64_t output_samples(uint64_t source, unsigned rate) {
    return source / rate * PCM_RATE + source % rate * PCM_RATE / rate;
}

static uint64_t source_samples(uint64_t output) {
    return movie.audio_trim + output / PCM_RATE * movie.audio_rate +
           output % PCM_RATE * movie.audio_rate / PCM_RATE;
}

static void audio_stop(void) {
    if (movie.audio_count) OS(13, PCM_STOP, 0, 0, 0);
}

static void audio_seek(unsigned index) {
    audio_stop();
    if (!movie.audio_count) return;
    audio_base = audio_next = frame_time(index)*PCM_RATE/movie.rate;
    uint64_t samples = movie.audio_units;
    if (movie.audio_codec == AUDIO_MP3) {
        samples = (uint64_t)mp3_count*mp3_samples;
        mp3_reset();
    }
    if (movie.audio_codec == AUDIO_AAC) aac_reset();
    samples = samples > movie.audio_trim ? samples-movie.audio_trim : 0;
    if (movie.audio_edit_samples && samples > movie.audio_edit_samples)
        samples = movie.audio_edit_samples;
    audio_limit = output_samples(samples, movie.audio_rate);
    uint64_t duration = movie.duration*PCM_RATE/movie.rate;
    if (audio_limit > duration) audio_limit = duration;
    audio_failed = 0;
}

static void audio_pump(uint64_t elapsed) {
    if (!movie.audio_count || audio_failed || audio_next >= audio_limit) return;
    long pending = OS(13, PCM_PENDING, 0, 0, 0);
    if (pending < 0) return;
    uint64_t now = audio_base + elapsed*(PCM_RATE/TICKS_PER_SECOND);
    if (!pending && audio_next+2*PCM_BLOCK < now) audio_next = now;
    while (pending < 2 && audio_next < audio_limit && audio_next < now+2*PCM_BLOCK) {
        uint64_t remaining = audio_limit-audio_next;
        unsigned count = remaining < PCM_BLOCK ? remaining : PCM_BLOCK;
        uint64_t first = source_samples(audio_next), last = source_samples(audio_next+count-1);
        int read = movie.audio_codec == AUDIO_MP3 ? mp3_read(first, last-first+1, audio_input) :
                   movie.audio_codec == AUDIO_AAC ? aac_read(first, last-first+1, audio_input) :
                   read_audio_units(fd, &movie, first, last-first+1, audio_input);
        if (!read) { audio_failed = 1; return; }
        unsigned bytes = movie.audio_bits/8, channels = movie.audio_channels;
        for (unsigned i = 0; i < count; ++i) {
            const unsigned char *sample = audio_input+(source_samples(audio_next+i)-first)*bytes*channels;
            for (unsigned channel = 0; channel < channels; ++channel) {
                int value = audio_sample(sample+channel*bytes, bytes);
                audio_output[i*channels+channel] = mute ? 0 : value*(int)volume/10;
            }
        }
        if (OS(13, PCM_WRITE, audio_output, count*channels*2, channels) < 0) return;
        audio_next += count;
        ++pending;
    }
}
