// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > lights > room_light_colour_f2.c */
/* The light that colours File 2's rooms. */

#include "common.h"
#include "room_light_colour_f2.h"

/* The number itself. match: it goes second in a sum then; with the plain number the two change places.
   File 2 only. */
static inline s32 Identity_S32(s32 v) {
    return v;
}

/* Colours all of the room's light, so that the room glows or pulses: moves the colour one frame along its program (a
   list of changes over time) and, while the light's bit is set, adds it to the scene's lights; adds black otherwise.
   Runs once a frame for each colour record of the room (Room_StartColourEffects sets it going).
   Name: worked out from what it does.
   Games: File 2 only.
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
        /* fallthrough */
    case 1:
        switch (p->step) {
        case 0:
            p->step++;
            p->col[3] = 1.0f;
            p->col[0] = 1.0f;
            p->col[1] = 1.0f;
            p->col[2] = 1.0f;
            /* fallthrough */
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
        gSceneLights.nearLightOffset.x = p->col[0] * p->bright;
        gSceneLights.nearLightOffset.y = p->col[1] * p->bright;
        gSceneLights.nearLightOffset.z = p->col[2] * p->bright;
        gSceneLights.mainLightOffset.x = p->col[0] * p->shine;
        gSceneLights.mainLightOffset.y = p->col[1] * p->shine;
        gSceneLights.mainLightOffset.z = p->col[2] * p->shine;
    } else {
        gSceneLights.offset1[0] = 0;
        gSceneLights.offset1[1] = 0;
        gSceneLights.offset1[2] = 0;
        gSceneLights.offset1[3] = 0;
        gSceneLights.offset2[0] = 0;
        gSceneLights.offset2[1] = 0;
        gSceneLights.offset2[2] = 0;
        gSceneLights.offset2[3] = 0;
        gSceneLights.nearLightOffset.x = 0.0f;
        gSceneLights.nearLightOffset.y = 0.0f;
        gSceneLights.nearLightOffset.z = 0.0f;
        gSceneLights.mainLightOffset.x = 0.0f;
        gSceneLights.mainLightOffset.y = 0.0f;
        gSceneLights.mainLightOffset.z = 0.0f;
    }
}
