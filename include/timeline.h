#ifndef TIMELINE_H
#define TIMELINE_H
#include "params.h"

typedef enum TimelinePhase {
    TL_INTRO_CUBES = 0, TL_TRACKER_START,
    TL_MARBLE_ROTATE,   TL_MARBLE_WORM,
    TL_CHECKER_ROTATE,  TL_CHECKER_WORM,
    TL_BOX_REVEAL,      TL_EXPLOSION,
    TL_BOX_IMPLODE,     TL_COUNT
} TimelinePhase;

typedef struct Timeline {
    float starts[TL_COUNT];
    float durations[TL_COUNT];
    float total;
} Timeline;

void          timeline_build         (Timeline *tl, const ParamsTimeline *p);
float         timeline_phase_start   (const Timeline *tl, TimelinePhase phase);
float         timeline_phase_duration(const Timeline *tl, TimelinePhase phase);
TimelinePhase timeline_phase_at      (const Timeline *tl, float t);
const char   *timeline_phase_name    (TimelinePhase phase);
#endif
