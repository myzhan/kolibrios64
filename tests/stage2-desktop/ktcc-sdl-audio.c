/* Sparse PCM impulses. Different signs identify the two link modes. */
#include <SDL_audio.h>
#include <assert.h>
#include <stdio.h>
#include <string.h>

static struct {
    Uint8 *wav;
    unsigned position;
    int invert;
    volatile unsigned calls, error;
} probe;

static void fill(void *arg, Uint8 *buf, int bytes)
{
    int mono = probe.wav != NULL;
    if (arg != &probe || bytes != 127 * (mono ? 1 : 4)) {
        probe.error = 1;
        return;
    }
    for (int i = 0; i < bytes; ++i)
        if (buf[i] != (mono ? 128 : 0)) probe.error = 2;
    for (int i = 0; i < 127; ++i, ++probe.position) {
        if (mono) {
            int value = probe.wav[probe.position % 128];
            buf[i] = probe.invert ? 256 - value : value;
        } else if (probe.position % 512 == 32) {
            /* Signed big endian. Left magnitude 24576, right -12288. */
            buf[4*i] = probe.invert ? 0xa0 : 0x60;
            buf[4*i+2] = probe.invert ? 0x30 : 0xd0;
        }
    }
    ++probe.calls;
}

static void await_callbacks(unsigned target)
{
    for (int i = 0; i < 300 && !probe.error && probe.calls < target; ++i) SDL_Delay(10);
    assert(!probe.error && probe.calls >= target);
}

static void play(SDL_AudioSpec *s)
{
    SDL_AudioSpec got;
    probe.calls = probe.position = probe.error = 0;
    s->callback = fill;
    s->userdata = &probe;
    s->samples = 127;  /* deliberately incommensurate with both pulse intervals */
    assert(!SDL_OpenAudio(s, &got));
    assert(SDL_OpenAudio(s, NULL) < 0);
    assert(SDL_GetAudioStatus() == SDL_AUDIO_PAUSED);
    assert(got.freq == s->freq && got.channels == s->channels && got.format == s->format);
    assert(got.size == (probe.wav ? 127 : 508) && got.silence == (probe.wav ? 128 : 0));
    if (probe.wav) {
        Uint8 data[] = {224, 32};
        SDL_MixAudio(data, data, 2, SDL_MIX_MAXVOLUME);
        assert(data[0] == 255 && data[1] == 0);
    } else {
        Uint8 data[] = {0x60, 0, 0xa0, 0};
        SDL_MixAudio(data, data, 4, SDL_MIX_MAXVOLUME);
        assert(!memcmp(data, "\x7f\xff\x80\0", 4));
    }
    SDL_Delay(40);
    assert(probe.calls == 0);
    SDL_PauseAudio(0);
    assert(SDL_GetAudioStatus() == SDL_AUDIO_PLAYING);
    unsigned count = probe.wav ? 20 : 60;
    await_callbacks(count);
    SDL_LockAudio();
    unsigned before = probe.calls;
    SDL_Delay(80);
    assert(probe.calls == before);
    SDL_UnlockAudio();
    await_callbacks(before + 4);
    SDL_PauseAudio(1);
    assert(SDL_GetAudioStatus() == SDL_AUDIO_PAUSED);
    before = probe.calls;
    SDL_Delay(80);
    assert(probe.calls == before);
    SDL_PauseAudio(0);
    await_callbacks(before + count);
    SDL_CloseAudio();
    assert(SDL_GetAudioStatus() == SDL_AUDIO_STOPPED && !probe.error);
}

int main(int argc, char **argv)
{
    assert(argc == 2);
    probe.invert = !strcmp(argv[1], "auto");
    SDL_AudioSpec s = {0};
    s.freq = 24000;
    s.format = AUDIO_S16MSB;
    s.channels = 2;
    s.callback = fill;
    assert(SDL_OpenAudio(&s, NULL) < 0);
    assert(!SDL_Init(SDL_INIT_AUDIO));
    char name[32];
    assert(SDL_AudioDriverName(name, sizeof(name)) == name && !strcmp(name, "KolibriAudio"));
    s.channels = 3;
    assert(SDL_OpenAudio(&s, NULL) < 0);
    s.channels = 2;
    play(&s);
    Uint32 size = 1;
    assert(!SDL_LoadWAV("/bad.wav", &s, &probe.wav, &size));
    assert(!probe.wav && !size);
    assert(SDL_LoadWAV("/pulse.wav", &s, &probe.wav, &size) == &s);
    assert(size == 128 && s.freq == 8000 && s.format == AUDIO_U8 && s.channels == 1);
    for (unsigned i = 0; i < size; ++i) assert(probe.wav[i] == (i == 17 ? 224 : 128));
    play(&s);
    SDL_FreeWAV(probe.wav);
    SDL_Quit();
    assert(!SDL_AudioDriverName(name, sizeof(name)));
    puts(probe.invert ? "SDL automatic audio OK" : "SDL archive audio OK");
    return 0;
}
