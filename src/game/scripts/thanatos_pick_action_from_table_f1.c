/* FILE 1 ONLY | game > scripts > thanatos_pick_action_from_table_f1.c */
/* One function of File 1: Thanatos_PickActionFromTable. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "script.h"
#include "job.h"
#include "thanatos_pick_action_from_table_f1_decls.h"


/* match: (his file gives no note for these settings) */
#pragma push
#pragma optimization_level 4 /* match: keeps t and far in the original saved registers */
/* Picks the actor's next action from D_007092F0 by whether its target is past 300 units, sets its wait timer, and
   starts motion 4 when entering action 6, step 1 without unkD65.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_PickActionFromTable(Thing *t) {
    u8 far;
    f32 start;

    if (func_006D4380(t) == 0) {
        D_0023C02C = random_number(1) & 0xF;
        far = (t->targetDist <= 300.0f) ^ 1;
        for (D_0023C034 = 0; D_0023C034 < 3; D_0023C034++) {
            t->act[D_0023C034] = D_007092F0[t->unk_4][far][D_0023C02C][D_0023C034];
        }
        t->act[2] = 0xFF;
        t->act[3] = 0;
        if (t->act[0] == 2 && t->act[1] == 3 && t->unk_D50 != 0) {
            t->act[0] = 6;
            t->act[1] = 1;
        }
        t->timer0 = D_007094F0[random_number(1) & 7];
        t->timer0 /= gFrameStep;
        if (t->timer0 == 0) {
            t->unkD6B = 1;
        } else {
            t->unkD6B = 0;
        }
        if ((t->unkD65 = D_007092F0[t->unk_4][far][D_0023C02C][3]) != 0) {
            t->unkD48 = 180 / gFrameStep;
        } else {
            t->unkD48 = 0;
            if (t->act[0] == 6 && t->act[1] == 1) {
                start = (u32)func_006D2B30(t);
                if (start) {
                    or_primary_motion_track_flags_82(t);
                    Enemy_StartMotionForSet(t, 4, 0, start, 10.0f);
                } else {
                    t->act[1] = 0;
                }
            }
        }
        return;
    }
}
#pragma pop
