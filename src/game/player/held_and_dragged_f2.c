// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > held_and_dragged_f2.c */
/* A character pulled in front of the enemy that caught it (action 5, step 13). */

#include "grabbed.h"
#include "held_and_dragged_f2.h"
#include "enums/actor_type.h"
#include "held_and_dragged_f2_names.h"

/* Action 5, step 13: the character is drawn to a spot in front of the enemy and turned round to face it, hurt there
   again and again, and when the enemy finishes with it either gets up or dies where it is.
   File 2 only. */
void Char_HeldAndDragged(DrawObjFull *o) {
    Vec3 spot;
    Vec3 to;
    Enemy *by = NULL;
    DrawObjFull *who;
    u8 step = o->act[2];

    o->moveFlags |= 0x19;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        stand_again(o, 10.0f);
        return;
    }
    if (o->act[2] != 0) {
        by = &gEnemyPool[gEnemySets[o->grabPartner].obj];
        if (by == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->act[2] < 5) {
            if (o->type == ACTOR_TYPE_PLAYER) {
                if (by->targetIndex != o->kind) {
                    o->act[2] = 0xFF;
                }
            }
            if (!Enemy_HasActionTwoFlag(by) || o->grabSignal == GRAB_ENEMY_HURT) {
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
        o->unk_D10 = 1;
        Char_SaveStart(o);
        o->grabTimer = 0;
        o->grabSignal = 0;
        o->unkB9D[2] = 0;
        who = Char_Get(o->hitterType, o->hitterIndex);
        if (who == NULL) {
            stand_again(o, 10.0f);
            return;
        }
        o->unkB24 = who;
        o->grabPartner = who->character;
        who->grabHeld = 1;
        who->grabSignal = GRAB_CAUGHT;
        who->grabPartner = o->kind;
        who->unkB24 = o;
        who->grabKind = 17;
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        break;
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        o->timer1 = 0;
        o->timer2 = 0;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, &gHeldAndDraggedMotions[(u8)o->motionGroup * 3]);
        spot = gHeldAndDraggedSpot;
        flvecApplyMat33_2(&spot, by->mtx);
        spot.x += by->mtx[12];
        spot.y += by->mtx[13];
        spot.z += by->mtx[14];
        *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
        *(Vec3 *)o->moveStart = spot;
        o->timer2 = 8;
        interpolate_position_smooth(o->pos, o->moveSum, o->moveStart, 8 - o->timer2, 8.0f);
        if (o->timer2 != 0) {
            o->timer2--;
        }
        Actor_SetTrackRestartMarks(o);
        break;
    case 3:
        interpolate_position_smooth(o->pos, o->moveSum, o->moveStart, 8 - o->timer2, 8.0f);
        if (o->timer2 != 0) {
            o->timer2--;
        }
        if (o->timer1 != 0) {
            o->timer1--;
            o->rot[1] += o->easeHeading;
        } else if (Motion_PassesFrame(o, 0, 0.0f, 1.0f)) {
            o->timer1 = gOptions.halfRate ? 5 : 10;
            o->easeHeading = (s16)((u16)(by->rot[1] + 0x8000) - (u16)o->rot[1]) / o->timer1;
        }
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 0x1E);
            o->act[2]++;
        }
        break;
    case 4:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 0x1F);
        }
        if (o->grabSignal == GRAB_KILL) {
            o->grabSignal = 0;
            if (o->hp > 1) {
                o->act[2] = 5;
            } else {
                o->act[2] = 7;
                o->moveFlags |= 2;
                or_primary_motion_track_flags_82(o);
                Char_StartMotionRef(o, 0.0f, 0.0f, &gHeldAndDraggedMotions[(u8)o->motionGroup * 3 + 1]);
                request_random_actor_sound_variant(o);
                to = gHeldAndDraggedDeathSpot;
                flvecApplyMat33_2(&to, by->mtx);
                o->pos[0] = to.x + by->mtx[12];
                o->pos[1] = to.y + by->mtx[13];
                o->pos[2] = to.z + by->mtx[14];
                o->rot[1] = by->rot[1] + 0x8000;
            }
        }
        break;
    case 5:
        o->act[2]++;
        by->grabAnswer = GRAB_ESCAPED;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &gHeldAndDraggedMotions[(u8)o->motionGroup * 3 + 2]);
        break;
    case 6:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            stand_again(o, 10.0f);
        }
        break;
    case 7:
        o->moveFlags |= 2;
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 8:
        o->moveFlags |= 2;
        o->hp = 0;
        o->status |= 0x140;
        Char_DropHeldItems(o, 0);
        o->motionKind = 0xA0;
        start_step(o, 4, 8);
        o->status |= 0x400000;
        Char_SendUpdate(o, 1);
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        break;
    case 0xFF:
        stand_again(o, 10.0f);
        break;
    }
}

/* Action 5, step 5: the character is drawn to a spot at the side of the enemy that caught it, hurt there again and
   again, and stands up when the enemy lets go.
   match: the last case leaves with a return.
   File 2 only. */
void Char_HeldAtSideOfEnemy(DrawObjFull *o) {
    Vec3 spot;
    Enemy *by = NULL;
    DrawObjFull *who;
    u8 step = o->act[2];

    o->moveFlags |= 8;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        stand_again(o, 10.0f);
        return;
    }
    if (o->act[2] != 0) {
        by = &gEnemyPool[gEnemySets[o->grabPartner].obj];
        if (by == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == ACTOR_TYPE_PLAYER) {
            if (by->targetIndex != o->kind) {
                o->act[2] = 0xFF;
            }
        }
        if (!Enemy_HasActionTwoFlag(by) || o->grabSignal == GRAB_ENEMY_HURT) {
            if (o->act[2] < 5) {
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
        o->unk_D10 = 1;
        Char_SaveStart(o);
        o->grabTimer = 0;
        o->grabSignal = 0;
        o->unkB9D[2] = 0;
        who = Char_Get(o->hitterType, o->hitterIndex);
        if (who == NULL) {
            stand_again(o, 10.0f);
            return;
        }
        o->unkB24 = who;
        o->grabPartner = who->character;
        who->grabHeld = 1;
        who->grabSignal = GRAB_CAUGHT;
        who->grabPartner = o->kind;
        who->unkB24 = o;
        who->grabKind = 6;
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        break;
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        o->timer1 = 0;
        o->timer2 = 0;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_0071E940[(u8)o->motionGroup * 2]);
        spot.x = 170.0f;
        spot.y = 0.0f;
        spot.z = -20.0f;
        flvecApplyMat33_2(&spot, by->mtx);
        ((f32 *)&spot)[0] += by->mtx[12];
        ((f32 *)&spot)[1] += by->mtx[13];
        ((f32 *)&spot)[2] += by->mtx[14];
        *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
        *(Vec3 *)o->moveStart = spot;
        o->timer2 = 8;
        interpolate_position_smooth(o->pos, o->moveSum, o->moveStart, 8 - o->timer2, 8.0f);
        if (o->timer2 != 0) {
            o->timer2--;
        }
        Actor_SetTrackRestartMarks(o);
        break;
    case 3:
        interpolate_position_smooth(o->pos, o->moveSum, o->moveStart, 8 - o->timer2, 8.0f);
        if (o->timer2 != 0) {
            o->timer2--;
        }
        if (o->timer1 != 0) {
            o->timer1--;
            o->rot[1] += o->easeHeading;
        } else if (Motion_PassesFrame(o, 0, 0.0f, 1.0f)) {
            o->timer1 = gOptions.halfRate ? 5 : 10;
            o->easeHeading = (s16)((u16)(by->rot[1] - 0x4000) - (u16)o->rot[1]) / o->timer1;
        }
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 0x18);
            o->act[2]++;
        }
        break;
    case 4:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 0x19);
        }
        if (o->grabSignal == GRAB_KILL) {
            o->grabSignal = 0;
            o->act[2]++;
        }
        break;
    case 5:
        by->grabAnswer = GRAB_ESCAPED;
        or_primary_motion_track_flags_82(o);
        o->act[2]++;
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_0071E940[(u8)o->motionGroup * 2 + 1]);
        break;
    case 6:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->noHitTimer = gOptions.halfRate ? 30 : 60;
        stand_again(o, 10.0f);
        return;
    }
}
