#include <math.h>
#include <raylib.h>
#include "app.h"

void app_init(AppState *app, const char *params_path) {
    params_load(&app->params, params_path ? params_path : "config/params.toml");
    timeline_build(&app->timeline, &app->params.timeline);
    music_system_reset(&app->music);
    app->tracker_started = 0;

    const ParamsWindow *w = &app->params.window;
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_RESIZABLE);
    InitWindow(w->width, w->height, w->title);
    SetTargetFPS(w->target_fps);

    music_init();
    visuals_init(&app->visuals, &app->params);

    app->camera = (Camera3D){
        .position   = { 8.5f, 5.0f, 9.0f },
        .target     = { 0.0f, 0.0f, 0.0f },
        .up         = { 0.0f, 1.0f, 0.0f },
        .fovy       = 45.0f,
        .projection = CAMERA_PERSPECTIVE
    };
}

void app_shutdown(AppState *app) {
    music_unload_module(&app->music);
    visuals_shutdown(&app->visuals);
    music_shutdown();
    CloseWindow();
}

static void update_camera(AppState *app, float t) {
    const ParamsVisuals *v = &app->params.visuals;
    float orbit = t * v->camera_orbit_speed;
    app->camera.position = (Vector3){
        v->camera_radius * cosf(orbit),
        2.8f + v->camera_height_amp * sinf(t * v->camera_height_freq),
        v->camera_radius * sinf(orbit)
    };
    app->camera.target = (Vector3){0, 0, 0};
}

void app_run(AppState *app, const char *module_path) {
    const Timeline *tl = &app->timeline;
    while (!WindowShouldClose()) {
        float timeline = fmodf((float)GetTime(), tl->total);
        float dt       = GetFrameTime();
        TimelinePhase phase   = timeline_phase_at(tl, timeline);
        float phase_t         = timeline - timeline_phase_start(tl, phase);
        int   hit_count       = 0;

        if (!app->tracker_started && phase >= TL_TRACKER_START && module_path) {
            music_load_module(&app->music, module_path, app->params.audio.sample_rate);
            app->tracker_started = 1;
        }

        if (phase == TL_EXPLOSION || phase == TL_BOX_IMPLODE) {
            float exp_t = (phase == TL_EXPLOSION)
                ? phase_t
                : timeline_phase_duration(tl, TL_EXPLOSION);
            visuals_update_fragments(&app->visuals, &app->params, exp_t, dt, &hit_count);
        }
        if (phase == TL_INTRO_CUBES && phase_t < 0.05f)
            visuals_reset_fragments(&app->visuals, &app->params);

        update_camera(app, timeline);

        BeginDrawing();
        ClearBackground((Color){4, 6, 14, 255});

        if (phase <= TL_TRACKER_START) {
            float glow = (phase == TL_TRACKER_START)
                ? Clamp(phase_t / timeline_phase_duration(tl, TL_TRACKER_START), 0.0f, 1.0f)
                : 0.0f;
            visuals_draw_intro_cubes(&app->visuals, &app->params, app->camera, timeline, glow);
        } else if (phase <= TL_CHECKER_WORM) {
            visuals_draw_tunnel(&app->visuals, &app->params, phase, timeline, hit_count);
        } else {
            visuals_draw_tunnel(&app->visuals, &app->params, TL_CHECKER_WORM, timeline, hit_count);
            visuals_draw_box_sequence(&app->visuals, &app->params, tl, app->camera, phase, phase_t, hit_count);
        }

        DrawRectangle(14, 14, 760, 124, Fade(BLACK, 0.45f));
        DrawText("tracker tunnel timeline", 28, 24, 28, RAYWHITE);
        DrawText("intro cubes -> tracker start -> marble rotate -> marble worm -> "
                 "checker rotate -> checker worm -> box reveal -> explosion -> implosion",
                 28, 58, 16, SKYBLUE);
        DrawText("Open-front mirror box: front wall intentionally missing", 28, 82, 18, LIGHTGRAY);
        DrawText(TextFormat("Phase: %-18s  Music: %s",
                 timeline_phase_name(phase),
                 music_is_playing(&app->music) ? "playing" : "idle"),
                 28, 108, 18, GOLD);

        EndDrawing();
    }
}
