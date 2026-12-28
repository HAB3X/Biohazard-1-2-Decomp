// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 1 ONLY | game > enemies > common update > char_step_paired_grab_f1.c */
/* A character held by the enemy it faces, in File 1 (File 2's is in held_by_enemy_steps_f2.c). */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "object.h"
#include "thing.h"
#include "enemy.h"
#include "gamedecl.h"
#include "grabbed.h"
#include "char_action_steps.h"
#include "char_step_paired_grab_f1_decls.h"
#include "enums/actor_type.h"


/* Being held (action 5), step 2: the character stands turned to the enemy that holds it. Runs once a frame while it is
   held this way. The two tell each other how it goes with a signal byte (GRAB_*). The parts, in act[2]:
   - 0: find the enemy and tie the two together; no enemy, or a change of motion from outside: stand again;
   - 1: turn to the enemy until it says it is there (GRAB_READY), then start the first motion;
   - 2, 3: play it, then start the held motion;
   - 4, 5: hurt once (hit 8), then hurt again each time the motion ends (hit 9), until the enemy ends it (GRAB_KILL);
   - 10, 11: tell the enemy it got away and play the last motion;
   - 255: stand again, safe from hits for one second.
   It also ends when the enemy leaves its grab, is hurt, or turns to another player.
   Name: a guess from what it does, not checked.
   Games: File 1 only.
   Versions: Japanese. */
void Char_HeldFacingEnemy(DrawObjFull *o) {
    Enemy *by = NULL;
    u8 step = o->act[2];

    o->moveFlags |= 4 | 8; /* cannot be hit; its motion's move is not scaled */
    o->noHitTimer = NO_HIT_FOREVER;
    if (Char_TakeMotionChange(o)) {
        stand_again(o, 10.0f);
        return;
    }
    if (o->act[2] != 0) {
        by = &gEnemyPool[gEnemySets[o->grabPartner].obj];
        /* match: by is a place in the pool and never NULL, so this test does nothing; without it the code is 5
           instructions shorter. */
        if (by == NULL) {
            o->act[2] = 0xFF;
        }
        if (!Enemy_HasActionTwoFlag(by) || o->grabSignal == GRAB_ENEMY_HURT) {
            if (o->act[2] != 11) {
                o->act[2] = 0xFF;
            }
        }
        if (o->type == ACTOR_TYPE_PLAYER) {
            if (by->targetIndex != o->kind) {
                o->act[2] = 0xFF;
            }
        }
    }
    if (o->act[2] != step) {
        Char_SendUpdate(o, 1);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0xB0;
        o->startingMotion = 1;
        Char_SaveStart(o);
        o->grabTimer = 0;
        o->grabSignal = 0;
        o->grabSubFlag = 0;
        by = (Enemy *)Char_Get(o->hitterType, o->hitterIndex);
        if (by == NULL) {
            stand_again(o, 10.0f);
            return;
        }
        o->holder = (DrawObjFull *)by;
        o->grabPartner = by->set;
        by->grabHeld = 1;
        by->grabAnswer = GRAB_CAUGHT;
        by->foundIndex = o->kind;
        by->found = o;
        by->carryMove[0] = 0.0f;
        by->carryMove[1] = 0.0f;
        by->carryMove[2] = 0.0f;
        o->act[3] = Char_IsInFrontOf(o, by, 0) != 0;
        o->rot[1] = Geom_HeadingTo(o->pos, by->pos);
        by->hitWhere = o->act[3];
        by->grabKind = 2;
        o->timer0 = gOptions.halfRate ? 30 : 60;
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, 0x2051, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    case 1:
        o->rot[1] = Geom_HeadingTo(o->pos, by->pos);
        if (o->grabSignal == GRAB_READY) {
            o->act[2]++;
            o->grabSignal = 0;
            Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD340[(u8)o->motionGroup * 5]);
            Actor_SetTrackRestartMarks(o);
        } else {
            Actor_AdvanceMotionTracks(o, 1.0f);
            o->rootMove[0] = 0.0f;
            o->rootMove[1] = 0.0f;
            o->rootMove[2] = 0.0f;
        }
        break;
    case 2:
        o->rot[1] = Geom_HeadingTo(o->pos, by->pos);
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[2]++;
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD340[(u8)o->motionGroup * 5 + 1]);
        Actor_SetTrackRestartMarks(o);
        break;
    case 4:
        o->act[2]++;
        Char_TakeHitByKind(o, 8);
        Actor_AdvanceMotionTracks(o, 1.0f);
        break;
    case 5:
        if (o->grabSignal == GRAB_KILL) {
            o->grabSignal = 0;
            o->act[2] = 10;
        }
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 9);
        }
        break;
    case 10:
        o->act[2]++;
        by->grabAnswer = GRAB_ESCAPED;
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD340[(u8)o->motionGroup * 5 + 3]);
        break;
    case 11:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->noHitTimer = gOptions.halfRate ? 30 : 60;
        stand_again(o, 15.0f);
        return;
    }
    if (by != NULL) {
        /* The enemy is moved along with the character.
           match: the return at the very end is the original's; without it the code is 15 instructions shorter. */
        *(Vec3 *)by->carryMove = *(Vec3 *)o->lastMove;
        return;
    }
}
