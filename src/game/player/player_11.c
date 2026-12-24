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
#include "game_player_types.h"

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

#ifndef VERSION_F2   /* File 2's copy is in SLPM_656.92/game/m_more4.c */
s16 Char_GetTurnSpeed(DrawObjFull *o);
#endif

extern u8 gClaimHolders[0x10];
extern u8 gClaimTimes[0x10];
extern u8 gClaimCounts[0x10];
extern u8 D_0048AE50[0x10];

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
    o->motionKind = 0x15; /* what others see it doing: number 0x15 (not named yet) */
    o->act[0] = 1;
    o->act[1] = 0x24;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o); /* remember where it stands as this begins */
    clear_answer_and_send_item_message(o, 2, slot);
    return 0;
}
#endif

/* Idles in the standing pose: starts the stand motion, then plays it out and its follow-up.
   Both games. */
void Char_StepStand(DrawObjFull *o) {
    o->flags |= 0x100;
    o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
    /* If it was just told to change its animation, start this step from its beginning. */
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
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->startingMotion = 0;
        Char_ClearStart(o);
        o->vel[0] = 0;
        o->vel[1] = 0;
        o->vel[2] = 0;
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        Char_StartMotion(o, 0x2050, 0.0f, 0.0f); /* the standing animation, blended in over 0 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        return;
    case 1:
        o->act[2] = 0xA;
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->startingMotion = 0;
        Char_ClearStart(o);
        o->motionSpeed = 1.0f; /* animations play at normal speed */
    case 0xA:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2]++; /* on to the next piece */
            if (o->motion != 0x2001) {
                Char_StartMotion(o, 0x2051, 0.0f, 8.0f);
                Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
                return;
            }
        }
        break;
    case 0xB:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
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
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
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
        o->act[2]++; /* on to the next piece */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        switch (o->motion) {
        case 0x2004:
            break;
        default:
            Char_StartMotion(o, 0x2004, 0.0f, 10.0f);
            break;
        }
        o->motionKind = 2;
        o->startingMotion = 1; /* 1 while a special animation is being started */
        break;
    case 1:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 2;
        o->startingMotion = 1; /* 1 while a special animation is being started */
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
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
#else
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        if (floorAhead != 1) {
            if (o->motion != 0x2009 && o->motion != 0x2004) {
                Char_StartMotion(o, 0x2004, 0.0f, 10.0f);
            }
        }
        o->motionSpeed *= o->walkScale;
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
#endif
    case 2:
#ifdef VERSION_F2
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        o->motionSpeed *= o->walkScale;
#endif
        Char_StepWalkTrack(o);
        Actor_AdvanceMotionTracks(o, o->motionSpeed); /* move the animation on by one frame */
        break;
    default:
    case 0xFF:
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    }
}

/* Walks to the door spot, then eases the character onto it, facing it, before going on to the next state.
   File 1 only. */
void Char_StepDoorAlign(DrawObjFull *o) {
    AlignFramesView *v = (AlignFramesView *)o;
    f32 n;
    s32 frames;

    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does */
    o->moveFlags |= 0xF;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        /* What others see it doing: 0x1A, "going through a door or a lift, or dropping to another place". */
        o->motionKind = 0x1A;
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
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
        o->act[2]++; /* on to the next piece */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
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
                /* The animation must not move it this frame. */
                o->rootMove[0] = 0;
                o->rootMove[1] = 0;
                o->rootMove[2] = 0;
                if (v->alignFrames == 0) {
                    *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
                    o->rot[1] = o->moveHeading;
                }
            }
            if (Actor_AdvanceMotionTracks(o, 1.0f)) {
                o->act[2]++; /* on to the next piece */
            }
            break;
        default:
            if (Actor_AdvanceMotionTracks(o, o->motionSpeed)) {
                o->act[2]++; /* on to the next piece */
            }
        }
        break;
    case 3:
        o->act[0] = 1;
        o->act[1] = 0x34;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        break;
    }
}

/* Action two, steps 0xF and 0x10: plays D_006DC4A8, then waits for the event byte 0x116 and plays 0x3089 before going
   back to idle.
   Written this way so it rebuilds the original exactly; the game plays the same. match: the byte 0x116 is read
   through FIELD and cleared through an integer address (one address register otherwise). File 1 only.
   Games: File 1 only.
   Versions: Japanese. */
void Player_Action2Steps0FAnd10(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x80; /* what others see it doing: number 0x80 (not named yet) */
        FIELD(o, u8, 0xD10) = 1;
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        FIELD(o, u8, 0xD32) = 1;
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        o->aimPitch = 0;
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC4A8);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->motionKind = 0; /* what others see it doing: nothing special */
            o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
            /* Back to action 1 (moving about normally), standing. */
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        }
        if (o->touched != 0) {
            (*(u8 *)((s32)o + 0x116)) = 0;
            o->contactFlags |= 1;
            o->act[2] = 3;
        }
        break;
    case 3:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, 0x3089, 0.0f, 10.0f);
        break;
    case 4:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->motionKind = 0; /* what others see it doing: nothing special */
            o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
            /* Back to action 1 (moving about normally), standing. */
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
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
