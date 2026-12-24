// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > player > held_at_bone.c */
/* A character held at a bone of the enemy that caught it (action 5, step 4). */

#include "grabbed.h"
#include "held_at_bone.h"
#include "enums/actor_type.h"

/* Action 5, step 4: the character is drawn under bone HOLD_BONE of the enemy over a few frames, blending in by how far
   it was, and hurt there; when the enemy says so or is hurt it is let go, gets up, or lies down and dies.
   Both games. */
void Char_HeldAtBone(DrawObjFull *o) {
    Vec3 to;
    Vec3 dir;
    Enemy *by = NULL;
    DrawObjFull *who;
    f32 near;
    u8 step = o->act[2];

    o->moveFlags |= VER(0xC, 8);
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
        if (!Enemy_HasActionTwoFlag(by) && o->act[2] < 5) {
            o->act[2] = 5;
        }
        if (o->grabSignal == GRAB_ENEMY_HURT && o->act[2] == 4 &&
            !(o->motionTracks[0].frame < o->motionTracks[0].unk8)) {
            o->act[2] = 5;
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
        who->grabKind = 5;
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
        dir.x = by->pos[0] - o->pos[0];
        dir.y = by->pos[1] - o->pos[1];
        dir.z = by->pos[2] - o->pos[2];
        ((f32 *)&dir)[1] = 0.0f;   /* match: through the array: keeps the vector in place */
        near = flAbs(flvecCalcLength((f32 *)&dir)) / 150.0f;
        near = near > 1.0f ? 1.0f : near;
        flvecNormalize((f32 *)&dir);
        Char_BlendTwoMotions(o, &gHeldAtBoneMotions[(u8)o->motionGroup * 4],
                             &gHeldAtBoneMotions[(u8)o->motionGroup * 4 + 1], 1.0f - near);
        to.x = ACTOR_BONES(by)[HOLD_BONE]->world[3][0];
        to.z = ACTOR_BONES(by)[HOLD_BONE]->world[3][2];
        to.y = o->pos[1];
        interpolate_position_smooth(o->pos, o->pos, (f32 *)&to, 1.0f, 2.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    case 3:
        o->act[2]++;
        advance_four_tracks_then_blend(o, 1.0f, o->motionTracks[0].weight);
        to.x = ACTOR_BONES(by)[HOLD_BONE]->world[3][0];
        to.z = ACTOR_BONES(by)[HOLD_BONE]->world[3][2];
        to.y = o->pos[1];
        interpolate_position_smooth(o->pos, o->pos, (f32 *)&to, 1.0f, 2.0f);
        Char_TakeHitByKind(o, 0x10);
#ifdef VERSION_F2
        request_class0_actor_sound(o, 24);
#endif
        break;
    case 4:
        if ((u8)advance_four_tracks_then_blend(o, 1.0f, o->motionTracks[0].weight) == 2) {
            Char_TakeHitByKind(o, 0x11);
#ifdef VERSION_F2
            request_class0_actor_sound(o, 24);
#endif
        }
        o->pos[0] = ACTOR_BONES(by)[HOLD_BONE]->world[3][0];
        o->pos[2] = ACTOR_BONES(by)[HOLD_BONE]->world[3][2];
        if (o->grabSignal == GRAB_KILL) {
            o->grabSignal = 0;
            o->act[2]++;
        }
        break;
    case 5:
        by->grabAnswer = GRAB_ESCAPED;
        or_primary_motion_track_flags_82(o);
        o->act[2]++;
        Char_StartMotionRef(o, 0.0f, 10.0f, &gHeldAtBoneMotions[(u8)o->motionGroup * 4 + 2]);
        break;
    case 6:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 8;
            return;
        }
        if (o->hp > 1 && IS_AT_RISING_FRAME(o)) {
            o->act[2]++;
            or_primary_motion_track_flags_82(o);
            Char_StartMotionRef(o, 0.0f, 10.0f, &gHeldAtBoneMotions[(u8)o->motionGroup * 4 + 3]);
        }
        return;
    case 7:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 8:
        o->act[2]++;
        set_head_node_height_by_mode(o, 0);
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, 0x1043, 0.0f, 10.0f);
        break;
    case 9:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->status &= VER(~0x40000, ~0x100000);
            if (o->type == ACTOR_TYPE_NPC) {
                Char_DropHeldItems(o, 0);
                o->motionKind = 0xA0;
                o->act[0] = 4;
                o->act[1] = 0;
                o->act[2] = 10;
                o->act[3] = 0;
                Char_SaveStart(o);
                Char_SendUpdate(o, 1);
            } else {
                Char_PickEndAction(o, 10);
            }
        }
        break;
    case 0xFF:
        o->noHitTimer = gOptions.halfRate ? 30 : 60;
        stand_again(o, 10.0f);
        break;
    }
}
