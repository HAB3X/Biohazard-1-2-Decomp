/* FILE 2 ONLY | game > enemies > thanatos > thanatos_strike_step_f2.c */
/* Action 2, steps 0, 1 and 3: strikes at its target with the step's motion (D_0023B2C0), turned toward it first when
   it is out of view, setting its two strike sizes (0xC78, 0xC68) from D_0023B2C8. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "options.h"
#include "gamedecl.h"
#include "thanatos_strike_step_f2_decls.h"

/* Action 2, steps 0, 1 and 3: strikes at its target with the step's motion (D_0024A2C8), turned toward it first when
   it is out of view, setting its two strike sizes (0xC78, 0xC68) from D_0024A2D0. It stops (Thanatos_ChooseNext) on the
   motion's event bit 0x40. Past the step's frame (D_0023B2A8) it turns after a target that has left its view, as
   Thanatos_TurnAndWatchTarget does.
   File 2 clears its motion tracks from step 0xFF too, and in step 1 waits until the target is out of view.
   File 2 only. */
void Thanatos_StrikeStepF2(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 1;
        Thanatos_SetMotion(t, D_0024A2C8[t->act[1]], 0, 0.0f, 10.0f);
        Actor_ClearTrackRestartMarks((Actor *)t);
        if (Enemy_IsInView((Actor *)t, ((Thing *)gThanatosTarget)->pos, 0x1554) == 0) {
            Thanatos_SetTurnToPoint(t, (Vec3 *)((Thing *)gThanatosTarget)->pos, 0xB6);
        }
        t->unkC80 = 1;
        t->unkC81 = 1;
        t->postureQuat.v[2] = D_0024A2D0[t->act[1]][0];
        t->unkC68 = D_0024A2D0[t->act[1]][1];
        t->tellOthers = 0x3C;
        break;
    case 0:
        t->act[2] = 1;
        if (Enemy_IsInView((Actor *)t, ((Thing *)gThanatosTarget)->pos, 0x1554) == 0) {
            Thanatos_SetTurnToPoint(t, (Vec3 *)((Thing *)gThanatosTarget)->pos, 0xB6);
        }
        t->unkC80 = 1;
        t->unkC81 = 1;
        t->postureQuat.v[2] = D_0024A2D0[t->act[1]][0];
        t->unkC68 = D_0024A2D0[t->act[1]][1];
        Thanatos_SetMotion(t, D_0024A2C8[t->act[1]], 0, 0.0f, 10.0f);
        Actor_ClearTrackRestartMarks((Actor *)t);
        break;
    case 1:
        /* File 2 waits until the target is out of view. */
        if (Enemy_IsInView((Actor *)t, ((Thing *)gThanatosTarget)->pos, 0x1554) == 0) {
            t->act[2] = 2;
            t->timer0 = -1;
        }
        /* fall through */
    case 2:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        if (((MotionTrack *)&t->layers[0])->event & 0x40) {
            Thanatos_ChooseNext(t);
        }
        break;
    }
    switch (t->act[3]) {
    case 0:
        if (!(t->layers[0].frame < (f32)D_0023B2A8[t->act[1]])) {
            if (Enemy_IsInView((Actor *)t, ((Thing *)gThanatosTarget)->pos, 0x1554) == 0) {
                t->act[3] = 1;
                Thanatos_SetTurnToPoint(t, (Vec3 *)((Thing *)gThanatosTarget)->pos, D_0023B2B8[t->act[1]]);
            } else {
                t->act[3] = 99;
            }
        }
        break;
    case 1:
        if (Enemy_IsInView((Actor *)t, ((Thing *)gThanatosTarget)->pos, D_0023B2B0[t->act[1]]) != 0) {
            t->act[3]++;
        } else if (Thanatos_IsInStrikeFrames(t) != 0) {
            t->rot[1] += t->turnStep;
        }
        break;
    }
}
