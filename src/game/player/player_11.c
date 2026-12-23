/* BOTH GAMES | game > player > player_11.c */
/* Player. */

#include "common.h"
#include "script.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "thing.h"
#include "gamedecl.h"
#include "vu0.h"
#include "game.h"
#include "options.h"
#include "model.h"
#include "relation.h"
#include "enums/actor_type.h"
#ifdef VERSION_F2
#include "char_action_steps.h"
#include "alpha_hunter_actions.h"
#include "batch_gameplay_step.h"
#include "enemy_update.h"
#include "hurt_terminal_step.h"
#include "game_player_movement_decls.h"
#include "game_player_decls.h"
#endif
#include "player_11_decls.h"

s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
f32 Player_GetVirusPercent(void);
s32 actor_gauge_threshold(DrawObjFull *o, f32 pct);
extern f32 D_00239DC8;
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
extern u8 D_006DC4A8[];
/* 4 words (2 with ItemSlot_PutAway(s32 i), which clashes with the u8 prototype here): the masked slot and the loaded
   field swap v0/v1 in the compare */

void interpolate_position_smooth(f32 *pos, const f32 *from, const f32 *to, f32 t, f32 n);
void Angle_Ease(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n);

typedef struct {
    u8 pad00[0x12];
    s16 alignFrames; /* 0x12: frames left of the alignment */
} AlignFramesView;
#ifndef VERSION_F2   /* File 2's copy is in SLPM_656.92/game/m_more4.c */
s16 Char_GetTurnSpeed(DrawObjFull *o);
#endif

extern u8 gClaimHolders[0x10];
extern u8 gClaimTimes[0x10];
extern u8 gClaimCounts[0x10];
extern u8 D_0048AE50[0x10];

#define BONE_POS(m, i) ((f32 *)(((u8 **)((Slot1468 *)(m))->blockTable)[i] + 0x30))

void ScriptTimers_Clear(void);
void Rel_SortByDistance(f32 *dist, s32 n, u8 *ids);

/* Changes the progression gauge (unkBAC) of o by amount: mode 0 adds it, when none of unkBB6/BB8/BBA, status bit
   0x400000
   or flag 0x1000 holds, and returns 1 when the gauge reached its cap gVirusMax[unkB98] (flag 0x10000000 raised once,
   with
   a sound for the local player); mode 1 takes it off, down to 0. Only the active player (type 0, gGamePlayerNo) takes
   part.
   File 1 only. */
s32 adjust_virus_gauge_with_gates(DrawObjFull *o, u16 amount,
        s8 mode) {
    u32 gauge;
    u32 limit;

    switch (o->type) {
    case ACTOR_TYPE_PLAYER:
        if (o->kind != gGamePlayerNo[0]) {
            return 0;
        }
        break;
    case ACTOR_TYPE_NPC:
        return 0;
    }
    switch (mode) {
    case 0:
        if (o->virusHold1 != 0 || o->virusHold2 != 0 || o->virusHold3 != 0) {
            return 0;
        }
        if (o->flags & 0x1000) {
            return 0;
        }
        if (o->status & 0x400000) {
            return 0;
        }
        gauge = o->virus;
        Virus_SendThresholdMessages(o, gauge, gauge + amount);
        o->virus += amount;
        if (!(Player_GetVirusPercent() < D_00239DC8)) {
            actor_gauge_threshold(o, 100.0f);
        }
        limit = gVirusMax[o->character];
        if ((u32)o->virus >= limit) {
            o->virus = limit;
            if (is_locally_controlled_actor(o) == 1) {
                if (!(o->flags & 0x10000000)) {
                    o->flags |= 0x10000000;
                    Log_EventRecordWithValues(0x24, 0, 0);
                }
            }
            return 1;
        }
        return 0;
    case 1:
        gauge = o->virus - amount;
        if ((s32)gauge <= 0) {
            o->virus = 0;
        } else {
            o->virus = gauge;
        }
        return 0;
    default:
        return 0;
    }
}
/* 4 words (2 with ItemSlot_PutAway(s32 i), which clashes with the u8 prototype here): the masked slot and the loaded
   field swap v0/v1 in the compare */
#ifdef NON_MATCHING

/* Both games. */
s32 admit_item_action_24_and_put_away_hand(DrawObjFull *o, s32 slot) {
    if (gRoomItems[(u8)slot].active == 0) {
        return 1;
    }
    if (Char_ItemActionBlocked(o, 6)) {
        return 1;
    }
    o->useItem = slot;
    if ((u8)slot == o->handItem) {
        ItemSlot_PutAway(slot);
        o->handItem = 0;
        o->weaponKind = 0;
    }
    o->motionKind = 0x15;
    o->act[0] = 1;
    o->act[1] = 0x24;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
    clear_answer_and_send_item_message(o, 2, slot);
    return 0;
}
#endif

/* Idles in the standing pose: starts the stand motion, then plays it out and its follow-up.
   Both games. */
void Char_StepStand(DrawObjFull *o) {
    o->flags |= 0x100;
    o->actionFlags &= ~1;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    if (Char_CheckConditionChange(o)) {
#ifdef VERSION_F2
        Char_PlayConditionMotion((ActorF2 *)o);
#endif
        return;
    }
    switch (o->act[2]) {
    default:
        return;
    case 0:
        o->act[2]++;
        o->motionKind = 0;
        o->unk_D10 = 0;
        Char_ClearStart(o);
        o->vel[0] = 0;
        o->vel[1] = 0;
        o->vel[2] = 0;
        o->motionSpeed = 1.0f;
        Char_StartMotion(o, 0x2050, 0.0f, 0.0f);
        Actor_SetTrackRestartMarks(o);
        return;
    case 1:
        o->act[2] = 0xA;
        o->motionKind = 0;
        o->unk_D10 = 0;
        Char_ClearStart(o);
        o->motionSpeed = 1.0f;
    case 0xA:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2]++;
            if (o->motion != 0x2001) {
                Char_StartMotion(o, 0x2051, 0.0f, 8.0f);
                Actor_SetTrackRestartMarks(o);
                return;
            }
        }
        break;
    case 0xB:
        Actor_AdvanceMotionTracks(o, 1.0f);
        break;
    }

}

/* Turns the character while it walks forward, with the walk motion running at its own speed.
   Both games. */
void actor_action_one_states_09_0a_0b(DrawObjFull *o) {
    f32 probe[3];
    u8 floorAhead;

    o->flags |= 0x100;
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
    switch (o->act[1]) {
    case 9:
    case 0xA:
    case 0xB:
        o->flags |= 0x100;
        break;
    }
    switch (o->act[1]) {
    case 9:
        break;
    case 0xA:
        o->rot[1] += Char_GetTurnSpeed(o);
        break;
    case 0xB:
        o->rot[1] -= Char_GetTurnSpeed(o);
        break;
    }
    floorAhead = Char_IsFloorKind1Ahead(o, probe);
    Char_StartWalkMotion(o, 1);
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionSpeed = 1.0f;
        or_primary_motion_track_flags_82(o);
        switch (o->motion) {
        case 0x2004:
            break;
        default:
            Char_StartMotion(o, 0x2004, 0.0f, 10.0f);
            break;
        }
        o->motionKind = 2;
        o->unk_D10 = 1;
        break;
    case 1:
        o->act[2]++;
        o->motionKind = 2;
        o->unk_D10 = 1;
        switch (o->act[1]) {
        case 9:
        case 0xA:
        case 0xB:
            Char_ClearStart(o);
        }
#ifdef VERSION_F2   /* File 2 only keeps motion 0x2004, and sets the speed every step (below) */
        if (floorAhead != 1) {
            if (o->motion != 0x2004) {
                Char_StartMotion(o, 0x2004, 0.0f, 10.0f);
            }
        }
        Actor_SetTrackRestartMarks(o);
#else
        o->motionSpeed = 1.0f;
        if (floorAhead != 1) {
            if (o->motion != 0x2009 && o->motion != 0x2004) {
                Char_StartMotion(o, 0x2004, 0.0f, 10.0f);
            }
        }
        o->motionSpeed *= o->walkScale;
        Actor_SetTrackRestartMarks(o);
#endif
    case 2:
#ifdef VERSION_F2
        o->motionSpeed = 1.0f;
        o->motionSpeed *= o->walkScale;
#endif
        Char_StepWalkTrack(o);
        Actor_AdvanceMotionTracks(o, o->motionSpeed);
        break;
    default:
    case 0xFF:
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

/* Walks to the door spot, then eases the character onto it, facing it, before going on to the next state.
   File 1 only. */
void Char_StepDoorAlign(DrawObjFull *o) {
    AlignFramesView *v = (AlignFramesView *)o;
    f32 n;
    s32 frames;

    o->moveFlags |= 0xF;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x1A;
        o->unk_D10 = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        switch (o->act[1]) {
        case 0x33:
            o->act[2] = 1;
            break;
        default:
            Char_StepToDoorSpot(o, 0);
        }
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        o->motionSpeed = 1.0f;
        or_primary_motion_track_flags_82(o);
        switch (o->act[1]) {
        case 0x33:
            Char_StartMotion(o, 0x205B, 0.0f, 6.0f);
            *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
            *(s16 *)o->unkC4E = o->rot[1];
            v->alignFrames = gOptions.halfRate ? 0xA : 0x14;
            break;
        case 0x5D:
            o->rot[1] += -0x8000;
            Char_StartMotion(o, 0x205C, 0.0f, 0.0f);
            break;
        case 0x64:
            Char_StartMotion(o, 0x205C, 0.0f, 0.0f);
            o->rot[1] += -0x8000;
            break;
        }
        break;
    case 2:
        switch (o->act[1]) {
        case 0x33:
            if (v->alignFrames != 0) {
                frames = gOptions.halfRate ? 0xA : 0x14;
                n = frames;
                v->alignFrames--;
                interpolate_position_smooth(o->pos, o->moveSum, o->moveStart, n - v->alignFrames, n);
                Angle_Ease(&o->rot[1], (s16 *)o->unkC4E, &o->moveHeading, n - v->alignFrames, n);
                o->rootMove[0] = 0;
                o->rootMove[1] = 0;
                o->rootMove[2] = 0;
                if (v->alignFrames == 0) {
                    *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
                    o->rot[1] = o->moveHeading;
                }
            }
            if (Actor_AdvanceMotionTracks(o, 1.0f)) {
                o->act[2]++;
            }
            break;
        default:
            if (Actor_AdvanceMotionTracks(o, o->motionSpeed)) {
                o->act[2]++;
            }
        }
        break;
    case 3:
        o->act[0] = 1;
        o->act[1] = 0x34;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

/* Action two, steps 0xF and 0x10: plays D_006DC4A8, then waits for the event byte 0x116 and plays 0x3089 before going
   back to idle.
   match: the byte 0x116 is read through FIELD and cleared through an integer address (one address register otherwise).
   File 1 only. */
void Player_Action2Steps0FAnd10(DrawObjFull *o) {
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
        o->motionKind = 0x80;
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        FIELD(o, u8, 0xD32) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        o->aimPitch = 0;
    case 1:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC4A8);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->motionKind = 0;
            o->actionFlags &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            Actor_SetTrackRestartMarks(o);
        }
        if (o->touched != 0) {
            (*(u8 *)((s32)o + 0x116)) = 0;
            o->contactFlags |= 1;
            o->act[2] = 3;
        }
        break;
    case 3:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, 0x3089, 0.0f, 10.0f);
        break;
    case 4:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->motionKind = 0;
            o->actionFlags &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            Actor_SetTrackRestartMarks(o);
        }
        break;
    }
}

/* Clears the claim owner tables and the four pending command slots.
   File 1 only. */
void initialize_claim_owner_arrays(void) {
    memset(gClaimHolders, 0xFF, sizeof(gClaimHolders));
    memset(gClaimTimes, 0, sizeof(gClaimTimes));
    memset(gClaimCounts, 0, sizeof(gClaimCounts));
    memset(D_0048AE50, -1, sizeof(D_0048AE50));
    ScriptTimers_Clear();
}

/* Clears the script timers (gScriptTimers).
   File 1 only. */
void ScriptTimers_Clear(void) {
    memset(gScriptTimers, 0, sizeof(gScriptTimers));
}
/* not matching: File 1: 510 instructions differ (original: 711), File 2: 539 instructions differ (original: 716) */
#ifdef NON_MATCHING

/* Both games. */
void rebuild_target_distance_bearing_admission_caches_and_sorted_lists_candidate(void) {
    f32 rows[68][68];
    f32 cols[68][68];
    s32 count[10];
    f32 from[3];
    f32 to[3];
    DrawObjFull *p;
    Npc *n;
    Thing *t;
    Relation *r;
    f32 *pos;
    f32 d;
    s32 nrows;
    s32 i;
    s32 j;
    s32 blockedBy;

    nrows = 0;
    if (is_session_offline() == 1) {
        for (i = 0; i < 8; i++) {
            for (j = 0; j < 8; j++) {
                r = &gCharRelations[i][j];
                r->dist = flvecCalcDistance(gPlayers[i].pos, gPlayers[j].pos);
                r->angle = Geom_HeadingTo(gPlayers[i].pos, gPlayers[j].pos);
            }
        }
        nrows = 0;
    }

    /* players and things */
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 50; j++) {
            D_00383F50[j][i] = 0xFF;
            D_003840E0[i][j] = 0xFF;
        }
    }
    for (i = 0; i < 8; i++, nrows++) {
        count[i] = 0;
        p = &gPlayers[i];
        if (p->active == 0) {
            continue;
        }
        pos = BONE_POS(p->model, 11);
        from[0] = pos[0];
        from[1] = pos[1];
        from[2] = pos[2];
        for (j = 0; j < 50; j++) {
            t = &gEnemyPool[j];
            if (p->room != t->room || t->active == 0 || (t->enemyFlags & 0x100)) {
                continue;
            }
            r = &gPlayerRelations[i][j];
            D_003840E0[nrows][count[i]] = j;
            D_00383F50[count[i]][nrows] = i;
            d = flvecCalcDistance(p->pos, t->pos);
            r->dist = d;
            cols[count[i]][nrows] = d;
            rows[nrows][count[i]] = d;
            if (*(s32 *)t->model->blockTable != 0) {
                pos = BONE_POS(t->model, t->unk551);
            } else {
                pos = t->pos;
            }
            to[0] = pos[0];
            to[1] = pos[1];
            to[2] = pos[2];
            r->angle = Geom_HeadingTo(from, to);
            if (r->dist < 3000.0f) {
                /* The original passes no fifth argument: the callee writes through whatever t0 holds. */
                r->hidden = Coll_IsBlockedOnGrid0(from, to, 0x4FFFF, 0, &blockedBy);
            } else {
                r->hidden = 1;
            }
            if (from[1] > to[1]) {
                to[1] += 1.0f;
            } else {
                to[1] -= 1.0f;
            }
            r->unk7 = Coll_IsLineBlocked(from, to, 0xFF, 0x81);
            count[i]++;
        }
    }
    for (i = 0; i < nrows; i++) {
        for (j = 0; j < count[i]; j++) {
            Rel_SortByDistance(rows[i], count[i], D_003840E0[i]);
            Rel_SortByDistance(cols[j], nrows, D_00383F50[j]);
        }
    }

    /* NPCs and things */
    nrows = 0;
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 50; j++) {
            D_00383B50[j][i] = 0xFF;
            D_00383D50[i][j] = 0xFF;
        }
    }
    for (i = 0; i < 10; i++, nrows++) {
        count[i] = 0;
        n = &gNpcPool[i];
        if (n->active == 0) {
            continue;
        }
        pos = BONE_POS(n->model, 11);
        from[0] = pos[0];
        from[1] = pos[1];
        from[2] = pos[2];
        for (j = 0; j < 50; j++) {
            t = &gEnemyPool[j];
            if (n->room != t->room || t->active == 0 || (t->enemyFlags & 0x100)) {
                continue;
            }
            r = &gNpcRelations[i][j];
            D_00383D50[nrows][count[i]] = j;
            D_00383B50[count[i]][nrows] = i;
            d = flvecCalcDistance(n->pos, t->pos);
            r->dist = d;
            cols[count[i]][nrows] = d;
            rows[nrows][count[i]] = d;
            if (*(s32 *)t->model->blockTable != 0) {
                pos = BONE_POS(t->model, t->unk551);
            } else {
                pos = t->pos;
            }
            to[0] = pos[0];
            to[1] = pos[1];
            to[2] = pos[2];
            r->angle = Geom_HeadingTo(from, to);
            r->hidden = 0;
            r->unk7 = 0;
            count[i]++;
        }
    }
    for (i = 0; i < nrows; i++) {
        for (j = 0; j < count[i]; j++) {
            Rel_SortByDistance(rows[i], count[i], D_00383D50[i]);
            Rel_SortByDistance(cols[j], nrows, D_00383B50[j]);
        }
    }

    /* players and NPCs */
    nrows = 0;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 10; j++) {
            D_00383AB0[j][i] = 0xFF;
            D_00383B00[i][j] = 0xFF;
        }
    }
    for (i = 0; i < 8; i++) {
        count[i] = 0;
        p = &gPlayers[i];
        if (p->active == 0) {
            continue;
        }
        for (j = 0; j < 10; j++) {
            n = &gNpcPool[j];
            if (p->room != n->room || n->active == 0) {
                continue;
            }
            r = &D_00384270[i][j];
            D_00383B00[nrows][count[i]] = j;
            D_00383AB0[count[i]][nrows] = i;
            d = flvecCalcDistance(p->pos, n->pos);
            r->dist = d;
            cols[count[i]][nrows] = d;
            rows[nrows][count[i]] = d;
            r->angle = p->unk92 - n->unk92;
            r->hidden = 0;
            count[i]++;
        }
        nrows++;
    }
    for (i = 0; i < nrows; i++) {
        for (j = 0; j < count[i]; j++) {
            Rel_SortByDistance(rows[i], count[i], D_00383B00[i]);
            Rel_SortByDistance(cols[j], nrows, D_00383AB0[j]);
        }
    }
}
#endif

/* Sorts n distances, and their ids alike, nearest first.
   Both games. */
void Rel_SortByDistance(f32 *dist, s32 n, u8 *ids) {
    s32 i;
    s32 j;
    f32 t;
    u8 k;

    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (dist[i] > dist[j]) {
                t = dist[i];
                dist[i] = dist[j];
                dist[j] = t;
                k = ids[i];
                ids[i] = ids[j];
                ids[j] = k;
            }
        }
    }
}
