#include <math.h>
#include <raylib.h>
#include <raymath.h>
#include "fragments.h"

#ifndef PI
#define PI 3.14159265358979323846f
#endif

void fragments_reset(FragmentRect *frag, const ParamsFragments *p) {
    for (int i = 0; i < p->count && i < MAX_FRAGMENTS; i++) {
        float a = ((float)i / (float)p->count) * 2.0f * PI;
        float r = 0.45f + 0.12f * sinf(i * 0.7f);
        float y = -2.4f + 4.8f * ((float)(i % 14) / 13.0f);
        Vector3 start   = { cosf(a)*r, y, sinf(a)*r };
        Vector3 outward = Vector3Normalize((Vector3){ start.x*1.1f, 0.20f*sinf(i*1.3f), start.z*1.1f });
        frag[i] = (FragmentRect){
            .start = start,
            .pos   = start,
            .vel   = Vector3Scale(outward, p->speed_base + p->speed_spread * ((float)(i%7)/6.0f)),
            .size  = { 0.18f + 0.12f*((i%5)/4.0f), 0.06f + 0.12f*((i%3)/2.0f), 0.08f },
            .color = ColorFromHSV(fmodf(40.0f + i*7.0f, 360.0f), 0.68f, 0.95f),
            .delay = p->spawn_delay_step * i,
            .life  = 0.0f, .active = 0, .hit = 0
        };
    }
}

void fragments_update(FragmentRect *frag, const ParamsFragments *p, float phase_t, float dt, int *hit_count) {
    *hit_count = 0;
    float b = p->hit_boundary;
    for (int i = 0; i < p->count && i < MAX_FRAGMENTS; i++) {
        FragmentRect *f = &frag[i];
        if (phase_t < f->delay) continue;
        f->active = 1;
        if (!f->hit) {
            f->life += dt;
            f->pos   = Vector3Add(f->start, Vector3Scale(f->vel, f->life));
            f->pos.y += 0.20f * sinf(phase_t*5.0f + i*0.37f);
            if (fabsf(f->pos.x)>b || fabsf(f->pos.y)>b || fabsf(f->pos.z)>b) {
                f->hit   = 1;
                f->pos.x = Clamp(f->pos.x, -b, b);
                f->pos.y = Clamp(f->pos.y, -b, b);
                f->pos.z = Clamp(f->pos.z, -b, b);
            }
        }
        if (f->hit) (*hit_count)++;
    }
}

void fragments_draw(const FragmentRect *frag, const ParamsFragments *p) {
    for (int i = 0; i < p->count && i < MAX_FRAGMENTS; i++) {
        if (!frag[i].active) continue;
        DrawCubeV(frag[i].pos, frag[i].size, frag[i].color);
        DrawCubeWiresV(frag[i].pos, frag[i].size, Fade(WHITE, 0.7f));
    }
}
