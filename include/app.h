#ifndef APP_H
#define APP_H
#include "params.h"
#include "music.h"
#include "timeline.h"
#include "visuals.h"

typedef struct AppState {
    Params       params;
    MusicSystem  music;
    VisualState  visuals;
    Timeline     timeline;
    Camera3D     camera;
    int          tracker_started;
} AppState;

void app_init    (AppState *app, const char *params_path);
void app_shutdown(AppState *app);
void app_run     (AppState *app, const char *module_path);
#endif
