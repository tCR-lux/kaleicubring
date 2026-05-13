#ifndef PARAMS_H
#define PARAMS_H

typedef struct ParamsWindow   { int width, height, target_fps; char title[128]; } ParamsWindow;
typedef struct ParamsAudio    { int sample_rate; } ParamsAudio;
typedef struct ParamsTimeline {
    float intro_cubes, tracker_start, marble_rotate, marble_worm;
    float checker_rotate, checker_worm, box_reveal, explosion, box_implode;
} ParamsTimeline;
typedef struct ParamsVisuals  { float camera_orbit_speed, camera_height_amp, camera_height_freq, camera_radius; } ParamsVisuals;
typedef struct ParamsTunnel   { float marble_spin, checker_spin, worm_amplitude, radial_breath; } ParamsTunnel;
typedef struct ParamsIntro    { int strands, cubes_per_strand; float strand_radius, strand_spread, cube_base_size, cube_pulse_amp; } ParamsIntro;
typedef struct ParamsBox      { float half_size, panel_thickness, panel_alpha_base, panel_alpha_full, implode_factor; } ParamsBox;
typedef struct ParamsFragments{ int count; float speed_base, speed_spread, spawn_delay_step, hit_boundary; } ParamsFragments;

typedef struct Params {
    ParamsWindow    window;
    ParamsAudio     audio;
    ParamsTimeline  timeline;
    ParamsVisuals   visuals;
    ParamsTunnel    tunnel;
    ParamsIntro     intro;
    ParamsBox       box;
    ParamsFragments fragments;
} Params;

int  params_load    (Params *p, const char *path);
void params_defaults(Params *p);
#endif
