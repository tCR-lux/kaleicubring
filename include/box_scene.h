#ifndef BOX_SCENE_H
#define BOX_SCENE_H
#include <raylib.h>
#include "fragments.h"
#include "timeline.h"
#include "params.h"

#define PANEL_COUNT 5

typedef struct BoxPanel { Vector3 center, size, normal; Color color; } BoxPanel;

void box_scene_init(BoxPanel *panels, const ParamsBox *p);
void box_scene_draw(const BoxPanel *panels,
                    const FragmentRect *fragments, const ParamsFragments *fp,
                    Camera3D camera,
                    TimelinePhase phase, float phase_t,
                    const Timeline *tl,
                    const ParamsBox *bp,
                    int hit_count);
#endif
