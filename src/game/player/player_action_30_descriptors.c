/* BOTH GAMES | game > player > player_action_30_descriptors.c */
/* Player. */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "item.h"
#include "gamedecl.h"
#include "talkcond.h"
#include "vu0.h"
#include "actor_step.h"
#include "batch_gameplay_step.h"
#include "enemy_update.h"
#include "hurt_terminal_step.h"
#include "caterpillar_init_f1.h"
#include "engine_models_and_animation_decls.h"
#include "player_movement.h"
#include "game_player_decls.h"
#include "player_start_action_steps_decls.h"
#include "player_action_30_descriptors_decls.h"
#include "enums/actor_type.h"

void Char_StartMotionRef(DrawObjFull *o, void *ref, f32 start, f32 blend);

typedef struct {
    u8 kind;            /* 0x00 */
    u8 len;             /* 0x01 */
    u8 unk2;
    u8 unk3;
    u8 data[0x3C];      /* 0x04 */
} CharMsg;

/* An item message to the server (8 bytes). */
typedef struct {
    u8 kind;            /* 1 ask to pick up, 2 give up ... */
    u8 len;
    u8 unk2;
    u8 unk3;
    u8 item;
    u8 who;             /* the player's id */
    u8 req;             /* the request's number */
    s8 dir;             /* the heading's high byte (3, 5) */
} ItemMsg;

/* The message's bytes by their place in the original's stack frame (the message is at 0x50). */
#define M8(off) (*(u8 *)&m.data[(off) - 0x54])

#define M16(off) (*(s16 *)&m.data[(off) - 0x54])
#define M32(off) (*(s32 *)&m.data[(off) - 0x54])
#define MF(off) (*(f32 *)&m.data[(off) - 0x54])

f32 Virus_ToPercent(u32 n);
void Char_SendUpdate(DrawObjFull *o, u8 kind);

/* Plays the motion D_006D5958 of action 0x30, ends the player's job that waits for it and puts the actor back in action
   1, standing (motion 0x2050); a pending motion change puts it back at once.
   File 1 only. */
void Player_InteractionMotionA(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0;
        o->actionFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x30;
        o->unk_D10 = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, D_006D5958, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        InteractionJob_FinishForPlayer(o);
        o->motionKind = 0;
        o->actionFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    }
}

/* As Player_InteractionMotionA, with the motion D_006D5968.
   File 1 only. */
void Player_InteractionMotionB(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0;
        o->actionFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x30;
        o->unk_D10 = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, D_006D5968, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        InteractionJob_FinishForPlayer(o);
        o->motionKind = 0;
        o->actionFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    }
}

/* Plays the motion D_006D5998 of action 0x30 and stays in it.
   File 1 only. */
void hold_action30_descriptor7092c8(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->flags |= 0x40;
    o->flags |= 0x1000000;
    o->castsShadow = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x30;
        o->unk_D10 = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, D_006D5998, 0.0f, 20.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f);
        break;
    }
}

#ifdef VERSION_F2
/* play_ba0_ba4_flagged_action30's copy with its own motion (D_007179A0); it ends in action 1, substate 0xC8.
   File 2 only. */
void f2_func_0055D6D0(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->status |= 0x2000;
    o->flags |= 0x40;
    o->flags |= 0x1000000;
    o->noHitTimer = 0xFF;
    o->castsShadow = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x30;
        o->unk_D10 = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, D_007179A0, 0.0f, 20.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[0] = 1;
        o->act[1] = 0xC8;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}
#endif

#ifdef VERSION_F2
/* Action 0x30 with motion D_007179C0: plays it with all five move flags, status bit 0x2000 and flag 0x40, no shadow and
   no hits, then finishes the player's interaction job (func_00590380) and stands. The same shape as
   play_descriptor_2e1_then_return.
   File 2 only. */
void func_0055DD90(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->status |= 0x2000;
    o->flags |= 0x40;
    o->noHitTimer = 0xFF;
    o->castsShadow = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x30;
        o->unk_D10 = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, D_007179C0, 0.0f, 20.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        func_00590380(o);
        o->motionKind = 0;
        o->actionFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    }
}
#endif

/* Plays the motion D_006D59A0 of action 0x30, then puts the actor in action 1, substate 0xC8.
   Both games. */
void play_ba0_ba4_flagged_action30(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->status |= VER(0x800000, 0x2000);   /* File 2 moved this bit */
    o->flags |= 0x40;
    o->flags |= 0x1000000;
    o->noHitTimer = 0xFF;
    o->castsShadow = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x30;
        o->unk_D10 = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, D_006D59A0, 0.0f, 20.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[0] = 1;
        o->act[1] = VER(0xC8, 0xC5);
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

/* Plays the motion D_006D59A8 of action 0x30 and stays in it.
   File 1 only. */
void hold_action30_descriptor7092d8(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->flags |= 0x40;
    o->flags |= 0x1000000;
    o->castsShadow = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x30;
        o->unk_D10 = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, D_006D59A8, 0.0f, 20.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f);
        break;
    }
}

/* As play_ba0_ba4_flagged_action30, with the motion D_006D59B0 and substate 0xC5.
   File 1 only. */
void play_ba0_ba4_flagged_action30_c5(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->status |= 0x800000;
    o->flags |= 0x40;
    o->flags |= 0x1000000;
    o->noHitTimer = 0xFF;
    o->castsShadow = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x30;
        o->unk_D10 = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, D_006D59B0, 0.0f, 20.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[0] = 1;
        o->act[1] = 0xC5;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

/* Player i's health in four steps: 0 from 75%, 1 from 50%, 2 from 25%, 3 below. */
/* likely: Player_GetHealthLevel (high; a player's health in four steps;
   not applied: another overlay has its own function at this address)
   Both games. */
s32 Player_GetHealthLevel(s32 i) {
    DrawObjFull *p = &gPlayers[i];
    f32 v;

    if (p->maxHp != 0) {
        v = (f32)p->hp / (f32)p->maxHp;
    } else {
        v = 1.0f;
    }
    if (v >= 0.75f) {
        return 0;
    }
    if (v >= 0.5f) {
        return 1;
    }
    if (v >= 0.25f) {
        return 2;
    }
    return 3;
}

/* Player i's virus gauge in four steps: 0 below 50%, 1 below 80%, 2 below 90%, 3.
   Both games. */
s32 Player_GetVirusLevel(s32 i) {
    DrawObjFull *p = &gPlayers[i];
    s32 v = 100.0f * ((f32)(u32)p->virus / (f32)gVirusMax[p->character]);

    if (v >= 90) {
        return 3;
    }
    if (v >= 80) {
        return 2;
    }
    return v >= 50;
}

/* Whether o (action 1) is in one of the steps that count as standing for the others.
   File 1 only. */
s32 Char_IsStandingStep(DrawObjFull *o) {
    switch (o->act[0]) {
    case 1:
        switch (o->act[1]) {
        case 0x0:
        case 0x1:
        case 0x2:
        case 0x3:
        case 0x4:
        case 0x5:
        case 0x6:
        case 0x7:
        case 0x8:
        case 0x9:
        case 0xA:
        case 0xB:
        case 0xC:
        case 0xD:
        case 0xE:
        case 0x31:
        case 0x32:
        case 0x98:
        case 0x99:
        case 0x9A:
        case 0x9B:
        case 0x9C:
        case 0x9D:
        case 0x9E:
        case 0x9F:
        case 0xA0:
        case 0x24:
        case 0x74:
        case 0x75:
        case 0x76:
        case 0x77:
        case 0x78:
        case 0x79:
        case 0x7A:
        case 0x7B:
        case 0x7C:
        case 0x4A:
        case 0x4B:
        case 0x4C:
        case 0x4D:
        case 0x4E:
        case 0x4F:
        case 0x50:
        case 0x51:
        case 0x52:
        case 0x53:
        case 0x54:
        case 0x55:
        case 0xCD:
        case 0xD0:
        case 0xD1:
        case 0x81:
        case 0x82:
        case 0x83:
            return 1;
        }
        break;
    }
    return 0;
}

/* (Online) the message for our virus passing 50, 70 or 90% (0x21-0x23) going from to to.
   Both games. */
void Virus_SendThresholdMessages(DrawObjFull *o, u32 from, u32 to) {
    f32 a;
    f32 b;

    if (is_locally_controlled_actor(o)) {
        a = Virus_ToPercent(from);
        b = Virus_ToPercent(to);
        if (a < 50.0f && !(b < 50.0f)) {
            Log_EventRecordWithValues(0x21, 0, 0);
            return;
        }
        if (a < 70.0f && !(b < 70.0f)) {
            Log_EventRecordWithValues(0x22, 0, 0);
            return;
        }
        if (a < 90.0f && !(b < 90.0f)) {
            Log_EventRecordWithValues(0x23, 0, 0);
            return;
        }
    }
}

/* NOT USED BY FILE 2: its own is in game/player/player_36_f2.c. */
/* Our player's virus gauge, in % (o isn't used).
   File 1 only. */
f32 Player_GetVirusPercent(DrawObjFull *o) {
    DrawObjFull *p = &gPlayers[gGame.playerNo];

    return 100.0f * ((f32)(u32)p->virus / (f32)gVirusMax[p->character]);
}

/* A virus count n as our player's %.
   Both games. */
f32 Virus_ToPercent(u32 n) {
    DrawObjFull *p = &gPlayers[gGame.playerNo];

    return 100.0f * ((f32)n / (f32)gVirusMax[p->character]);
}

/* That in four steps: 0 below 50%, 1 below 80%, 2 below 90%, 3.
   Both games. */
u8 Player_GetVirusBandLocal(DrawObjFull *o) {
    f32 v = Player_GetVirusPercent(o);
    u8 r;

    if (!(v < 90.0f)) {
        r = 3;
    } else if (!(v < 80.0f)) {
        r = 2;
    } else if (!(v < 50.0f)) {
        r = 1;
    } else {
        r = 0;
    }
    return r;
}

/* Action 1, substates 0x4D to 0x4F: holds motion 0x1011 while standing still (0x4D) or turning one way (0x4E) or the
   other (0x4F); a pending motion change goes to substate 0x4A.
   File 1 only. */
void Player_TurnLoopA(DrawObjFull *o) {
    o->moveFlags |= 0x10;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    switch (o->act[1]) {
    case 0x4D:
        break;
    case 0x4E:
        o->rot[1] -= Char_GetTurnSpeed(o);
        break;
    case 0x4F:
        o->rot[1] += Char_GetTurnSpeed(o);
        break;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
    case 1:
        o->act[2]++;
        o->motionKind = 0x22;
        o->unk_D10 = 1;
        Char_ClearStart(o);
        o->motionSpeed = 1.0f;
        if (o->motion != 0x1011) {
            Char_StartMotion(o, 0x1011, 0.0f, 40.0f);
            Actor_SetTrackRestartMarks(o);
        }
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f);
        break;
    }
}

/* As Player_TurnLoopA, for substates 0x50 to 0x52 and motion 0x1015.
   File 1 only. */
void Player_TurnLoopB(DrawObjFull *o) {
    o->moveFlags |= 0x10;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    switch (o->act[1]) {
    case 0x50:
        break;
    case 0x51:
        o->rot[1] -= Char_GetTurnSpeed(o);
        break;
    case 0x52:
        o->rot[1] += Char_GetTurnSpeed(o);
        break;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
    case 1:
        o->act[2]++;
        o->motionKind = 0x24;
        o->unk_D10 = 1;
        Char_ClearStart(o);
        o->motionSpeed = 1.0f;
        if (o->motion != 0x1015) {
            Char_StartMotion(o, 0x1015, 0.0f, 40.0f);
            Actor_SetTrackRestartMarks(o);
        }
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f);
        break;
    }
}
/* not matching: File 1: 553 instructions differ (original: 585), File 2: 722 instructions differ (original: 646) */
#ifdef NON_MATCHING

/* Both games. */
void Char_SendUpdate(DrawObjFull *o, u8 kind) {
    CharMsg m;
    s32 pri = 4;
    DrawObjFull *p;
    s32 i;
    u16 v;

    if (!is_session_submode_1_or_2() || D_0048BF88 != 0) {
        return;
    }
    switch (o->type) {
    case ACTOR_TYPE_PLAYER:
        if (o->kind != gGame.playerNo) {
            return;
        }
        break;
    case ACTOR_TYPE_NPC:
        if (!(o->status & 0x10000000)) {
            return;
        }
        break;
    default:
        return;
    }
    if (o->status & 4) {
        return;
    }
    if (D_0023BF0C == kind) {
        return;
    }
    m.unk3 = 0;
    m.unk2 = 0;
    switch (kind) {
    case 0:
        return;
    case 1:
        pri = 4;
        if (Char_IsStandingStep(o)) {
            o->status |= 0x8000000;
        } else {
            o->status &= ~0x8000000;
        }
        m.kind = kind;
        m.len = 0x2C;
        M8(0x54) = o->act[0];
        M8(0x55) = o->act[1];
        M8(0x56) = o->act[2];
        M8(0x57) = o->act[3];
        M8(0x74) = o->room;
        MF(0x58) = o->pos[0];
        MF(0x5C) = o->pos[1];
        MF(0x60) = o->pos[2];
        M16(0x64) = o->unk92;
        M16(0x66) = o->hp;
        M32(0x68) = o->status;
        M8(0x6C) = o->handItem;
        M8(0x6D) = o->useItem;
        M8(0x6E) = FIELD(o, u8, 0xC80);
        M8(0x6F) = o->o_unkCB0;
        M16(0x70) = o->aimPitch;
        M16(0x72) = FIELD(o, s16, 0xCD4);
        M8(0x75) = o->o_unkCDC;
        M8(0x77) = Player_GetVirusBandLocal(o);
        M8(0x78) = FIELD(o, u8, 0xCAA);
        M8(0x79) = FIELD(o, u8, 0xCAB);
        if (o->flags & 0x20000000) {
            M8(0x7A) = 1;
        } else {
            M8(0x7A) = 0;
        }
        if (o->type == ACTOR_TYPE_NPC) {
            M8(0x76) = o->npcModel;
        }
        D_0023BF0C = kind;
        break;
    case 2:
        pri = 2;
        if (Char_IsStandingStep(o)) {
            o->status |= 0x8000000;
        } else {
            o->status &= ~0x8000000;
        }
        m.kind = kind;
        m.len = 0x18;
        MF(0x54) = o->pos[0];
        MF(0x58) = o->pos[1];
        MF(0x5C) = o->pos[2];
        M16(0x64) = o->unk92;
        M32(0x60) = o->status;
        M8(0x66) = Player_GetVirusBandLocal(o);
        break;
    case 3:
        m.kind = kind;
        pri = 4;
        m.len = 0x20;
        for (i = 0; i < 7; i++) {
            M32(0x54 + i * 4) = FIELD(o, s32, 0xAB8 + i * 4);
        }
        break;
    case 4:
        m.kind = kind;
        m.len = 8;
        pri = 4;
        M8(0x54) = o->pickUpAsked;
        M8(0x55) = o->pickUpHeight;
        M8(0x56) = o->pickUpItem;
        M8(0x57) = FIELD(o, u8, 0xC7B);
        break;
    case 5:
        m.kind = kind;
        m.len = 0x34;
        pri = 4;
        M8(0x54) = o->act[0];
        M8(0x55) = o->act[1];
        M8(0x56) = o->act[2];
        M8(0x57) = o->act[3];
        M16(0x58) = o->pos[0];
        M16(0x5A) = o->pos[1];
        M16(0x5C) = o->pos[2];
        M16(0x5E) = o->unk92;
        M16(0x60) = o->hp;
        M8(0x62) = o->room;
        M32(0x64) = o->status;
        M8(0x68) = o->hitterType;
        M8(0x69) = o->hitterIndex;
        M8(0x6A) = o->hitterOwnerType;
        M8(0x6B) = o->hitterOwnerIndex;
        M8(0x6C) = o->hitStrength;
        M8(0x6D) = o->hitMotion;
        M8(0x6E) = FIELD(o, u8, 0x14C);
        M8(0x6F) = o->hitKind;
        M8(0x70) = o->hitFlags;
        M8(0x71) = Player_GetVirusBandLocal(o);
        *(Vec3 *)&MF(0x74) = FIELD(o, Vec3, 0x12C);
        M32(0x80) = FIELD(o, s32, 0x11C);
        if (o->type == ACTOR_TYPE_NPC) {
            M8(0x63) = o->npcModel;
        }
        D_0023BF0C = kind;
        break;
    case 6:
        m.kind = kind;
        m.len = 0x14;
        pri = 4;
        MF(0x54) = FIELD(o, f32, 0xC34);
        MF(0x58) = FIELD(o, f32, 0xC38);
        MF(0x5C) = FIELD(o, f32, 0xC3C);
        M16(0x60) = o->moveHeading;
        break;
    case 7:
        m.kind = kind;
        m.len = 0xC;
        pri = 4;
        M16(0x54) = FIELD(o, u16, 0xD92);
        M8(0x56) = o->itemA;
        M8(0x57) = o->itemB;
        M8(0x58) = o->itemHolder;
        M8(0x59) = FIELD(o, u8, 0xDA5);
        M8(0x5A) = o->useItem;
        if (is_session_offline() == 1) {
            if ((FIELD(o, u16, 0xD92) & 1) && o->itemB != 0) {
                FIELD(&gPlayers[o->itemB - 1], u8, 0xC78) = 2;
                FIELD(&gPlayers[o->itemB - 1], u8, 0xC79) = 0;
                FIELD(&gPlayers[o->itemB - 1], u8, 0xC7A) = o->pickUpItem;
            }
            if ((FIELD(o, u16, 0xD92) & 4) && o->itemHolder != 0) {
                FIELD(&gPlayers[o->itemHolder - 1], u8, 0xC78) = 2;
                FIELD(&gPlayers[o->itemHolder - 1], u8, 0xC79) = 1;
            }
            if ((FIELD(o, u16, 0xD92) & 0x100) && o->itemHolder != 0) {
                FIELD(&gPlayers[o->itemHolder - 1], u8, 0xC78) = 2;
                FIELD(&gPlayers[o->itemHolder - 1], u8, 0xC79) = 0;
                FIELD(&gPlayers[o->itemHolder - 1], u8, 0xC7A) = o->pickUpItem;
            }
        }
        break;
    case 8:
        m.kind = kind;
        m.len = 0xC;
        pri = 4;
        M16(0x54) = FIELD(o, s16, 0xC64);
        M16(0x56) = o->o_unkC66;
        M16(0x58) = FIELD(o, s16, 0xC68);
        M16(0x5A) = FIELD(o, s16, 0xC6A);
        if (is_session_offline() == 1) {
            v = M16(0x56);
            switch ((v & 0x8000) >> 15) {
            case 0:
                p = &gPlayers[v & 0x7FFF];
                break;
            case 1:
                p = Npc_FindInUseByModel(v & 0x7FFF);
                break;
            }
            if (p == NULL) {
                return;
            }
            FIELD(p, s16, 0xC64) = M16(0x54);
            p->o_unkC66 = M16(0x56);
            FIELD(p, s16, 0xC68) = M16(0x58);
            FIELD(p, s16, 0xC6A) = M16(0x5A);
            FIELD(p, u16, 0xC66) = o->kind;
        }
        break;
    case 9:
        m.len = 8;
        m.kind = kind;
        pri = 4;
        M8(0x54) = o->o_unkCB0;
        M8(0x55) = gRoomObjects[o->o_unkCB0].x;
        M8(0x56) = gRoomObjects[o->o_unkCB0].y;
        break;
    case 10:
        pri = 4;
        m.kind = kind;
        m.len = 0x10;
        M8(0x54) = FIELD(o, u8, 0xCAA);
        M8(0x55) = FIELD(o, u8, 0xCAB);
        flMemcpy(&M8(0x56), (u8 *)o + 0xC84, pri);
        break;
    case 11:
        m.kind = kind;
        m.len = 0x14;
        pri = 4;
        M32(0x54) = o->talkEntry;
        M16(0x58) = o->listener;
        M16(0x5A) = o->listenerPlayer;
        M32(0x60) = o->o_unkDC1;
        M8(0x5C) = o->talkPicked;
        M8(0x5E) = o->o_talkCmd;
        M8(0x5D) = !(Player_GetVirusPercent(o) < 90.0f);
        FIELD(o, s32, 0xDB8) = (s8)M8(0x5D);
        break;
    case 12:
        pri = 4;
        m.len = 8;
        m.kind = kind;
        flMemcpy(&M8(0x54), (u8 *)o + 0xC84, pri);
        break;
    case 13:
        return;
    case 14:
        m.kind = kind;
        m.len = 0xC;
        pri = 4;
        M32(0x54) = o->status;
        M16(0x58) = o->hp;
        break;
    case 15:
        pri = 4;
        m.len = 8;
        m.kind = kind;
        flMemcpy(&M8(0x54), (u8 *)o + 0xC89, pri);
        break;
    }
    switch (o->type) {
    case ACTOR_TYPE_PLAYER:
        Session_SendMessage(o->kind + 1, &m, 0, pri);
        break;
    case ACTOR_TYPE_NPC:
        Session_SendMessage(get_first_room_owner(gOptions.room) + 1, &m, 0, pri);
        break;
    }
}
#endif

/* About item: online, our player tells the server (kinds 1, 3, 5 are new requests, answered in
   unkB34); offline those are granted at once.
   Both games. */
void clear_answer_and_send_item_message(DrawObjFull *o, u8 kind, u8 item) {
    ItemMsg m;

    memset(&o->serverAnswer, 0, 4);
    if (is_session_submode_1_or_2() == 1) {
        if (o->type == ACTOR_TYPE_PLAYER && o->kind == gGame.playerNo && item != 0) {
            m.unk3 = 0;
            m.unk2 = 0;
            switch (kind) {
            case 1:
                o->requestId = ++o->lastRequest;
                m.kind = kind;
                m.len = 8;
                m.item = item;
                m.who = o->room;
                m.req = o->lastRequest;
                break;
            case 2:
                m.kind = kind;
                m.len = 8;
                m.item = item;
                m.who = o->room;
                m.req = o->lastRequest;
                break;
            case 3:
                o->requestId = ++o->lastRequest;
                m.kind = kind;
                m.len = 8;
                m.item = item;
                m.dir = o->rot[1] >> 8;
                m.who = o->room;
                m.req = o->lastRequest;
                break;
            case 4:
                m.kind = kind;
                m.len = 8;
                m.item = item;
                m.who = o->room;
                m.req = o->lastRequest;
                break;
            case 5:
                o->requestId = ++o->lastRequest;
                m.kind = kind;
                m.len = 8;
                m.item = item;
                m.dir = o->rot[1] >> 8;
                m.who = o->room;
                m.req = o->lastRequest;
                break;
            case 6:
                m.kind = kind;
                m.len = 8;
                m.item = item;
                m.who = o->room;
                m.req = o->lastRequest;
                break;
            }
            Session_SendMessage(o->kind + 1, &m, 1, 4);
        }
    } else {
        switch (kind) {
        case 1:
            o->serverAnswer = 1;
            break;
        case 3:
            o->serverAnswer = 1;
            break;
        case 5:
            o->serverAnswer = 1;
            break;
        }
    }
}

/* The server's answer r (1 yes, 2 no) to player to's (1-based) item request req.
   File 1 only. */
void Item_SetRequestReply(s32 to, s32 r, s32 req) {
    DrawObjFull *p;

    if (is_session_submode_1_or_2() != 0) {
        p = &gPlayers[to - 1];
        p->serverAnswer = r;
        p->serverAnswerTo = req;
    }
}

/* Tells who holds a timed claim slot: 0 the owner (online: us, with its two values at 0x48AE50 and 0x48AE70 equal),
   1 nobody (its value at 0x48AE30 is 0), 2 someone else.
   Both games. */
s32 Claim_WhoHolds(s32 slot, s32 owner) {
    if (is_session_offline() == 1 || is_session_submode_1_or_2() == 0) {
        if ((u8)owner == gWorldState.claimHolder[slot]) {
            return 0;
        }
    } else if (gGamePlayerNo[0] == gWorldState.claimHolder[slot]) {
        if (gWorldState.claimCount[slot] == gWorldState.claimStamp[slot]) {
            return 0;
        }
    }
    return gWorldState.claimTime[slot] == 0 ? 1 : 2;
}

#ifndef VERSION_F2
#define FINISH_F1_ACTION30(a) \
    do { \
        (a)->motionKind = 0; \
        (a)->actionFlags &= ~1; \
        (a)->act[0] = 1; \
        (a)->act[1] = 0; \
        (a)->act[2] = 1; \
        (a)->act[3] = 0; \
        Char_SaveStart(a); \
        Char_StartMotion((a), 0x2050, 0.0f, 10.0f); \
        Actor_SetTrackRestartMarks(a); \
    } while (0)

/* Action 0x30: eases the character to its saved goal plus motion root travel, plays out the motion, and finishes.
   File 1 only. */
void Char_AlignAction30ToGoal(DrawObjFull *a) {
    f32 delta[3];
    f32 total;

    a->moveFlags |= 0x1F;
    a->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(a) != 0) {
        FINISH_F1_ACTION30(a);
        return;
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->motionKind = 0x30;
        a->unk_D10 = 1;
        Char_SaveStart(a);
        a->rootMove[0] = 0.0f;
        a->rootMove[1] = 0.0f;
        a->rootMove[2] = 0.0f;
        a->moveStart[0] = a->standPos[0];
        a->moveStart[2] = a->standPos[2];
        a->moveStart[1] = a->pos[1];
        *(u16 *)&a->moveHeading = a->standHeading;
    case 1:
        a->act[2]++;
        or_primary_motion_track_flags_82(a);
        Char_StartMotionRef(a, D_006D5970, 0.0f, 10.0f);
        *(StepVec3Val *)a->moveSum = *(StepVec3Val *)a->pos;
        *(s16 *)a->unkC4E = a->rot[1];
        a->timer3 = (gOptionsHalfRate[0] != 0) ? 0xA : 0x14;
        flCalcTransVelocity(0.0f, 20.0f, delta, ((FlBone **)((Slot1468 *)a->model)->blockTable)[1]);
        flvecRotY(delta, D_00239D30 * (f32)(s32)*(u16 *)&a->moveHeading / 65536.0f);
        ((Vec3 *)a->moveStart)->x += ((Vec3 *)delta)->x;
        ((Vec3 *)a->moveStart)->y += ((Vec3 *)delta)->y;
        ((Vec3 *)a->moveStart)->z += ((Vec3 *)delta)->z;
        break;
    case 2:
        if (a->timer3 != 0) {
            total = (gOptionsHalfRate[0] != 0) ? 0xA : 0x14;
            a->timer3--;
            interpolate_position_smooth(a->pos, a->moveSum, a->moveStart, total - (f32)a->timer3, total);
            Angle_Ease(&a->rot[1], (s16 *)a->unkC4E, &a->moveHeading, total - (f32)a->timer3, total);
            a->rootMove[0] = 0.0f;
            a->rootMove[1] = 0.0f;
            a->rootMove[2] = 0.0f;
            if (a->timer3 == 0) {
                *(StepVec3Val *)a->pos = *(StepVec3Val *)a->moveStart;
                a->rot[1] = a->moveHeading;
            }
        }
        if (Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            a->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        InteractionJob_FinishForPlayer(a);
        FINISH_F1_ACTION30(a);
        break;
    }
}
#endif
