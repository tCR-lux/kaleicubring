#include <math.h>
#include <raylib.h>
#include "visuals.h"

#ifndef PI
#define PI 3.14159265358979323846f
#endif

static Vector3 spiral_point(float t, float phase, float base_r, float spread, float time) {
    float r = base_r + spread * sinf(time * 0.9f + t * 0.8f);
    return (Vector3){ r * cosf(t + phase), -3.5f + 0.28f * t, r * sinf(t + phase) };
}

void visuals_init(VisualState *vs, const Params *p) {
    vs->tunnel_shader = LoadShader(0, "shaders/tunnel_timeline.fs");
    Image img = GenImageColor(8, 8, WHITE);
    vs->white_texture = LoadTextureFromImage(img);
    UnloadImage(img);
    box_scene_init(vs->panels, &p->box);
    fragments_reset(vs->fragments, &p->fragments);
}

void visuals_shutdown(VisualState *vs) {
    UnloadShader(vs->tunnel_shader);
    UnloadTexture(vs->white_texture);
}

void visuals_reset_fragments(VisualState *vs, const Params *p) {
    fragments_reset(vs->fragments, &p->fragments);
}

void visuals_update_fragments(VisualState *vs, const Params *p, float phase_t, float dt, int *hit_count) {
    fragments_update(vs->fragments, &p->fragments, phase_t, dt, hit_count);
}

void visuals_draw_intro_cubes(const VisualState *vs, const Params *p, Camera3D cam, float time, float tracker_glow) {
    (void)vs;
    BeginMode3D(cam);
    DrawGrid(24, 1.0f);
    for (int s = 0; s < p->intro.strands; s++) {
        float sp = ((float)s / (float)p->intro.strands) * 2.0f * PI + time * 0.35f;
        float r  = p->intro.strand_radius + p->intro.strand_spread * s;
        for (int i = 0; i < p->intro.cubes_per_strand; i++) {
            float t   = 0.42f * i;
            Vector3 pos = spiral_point(t, sp, r, 0.25f, time);
            float sz  = p->intro.cube_base_size + p->intro.cube_pulse_amp * sinf(time * 2.3f + i * 0.18f + s);
            Color face = ColorFromHSV(fmodf((float)(s * 360 / p->intro.strands) + i * 1.7f + time * 20.0f + tracker_glow * 60.0f, 360.0f), 0.55f, 0.95f);
            DrawCube(pos, sz, sz, sz, face);
            DrawCubeWires(pos, sz, sz, sz, Fade(WHITE, 0.85f));
        }
    }
    DrawSphere((Vector3){0.0f, 2.0f + 0.5f*sinf(time), 0.35f*sinf(time*0.5f)},
               0.35f + 0.08f * tracker_glow, Fade(RAYWHITE, 0.85f));
    EndMode3D();
}

void visuals_draw_tunnel(const VisualState *vs, const Params *p, TimelinePhase phase, float timeline, int hit_count) {
    Shader sh = vs->tunnel_shader;
    float res[2] = { (float)GetScreenWidth(), (float)GetScreenHeight() };
    float mode   = 0.0f;
    if      (phase == TL_MARBLE_WORM)    mode = 1.0f;
    else if (phase == TL_CHECKER_ROTATE) mode = 2.0f;
    else if (phase >= TL_CHECKER_WORM)   mode = 3.0f;
    float hits   = (float)hit_count;
    float mspin  = p->tunnel.marble_spin;
    float cspin  = p->tunnel.checker_spin;
    float wamp   = p->tunnel.worm_amplitude;
    float breath = p->tunnel.radial_breath;

    SetShaderValue(sh, GetShaderLocation(sh, "uTime"),        &timeline, SHADER_UNIFORM_FLOAT);
    SetShaderValue(sh, GetShaderLocation(sh, "uResolution"),  res,       SHADER_UNIFORM_VEC2);
    SetShaderValue(sh, GetShaderLocation(sh, "uMode"),        &mode,     SHADER_UNIFORM_FLOAT);
    SetShaderValue(sh, GetShaderLocation(sh, "uHitCount"),    &hits,     SHADER_UNIFORM_FLOAT);
    SetShaderValue(sh, GetShaderLocation(sh, "uMarbleSpin"),  &mspin,    SHADER_UNIFORM_FLOAT);
    SetShaderValue(sh, GetShaderLocation(sh, "uCheckerSpin"), &cspin,    SHADER_UNIFORM_FLOAT);
    SetShaderValue(sh, GetShaderLocation(sh, "uWormAmp"),     &wamp,     SHADER_UNIFORM_FLOAT);
    SetShaderValue(sh, GetShaderLocation(sh, "uBreath"),      &breath,   SHADER_UNIFORM_FLOAT);

    Rectangle src = { 0, 0, (float)vs->white_texture.width, -(float)vs->white_texture.height };
    Rectangle dst = { 0, 0, (float)GetScreenWidth(),         (float)GetScreenHeight() };
    BeginShaderMode(sh);
    DrawTexturePro(vs->white_texture, src, dst, (Vector2){0}, 0.0f, WHITE);
    EndShaderMode();
}

void visuals_draw_box_sequence(const VisualState *vs, const Params *p, const Timeline *tl,
                                Camera3D cam, TimelinePhase phase, float phase_t, int hit_count) {
    box_scene_draw(vs->panels, vs->fragments, &p->fragments, cam, phase, phase_t, tl, &p->box, hit_count);
}
