// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > lights > room_light_colour_f2.c */
/* The light that colours File 2's rooms. */

#include "common.h"
#include "room_light_colour_f2.h"

/* The number itself; it goes second in a sum then.
   File 2 only. */
static inline s32 Identity_S32(s32 v) {
    return v;
}

/* Runs the curves of a light and, while its bit is set, gives the room its colours; black otherwise.
   Room_StartColourEffects hands it on to be run.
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
                    Effect_StepKeyedChannel(p, d, e->c, e->b, e->a);
                }
            }
            break;
        }
        break;
    }
    if (D_003B31F0[0] & (1 << p->slot)) {
        D_003134A0[0] = (s32)(255.0f * (p->col[0] * p->bright));
        D_003134A0[1] = (s32)(255.0f * (p->col[1] * p->bright));
        D_003134A0[2] = (s32)(255.0f * (p->col[2] * p->bright));
        D_003134A0[3] = (s32)(255.0f * (p->col[3] * p->bright));
        D_003134AC[0] = (s32)(255.0f * (p->col[0] * p->bright));
        D_003134AC[1] = (s32)(255.0f * (p->col[1] * p->bright));
        D_003134AC[2] = (s32)(255.0f * (p->col[2] * p->bright));
        D_003134AC[3] = (s32)(255.0f * (p->col[3] * p->bright));
        D_003134C0[0] = p->col[0] * p->bright;
        D_003134C0[1] = p->col[1] * p->bright;
        D_003134C0[2] = p->col[2] * p->bright;
        D_003134B4[0] = p->col[0] * p->shine;
        D_003134B4[1] = p->col[1] * p->shine;
        D_003134B4[2] = p->col[2] * p->shine;
    } else {
        D_003134A0[0] = 0;
        D_003134A0[1] = 0;
        D_003134A0[2] = 0;
        D_003134A0[3] = 0;
        D_003134AC[0] = 0;
        D_003134AC[1] = 0;
        D_003134AC[2] = 0;
        D_003134AC[3] = 0;
        D_003134C0[0] = 0.0f;
        D_003134C0[1] = 0.0f;
        D_003134C0[2] = 0.0f;
        D_003134B4[0] = 0.0f;
        D_003134B4[1] = 0.0f;
        D_003134B4[2] = 0.0f;
    }
}
