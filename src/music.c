#include <string.h>
#include "music.h"

static MusicSystem *g_active = NULL;

static void audio_cb(void *bufferData, unsigned int frames) {
    if (!g_active || !g_active->loaded || !g_active->playing || !bufferData) return;
    int bytes = (int)(frames * 2 * sizeof(short));
    if (xmp_play_buffer(g_active->ctx, bufferData, bytes, 1) != 0)
        g_active->playing = 0;
}

int music_init(void) {
    InitAudioDevice();
    return IsAudioDeviceReady();
}

void music_shutdown(void) {
    CloseAudioDevice();
}

void music_system_reset(MusicSystem *m) {
    memset(m, 0, sizeof(*m));
}

int music_load_module(MusicSystem *m, const char *path, int sample_rate) {
    music_system_reset(m);
    m->ctx = xmp_create_context();
    if (!m->ctx) return 0;
    if (xmp_load_module(m->ctx, path) != 0)   { music_unload_module(m); return 0; }
    if (xmp_start_player(m->ctx, sample_rate, 0) != 0) { music_unload_module(m); return 0; }
    m->stream = LoadAudioStream(sample_rate, 16, 2);
    if (!m->stream.buffer) { music_unload_module(m); return 0; }
    m->sample_rate = sample_rate;
    m->loaded      = 1;
    m->playing     = 1;
    g_active       = m;
    SetAudioStreamCallback(m->stream, audio_cb);
    PlayAudioStream(m->stream);
    return 1;
}

void music_unload_module(MusicSystem *m) {
    if (m->loaded)        StopAudioStream(m->stream);
    if (m->stream.buffer) UnloadAudioStream(m->stream);
    if (m->ctx) {
        xmp_end_player(m->ctx);
        xmp_release_module(m->ctx);
        xmp_free_context(m->ctx);
    }
    if (g_active == m) g_active = NULL;
    music_system_reset(m);
}

int music_is_playing(const MusicSystem *m) { return m->playing; }
