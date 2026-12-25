/* FILE 2 ONLY | game > enemies > thanatos > thanatos_strike_step_f2.c */
/* Thanatos, File 2: its strikes.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   The game runs at 30 frames a second, so a timer of 30 lasts one second. Where the code divides a number by
   gFrameStep (2 in play), that number is in sixtieths of a second (0x12C, 300, is 5 seconds). Distances are game
   units.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "options.h"
#include "gamedecl.h"
#include "thanatos_strike_step_f2_decls.h"

/* Action 2, steps 0, 1 and 3: Thanatos strikes at its target.

   What the player sees: Thanatos swings at the character with the blow for this step. If the character is not in front
   of it when the blow starts, it turns toward them first; late in the blow it may turn after a character who has
   stepped out of the way.
    Runs every frame while Thanatos is in action 2, step 0, 1 or 3 (File 2's attack table D_0074C890).
   In: t, Thanatos. Out: nothing; at the animation's 0x40 event mark (where it may end) it chooses what to do next.

   The pieces, by the number in act[2]: 0xFF and 0 start the blow (0xFF also tells the other players, message 0x3C); 1
   plays it and watches for the target leaving its view; 2 plays it to the mark. Beside them act[3] handles the late
    turn: 0 waits for the step's frame (D_0023B2A8); then, with the target out of view, 1 turns after it at the step's
   rate (D_0023B2B8) only while the blow can land (Thanatos_IsInStrikeFrames), until the target is inside the step's
   view (D_0023B2B0); with the target in view it stops looking (act[3] 99, a value no case handles).
   As the blow starts it sets its reach going (as File 1's Thanatos_StrikeStep): the ramp Thanatos_StepRampValue moves,
   so the collision sphere reaches out with the blow. Its motions come from D_0024A2C8 and the reach (a limit, kept in
   postureQuat.v[2] at 0xC94, and a step a frame, unkC68) from D_0024A2D0, by step.
   How the games differ: File 1's piece 1 moves on when the target is IN view; this one when it is out of view.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Thanatos_StrikeStepF2(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 1;
        Thanatos_SetMotion(t, D_0024A2C8[t->act[1]], 0, 0.0f, 10.0f);
        Actor_ClearTrackRestartMarks((Actor *)t);
        /* The target is outside its view, 0x1554 wide (30 degrees: 15 either side of straight ahead): turn toward
           it at 0xB6 a frame (about 1 degree). */
        if (Enemy_IsInView((Actor *)t, ((Thing *)gThanatosTarget)->pos, 0x1554) == 0) {
            Thanatos_SetTurnToPoint(t, (Vec3 *)((Thing *)gThanatosTarget)->pos, 0xB6);
        }
        /* The reach of this blow: the ramp on (unkC80 and unkC81), its limit and its step from the table, by step. */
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
        /* The target left its view: on to piece 2. */
        if (Enemy_IsInView((Actor *)t, ((Thing *)gThanatosTarget)->pos, 0x1554) == 0) {
            t->act[2] = 2;
            t->timer0 = -1;
        }
        /* No "break": piece 2 follows at once. */
    case 2:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (((MotionTrack *)&t->layers[0])->event & 0x40) {
            Thanatos_ChooseNext(t);
        }
        break;
    }
    /* The late turn, beside the pieces above. */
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
