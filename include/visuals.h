#ifndef VISUALS_H
#define VISUALS_H
#include <raylib.h>
#include "timeline.h"
#include "fragments.h"
#include "box_scene.h"
#include "params.h"

typedef struct VisualState {
    Shader       tunnel_shader;
    Texture2D    white_texture;
    BoxPanel     panels[PANEL_COUNT];
    FragmentRect fragments[MAX_FRAGMENTS];
} VisualState;

void visuals_init            (VisualState *vs, const Params *p);
void visuals_shutdown        (VisualState *vs);
void visuals_reset_fragments (VisualState *vs, const Params *p);
void visuals_update_fragments(VisualState *vs, const Params *p, float phase_t, float dt, int *hit_count);
void visuals_draw_intro_cubes  (const VisualState *vs, const Params *p, Camera3D cam, float time, float tracker_glow);
void visuals_draw_tunnel       (const VisualState *vs, const Params *p, TimelinePhase phase, float timeline, int hit_count);
void visuals_draw_box_sequence (const VisualState *vs, const Params *p, const Timeline *tl, Camera3D cam, TimelinePhase phase, float phase_t, int hit_count);
#endif
