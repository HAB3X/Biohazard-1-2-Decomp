/* FILE 1 ONLY | game > rooms > lights > color_prog_tick_global_f1.c */
/* The coloured lights of a room, in File 1. File 2's copy is room_light_colour_f2.c. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "scene.h"
#include "color_prog_tick_global_f1_decls.h"

/* match: gives the number itself, so it goes second in a sum; a plain i swaps the two operands of one addition.
   Games: File 1 only.
   Versions: Japanese. */
static inline s32 Identity_S32(s32 v) {
    return v;
}

#pragma push
#pragma optimization_level 4 /* match: at the file's own level, four instructions differ */
/* Runs one of the room's coloured lights for a frame: steps the colour curves of its active group and, while its bit of
   the light mask (D_003AEF70) is set, gives the scene its colour times its two strengths (bright, shine). While the
   bit is clear, it takes the colour off the scene again (all zeros).
   Room_StartColourEffects hands it on to be run each frame.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void ColorProg_TickGlobal(Obj250L *p0) {
    RoomLightFx *p = (RoomLightFx *)p0;
    s32 i;
    RoomLightRun *d = p->def;
    LightPart *e;

    switch (p->state) {
    case 0:
        p->state++;
        p->visible = 0;
        p->unk1F8 = p->def->unk18;
    case 1:
        switch (p->step) {
        case 0:
            p->step++;
            p->col[3] = 1.0f;
            p->col[0] = 1.0f;
            p->col[1] = 1.0f;
            p->col[2] = 1.0f;
        case 1:
            if (p->group != 0) {
                for (i = 0; i < d->groups[p->group - 1].n; i++) {
                    e = &d->parts[d->groups[p->group - 1].first + Identity_S32(i)];
                    Effect_StepKeyedChannel(p, d, e->channel, e->keyCount, e->firstKey);
                }
            }
            break;
        }
        break;
    }
    if (D_003AEF70[0] & (1 << p->slot)) {
        gSceneLights.offset1[0] = 255.0f * (p->col[0] * p->bright);
        gSceneLights.offset1[1] = 255.0f * (p->col[1] * p->bright);
        gSceneLights.offset1[2] = 255.0f * (p->col[2] * p->bright);
        gSceneLights.offset1[3] = 255.0f * (p->col[3] * p->bright);
        gSceneLights.offset2[0] = 255.0f * (p->col[0] * p->bright);
        gSceneLights.offset2[1] = 255.0f * (p->col[1] * p->bright);
        gSceneLights.offset2[2] = 255.0f * (p->col[2] * p->bright);
        gSceneLights.offset2[3] = 255.0f * (p->col[3] * p->bright);
        gSceneLights.unk310.x = p->col[0] * p->bright;
        gSceneLights.unk310.y = p->col[1] * p->bright;
        gSceneLights.unk310.z = p->col[2] * p->bright;
        gSceneLights.unk304.x = p->col[0] * p->shine;
        gSceneLights.unk304.y = p->col[1] * p->shine;
        gSceneLights.unk304.z = p->col[2] * p->shine;
    } else {
        gSceneLights.offset1[0] = 0;
        gSceneLights.offset1[1] = 0;
        gSceneLights.offset1[2] = 0;
        gSceneLights.offset1[3] = 0;
        gSceneLights.offset2[0] = 0;
        gSceneLights.offset2[1] = 0;
        gSceneLights.offset2[2] = 0;
        gSceneLights.offset2[3] = 0;
        gSceneLights.unk310.x = 0.0f;
        gSceneLights.unk310.y = 0.0f;
        gSceneLights.unk310.z = 0.0f;
        gSceneLights.unk304.x = 0.0f;
        gSceneLights.unk304.y = 0.0f;
        gSceneLights.unk304.z = 0.0f;
    }
}
#pragma pop
