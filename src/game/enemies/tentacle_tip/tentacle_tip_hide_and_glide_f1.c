/* FILE 1 ONLY | game > enemies > tentacle tip > tentacle_tip_hide_and_glide_f1.c */
/* The tentacle tip (enemy type 55), File 1: hiding it at one point of a scenario, and gliding to a pose another
   player's machine sent.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "savedtarget.h"
#include "options.h"
#include "job.h"
#include "prompt_wait_step.h"
#include "enemy_ai.h"
#include "giant_spider_f1_decls.h"
#include "enums/scenario.h"

void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
void Variant_KeepOrPickMotion(Thing *t, s32 id, f32 blend);
void TentacleTip_StartActionSavingOld(Thing *t, s32 a, s32 b);

/* Hides the tentacle tip when, in The Hive (scenario 28), room 33 (0x21), the room's camera number 6 is the one in use
   (rooms are shown from fixed cameras; this is one view of that room).

   Runs every frame, from TentacleTip_Update; you see the tip vanish when the view changes to that camera. In: t, the
   tentacle tip. Out: nothing; it is not drawn, its hidden step is noted as 11 (step 10 written plus one, in it and in
   its enemy set's record), the other players are told (message 0x32: its hidden step), and it goes to action 5,
   step 10. Nothing happens if it is hidden already.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void TentacleTip_HideInScenario1C(Thing *t) {
    if (t->visible != 0) {
        if (t->act[0] == 5 && t->act[1] == 0xA) { /* already in action 5, step 10 */
            return;
        }
        if (gOptions.scenario == SCENARIO_THE_HIVE && gOptions.room == 0x21 && gRoomCamerasCurrent[0] == 6) {
            t->visible = 0; /* not drawn */
            /* its own note of the hidden step (unkC2B, the byte at 0xC2B in File 1, 0xC48 in File 2): 11 */
            FIELD(t, u8, VER(0xC2B, 0xC48)) = 0xB;
            gEnemySets[t->set].hiddenStep = 0xB;
            Enemy_SendChangedMessage(t, 0x32);
            TentacleTip_StartActionSavingOld(t, 5, 0xA);
        }
    }
}

/* Move, step 9: the tentacle tip glides to the place and heading another player's machine sent.

    What the player sees: online, over 20 frames (two thirds of a second) it slides to where the other machine says it
   is, crawling (animation 1, or 2 from more than 200 game units away).
   Runs every frame while it is in action 1, step 9.
   In: t, the tentacle tip. Out: nothing; at the end it is exactly at the sent place, in the action, step and timers
   sent with it.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void TentacleTip_GlideToSentPose(Thing *t) {

    t->moveFlags = 5; /* walls do not stop it and nothing can hit it */
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        /* Piece 0: cut the whole move and turn into 20 equal parts, and start walking. */
        t->slideTime = 0x14; /* 20 frames */
        t->slideStep[0] /= t->slideTime;
        t->slideStep[1] /= t->slideTime;
        t->slideStep[2] /= t->slideTime;
        t->slideTurn /= t->slideTime;
        if (t->slideRun != 0) {
            Variant_KeepOrPickMotion(t, 2, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        } else {
            Variant_KeepOrPickMotion(t, 1, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 1:
        /* Piece 1: one part of the move and turn each frame; after the last, snap to the sent place and take up the
           sent action. */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        Vec3_Add(t->pos, t->slideStep, t->pos);
        t->rot[1] = t->rot[1] + t->slideTurn;
        if (--t->slideTime <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)t->slideEnd;
            t->rot[1] = t->slideHeading;
            t->act[0] = t->slideAct[0];
            t->act[1] = t->slideAct[1];
            t->act[2] = t->slideAct[2];
            t->act[3] = t->slideAct[3];
            t->timer0 = t->slideTimer0;
            t->timer1 = t->slideTimer1;
        }
        break;
    }
}
