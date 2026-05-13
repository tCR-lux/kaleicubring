#ifndef FRAGMENTS_H
#define FRAGMENTS_H
#include <raylib.h>
#include "params.h"

#define MAX_FRAGMENTS 128

typedef struct FragmentRect {
    Vector3 start, pos, vel, size;
    Color   color;
    float   delay, life;
    int     active, hit;
} FragmentRect;

void fragments_reset (FragmentRect *frag, const ParamsFragments *p);
void fragments_update(FragmentRect *frag, const ParamsFragments *p, float phase_t, float dt, int *hit_count);
void fragments_draw  (const FragmentRect *frag, const ParamsFragments *p);
#endif
