#ifndef MUSIC_H
#define MUSIC_H
#include <raylib.h>
#include <xmp.h>

typedef struct MusicSystem {
    xmp_context ctx;
    AudioStream stream;
    int loaded, playing, sample_rate;
    void *_self;
} MusicSystem;

int  music_init         (void);
void music_shutdown     (void);
void music_system_reset (MusicSystem *m);
int  music_load_module  (MusicSystem *m, const char *path, int sample_rate);
void music_unload_module(MusicSystem *m);
int  music_is_playing   (const MusicSystem *m);
#endif
