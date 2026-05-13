#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "params.h"

void params_defaults(Params *p) {
    p->window.width = 1280;
    p->window.height = 720;
    p->window.target_fps = 60;
    strncpy(p->window.title, "tracker tunnel timeline", sizeof(p->window.title)-1);
    p->audio.sample_rate = 48000;
    p->timeline.intro_cubes    = 8.0f;
    p->timeline.tracker_start  = 4.0f;
    p->timeline.marble_rotate  = 8.0f;
    p->timeline.marble_worm    = 8.0f;
    p->timeline.checker_rotate = 8.0f;
    p->timeline.checker_worm   = 8.0f;
    p->timeline.box_reveal     = 6.0f;
    p->timeline.explosion      = 10.0f;
    p->timeline.box_implode    = 8.0f;
    p->visuals.camera_orbit_speed = 0.18f;
    p->visuals.camera_height_amp  = 1.4f;
    p->visuals.camera_height_freq = 0.12f;
    p->visuals.camera_radius      = 10.0f;
    p->tunnel.marble_spin    =  0.28f;
    p->tunnel.checker_spin   = -0.34f;
    p->tunnel.worm_amplitude =  1.0f;
    p->tunnel.radial_breath  =  0.12f;
    p->intro.strands          = 7;
    p->intro.cubes_per_strand = 56;
    p->intro.strand_radius    = 2.5f;
    p->intro.strand_spread    = 0.22f;
    p->intro.cube_base_size   = 0.14f;
    p->intro.cube_pulse_amp   = 0.05f;
    p->box.half_size         = 6.4f;
    p->box.panel_thickness   = 0.08f;
    p->box.panel_alpha_base  = 0.12f;
    p->box.panel_alpha_full  = 0.54f;
    p->box.implode_factor    = 0.85f;
    p->fragments.count            = 56;
    p->fragments.speed_base       = 2.2f;
    p->fragments.speed_spread     = 1.4f;
    p->fragments.spawn_delay_step = 0.035f;
    p->fragments.hit_boundary     = 5.6f;
}

static void apply_kv(Params *p, const char *section, const char *key, const char *value) {
#define FVAL ((float)atof(value))
#define IVAL ((int)atoi(value))
    if (!strcmp(section, "window")) {
        if (!strcmp(key, "width"))      p->window.width = IVAL;
        if (!strcmp(key, "height"))     p->window.height = IVAL;
        if (!strcmp(key, "target_fps")) p->window.target_fps = IVAL;
        if (!strcmp(key, "title"))      strncpy(p->window.title, value, sizeof(p->window.title)-1);
    } else if (!strcmp(section, "audio")) {
        if (!strcmp(key, "sample_rate")) p->audio.sample_rate = IVAL;
    } else if (!strcmp(section, "timeline")) {
        if (!strcmp(key, "intro_cubes_duration"))    p->timeline.intro_cubes    = FVAL;
        if (!strcmp(key, "tracker_start_duration"))  p->timeline.tracker_start  = FVAL;
        if (!strcmp(key, "marble_rotate_duration"))  p->timeline.marble_rotate  = FVAL;
        if (!strcmp(key, "marble_worm_duration"))    p->timeline.marble_worm    = FVAL;
        if (!strcmp(key, "checker_rotate_duration")) p->timeline.checker_rotate = FVAL;
        if (!strcmp(key, "checker_worm_duration"))   p->timeline.checker_worm   = FVAL;
        if (!strcmp(key, "box_reveal_duration"))     p->timeline.box_reveal     = FVAL;
        if (!strcmp(key, "explosion_duration"))      p->timeline.explosion      = FVAL;
        if (!strcmp(key, "box_implode_duration"))    p->timeline.box_implode    = FVAL;
    } else if (!strcmp(section, "visuals")) {
        if (!strcmp(key, "camera_orbit_speed")) p->visuals.camera_orbit_speed = FVAL;
        if (!strcmp(key, "camera_height_amp"))  p->visuals.camera_height_amp  = FVAL;
        if (!strcmp(key, "camera_height_freq")) p->visuals.camera_height_freq = FVAL;
        if (!strcmp(key, "camera_radius"))      p->visuals.camera_radius      = FVAL;
    } else if (!strcmp(section, "tunnel")) {
        if (!strcmp(key, "marble_spin"))    p->tunnel.marble_spin    = FVAL;
        if (!strcmp(key, "checker_spin"))   p->tunnel.checker_spin   = FVAL;
        if (!strcmp(key, "worm_amplitude")) p->tunnel.worm_amplitude = FVAL;
        if (!strcmp(key, "radial_breath"))  p->tunnel.radial_breath  = FVAL;
    } else if (!strcmp(section, "intro")) {
        if (!strcmp(key, "strands"))          p->intro.strands          = IVAL;
        if (!strcmp(key, "cubes_per_strand")) p->intro.cubes_per_strand = IVAL;
        if (!strcmp(key, "strand_radius"))    p->intro.strand_radius    = FVAL;
        if (!strcmp(key, "strand_spread"))    p->intro.strand_spread    = FVAL;
        if (!strcmp(key, "cube_base_size"))   p->intro.cube_base_size   = FVAL;
        if (!strcmp(key, "cube_pulse_amp"))   p->intro.cube_pulse_amp   = FVAL;
    } else if (!strcmp(section, "box")) {
        if (!strcmp(key, "half_size"))        p->box.half_size        = FVAL;
        if (!strcmp(key, "panel_thickness"))  p->box.panel_thickness  = FVAL;
        if (!strcmp(key, "panel_alpha_base")) p->box.panel_alpha_base = FVAL;
        if (!strcmp(key, "panel_alpha_full")) p->box.panel_alpha_full = FVAL;
        if (!strcmp(key, "implode_factor"))   p->box.implode_factor   = FVAL;
    } else if (!strcmp(section, "fragments")) {
        if (!strcmp(key, "count"))              p->fragments.count            = IVAL;
        if (!strcmp(key, "speed_base"))         p->fragments.speed_base       = FVAL;
        if (!strcmp(key, "speed_spread"))       p->fragments.speed_spread     = FVAL;
        if (!strcmp(key, "spawn_delay_step"))   p->fragments.spawn_delay_step = FVAL;
        if (!strcmp(key, "hit_boundary"))       p->fragments.hit_boundary     = FVAL;
    }
#undef FVAL
#undef IVAL
}

int params_load(Params *p, const char *path) {
    params_defaults(p);
    FILE *f = fopen(path, "r");
    if (!f) return 0;
    char line[256], section[64] = "", key[64], value[128];
    while (fgets(line, sizeof(line), f)) {
        char *s = line;
        while (*s == ' ' || *s == '\t') s++;
        if (*s == '#' || *s == ';' || *s == '\0' || *s == '\n') continue;
        if (*s == '[') {
            char *end = strchr(s+1, ']');
            if (end) { *end = '\0'; strncpy(section, s+1, sizeof(section)-1); }
            continue;
        }
        char *eq = strchr(s, '=');
        if (!eq) continue;
        *eq = '\0';
        char *k = s, *v = eq+1;
        while (*k==' '||*k=='\t') k++;
        char *ke = k+strlen(k)-1; while(ke>k&&(*ke==' '||*ke=='\t')) *ke--='\0';
        while (*v==' '||*v=='\t') v++;
        char *ve = v+strlen(v)-1; while(ve>v&&(*ve=='\n'||*ve=='\r'||*ve==' '||*ve=='"')) *ve--='\0';
        if (*v=='"') v++;
        strncpy(key, k, sizeof(key)-1);
        strncpy(value, v, sizeof(value)-1);
        apply_kv(p, section, key, value);
    }
    fclose(f);
    return 1;
}
