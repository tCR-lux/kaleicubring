#include <raylib.h>
#include <raymath.h>
#include "box_scene.h"

void box_scene_init(BoxPanel *panels, const ParamsBox *p) {
    float s = p->half_size, t = p->panel_thickness;
    Color c = {130, 180, 255, 110};
    panels[0] = (BoxPanel){ .center={  0,  0, -s }, .size={ s*2, s*2, t   }, .normal={ 0, 0, 1}, .color=c };
    panels[1] = (BoxPanel){ .center={ -s,  0,  0 }, .size={ t,   s*2, s*2 }, .normal={ 1, 0, 0}, .color=c };
    panels[2] = (BoxPanel){ .center={  s,  0,  0 }, .size={ t,   s*2, s*2 }, .normal={-1, 0, 0}, .color=c };
    panels[3] = (BoxPanel){ .center={  0,  s,  0 }, .size={ s*2, t,   s*2 }, .normal={ 0,-1, 0}, .color=c };
    panels[4] = (BoxPanel){ .center={  0, -s,  0 }, .size={ s*2, t,   s*2 }, .normal={ 0, 1, 0}, .color=c };
}

void box_scene_draw(const BoxPanel *panels,
                    const FragmentRect *fragments, const ParamsFragments *fp,
                    Camera3D camera,
                    TimelinePhase phase, float phase_t,
                    const Timeline *tl,
                    const ParamsBox *bp,
                    int hit_count) {
    float reveal  = 1.0f, implode = 0.0f;
    if (phase == TL_BOX_REVEAL)  reveal  = phase_t / timeline_phase_duration(tl, TL_BOX_REVEAL);
    if (phase == TL_BOX_IMPLODE) implode = phase_t / timeline_phase_duration(tl, TL_BOX_IMPLODE);

    BeginMode3D(camera);
    for (int i = 0; i < PANEL_COUNT; i++) {
        BoxPanel pan = panels[i];
        Vector3 c = pan.center;
        if (implode > 0.0f) c = Vector3Scale(c, 1.0f - bp->implode_factor * implode);
        float alpha = bp->panel_alpha_base + (bp->panel_alpha_full - bp->panel_alpha_base) * reveal;
        DrawCubeV(c, pan.size, Fade(pan.color, alpha));
        DrawCubeWiresV(c, pan.size, Fade(SKYBLUE, 0.35f + 0.45f * reveal));

        int rc = (hit_count < fp->count) ? hit_count : fp->count;
        for (int j = 0; j < rc && j < MAX_FRAGMENTS; j++) {
            Vector3 rp = fragments[j].pos;
            if (i == 0) rp.z =  2.0f * pan.center.z - fragments[j].pos.z;
            if (i == 1) rp.x =  2.0f * pan.center.x - fragments[j].pos.x;
            if (i == 2) rp.x = -2.0f * pan.center.x + fragments[j].pos.x;
            if (i == 3) rp.y = -2.0f * pan.center.y + fragments[j].pos.y;
            if (i == 4) rp.y =  2.0f * pan.center.y - fragments[j].pos.y;
            DrawCubeV(rp, Vector3Scale(fragments[j].size, 0.65f),
                      Fade(fragments[j].color, alpha * 0.3f));
        }
    }
    DrawSphere((Vector3){0,0,0}, 0.25f, Fade(RAYWHITE, 0.9f));
    if (phase == TL_EXPLOSION || phase == TL_BOX_IMPLODE)
        fragments_draw(fragments, fp);
    EndMode3D();
}
