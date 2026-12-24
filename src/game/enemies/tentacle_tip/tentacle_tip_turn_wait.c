/* BOTH GAMES | game > enemies > tentacle tip > tentacle_tip_turn_wait.c */
/* GAME.BIN: actor turns and waits, effects and shots an actor makes, room points and the release of the NPC models. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "zone.h"
#include "item.h"
#include "shot.h"
#include "effect.h"
#include "options.h"
#include "thing.h"
#include "alpha_hunter_actions.h"
#include "enemy_update.h"
#include "enemy_ai.h"

s32 TentacleTip_PickTarget(DrawObjFull *o);
void Enemy_StartRandomAction1Step(DrawObjFull *o);
void TentacleTip_ChooseAction(DrawObjFull *o);
void Variant_KeepOrPickMotion(DrawObjFull *o, s32 motion, f32 start);

/* A variant F actor turning on the spot: it starts the left or right turn motion (by act[3]) and turns 364 (2
   degrees) per 60th of a second until its wait runs out, then picks its next state; when it finds a target it reacts
   to that one instead.
   Both games. */
void TentacleTip_TurnInPlace(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        if (o->act[3] != 0) {
            ((Thing *)o)->turnStep = gFrameStep * 0x16C;
            Variant_KeepOrPickMotion(o, 4, 0.0f);
        } else {
            ((Thing *)o)->turnStep = gFrameStep * -0x16C;
            Variant_KeepOrPickMotion(o, 3, 0.0f);
        }
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 1:
        o->unk92 += ((Thing *)o)->turnStep;
        if (--o->timer1 < 0) {
            Enemy_StartRandomAction1Step(o);
        } else if (TentacleTip_PickTarget(o) != 0) {
            TentacleTip_ChooseAction(o);
        }
        Actor_AdvanceMotionTracks(o, gEnemySpeeds[*((u8 *)&o->status + 1)][0]); /* move the animation on by one frame */
        break;
    }
}
