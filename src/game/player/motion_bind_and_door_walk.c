/* BOTH GAMES | game > player > motion_bind_and_door_walk.c */
/* Binding a whole-model motion, testing a pick-up target, walking through a door and sending the own state. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "camera.h"
#include "ctrl.h"
#include "message.h"
#include "map_state.h"
#include "enemy.h"
#include "job.h"
#include "savedtarget.h"
#include "motion_bind_and_door_walk_decls.h"
#include "enums/actor_type.h"

#ifdef VERSION_F2
/* Walks to a spot, plays a motion, turns a quarter turn with the next one and goes on to step 0xCD (steps 0xCE and
   0xCF turn opposite ways). File 2 sets status bit 0x2000 instead, and blends the first motion in from 16 frames
   back for character type 2 and 8 for the others.
   File 2 only. */
void Char_AlignToSavedGoalF2(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->status |= VER(0x800000, 0x2000);
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x27;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        o->motionKind = 0x27;
        o->motionSpeed = 1.0f;
        or_primary_motion_track_flags_82(o);
#ifdef VERSION_F2
        /* File 2 blends in from 16 frames back for character type 2 (byte 0xBB2), 8 for the others */
        Char_StartMotionRef(o, 0.0f, *((u8 *)o + 0xBB2) == 2 ? -16.0f : -8.0f, (MotRef *)(D_006D57D0
            + (o->act[1] == 0xCE ? 1 : 2) * 8));
#else
        Char_StartMotionRef(o, 0.0f, 10.0f, (MotRef *)(D_006D57D0 + (o->act[1] == 0xCE ? 1 : 2) * 8));
#endif
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed)) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        o->unk92 += (s16)(o->act[1] == 0xCE ? 0x4000 : 0xC000);
        Char_StartMotionRef(o, 0.0f, 0.0f, (MotRef *)(D_006D57D0 + (o->act[1] == 0xCE ? 3 : 4) * 8));
        Actor_SetTrackRestartMarks(o);
        break;
    case 4:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) == 1) {
            o->act[2]++;
        }
        break;
    case 5:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) == 1) {
            o->act[2] = 0xFF;
            or_primary_motion_track_flags_82(o);
        }
        break;
    case 0xFF:
        o->act[0] = 1;
        o->act[1] = 0xCD;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}
#endif

#ifdef VERSION_F2
/* Sets the owner's matrix from six curves at a time (translation x y z, then rotation x y z); returns 1 once a curve
   has run out of keys.
   Both games; File 2 returns 1 when there is no owner.
   File 2 only. */
u8 Curve_SetOwnerMatrixF2(CurveMatrixOwner *owner, CurveRef *curves, f32 time) {
    f32 v[6];
    s32 i;
    CurveRef *c;
    s32 frame;
    s32 end;

    end = 0;
#ifdef VERSION_F2
    if (owner == NULL) {   /* File 2 also checks for no owner */
        return 1;
    }
#endif
    flmatInit(owner->matrix);
    frame = time;
    for (i = 0; i < 6; i++) {
        v[i] = 0.0f;
        c = &curves[i];
        if (c->keys != NULL && c->count != 0) {
            v[i] = interpolate_key_pairs_and_mark_end((KeyPair *)c->keys, frame, c->count, &end);
        }
    }
    flmatSetXYZ33(owner->matrix, v[3], v[4], v[5]);
    flmatSetTrans(owner->matrix, v[0], v[1], v[2]);
    return end;
}
#endif

/* Action 0x42 or 0x65 at a door (motion kind 7): walks to the door spot (0x65 by the third way), then walks on through
   it for the door's walk-on distance, 0x42 first playing motion 0x2020 and walking in 0x2021. At a door it then fades
   out and changes rooms; elsewhere it goes on to action 0x7E.
   File 2 starts the action 0x42 walk with a blend of -16 or -8, by the byte at 0xBB2, and uses its own
   status bit.
   Both games. */
void Char_WalkThroughDoorForActions42And65(DrawObjFull *o) {
    o->moveFlags |= 0x1D;
    o->flags |= 0x10000;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        if (o->atDoor && o->type == ACTOR_TYPE_PLAYER) {
            announce_own_player_left_room(o->kind);
        }
        o->status |= VER(0x10000, 0x2000000);
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        switch (o->act[1]) {
        case 0x42:
            o->motionKind = 0xA;
            break;
        case 0x65:
            o->motionKind = 7;
            break;
        }
        switch (o->act[1]) {
        case 0x42:
            Char_StepToDoorSpot(o, 0);
            break;
        case 0x65:
            Char_StepToDoorSpot(o, 2);
            break;
        }
        o->motionKind = 7;
        break;
    default:
    case 1:
        switch (o->act[1]) {
        case 0x42:
            if (Char_StepToDoorSpot(o, 0)) {
                o->act[2] = 2;
            }
            break;
        case 0x65:
            if (Char_StepToDoorSpot(o, 2)) {
                o->act[2] = 2;
            }
            break;
        }
        break;
    case 2:
        o->motionKind = 7;
        o->moveSum[0] = 0.0f;
        o->moveSum[1] = 0.0f;
        o->moveSum[2] = 0.0f;
        o->motionSpeed = 1.0f;
        switch (o->act[1]) {
        case 0x42:
            o->act[2]++;
            Char_StartMotion(o, 0x2020, 0.0f, VER(3.0f, *((u8 *)o + 0xBB2) == 2 ? -16.0f : -8.0f));
            break;
        case 0x65:
            o->act[2] = 5;
            o->timer0 = 0;
            o->moveSum[2] = o->walkOn;
            break;
        }
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            o->act[2]++;
        }
        break;
    case 4:
        o->act[2]++;
        o->timer0 = 0;
        o->moveSum[2] = o->walkOn;
        o->motionSpeed = 1.0f;
        Char_StartMotion(o, 0x2021, 0.0f, 3.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    case 5:
        if (o->type == ACTOR_TYPE_PLAYER && o->atDoor && !((f32)o->timer0++ < D_006E78FC[o->doorAction * 4])) {
            o->act[2]++;
            Char_SetStopStatus(o);
        }
    case 6:
        Actor_AdvanceMotionTracks(o, o->motionSpeed);
        o->moveSum[2] -= o->rootMove[2];
        if (o->moveSum[2] <= 0.0f) {
            if (!o->atDoor) {
                o->status &= ~VER(0x10000, 0x2000000);
                o->act[0] = 1;
                o->act[1] = 0x7E;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
            } else {
                o->act[2] = 7;
                Char_StartColorFade(o, 0xFF, gOptions.halfRate ? 15 : 30);
            }
        }
        break;
    case 7:
        if (o->type == ACTOR_TYPE_NPC) {
            o->motionKind = 0;
            o->actionFlags &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            Actor_SetTrackRestartMarks(o);
        } else if (o->fadeTime == 0) {
            Npc_TakePartnerThroughDoor(o);
        }
        break;
    }
}

#ifdef VERSION_F1
/* Online, our own player tells the others its state: kind 1 its action, place, facing, health, status and the
   rest of what they show (clearing status bit 0x8000000 first), kind 7 what it did with items this frame. Kind 0 and
   other characters send nothing.
   File 1 only. */
void Char_SendOwnUpdate(DrawObjFull *o, u8 kind) {
    struct {
        u8 kind;
        u8 len;
        u8 unk2;
        u8 unk3;
        u8 data[60];
    } m;
    s32 pri = 4;

    if (!is_session_submode_1_or_2()) {
        return;
    }
    switch (o->type) {
    case ACTOR_TYPE_PLAYER:
        if (o->kind != gGame.playerNo) {
            return;
        }
        break;
    default:
        return;
    }
    m.unk3 = 0;
    m.unk2 = 0;
    switch (kind) {
    case 0:
        return;
    case 1:
        pri = 4;
        o->status &= ~0x8000000;
        m.kind = kind;
        m.len = 0x2C;
        m.data[0] = o->act[0];
        m.data[1] = o->act[1];
        m.data[2] = o->act[2];
        m.data[3] = o->act[3];
        m.data[0x20] = o->room;
        *(f32 *)&m.data[4] = o->pos[0];
        *(f32 *)&m.data[8] = o->pos[1];
        *(f32 *)&m.data[0xC] = o->pos[2];
        *(s16 *)&m.data[0x10] = o->unk92;
        *(s16 *)&m.data[0x12] = o->hp;
        *(s32 *)&m.data[0x14] = o->status;
        m.data[0x18] = o->handItem;
        m.data[0x19] = o->useItem;
        m.data[0x1A] = o->unk_C80;
        m.data[0x1B] = o->unkCB0;
        *(s16 *)&m.data[0x1C] = o->aimPitch;
        *(s16 *)&m.data[0x1E] = o->aimPitchAdd;
        m.data[0x21] = o->unkCDC;
        m.data[0x23] = Player_GetVirusBandLocal();
        m.data[0x24] = o->unk_CAA;
        m.data[0x25] = o->unkCAB;
        if (o->flags & 0x20000000) {
            m.data[0x26] = 1;
        } else {
            m.data[0x26] = 0;
        }
        break;
    case 7:
        m.kind = kind;
        m.len = 0xC;
        pri = 4;
        *(u16 *)&m.data[0] = o->itemEvents;
        m.data[2] = o->itemA;
        m.data[3] = o->itemB;
        m.data[4] = o->itemHolder;
        m.data[5] = o->unkDA5;
        m.data[6] = o->useItem;
        break;
    }
    Session_SendMessage(o->kind + 1, (u8 *)&m, 0, pri);
}
#endif
