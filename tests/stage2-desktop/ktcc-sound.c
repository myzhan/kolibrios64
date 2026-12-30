/* Guest libsound probe. Both signals are isolated DC pulses with silent guards. */
#include <assert.h>
#include <sys/ksys.h>
#include <sound.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static short stereo[16384][2];
static unsigned char mono[2048];

static void wav_formats(void)
{
    static const unsigned rates[] = {48000, 44100, 32000, 24000, 22050, 16000, 12000, 11025, 8000};
    WAVEHEADER h = {0};
    assert(sizeof(h) == 44);
    h.riff_id = 0x46464952;
    h.riff_size = 36 + 1024;
    h.riff_format = 0x45564157;
    h.fmt_id = 0x20746d66;
    h.fmt_size = 16;
    h.wFormatTag = 1;
    h.data_id = 0x61746164;
    h.data_size = 1024;
    unsigned code = 1;
    for (int bits = 16; bits >= 8; bits -= 8)
        for (int i = 0; i < 9; ++i)
            for (int channels = 2; channels; --channels) {
                h.nSamplesPerSec = rates[i];
                h.nChannels = channels;
                h.wBitsPerSample = bits;
                h.nBlockAlign = channels * bits / 8;
                h.nAvgBytesPerSec = rates[i] * h.nBlockAlign;
                assert(test_wav(&h) == code);
                ++code;
            }
    h.nSamplesPerSec = 96000;
    assert(!test_wav(&h));
    h.nSamplesPerSec = 8000;
    h.wFormatTag = 3;
    assert(!test_wav(&h));
    h.wFormatTag = 1;
    h.riff_id = 0;
    assert(!test_wav(&h));
}

/* Run a second copy of this program while the first has a live handle.
   The child sends a handle through the thread mailbox only after proving
   that neither a query nor a destroy can access the parent's buffer. */
static int child(const char *handle, const char *parent)
{
    SNDBUF foreign = strtoul(handle, NULL, 10), own;
    int bytes;
    if (GetBufferSize(foreign, &bytes) >= 0 || DestroyBuffer(foreign) >= 0) return 1;
    if (CreateBuffer(PCM_STATIC | PCM_2_16_48, 8192, &own)) return 2;
    if (GetBufferSize(own, &bytes) || bytes != 8192) return 3;
    /* Leave the buffer live. Driver cleanup must handle owner exit. */
    return k64_call(10, 34, strtol(parent, NULL, 10), (long)&own, sizeof(own)) != 0;
}

static void ownership(const char *program)
{
    SNDBUF own, stale;
    char args[64];
    int bytes;
    assert(!CreateBuffer(PCM_STATIC | PCM_2_16_48, 4096, &own));
    sprintf(args, "%u %ld", own, k64_call(10, 33, 0, 0, 0));
    long pid = k64_call(10, 26, (long)program, (long)args, 0);
    assert(pid > 0 && !k64_call(10, 11, pid, 0, 0));
    assert(k64_call(10, 35, (long)&stale, sizeof(stale), 0) == sizeof(stale));
    assert(!GetBufferSize(own, &bytes) && bytes == 4096);
    assert(GetBufferSize(stale, &bytes) < 0 && DestroyBuffer(stale) < 0);
    assert(!DestroyBuffer(own));
    puts("Sound ownership OK");
}

static void ring_pcm(void)
{
    /* Follow the original SDL audio thread. Each 24-byte event names
       the stream and the half ready to be refilled. */
    SNDBUF h;
    int bytes;
    ksys_signal_info_t signal;
    assert(sizeof(signal) == 24);
    assert(!CreateBuffer(PCM_RING | PCM_2_16_48, 0, &h));
    assert(!GetBufferSize(h, &bytes) && bytes == 32768);
    assert(SetFormat(h, PCM_1_8_8) < 0);
    assert(!_ksys_wait_signal_timeout(&signal, 1));
    assert(!PlayBuffer(h, 0));
    unsigned previous = ~0u;
    for (int i = 0; i < 3; ++i) {
        unsigned data[5];
        memset(&signal, 0, sizeof signal);
        if (i == 1) _ksys_wait_signal(&signal);
        else assert(_ksys_wait_signal_timeout(&signal, 300) == 24);
        assert(signal.id == 0xff000001u);
        memcpy(data, signal.data, sizeof(data));
        assert(data[1] == h && (data[2] == 0 || data[2] == bytes / 2));
        assert(data[2] != previous);
        previous = data[2];
        assert(!SetBuffer(h, stereo, data[2], bytes / 2));
    }
    assert(!StopBuffer(h));
    assert(!DestroyBuffer(h));
    puts("Ring PCM OK");
}

static void static_pcm(void)
{
    SNDBUF h;
    int left, right, pan, bytes, position;
    double stamp;
    assert(!CreateBuffer(PCM_STATIC | PCM_2_16_48, sizeof(stereo), &h));
    assert(!GetBufferSize(h, &bytes) && bytes == sizeof(stereo));
    assert(GetBufferFree(h, &bytes) < 0);
    assert(WaveOut(h, stereo, sizeof(stereo)) < 0);
    assert(SetVolume(h, 10, -12000) == 1);
    assert(!GetVolume(h, &left, &right) && left == 0 && right == -10000);
    assert(SetPan(h, 12000) == 1);
    assert(!GetPan(h, &pan) && pan == 10000);
    assert(SetVolume(h, -600, 0) == 1);
    assert(SetPan(h, -1200) == 1);
    assert(!GetVolume(h, &left, &right) && left == -600 && right == 0);
    assert(!GetPan(h, &pan) && pan == -1200);

    /* The initial negative left pulse must be skipped by SetBufferPos.
       Half gain on the left, quarter gain on the right via negative pan. */
    for (int i = 0; i < 1024; ++i) stereo[i][0] = -16384;
    for (int i = 3072; i < 6144; ++i) stereo[i][0] = 16384;
    for (int i = 8192; i < 11264; ++i) stereo[i][1] = -16384;
    for (int i = 12288; i < 14336; ++i) {
        stereo[i][0] = 16384;
        stereo[i][1] = -16384;
    }
    int half = sizeof(stereo) / 2;
    assert(!SetBuffer(h, stereo, 0, half));
    assert(!SetBuffer(h, stereo + 8192, half, half));
    assert(SetBuffer(h, stereo, sizeof(stereo), 4) < 0);
    assert(SetBufferPos(h, sizeof(stereo)) < 0);
    assert(!SetBufferPos(h, 4096));
    assert(!GetBufferPos(h, &position) && position == 4096);
    assert(!SetTimeBase(h, 1250.5));
    assert(!GetTimeStamp(h, &stamp) && stamp == 1250.5);
    assert(!PlayBuffer(h, PLAY_SYNC));
    /* 15360 frames remain at 48 kHz. */
    assert(!GetTimeStamp(h, &stamp) && stamp > 1569.5 && stamp < 1571.5);
    assert(!StopBuffer(h));
    assert(!ResetBuffer(h, 0));
    assert(!GetBufferPos(h, &position) && !position);
    assert(!GetTimeStamp(h, &stamp) && stamp == 0.0);
    assert(!DestroyBuffer(h));
    assert(DestroyBuffer(h) < 0);
    puts("Static PCM OK");
}

static void stream_pcm(void)
{
    SNDBUF h;
    unsigned format;
    int size, available, device;
    double stamp;
    assert(!CreateBuffer(PCM_OUT | PCM_2_16_44, 0, &h));
    assert(!GetBufferSize(h, &size) && size == 65536);
    assert(!GetBufferFree(h, &available) && available == size);
    assert(GetBufferPos(h, &available) < 0);
    assert(SetBufferPos(h, 0) < 0);
    assert(SetBuffer(h, mono, 0, 4) < 0);
    assert(PlayBuffer(h, 0) < 0);
    assert(!GetFormat(h, &format) && format == PCM_2_16_44);
    assert(!SetFormat(h, PCM_1_8_8));
    assert(!GetFormat(h, &format) && format == PCM_1_8_8);
    memset(mono, 128, sizeof(mono));
    memset(mono + 256, 192, 512);
    memset(mono + 1152, 64, 384);
    assert(!WaveOut(h, mono, sizeof(mono)));
    int moved = 0;
    for (int i = 0; i < 8; i++) {
        assert(!GetDevTime(&device) && device >= 0 && device < 1024);
        if (device) moved = 1;
        k64_call(10, 4, 1, 0, 0);
    }
    assert(moved);
    assert(!DrainBuffer(h));
    assert(!GetDevTime(&device) && device == 0);
    assert(!GetTimeStamp(h, &stamp) && stamp >= 255.0 && stamp <= 257.0);
    assert(!GetBufferFree(h, &available) && available == size);
    assert(!DestroyBuffer(h));
    puts("Stream PCM OK");
}

/* Use different sample rates and a shorter foreground buffer. Its
   destruction must leave the other process's remaining frames audible. */
static SNDBUF prepare_mix(int background)
{
    SNDBUF h;
    unsigned fmt = background ? PCM_2_16_12 : PCM_2_16_48;
    assert(!CreateBuffer(PCM_STATIC | fmt, sizeof(stereo), &h));
    for (int i = 0; i < 16384; i++) {
        stereo[i][0] = background ? -16384 : 8192;
        stereo[i][1] = background ? 16384 : -4096;
    }
    /* Leave 85 ms for the host WAV sink to flush the final pulse. */
    if (background) memset(stereo + 15360, 0, 1024 * sizeof(stereo[0]));
    assert(!SetBuffer(h, stereo, 0, sizeof(stereo)));
    return h;
}

static void mixed_pcm(const char *program)
{
    SNDBUF h = prepare_mix(0), ready = 0;
    char args[48];
    sprintf(args, "%ld", k64_call(10, 33, 0, 0, 0));
    long pid = k64_call(10, 26, (long)program, (long)args, 0);
    assert(pid > 0);
    for (int i = 0; i < 500; i++) {
        if (k64_call(10, 35, (long)&ready, sizeof(ready), 0) == sizeof(ready)) break;
        k64_call(10, 4, 1, 0, 0);
    }
    assert(ready && ready != h);
    assert(!PlayBuffer(h, PLAY_SYNC));
    assert(!DestroyBuffer(h));
    assert(!k64_call(10, 11, pid, 0, 0));
    puts("Concurrent PCM OK");
}

int main(int argc, char **argv)
{
    int version, saved, level;
    SNDBUF h;
    assert(!InitSound(&version) && version == 0x01000101);
    if (argc == 3) return child(argv[1], argv[2]);
    if (argc == 2) {
        h = prepare_mix(1);
        assert(!PlayBuffer(h, 0));
        assert(!k64_call(10, 34, strtol(argv[1], NULL, 10), (long)&h, sizeof(h)));
        assert(!DrainBuffer(h));
        double stamp;
        assert(!GetTimeStamp(h, &stamp) && stamp > 1365 && stamp < 1366);
        return DestroyBuffer(h) != 0;
    }
    wav_formats();
    ownership(argv[0]);
    assert(!GetMasterVol(&saved) && saved == -3 * 479);
    assert(!SetMasterVol(-2 * 479));
    assert(!GetMasterVol(&level) && level == -2 * 479);
    assert(!SetMasterVol(0));
    assert(!GetMasterVol(&level) && !level);
    assert(CreateBuffer(PCM_OUT | PCM_STATIC | PCM_2_16_48, 1024, &h) < 0);
    assert(CreateBuffer(37, 0, &h) < 0);
    ring_pcm();
    static_pcm();
    stream_pcm();
    mixed_pcm(argv[0]);
    assert(!SetMasterVol(saved));
    puts("libsound OK");
    return 0;
}
