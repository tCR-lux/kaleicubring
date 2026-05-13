#include "timeline.h"

void timeline_build(Timeline *tl, const ParamsTimeline *p) {
    tl->durations[TL_INTRO_CUBES]    = p->intro_cubes;
    tl->durations[TL_TRACKER_START]  = p->tracker_start;
    tl->durations[TL_MARBLE_ROTATE]  = p->marble_rotate;
    tl->durations[TL_MARBLE_WORM]    = p->marble_worm;
    tl->durations[TL_CHECKER_ROTATE] = p->checker_rotate;
    tl->durations[TL_CHECKER_WORM]   = p->checker_worm;
    tl->durations[TL_BOX_REVEAL]     = p->box_reveal;
    tl->durations[TL_EXPLOSION]      = p->explosion;
    tl->durations[TL_BOX_IMPLODE]    = p->box_implode;

    tl->starts[0] = 0.0f;
    for (int i = 1; i < TL_COUNT; i++)
        tl->starts[i] = tl->starts[i-1] + tl->durations[i-1];

    tl->total = 0.0f;
    for (int i = 0; i < TL_COUNT; i++)
        tl->total += tl->durations[i];
}

float timeline_phase_start(const Timeline *tl, TimelinePhase phase) {
    return (phase < TL_COUNT) ? tl->starts[phase] : 0.0f;
}

float timeline_phase_duration(const Timeline *tl, TimelinePhase phase) {
    return (phase < TL_COUNT) ? tl->durations[phase] : 0.0f;
}

TimelinePhase timeline_phase_at(const Timeline *tl, float t) {
    for (int i = TL_COUNT - 1; i >= 0; i--)
        if (t >= tl->starts[i]) return (TimelinePhase)i;
    return TL_INTRO_CUBES;
}

const char *timeline_phase_name(TimelinePhase phase) {
    static const char *names[] = {
        "intro cubes", "tracker start", "marble rotate", "marble worm",
        "checker rotate", "checker worm", "box reveal", "explosion", "box implode"
    };
    return (phase < TL_COUNT) ? names[phase] : "unknown";
}
