/* FILE 1 ONLY | game > enemies > common update > paired_grabs_f1.c */
/* A character grabbed by an enemy, File 1: the character's side of twelve kinds of grab. The enemy and its victim move
   through a grab together, so each tells the other how it is going through one byte, the "grab signal":
        1     the grab has started (or: the victim is still held)
        4, 5  the victim breaks free, or throws the enemy off
        6     the grab was broken from outside (the enemy was hit)
        0x62  the enemy has reached the next stage of the hold
        0x63  the enemy lets go
   Each function below is one step of the character's action 5; act[2] is the piece of the step.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "enemy_kind_handlers.h"
#include "options.h"
#include "game.h"
#include "enemy.h"
#include "vu0.h"
#include "gamedecl.h"
#include "char_action_steps.h"
#include "paired_grab_f1.h"
#include "enums/actor_type.h"



/* Action 5, the licker's grab: the character's side.

   What the player sees: the character is held; at frame 12 of its animation it is turned, over a few frames, to the
   angle the licker wants. When the licker lets go it breaks away; with no health left it falls dead.
   When the game runs it: once a frame while the character is held in this kind of grab.
   In: o, the character. Out: nothing; at the end it is back on its feet (safe from hits for one second), knocked down,
   or dead.

   Games: File 1 only.
   Versions: Japanese. */
void Char_StepPairedGrab3(DrawObjFull *o) {
    CharPairedGrabView *cg = (CharPairedGrabView *)o;
    Thing *partner = NULL;
    u8 prevStep = o->act[2];
    CharPairedGrabView *grabber;
    s32 rem;

    /* Every frame: nothing can hit it, and its animation moves it unscaled. */
    cg->moveFlags |= 0xC;
    cg->hitOffTimer = 0xFF;
    /* A change of animation ordered from outside ends the grab: back to standing. */
    if (Char_TakeMotionChange(o)) {
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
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
    /* After the first frame, check on the enemy: if it is gone, has another victim, or is no longer in its grab, jump
       to the end (0xFF) or to the letting-go piece. */
    if (o->act[2] != 0) {
        partner = &gEnemyPool[gEnemySets[cg->grabEnemySet].obj];
        if (partner == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == ACTOR_TYPE_PLAYER && ((EnemyGrabSlotView *)partner)->targetSlot != o->kind) {
            o->act[2] = 0xFF;
        }
        if (!Enemy_HasActionTwoFlag(partner)) {
            if (o->act[2] < 5) {
                o->act[2] = 5;
            }
        }
        if (cg->grabSignal == 6 && o->act[2] == 4 && !(cg->track0Frame < cg->track0End)) {
            o->act[2] = 5;
        }
    }
    /* (Online) tell the other players when the piece changed. */
    if (o->act[2] != prevStep) {
        Char_SendUpdate(o, 1); /* (online) tell the other players' machines (update kind 1) */
    }
    switch (o->act[2]) {
    default:
        return;
    case 0:
        o->act[2]++; /* on to the next piece */
        cg->grabLock = 0xB0;
        cg->grabInitFlag = 1;
        Char_SaveStart(o); /* remember where it stands as this begins */
        cg->grabTimer = 0;
        cg->grabSignal = 0;
        cg->grabSubFlag = 0;
        /* Find the enemy that asked for this grab. If there is none, back to standing. */
        grabber = (CharPairedGrabView *)Char_Get(cg->grabReqType, cg->grabReqSlot);
        if (grabber == NULL) {
            cg->grabLock = 0;
            cg->hurtFlags &= ~1;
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
        /* Tie the two together: each notes the other; the enemy is told the grab has started (signal 1) and which kind
           it is. */
        cg->grabPartner = grabber;
        cg->grabEnemySet = grabber->charId;
        grabber->grabActive = 1;
        grabber->grabSignal = 1;
        grabber->grabEnemySet = o->kind;
        grabber->grabPartner = o;
        grabber->grabResponseKind = 3;
        cg->vel[0] = 0.0f;
        cg->vel[1] = 0.0f;
        cg->vel[2] = 0.0f;
        break;
    case 1:
        o->act[2]++; /* on to the next piece */
    case 2:
        o->act[2]++; /* on to the next piece */
        o->timer1 = 0;
        o->timer2 = 0;
        /* set two options on the first animation layer (bits 2 and 0x80; not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD1E0[cg->sex * 3]);
        cg->easeStartPos = *(PairedGrabVec3 *)o->pos;
        cg->easeGoalPos = *(PairedGrabVec3 *)o->pos;
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 3:
        o->act[2]++; /* on to the next piece */
        Char_TakeHitByKind(o, 2); /* the grab hurts: take the damage for this kind of hit */
    case 4:
        if ((rem = o->timer2) != 0) {
            interpolate_position_smooth(o->pos, cg->easeStartPos.v, cg->easeGoalPos.v, (f32)(8 - (s16)rem), 8.0f);
            o->timer2--;
        }
        if (o->timer1 != 0) {
            o->timer1--;
            o->rot[1] += cg->easeStepYaw;
            if (o->timer1 == 0) {
                o->rot[1] = Licker_GetFacingAngle(partner);
            }
        } else if (Motion_PassesFrame(o, 0, 12.0f, 1.0f)) {
            o->timer1 = (s16)(gOptions.halfRate ? D_0023AC8C / 2.0f : D_0023AC8C);
            cg->easeStepYaw = (s16)((u16)Licker_GetFacingAngle(partner) - (u16)o->rot[1]) / o->timer1;
        }
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 3); /* the grab hurts: take the damage for this kind of hit */
        }
        /* The enemy lets go (signal 0x63). */
        if (cg->grabSignal == 0x63) {
            cg->grabSignal = 0;
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 5:
        /* Tell the enemy the character is coming free (signal 4). */
        ((CharPairedGrabView *)partner)->grabSignal = 4;
        /* set two options on the first animation layer (bits 2 and 0x80; not known yet) */
        or_primary_motion_track_flags_82(o);
        o->act[2]++; /* on to the next piece */
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD1E0[cg->sex * 3 + 1]);
        break;
    case 6:
        if (cg->hp > 1 && Motion_PassesFrame(o, 0, 21.0f, 1.0f)) {
            o->act[2]++; /* on to the next piece */
            /* set two options on the first animation layer (bits 2 and 0x80; not known yet) */
            or_primary_motion_track_flags_82(o);
            Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD1E0[cg->sex * 3 + 2]);
        } else if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 8;
        }
        break;
    case 7:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 8:
        o->act[2]++; /* on to the next piece */
        /* With no health left: fall dead (animation 0x1043). */
        set_head_node_height_by_mode(o, 0);
        /* set two options on the first animation layer (bits 2 and 0x80; not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, 0x1043, 0.0f, 10.0f);
        break;
    case 9:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            cg->netStatusFlags &= ~0x40000;
            /* Dead: a partner drops its items and goes to action 4; a player goes to its ending. */
            if (o->type == ACTOR_TYPE_NPC) {
                Char_DropHeldItems(o, 0); /* drop what it holds */
                cg->grabLock = 0xA0;
                o->act[0] = 4;
                o->act[1] = 0;
                o->act[2] = 10;
                o->act[3] = 0;
                Char_SaveStart(o); /* remember where it stands as this begins */
                Char_SendUpdate(o, 1); /* (online) tell the other players' machines (update kind 1) */
            } else {
                Char_PickEndAction(o, 10);
            }
        }
        break;
    case 0xFF: /* the end: one second safe from hits, then back to standing */
        cg->hitOffTimer = gOptions.halfRate ? 30 : 60;
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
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


/* Action 5, grab kind 8: the character's side.

   What the player sees: the character is held with its back to the enemy; at the end it plays either the letting-go
   animation or the breaking-free one.
   When the game runs it: once a frame while the character is held in this kind of grab.
   In: o, the character. Out: nothing; at the end it is back on its feet (safe from hits for one second), knocked down,
   or dead.

   Games: File 1 only.
   Versions: Japanese. */
void Char_StepPairedGrab8(DrawObjFull *o) {
    CharPairedGrabView *cg = (CharPairedGrabView *)o;
    Thing *partner = NULL;
    u8 prevStep = o->act[2];
    CharPairedGrabView *grabber;
    f32 total;

    /* Every frame: nothing can hit it, and its animation moves it unscaled. */
    cg->moveFlags |= 0xC;
    cg->hitOffTimer = 0xFF;
    /* A change of animation ordered from outside ends the grab: back to standing. */
    if (Char_TakeMotionChange(o)) {
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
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
    /* After the first frame, check on the enemy: if it is gone, has another victim, or is no longer in its grab, jump
       to the end (0xFF) or to the letting-go piece. */
    if (o->act[2] != 0) {
        partner = &gEnemyPool[gEnemySets[cg->grabEnemySet].obj];
        if (partner == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == ACTOR_TYPE_PLAYER && ((EnemyGrabSlotView *)partner)->targetSlot != o->kind) {
            o->act[2] = 0xFF;
        }
        if (!Enemy_HasActionTwoFlag(partner) || cg->grabSignal == 6) {
            if (o->act[2] < 5) {
                o->act[2] = 5;
            }
        }
    }
    /* (Online) tell the other players when the piece changed. */
    if (o->act[2] != prevStep) {
        Char_SendUpdate(o, 1); /* (online) tell the other players' machines (update kind 1) */
    }
    switch (o->act[2]) {
    default:
        return;
    case 0:
        o->act[2]++; /* on to the next piece */
        cg->grabLock = 0xB0;
        cg->grabInitFlag = 1;
        Char_SaveStart(o); /* remember where it stands as this begins */
        cg->grabTimer = 0;
        cg->grabSignal = 0;
        cg->grabSubFlag = 0;
        /* Find the enemy that asked for this grab. If there is none, back to standing. */
        grabber = (CharPairedGrabView *)Char_Get(cg->grabReqType, cg->grabReqSlot);
        if (grabber == NULL) {
            cg->grabLock = 0;
            cg->hurtFlags &= ~1;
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
        /* Tie the two together: each notes the other; the enemy is told the grab has started (signal 1) and which kind
           it is. */
        cg->grabPartner = grabber;
        cg->grabEnemySet = grabber->charId;
        grabber->grabActive = 1;
        grabber->grabSignal = 1;
        grabber->grabEnemySet = o->kind;
        grabber->grabPartner = o;
        grabber->grabResponseKind = 8;
        cg->vel[0] = 0.0f;
        cg->vel[1] = 0.0f;
        cg->vel[2] = 0.0f;
        break;
    case 1:
        o->act[2]++; /* on to the next piece */
    case 2:
        o->act[2]++; /* on to the next piece */
        o->timer1 = 0;
        o->timer2 = 0;
        /* set two options on the first animation layer (bits 2 and 0x80; not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD410[cg->sex * 3]);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        cg->easeGoalPos = *(PairedGrabVec3 *)o->pos;
        cg->easeGoalYaw = partner->rot[1] + 0x8000;
        cg->easeStartPos = *(PairedGrabVec3 *)o->pos;
        cg->easeStepYaw = o->rot[1];
        o->timer3 = (s16)(gOptions.halfRate ? 5.0f : 10.0f);
        break;
    case 3:
        if (o->timer3 != 0) {
            total = gOptions.halfRate ? 5.0f : 10.0f;
            o->timer3--;
            interpolate_position_smooth(o->pos, cg->easeStartPos.v, cg->easeGoalPos.v, total - (f32)o->timer3, total);
            Angle_Ease(&o->rot[1], &cg->easeStepYaw, &cg->easeGoalYaw, total - (f32)o->timer3, total);
            cg->vel[0] = 0.0f;
            cg->vel[1] = 0.0f;
            cg->vel[2] = 0.0f;
            if (o->timer3 == 0) {
                *(PairedGrabVec3 *)o->pos = cg->easeGoalPos;
                o->rot[1] = cg->easeGoalYaw;
            }
        }
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 12); /* the grab hurts: take the damage for this kind of hit */
            o->act[2]++;
        }
        break;
    case 4:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 13); /* the grab hurts: take the damage for this kind of hit */
        }
        /* The enemy lets go (signal 0x63). */
        if (cg->grabSignal == 0x63) {
            cg->grabSignal = 0;
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 5:
        /* Tell the enemy the character is coming free (signal 4). */
        ((CharPairedGrabView *)partner)->grabSignal = 4;
        /* set two options on the first animation layer (bits 2 and 0x80; not known yet) */
        or_primary_motion_track_flags_82(o);
        o->act[2]++; /* on to the next piece */
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD410[cg->sex * 3 + 1]);
        break;
    case 6:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 10:
        o->act[2]++; /* on to the next piece */
        /* set two options on the first animation layer (bits 2 and 0x80; not known yet) */
        or_primary_motion_track_flags_82(o);
        /* Tell the enemy it is being thrown off (signal 5). */
        ((CharPairedGrabView *)partner)->grabSignal = 5;
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD410[cg->sex * 3 + 2]);
        break;
    case 11:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF: /* the end: one second safe from hits, then back to standing */
        cg->hitOffTimer = gOptions.halfRate ? 30 : 60;
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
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


/* Action 5, grab kind 7: the character's side.

   What the player sees: the character is held where it stands and plays the letting-go animation when the enemy lets
   go.
   When the game runs it: once a frame while the character is held in this kind of grab.
   In: o, the character. Out: nothing; at the end it is back on its feet (safe from hits for one second), knocked down,
   or dead.

   Games: File 1 only.
   Versions: Japanese. */
void Char_StepPairedGrab7(DrawObjFull *o) {
    CharPairedGrabView *cg = (CharPairedGrabView *)o;
    Thing *partner = NULL;
    u8 prevStep = o->act[2];
    CharPairedGrabView *grabber;

    /* Every frame: nothing can hit it, and its animation moves it unscaled. */
    cg->moveFlags |= 0xC;
    cg->hitOffTimer = 0xFF;
    /* A change of animation ordered from outside ends the grab: back to standing. */
    if (Char_TakeMotionChange(o)) {
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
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
    /* After the first frame, check on the enemy: if it is gone, has another victim, or is no longer in its grab, jump
       to the end (0xFF) or to the letting-go piece. */
    if (o->act[2] != 0) {
        partner = &gEnemyPool[gEnemySets[cg->grabEnemySet].obj];
        if (partner == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == ACTOR_TYPE_PLAYER && ((EnemyGrabSlotView *)partner)->targetSlot != o->kind) {
            o->act[2] = 0xFF;
        }
        if (!Enemy_HasActionTwoFlag(partner) || cg->grabSignal == 6) {
            if (o->act[2] < 5) {
                o->act[2] = 0xFF;
            }
        }
    }
    /* (Online) tell the other players when the piece changed. */
    if (o->act[2] != prevStep) {
        Char_SendUpdate(o, 1); /* (online) tell the other players' machines (update kind 1) */
    }
    switch (o->act[2]) {
    default:
        return;
    case 0:
        o->act[2]++; /* on to the next piece */
        cg->grabLock = 0xB0;
        cg->grabInitFlag = 1;
        Char_SaveStart(o); /* remember where it stands as this begins */
        cg->grabTimer = 0;
        cg->grabSignal = 0;
        cg->grabSubFlag = 0;
        /* Find the enemy that asked for this grab. If there is none, back to standing. */
        grabber = (CharPairedGrabView *)Char_Get(cg->grabReqType, cg->grabReqSlot);
        if (grabber == NULL) {
            cg->grabLock = 0;
            cg->hurtFlags &= ~1;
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
        /* Tie the two together: each notes the other; the enemy is told the grab has started (signal 1) and which kind
           it is. */
        cg->grabPartner = grabber;
        cg->grabEnemySet = grabber->charId;
        grabber->grabActive = 1;
        grabber->grabSignal = 1;
        grabber->grabEnemySet = o->kind;
        grabber->grabPartner = o;
        grabber->grabResponseKind = 7;
        cg->vel[0] = 0.0f;
        cg->vel[1] = 0.0f;
        cg->vel[2] = 0.0f;
        break;
    case 1:
        o->act[2]++; /* on to the next piece */
    case 2:
        o->act[2]++; /* on to the next piece */
        o->timer1 = 0;
        o->timer2 = 0;
        /* set two options on the first animation layer (bits 2 and 0x80; not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD440[cg->sex * 2]);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        Char_TakeHitByKind(o, 14); /* the grab hurts: take the damage for this kind of hit */
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 14); /* the grab hurts: take the damage for this kind of hit */
            o->act[2]++;
        }
        break;
    case 4:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 15); /* the grab hurts: take the damage for this kind of hit */
        }
        /* The enemy lets go (signal 0x63). */
        if (cg->grabSignal == 0x63) {
            cg->grabSignal = 0;
            o->act[2] = 6;
        }
        break;
    case 5:
        /* Tell the enemy the character is coming free (signal 4). */
        ((CharPairedGrabView *)partner)->grabSignal = 4;
        /* set two options on the first animation layer (bits 2 and 0x80; not known yet) */
        or_primary_motion_track_flags_82(o);
        o->act[2] = 6;
    case 6:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 7:
        o->act[2]++; /* on to the next piece */
        /* set two options on the first animation layer (bits 2 and 0x80; not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD440[cg->sex * 2 + 1]);
        break;
    case 8:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF: /* the end: one second safe from hits, then back to standing */
        cg->hitOffTimer = gOptions.halfRate ? 30 : 60;
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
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


/* Action 5, grab kind 17: the character's side.

   What the player sees: the character is held up off the floor, at an angle from the enemy, until the enemy lets go and
   it drops to the floor.
   When the game runs it: once a frame while the character is held in this kind of grab.
   In: o, the character. Out: nothing; at the end it is back on its feet (safe from hits for one second), knocked down,
   or dead.

   Games: File 1 only.
   Versions: Japanese. */
void Char_StepPairedGrab17(DrawObjFull *o) {
    CharPairedGrabView *cg = (CharPairedGrabView *)o;
    Thing *partner = NULL;
    u8 floorKind = 0;
    u8 prevStep = o->act[2];
    CharPairedGrabView *grabber;
    PairedGrabVec3 localOfs;
    f32 floorY;

    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, its animation moves it unscaled,
       flag 0x10 (not known yet) */
    cg->moveFlags |= 0x1F;
    cg->hitOffTimer = 0xFF;
    /* A change of animation ordered from outside ends the grab: back to standing. */
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return;
    }
    /* After the first frame, check on the enemy: if it is gone, has another victim, or is no longer in its grab, jump
       to the end (0xFF) or to the letting-go piece. */
    if (o->act[2] != 0) {
        partner = &gEnemyPool[gEnemySets[cg->grabEnemySet].obj];
        if (partner == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == ACTOR_TYPE_PLAYER && ((EnemyGrabSlotView *)partner)->targetSlot != o->kind) {
            o->act[2] = 0xFF;
        }
        if (!Enemy_HasActionTwoFlag(partner) || cg->grabSignal == 6) {
            o->act[2] = 0xFF;
        }
    }
    /* (Online) tell the other players when the piece changed. */
    if (o->act[2] != prevStep) {
        Char_SendUpdate(o, 1); /* (online) tell the other players' machines (update kind 1) */
    }
    switch (o->act[2]) {
    default:
        return;
    case 0:
        o->act[2]++; /* on to the next piece */
        cg->grabLock = 0xB0;
        cg->grabInitFlag = 1;
        Char_SaveStart(o); /* remember where it stands as this begins */
        cg->grabTimer = 0;
        cg->grabSignal = 0;
        cg->grabSubFlag = 0;
        /* Find the enemy that asked for this grab. If there is none, back to standing. */
        grabber = (CharPairedGrabView *)Char_Get(cg->grabReqType, cg->grabReqSlot);
        if (grabber == NULL) {
            o->act[0] = 1;
            o->act[1] = 0x4A;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            break;
        }
        /* Tie the two together: each notes the other; the enemy is told the grab has started (signal 1) and which kind
           it is. */
        cg->grabPartner = grabber;
        cg->grabEnemySet = grabber->charId;
        grabber->grabActive = 1;
        grabber->grabSignal = 1;
        grabber->grabEnemySet = o->kind;
        grabber->grabPartner = o;
        grabber->grabResponseKind = 0x11;
        cg->vel[0] = 0.0f;
        cg->vel[1] = 0.0f;
        cg->vel[2] = 0.0f;
        break;
    case 1:
        o->act[2]++; /* on to the next piece */
    case 2:
        o->act[2]++; /* on to the next piece */
        /* set two options on the first animation layer (bits 2 and 0x80; not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD4A0[cg->sex * 2]);
        o->rot[1] = partner->rot[1];
        localOfs.v[0] = -47.0f;
        localOfs.v[2] = 192.0f;
        localOfs.v[1] = D_00239DD0;
        transform_local_offset_by_actor_yaw((DrawObjFull *)partner, o->pos, localOfs.v);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 3:
        o->act[2]++; /* on to the next piece */
        Char_TakeHitByKind(o, 0x1E); /* the grab hurts: take the damage for this kind of hit */
    case 4:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 0x1F); /* the grab hurts: take the damage for this kind of hit */
        }
        /* The enemy lets go (signal 0x63). */
        if (cg->grabSignal == 0x63) {
            cg->grabSignal = 0;
            o->act[2] = 6;
            /* set two options on the first animation layer (bits 2 and 0x80; not known yet) */
            or_primary_motion_track_flags_82(o);
            Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD4A0[cg->sex * 2 + 1]);
            o->rot[1] = partner->rot[1];
            localOfs.v[0] = -47.0f;
            localOfs.v[2] = 192.0f;
            localOfs.v[1] = D_00239DD0;
            transform_local_offset_by_actor_yaw((DrawObjFull *)partner, o->pos, localOfs.v);
        }
        break;
    case 5:
        /* Tell the enemy the character is coming free (signal 4). */
        ((CharPairedGrabView *)partner)->grabSignal = 4;
        o->act[2]++; /* on to the next piece */
        /* set two options on the first animation layer (bits 2 and 0x80; not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD4A0[cg->sex * 2 + 1]);
        o->rot[1] = partner->rot[1];
        localOfs.v[0] = -47.0f;
        localOfs.v[2] = 192.0f;
        localOfs.v[1] = D_00239DD0;
        transform_local_offset_by_actor_yaw((DrawObjFull *)partner, o->pos, localOfs.v);
        break;
    case 6:
        floorY = Coll_GetFloorHeight(o->pos, &floorKind, 3);
        if (floorKind == 3 && o->pos[1] <= floorY) {
            o->act[2]++; /* on to the next piece */
        } else {
            Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        }
        break;
    case 7:
        o->act[2]++; /* on to the next piece */
        /* set two options on the first animation layer (bits 2 and 0x80; not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, 0x1048, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 8:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            cg->netStatusFlags |= 0x120;
            Char_DropHeldItems(o, 0); /* drop what it holds */
            cg->grabLock = 0xA0;
            o->act[0] = 4;
            o->act[1] = 6;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            cg->netStatusFlags |= 0x1000;
            Char_SendUpdate(o, 1); /* (online) tell the other players' machines (update kind 1) */
            cg->vel[0] = 0.0f;
            cg->vel[1] = 0.0f;
            cg->vel[2] = 0.0f;
        }
        break;
    case 0xFF: /* the end: one second safe from hits, then back to standing */
        cg->hitOffTimer = gOptions.halfRate ? 30 : 60;
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        break;
    }
}


/* Action 5, grab kind 19: the character's side.

   What the player sees: the character is held at a set offset from the enemy and is then dropped to the floor, dead
   (action 4).
   When the game runs it: once a frame while the character is held in this kind of grab.
   In: o, the character. Out: nothing; at the end it is back on its feet (safe from hits for one second), knocked down,
   or dead.

   Games: File 1 only.
   Versions: Japanese. */
void Char_StepPairedGrab19(DrawObjFull *o) {
    CharPairedGrabView *cg = (CharPairedGrabView *)o;
    Thing *partner = NULL;
    u8 floorKind = 0;
    u8 prevStep = o->act[2];
    CharPairedGrabView *grabber;
    PairedGrabVec3 localOfs;
    f32 floorY;

    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, its animation moves it unscaled,
       flag 0x10 (not known yet) */
    cg->moveFlags |= 0x1F;
    cg->hitOffTimer = 0xFF;
    /* A change of animation ordered from outside ends the grab: back to standing. */
    if (Char_TakeMotionChange(o)) {
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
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
    /* After the first frame, check on the enemy: if it is gone, has another victim, or is no longer in its grab, jump
       to the end (0xFF) or to the letting-go piece. */
    if (o->act[2] != 0) {
        partner = &gEnemyPool[gEnemySets[cg->grabEnemySet].obj];
        if (partner == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == ACTOR_TYPE_PLAYER && ((EnemyGrabSlotView *)partner)->targetSlot != o->kind) {
            o->act[2] = 0xFF;
        }
        if (!Enemy_HasActionTwoFlag(partner) || cg->grabSignal == 6) {
            o->act[2] = 0xFF;
        }
    }
    /* (Online) tell the other players when the piece changed. */
    if (o->act[2] != prevStep) {
        Char_SendUpdate(o, 1); /* (online) tell the other players' machines (update kind 1) */
    }
    switch (o->act[2]) {
    default:
        return;
    case 0:
        o->act[2]++; /* on to the next piece */
        cg->grabLock = 0xB0;
        cg->grabInitFlag = 1;
        Char_SaveStart(o); /* remember where it stands as this begins */
        cg->grabTimer = 0;
        cg->grabSignal = 0;
        cg->grabSubFlag = 0;
        /* Find the enemy that asked for this grab. If there is none, back to standing. */
        grabber = (CharPairedGrabView *)Char_Get(cg->grabReqType, cg->grabReqSlot);
        if (grabber == NULL) {
            cg->grabLock = 0;
            cg->hurtFlags &= ~1;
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
        /* Tie the two together: each notes the other; the enemy is told the grab has started (signal 1) and which kind
           it is. */
        cg->grabPartner = grabber;
        cg->grabEnemySet = grabber->charId;
        grabber->grabActive = 1;
        grabber->grabSignal = 1;
        grabber->grabEnemySet = o->kind;
        grabber->grabPartner = o;
        grabber->grabResponseKind = 0x13;
        cg->vel[0] = 0.0f;
        cg->vel[1] = 0.0f;
        cg->vel[2] = 0.0f;
        break;
    case 1:
        o->act[2]++; /* on to the next piece */
    case 2:
        o->act[2]++; /* on to the next piece */
        /* set two options on the first animation layer (bits 2 and 0x80; not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD4C0[cg->sex * 2]);
        o->rot[1] = partner->rot[1];
        localOfs.v[0] = -20.0f;
        localOfs.v[2] = 209.0f;
        localOfs.v[1] = D_0023AC94;
        transform_local_offset_by_actor_yaw((DrawObjFull *)partner, o->pos, localOfs.v);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 3:
        o->act[2]++; /* on to the next piece */
        Char_TakeHitByKind(o, 0x20); /* the grab hurts: take the damage for this kind of hit */
    case 4:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 0x21); /* the grab hurts: take the damage for this kind of hit */
        }
        /* The enemy lets go (signal 0x63). */
        if (cg->grabSignal == 0x63) {
            cg->grabSignal = 0;
            o->act[2] = 6;
            /* set two options on the first animation layer (bits 2 and 0x80; not known yet) */
            or_primary_motion_track_flags_82(o);
            Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD4C0[cg->sex * 2 + 1]);
            o->rot[1] = partner->rot[1];
            localOfs.v[0] = -35.0f;
            localOfs.v[1] = 128.0f;
            localOfs.v[2] = 211.0f;
            transform_local_offset_by_actor_yaw((DrawObjFull *)partner, o->pos, localOfs.v);
        }
        break;
    case 5:
        /* Tell the enemy the character is coming free (signal 4). */
        ((CharPairedGrabView *)partner)->grabSignal = 4;
        o->act[2]++; /* on to the next piece */
        /* set two options on the first animation layer (bits 2 and 0x80; not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD4C0[cg->sex * 2 + 1]);
        o->rot[1] = partner->rot[1];
        localOfs.v[0] = -35.0f;
        localOfs.v[1] = 128.0f;
        localOfs.v[2] = 211.0f;
        transform_local_offset_by_actor_yaw((DrawObjFull *)partner, o->pos, localOfs.v);
        break;
    case 6:
        floorY = Coll_GetFloorHeight(o->pos, &floorKind, 3);
        if (floorKind == 3 && o->pos[1] <= floorY) {
            o->act[2]++; /* on to the next piece */
        } else {
            Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        }
        break;
    case 7:
        o->act[2]++; /* on to the next piece */
        /* set two options on the first animation layer (bits 2 and 0x80; not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, 0x1048, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 8:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            cg->netStatusFlags |= 0x120;
            Char_DropHeldItems(o, 0); /* drop what it holds */
            cg->grabLock = 0xA0;
            o->act[0] = 4;
            o->act[1] = 4;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            Char_SendUpdate(o, 1); /* (online) tell the other players' machines (update kind 1) */
            cg->vel[0] = 0.0f;
            cg->vel[1] = 0.0f;
            cg->vel[2] = 0.0f;
        }
        break;
    case 0xFF: /* the end: one second safe from hits, then back to standing */
        cg->hitOffTimer = gOptions.halfRate ? 30 : 60;
        Coll_GetFloorHeight(o->pos, &floorKind, 3);
        if (floorKind == 3) {
            o->act[0] = 1;
            o->act[1] = 0x4A;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
        } else {
            cg->grabLock = 0;
            cg->hurtFlags &= ~1;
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


/* Action 5, grab kind 11: the character's side.

   What the player sees: the character faces the way the enemy faces and goes through two stages of the hold (the enemy
   signals each with 0x62) before the end.
   When the game runs it: once a frame while the character is held in this kind of grab.
   In: o, the character. Out: nothing; at the end it is back on its feet (safe from hits for one second), knocked down,
   or dead.

   Games: File 1 only.
   Versions: Japanese. */
void Char_StepPairedGrab11(DrawObjFull *o) {
    CharPairedGrabView *cg = (CharPairedGrabView *)o;
    Thing *partner = NULL;
    u8 prevStep = o->act[2];

    /* Every frame: nothing can hit it, and its animation moves it unscaled. */
    cg->moveFlags |= 0xC;
    cg->hitOffTimer = 0xFF;
    /* A change of animation ordered from outside ends the grab: back to standing. */
    if (Char_TakeMotionChange(o)) {
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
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
    /* After the first frame, check on the enemy: if it is gone, has another victim, or is no longer in its grab, jump
       to the end (0xFF) or to the letting-go piece. */
    if (o->act[2] != 0) {
        partner = &gEnemyPool[gEnemySets[cg->grabEnemySet].obj];
        if (partner == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == ACTOR_TYPE_PLAYER && ((EnemyGrabSlotView *)partner)->targetSlot != o->kind) {
            o->act[2] = 0xFF;
        }
        if (!Enemy_HasActionTwoFlag(partner) || cg->grabSignal == 6) {
            switch (o->act[2]) {
            case 0:
            case 1:
            case 2:
                o->act[2] = 0xFF;
                break;
            case 3:
                if (cg->grabSignal != 0x63) {
                    o->act[2] = 0xFF;
                }
                break;
            }
        }
    }
    /* (Online) tell the other players when the piece changed. */
    if (o->act[2] != prevStep) {
        Char_SendUpdate(o, 1); /* (online) tell the other players' machines (update kind 1) */
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        cg->grabLock = 0xB0;
        cg->grabInitFlag = 1;
        Char_SaveStart(o); /* remember where it stands as this begins */
        cg->grabTimer = 0;
        cg->grabSignal = 0;
        cg->grabSubFlag = 0;
        o->timer0 = 0;
        partner = Char_Get(cg->grabReqType, cg->grabReqSlot);
        if (partner == NULL) {
            cg->grabLock = 0;
            cg->hurtFlags &= ~1;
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
        cg->grabPartner = partner;
        cg->grabEnemySet = ((CharPairedGrabView *)partner)->charId;
        ((CharPairedGrabView *)partner)->grabActive = 1;
        ((CharPairedGrabView *)partner)->grabSignal = 1;
        ((CharPairedGrabView *)partner)->grabEnemySet = o->kind;
        ((CharPairedGrabView *)partner)->grabPartner = o;
        ((CharPairedGrabView *)partner)->grabResponseKind = 11;
        ((CharPairedGrabView *)partner)->partnerOfs.v[0] = 0.0f;
        ((CharPairedGrabView *)partner)->partnerOfs.v[1] = 0.0f;
        ((CharPairedGrabView *)partner)->partnerOfs.v[2] = 0.0f;
        o->rot[1] = partner->rot[1];
        cg->vel[0] = 0.0f;
        cg->vel[1] = 0.0f;
        cg->vel[2] = 0.0f;
        /* set two options on the first animation layer (bits 2 and 0x80; not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD530[cg->sex * 6]);
        break;
    case 1:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        /* The enemy has reached the next stage of the hold (signal 0x62). */
        if (cg->grabSignal == 0x62) {
            cg->grabSignal = 0;
            o->act[2]++; /* on to the next piece */
            /* set two options on the first animation layer (bits 2 and 0x80; not known yet) */
            or_primary_motion_track_flags_82(o);
            Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD530[cg->sex * 6 + 1]);
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        /* The enemy has reached the next stage of the hold (signal 0x62). */
        if (cg->grabSignal == 0x62) {
            cg->grabSignal = 0;
            o->act[2]++; /* on to the next piece */
            /* set two options on the first animation layer (bits 2 and 0x80; not known yet) */
            or_primary_motion_track_flags_82(o);
            Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD530[cg->sex * 6 + 2]);
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            Char_TakeHitByKind(o, 0x14); /* the grab hurts: take the damage for this kind of hit */
        }
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            Char_TakeHitByKind(o, 0x15); /* the grab hurts: take the damage for this kind of hit */
        }
        if (cg->hp < 2) {
            o->act[2] = 8;
        } else if (cg->grabSignal == 0x63) {
            cg->grabSignal = 0;
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 4:
        o->act[2]++; /* on to the next piece */
        /* Tell the enemy the character is coming free (signal 4). */
        ((CharPairedGrabView *)partner)->grabSignal = 4;
        /* set two options on the first animation layer (bits 2 and 0x80; not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 8.0f, &D_006DD530[cg->sex * 6 + 4]);
        break;
    case 5:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 6:
        o->act[2]++; /* on to the next piece */
        /* set two options on the first animation layer (bits 2 and 0x80; not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 8.0f, &D_006DD530[cg->sex * 6 + 5]);
        /* Tell the enemy it is being thrown off (signal 5). */
        ((CharPairedGrabView *)partner)->grabSignal = 5;
        break;
    case 7:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 8:
        o->act[2]++; /* on to the next piece */
        cg->hp = 0; /* no health left */
        /* Tell the enemy the character is coming free (signal 4). */
        ((CharPairedGrabView *)partner)->grabSignal = 4;
        /* set two options on the first animation layer (bits 2 and 0x80; not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD530[cg->sex * 6 + 3]);
        break;
    case 9:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            cg->netStatusFlags &= ~0x40000;
            /* Dead: a partner drops its items and goes to action 4; a player goes to its ending. */
            if (o->type == ACTOR_TYPE_NPC) {
                Char_DropHeldItems(o, 0); /* drop what it holds */
                cg->grabLock = 0xA0;
                o->act[0] = 4;
                o->act[1] = 0;
                o->act[2] = 10;
                o->act[3] = 0;
                Char_SaveStart(o); /* remember where it stands as this begins */
                Char_SendUpdate(o, 1); /* (online) tell the other players' machines (update kind 1) */
            } else {
                Char_PickEndAction(o, 10);
            }
        }
        break;
    case 0xFF: /* the end: one second safe from hits, then back to standing */
        cg->hitOffTimer = gOptions.halfRate ? 30 : 60;
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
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
    if (partner != NULL) {
        ((CharPairedGrabView *)partner)->partnerOfs = ((CharPairedGrabView *)o)->grabExportOfs;
    }
}


/* Action 5, grab kind 12: the character's side.

   What the player sees: the character faces the enemy and goes through one stage of the hold (signal 0x62) before the
   end.
   When the game runs it: once a frame while the character is held in this kind of grab.
   In: o, the character. Out: nothing; at the end it is back on its feet (safe from hits for one second), knocked down,
   or dead.

   Games: File 1 only.
   Versions: Japanese. */
void Char_StepPairedGrab12(DrawObjFull *o) {
    CharPairedGrabView *cg = (CharPairedGrabView *)o;
    Thing *partner = NULL;
    u8 prevStep = o->act[2];

    /* Every frame: nothing can hit it, and its animation moves it unscaled. */
    cg->moveFlags |= 0xC;
    cg->hitOffTimer = 0xFF;
    /* A change of animation ordered from outside ends the grab: back to standing. */
    if (Char_TakeMotionChange(o)) {
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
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
    /* After the first frame, check on the enemy: if it is gone, has another victim, or is no longer in its grab, jump
       to the end (0xFF) or to the letting-go piece. */
    if (o->act[2] != 0) {
        partner = &gEnemyPool[gEnemySets[cg->grabEnemySet].obj];
        if (partner == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == ACTOR_TYPE_PLAYER && ((EnemyGrabSlotView *)partner)->targetSlot != o->kind) {
            o->act[2] = 0xFF;
        }
        if (!Enemy_HasActionTwoFlag(partner) || cg->grabSignal == 6) {
            switch (o->act[2]) {
            case 0:
            case 1:
                o->act[2] = 0xFF;
                break;
            case 2:
            case 3:
                if (cg->grabSignal != 0x63) {
                    o->act[2] = 0xFF;
                }
                break;
            }
        }
    }
    /* (Online) tell the other players when the piece changed. */
    if (o->act[2] != prevStep) {
        Char_SendUpdate(o, 1); /* (online) tell the other players' machines (update kind 1) */
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        cg->grabLock = 0xB0;
        cg->grabInitFlag = 1;
        Char_SaveStart(o); /* remember where it stands as this begins */
        cg->grabTimer = 0;
        cg->grabSignal = 0;
        cg->grabSubFlag = 0;
        o->timer0 = 0;
        partner = Char_Get(cg->grabReqType, cg->grabReqSlot);
        if (partner == NULL) {
            cg->grabLock = 0;
            cg->hurtFlags &= ~1;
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
        cg->grabPartner = partner;
        cg->grabEnemySet = ((CharPairedGrabView *)partner)->charId;
        ((CharPairedGrabView *)partner)->grabActive = 1;
        ((CharPairedGrabView *)partner)->grabSignal = 1;
        ((CharPairedGrabView *)partner)->grabEnemySet = o->kind;
        ((CharPairedGrabView *)partner)->grabPartner = o;
        ((CharPairedGrabView *)partner)->grabResponseKind = 12;
        ((CharPairedGrabView *)partner)->partnerOfs.v[0] = 0.0f;
        ((CharPairedGrabView *)partner)->partnerOfs.v[1] = 0.0f;
        ((CharPairedGrabView *)partner)->partnerOfs.v[2] = 0.0f;
        o->rot[1] = partner->rot[1] + 0x8000;
        cg->vel[0] = 0.0f;
        cg->vel[1] = 0.0f;
        cg->vel[2] = 0.0f;
        /* set two options on the first animation layer (bits 2 and 0x80; not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD590[cg->sex * 5]);
        break;
    case 1:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        /* The enemy has reached the next stage of the hold (signal 0x62). */
        if (cg->grabSignal == 0x62) {
            cg->grabSignal = 0;
            o->act[2]++; /* on to the next piece */
            /* set two options on the first animation layer (bits 2 and 0x80; not known yet) */
            or_primary_motion_track_flags_82(o);
            Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD590[cg->sex * 5 + 1]);
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            Char_TakeHitByKind(o, 0x16); /* the grab hurts: take the damage for this kind of hit */
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 0x17); /* the grab hurts: take the damage for this kind of hit */
        }
        /* The enemy lets go (signal 0x63). */
        if (cg->grabSignal == 0x63) {
            cg->grabSignal = 0;
            o->act[2] = 7;
        }
        break;
    case 3:
        o->act[2]++; /* on to the next piece */
        /* Tell the enemy the character is coming free (signal 4). */
        ((CharPairedGrabView *)partner)->grabSignal = 4;
        /* set two options on the first animation layer (bits 2 and 0x80; not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, -8.0f, &D_006DD590[cg->sex * 5 + 3]);
        break;
    case 4:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 5:
        o->act[2]++; /* on to the next piece */
        /* set two options on the first animation layer (bits 2 and 0x80; not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, -8.0f, &D_006DD590[cg->sex * 5 + 4]);
        /* Tell the enemy it is being thrown off (signal 5). */
        ((CharPairedGrabView *)partner)->grabSignal = 5;
        break;
    case 6:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 7:
        o->act[2]++; /* on to the next piece */
        cg->hp = 0; /* no health left */
        /* Tell the enemy the character is coming free (signal 4). */
        ((CharPairedGrabView *)partner)->grabSignal = 4;
        /* set two options on the first animation layer (bits 2 and 0x80; not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD590[cg->sex * 5 + 2]);
        break;
    case 8:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            cg->netStatusFlags &= ~0x40000;
            /* Dead: a partner drops its items and goes to action 4; a player goes to its ending. */
            if (o->type == ACTOR_TYPE_NPC) {
                Char_DropHeldItems(o, 0); /* drop what it holds */
                cg->grabLock = 0xA0;
                o->act[0] = 4;
                o->act[1] = 0;
                o->act[2] = 10;
                o->act[3] = 0;
                Char_SaveStart(o); /* remember where it stands as this begins */
                Char_SendUpdate(o, 1); /* (online) tell the other players' machines (update kind 1) */
            } else {
                Char_PickEndAction(o, 10);
            }
        }
        break;
    case 0xFF: /* the end: one second safe from hits, then back to standing */
        cg->hitOffTimer = gOptions.halfRate ? 30 : 60;
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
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
    if (partner != NULL) {
        ((CharPairedGrabView *)partner)->partnerOfs = ((CharPairedGrabView *)o)->grabExportOfs;
    }
}


/* Action 5, grab kind 18: the character's side.

   What the player sees: the character is pulled to bone 29 of the enemy's skeleton, facing away from it, then thrown
   down and left knocked down.
   When the game runs it: once a frame while the character is held in this kind of grab.
   In: o, the character. Out: nothing; at the end it is back on its feet (safe from hits for one second), knocked down,
   or dead.

   Games: File 1 only.
   Versions: Japanese. */
void Char_StepPairedGrab18(DrawObjFull *o) {
    CharPairedGrabView *cg = (CharPairedGrabView *)o;
    Thing *partner = NULL;
    u8 prevStep = o->act[2];
    CharPairedGrabView *grabber;
    f32 ratio;
    Vec3 goal;
    Vec3 diff;
    f32 stepY;
    s16 goalYaw;

    /* Every frame: nothing can hit it, and its animation moves it unscaled. */
    cg->moveFlags |= 0xC;
    cg->hitOffTimer = 0xFF;
    /* A change of animation ordered from outside ends the grab: back to standing. */
    if (Char_TakeMotionChange(o)) {
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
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
    /* After the first frame, check on the enemy: if it is gone, has another victim, or is no longer in its grab, jump
       to the end (0xFF) or to the letting-go piece. */
    if (o->act[2] != 0) {
        partner = &gEnemyPool[gEnemySets[cg->grabEnemySet].obj];
        if (partner == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == ACTOR_TYPE_PLAYER && ((EnemyGrabSlotView *)partner)->targetSlot != o->kind) {
            o->act[2] = 0xFF;
        }
        if (!Enemy_HasActionTwoFlag(partner)) {
            if (o->act[2] < 5) {
                o->act[2] = 5;
            }
        }
        if (cg->grabSignal == 6 && o->act[2] == 4 && !(cg->track0Frame < cg->track0End)) {
            o->act[2] = 5;
        }
    }
    /* (Online) tell the other players when the piece changed. */
    if (o->act[2] != prevStep) {
        Char_SendUpdate(o, 1); /* (online) tell the other players' machines (update kind 1) */
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        cg->grabLock = 0xB0;
        cg->grabInitFlag = 1;
        Char_SaveStart(o); /* remember where it stands as this begins */
        cg->grabTimer = 0;
        cg->grabSignal = 0;
        cg->grabSubFlag = 0;
        /* Find the enemy that asked for this grab. If there is none, back to standing. */
        grabber = (CharPairedGrabView *)Char_Get(cg->grabReqType, cg->grabReqSlot);
        if (grabber == NULL) {
            cg->grabLock = 0;
            cg->hurtFlags &= ~1;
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
        /* Tie the two together: each notes the other; the enemy is told the grab has started (signal 1) and which kind
           it is. */
        cg->grabPartner = grabber;
        cg->grabEnemySet = grabber->charId;
        grabber->grabActive = 1;
        grabber->grabSignal = 1;
        grabber->grabEnemySet = o->kind;
        grabber->grabPartner = o;
        grabber->grabResponseKind = 0x12;
        cg->vel[0] = 0.0f;
        cg->vel[1] = 0.0f;
        cg->vel[2] = 0.0f;
        break;
    case 1:
        o->act[2]++; /* on to the next piece */
    case 2:
        o->act[2]++; /* on to the next piece */
        o->timer1 = 0;
        /* set two options on the first animation layer (bits 2 and 0x80; not known yet) */
        or_primary_motion_track_flags_82(o);
        diff.x = partner->pos[0] - o->pos[0];
        diff.y = partner->pos[1] - o->pos[1];
        diff.z = partner->pos[2] - o->pos[2];
        ((PairedGrabVec3 *)&diff)->v[1] = 0.0f;
        ratio = flAbs(flvecCalcLength(&diff)) / 150.0f;
        ratio = (ratio > 1.0f) ? 1.0f : ratio;
        flvecNormalize(((PairedGrabVec3 *)&diff)->v);
        Char_BlendTwoMotions(o, &D_006DD5E0[cg->sex * 3], &D_006DD5E0[cg->sex * 3 + 1], 1.0f - ratio);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        goal.x = ((GrabJointPosView **)((Slot1468 *)partner->model)->blockTable)[29]->x;
        goal.z = ((GrabJointPosView **)((Slot1468 *)partner->model)->blockTable)[29]->z;
        goal.y = o->pos[1];
        interpolate_position_smooth(o->pos, o->pos, &goal.x, 1.0f, 2.0f);
        goalYaw = partner->rot[1] + 0x8000;
        Angle_Ease(&o->rot[1], &o->rot[1], &goalYaw, 1.0f, 2.0f);
        break;
    case 3:
        o->act[2]++; /* on to the next piece */
        advance_four_tracks_then_blend(
            o, 1.0f, cg->blendWeight);
        Char_TakeHitByKind(o, 0x22); /* the grab hurts: take the damage for this kind of hit */
        goal.x = ((GrabJointPosView **)((Slot1468 *)partner->model)->blockTable)[29]->x;
        goal.z = ((GrabJointPosView **)((Slot1468 *)partner->model)->blockTable)[29]->z;
        goal.y = o->pos[1];
        interpolate_position_smooth(o->pos, o->pos, &goal.x, 1.0f, 2.0f);
        goalYaw = partner->rot[1] + 0x8000;
        Angle_Ease(&o->rot[1], &o->rot[1], &goalYaw, 1.0f, 2.0f);
        break;
    case 4:
        if ((u8)advance_four_tracks_then_blend(
                o, 1.0f, cg->blendWeight) == 2) {
            Char_TakeHitByKind(o, 0x23); /* the grab hurts: take the damage for this kind of hit */
        }
        o->pos[0] = ((GrabJointPosView **)((Slot1468 *)partner->model)->blockTable)[29]->x;
        o->pos[2] = ((GrabJointPosView **)((Slot1468 *)partner->model)->blockTable)[29]->z;
        /* The enemy lets go (signal 0x63). */
        if (cg->grabSignal == 0x63) {
            cg->grabSignal = 0;
            o->act[2]++; /* on to the next piece */
        }
        goalYaw = partner->rot[1] + 0x8000;
        Angle_Ease(&o->rot[1], &o->rot[1], &goalYaw, 1.0f, 2.0f);
        break;
    case 5:
        /* Tell the enemy the character is coming free (signal 4). */
        ((CharPairedGrabView *)partner)->grabSignal = 4;
        /* set two options on the first animation layer (bits 2 and 0x80; not known yet) */
        or_primary_motion_track_flags_82(o);
        o->act[2]++; /* on to the next piece */
        o->rot[1] = partner->rot[1] + 0x8000;
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD5E0[cg->sex * 3 + 2]);
        ((CharPairedGrabView *)o)->contactFlags &= ~1;
        Sound_StartFromBank((SndOwner *)o, 0xCB, 0);
        break;
    case 6:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 7:
        o->act[2]++; /* on to the next piece */
        Char_StartMotion(o, 0x1042, 0.0f, 10.0f);
        ((CharPairedGrabView *)o)->contactFlags |= 1;
        o->timer0 = gOptions.halfRate ? 20 : 40;
        ((CharPairedGrabView *)o)->recoilY = -16.0f;
        stepY = ((CharPairedGrabView *)o)->recoilY / (f32)o->timer0;
        ((CharPairedGrabView *)o)->recoilStepY = stepY;
        ((CharPairedGrabView *)o)->recoilY -= stepY;
        ((CharPairedGrabView *)o)->recoilCurY = ((CharPairedGrabView *)o)->recoilY;
        o->timer0--;
        cg->hurtFlags |= 1;
        ((CharPairedGrabView *)o)->grabFxTimer = 0;
        ((CharPairedGrabView *)o)->grabFxRate = 1.0f / (gOptions.halfRate ? cg->track0Speed / 2.0f : cg->track0Speed);
        Effect_Spawn41AtActor(o);
        break;
    case 8:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        if (o->timer0 != 0) {
            cg->recoilY -= (--o->timer0 != 0) ? cg->recoilStepY : cg->recoilY;
            ((CharPairedGrabView *)o)->recoilCurY = ((CharPairedGrabView *)o)->recoilY;
        }
        break;
    case 0xFF: /* the end: one second safe from hits, then back to standing */
        cg->hitOffTimer = gOptions.halfRate ? 30 : 60;
        Char_KnockDown(o);
        break;
    }
}


/* Action 5, grab kind 21: the character's side.

   What the player sees: the character plays the grab's animation facing the way the enemy faces; how it comes out of it
   depends on the kind of floor it is on.
   When the game runs it: once a frame while the character is held in this kind of grab.
   In: o, the character. Out: nothing; at the end it is back on its feet (safe from hits for one second), knocked down,
   or dead.

   Games: File 1 only.
   Versions: Japanese. */
void Char_StepPairedGrab21(DrawObjFull *o) {
    CharPairedGrabView *cg = (CharPairedGrabView *)o;
    Thing *partner = NULL;
    u8 floorKind = 0;
    u8 prevStep = o->act[2];

    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, its animation moves it unscaled,
       flag 0x10 (not known yet) */
    cg->moveFlags |= 0x1F;
    cg->hitOffTimer = 0xFF;
    /* A change of animation ordered from outside ends the grab: back to standing. */
    if (Char_TakeMotionChange(o)) {
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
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
    /* After the first frame, check on the enemy: if it is gone, has another victim, or is no longer in its grab, jump
       to the end (0xFF) or to the letting-go piece. */
    if (o->act[2] != 0) {
        partner = &gEnemyPool[gEnemySets[cg->grabEnemySet].obj];
        if (partner == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == ACTOR_TYPE_PLAYER && ((EnemyGrabSlotView *)partner)->targetSlot != o->kind) {
            o->act[2] = 0xFF;
        }
    }
    /* (Online) tell the other players when the piece changed. */
    if (o->act[2] != prevStep) {
        Char_SendUpdate(o, 1); /* (online) tell the other players' machines (update kind 1) */
    }
    switch (o->act[2]) {
    default:
        return;
    case 0:
        o->act[2]++; /* on to the next piece */
        cg->grabLock = 0xB0;
        cg->grabInitFlag = 1;
        Char_SaveStart(o); /* remember where it stands as this begins */
        cg->grabTimer = 0;
        cg->grabSignal = 0;
        cg->grabSubFlag = 0;
        partner = (Thing *)Char_Get(cg->grabReqType, cg->grabReqSlot);
        if (partner == NULL) {
            cg->grabLock = 0;
            cg->hurtFlags &= ~1;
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
        cg->grabPartner = partner;
        cg->grabEnemySet = ((CharPairedGrabView *)partner)->charId;
        ((CharPairedGrabView *)partner)->grabActive = 1;
        ((CharPairedGrabView *)partner)->grabSignal = 1;
        ((CharPairedGrabView *)partner)->grabEnemySet = o->kind;
        ((CharPairedGrabView *)partner)->grabPartner = o;
        ((CharPairedGrabView *)partner)->grabResponseKind = 0x15;
        o->rot[1] = partner->rot[1];
        cg->vel[0] = 0.0f;
        cg->vel[1] = 0.0f;
        cg->vel[2] = 0.0f;
    case 1:
        o->act[2]++; /* on to the next piece */
    case 2:
        o->act[2]++; /* on to the next piece */
        /* set two options on the first animation layer (bits 2 and 0x80; not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD610[cg->sex * 2]);
        o->rot[1] = partner->rot[1];
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 3:
        o->act[2]++; /* on to the next piece */
    case 4:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 5:
        o->act[2]++; /* on to the next piece */
        o->pos[1] = cg->floorY - 160.0f;
        /* set two options on the first animation layer (bits 2 and 0x80; not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, -32.0f, &D_006DD610[cg->sex * 2 + 1]);
        break;
    case 6:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[0] = 1;
            o->act[1] = 0x4A;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
        }
        break;
    case 0xFF: /* the end: one second safe from hits, then back to standing */
        cg->hitOffTimer = gOptions.halfRate ? 30 : 60;
        Coll_GetFloorHeight(o->pos, &floorKind, 3);
        if (floorKind == 3) {
            o->act[0] = 1;
            o->act[1] = 0x4A;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
        } else {
            cg->grabLock = 0;
            cg->hurtFlags &= ~1;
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


/* Action 5, grab kind 26: the character's side.

   What the player sees: the character is put behind the enemy, 160 units below its last height; how it comes out
   depends on the kind of floor.
   When the game runs it: once a frame while the character is held in this kind of grab.
   In: o, the character. Out: nothing; at the end it is back on its feet (safe from hits for one second), knocked down,
   or dead.

   Games: File 1 only.
   Versions: Japanese. */
void Char_StepPairedGrab26(DrawObjFull *o) {
    CharPairedGrabView *cg = (CharPairedGrabView *)o;
    Thing *partner = NULL;
    u8 floorKind = 0;
    u8 prevStep = o->act[2];
    CharPairedGrabView *grabber;

    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, its animation moves it unscaled,
       flag 0x10 (not known yet) */
    cg->moveFlags |= 0x1F;
    cg->hitOffTimer = 0xFF;
    /* A change of animation ordered from outside ends the grab: back to standing. */
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return;
    }
    /* After the first frame, check on the enemy: if it is gone, has another victim, or is no longer in its grab, jump
       to the end (0xFF) or to the letting-go piece. */
    if (o->act[2] != 0) {
        partner = &gEnemyPool[gEnemySets[cg->grabEnemySet].obj];
        if (partner == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == ACTOR_TYPE_PLAYER && ((EnemyGrabSlotView *)partner)->targetSlot != o->kind) {
            o->act[2] = 0xFF;
        }
        if (!Enemy_HasActionTwoFlag(partner) || cg->grabSignal == 6) {
            o->act[2] = 0xFF;
        }
    }
    /* (Online) tell the other players when the piece changed. */
    if (o->act[2] != prevStep) {
        Char_SendUpdate(o, 1); /* (online) tell the other players' machines (update kind 1) */
    }
    switch (o->act[2]) {
    default:
        return;
    case 0:
        o->act[2]++; /* on to the next piece */
        cg->grabLock = 0xB0;
        cg->grabInitFlag = 1;
        Char_SaveStart(o); /* remember where it stands as this begins */
        cg->grabTimer = 0;
        cg->grabSignal = 0;
        cg->grabSubFlag = 0;
        /* Find the enemy that asked for this grab. If there is none, back to standing. */
        grabber = (CharPairedGrabView *)Char_Get(cg->grabReqType, cg->grabReqSlot);
        if (grabber == NULL) {
            o->act[0] = 1;
            o->act[1] = 0x4A;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            break;
        }
        /* Tie the two together: each notes the other; the enemy is told the grab has started (signal 1) and which kind
           it is. */
        cg->grabPartner = grabber;
        cg->grabEnemySet = grabber->charId;
        grabber->grabActive = 1;
        grabber->grabSignal = 1;
        grabber->grabEnemySet = o->kind;
        grabber->grabPartner = o;
        grabber->grabResponseKind = 0x1A;
        cg->vel[0] = 0.0f;
        cg->vel[1] = 0.0f;
        cg->vel[2] = 0.0f;
    case 1:
        o->act[2]++; /* on to the next piece */
        /* set two options on the first animation layer (bits 2 and 0x80; not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, 0x1010, 0.0f, 2.0f);
        break;
    case 2:
        cg->active1 = 0;
        /* The enemy has reached the next stage of the hold (signal 0x62). */
        if (cg->grabSignal == 0x62) {
            o->act[2]++; /* on to the next piece */
            cg->active1 = 1;
            /* set two options on the first animation layer (bits 2 and 0x80; not known yet) */
            or_primary_motion_track_flags_82(o);
            Char_StartMotionRef(o, 2.0f / (gOptions.halfRate ? 1.0f : 2.0f), 0.0f, &D_006DD6F0[cg->sex * 2 + 1]);
            *(PairedGrabVec3 *)o->pos = *(PairedGrabVec3 *)partner->pos;
            o->rot[1] = partner->rot[1];
        }
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            cg->active1 = 0;
            cg->hp = 0; /* no health left */
            cg->netStatusFlags |= 0x120;
            Char_DropHeldItems(o, 0); /* drop what it holds */
            cg->grabLock = 0xA0;
            o->act[0] = 4;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            cg->netStatusFlags |= 0x1000;
            Char_SendUpdate(o, 1); /* (online) tell the other players' machines (update kind 1) */
            cg->vel[0] = 0.0f;
            cg->vel[1] = 0.0f;
            cg->vel[2] = 0.0f;
        } else {
            *(PairedGrabVec3 *)o->pos = *(PairedGrabVec3 *)partner->pos;
            o->rot[1] = partner->rot[1];
        }
        break;
    case 0xFF: /* the end: one second safe from hits, then back to standing */
        cg->hitOffTimer = gOptions.halfRate ? 30 : 60;
        Coll_GetFloorHeight(o->pos, &floorKind, 3);
        if (floorKind == 3) {
            o->act[0] = 1;
            o->act[1] = 0x4A;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
        } else {
            cg->grabLock = 0;
            cg->hurtFlags &= ~1;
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


/* Action 5, grab kind 6: the character's side.

   What the player sees: the character is eased over 8 frames to a set offset from the enemy and turned to match it, and
   is let go when the enemy signals.
   When the game runs it: once a frame while the character is held in this kind of grab.
   In: o, the character. Out: nothing; at the end it is back on its feet (safe from hits for one second), knocked down,
   or dead.

   Games: File 1 only.
   Versions: Japanese. */
void Char_StepPairedGrab6(DrawObjFull *o) {
    CharPairedGrabView *cg = (CharPairedGrabView *)o;
    Thing *partner = NULL;
    u8 prevStep = o->act[2];
    CharPairedGrabView *grabber;
    PairedGrabVec3 localOfs;

    /* Every frame: nothing can hit it, and its animation moves it unscaled. */
    cg->moveFlags |= 0xC;
    cg->hitOffTimer = 0xFF;
    /* A change of animation ordered from outside ends the grab: back to standing. */
    if (Char_TakeMotionChange(o)) {
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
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
    /* After the first frame, check on the enemy: if it is gone, has another victim, or is no longer in its grab, jump
       to the end (0xFF) or to the letting-go piece. */
    if (o->act[2] != 0) {
        partner = &gEnemyPool[gEnemySets[cg->grabEnemySet].obj];
        if (partner == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == ACTOR_TYPE_PLAYER && ((EnemyGrabSlotView *)partner)->targetSlot != o->kind) {
            o->act[2] = 0xFF;
        }
        if (!Enemy_HasActionTwoFlag(partner) || cg->grabSignal == 6) {
            if (o->act[2] < 5) {
                o->act[2] = 0xFF;
            }
        }
    }
    /* (Online) tell the other players when the piece changed. */
    if (o->act[2] != prevStep) {
        Char_SendUpdate(o, 1); /* (online) tell the other players' machines (update kind 1) */
    }
    switch (o->act[2]) {
    default:
        return;
    case 0:
        o->act[2]++; /* on to the next piece */
        cg->grabLock = 0xB0;
        cg->grabInitFlag = 1;
        Char_SaveStart(o); /* remember where it stands as this begins */
        cg->grabTimer = 0;
        cg->grabSignal = 0;
        cg->grabSubFlag = 0;
        /* Find the enemy that asked for this grab. If there is none, back to standing. */
        grabber = (CharPairedGrabView *)Char_Get(cg->grabReqType, cg->grabReqSlot);
        if (grabber == NULL) {
            cg->grabLock = 0;
            cg->hurtFlags &= ~1;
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
        /* Tie the two together: each notes the other; the enemy is told the grab has started (signal 1) and which kind
           it is. */
        cg->grabPartner = grabber;
        cg->grabEnemySet = grabber->charId;
        grabber->grabActive = 1;
        grabber->grabSignal = 1;
        grabber->grabEnemySet = o->kind;
        grabber->grabPartner = o;
        grabber->grabResponseKind = 6;
        cg->vel[0] = 0.0f;
        cg->vel[1] = 0.0f;
        cg->vel[2] = 0.0f;
        break;
    case 1:
        o->act[2]++; /* on to the next piece */
    case 2:
        o->act[2]++; /* on to the next piece */
        o->timer1 = 0;
        o->timer2 = 0;
        /* set two options on the first animation layer (bits 2 and 0x80; not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD7B0[cg->sex * 2]);
        ((Vec3 *)&localOfs)->x = 140.0f;
        ((Vec3 *)&localOfs)->z = 0.0f;
        ((Vec3 *)&localOfs)->y = 0.0f;
        flvecApplyMat33_2(&localOfs, ((CharPairedGrabView *)partner)->mtx);
        localOfs.v[0] += ((CharPairedGrabView *)partner)->mtx[3][0];
        localOfs.v[1] += ((CharPairedGrabView *)partner)->mtx[3][1];
        localOfs.v[2] += ((CharPairedGrabView *)partner)->mtx[3][2];
        cg->easeStartPos = *(PairedGrabVec3 *)o->pos;
        cg->easeGoalPos = localOfs;
        o->timer2 = 8;
        interpolate_position_smooth(o->pos, cg->easeStartPos.v, cg->easeGoalPos.v, (f32)(8 - o->timer2), 8.0f);
        if (o->timer2 != 0) {
            o->timer2--;
        }
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 3:
        interpolate_position_smooth(o->pos, cg->easeStartPos.v, cg->easeGoalPos.v, (f32)(8 - o->timer2), 8.0f);
        if (o->timer2 != 0) {
            o->timer2--;
        }
        if (o->timer1 != 0) {
            o->timer1--;
            o->rot[1] += cg->easeStepYaw;
        } else if (Motion_PassesFrame(o, 0, 0.0f, 1.0f)) {
            o->timer1 = (s16)(gOptions.halfRate ? D_0023AC8C / 2.0f : D_0023AC8C);
            cg->easeStepYaw = (s16)((u16)partner->rot[1] - (u16)o->rot[1]) / o->timer1;
        }
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 0x18); /* the grab hurts: take the damage for this kind of hit */
            o->act[2]++;
        }
        break;
    case 4:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 0x19); /* the grab hurts: take the damage for this kind of hit */
        }
        /* The enemy lets go (signal 0x63). */
        if (cg->grabSignal == 0x63) {
            cg->grabSignal = 0;
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 5:
        /* Tell the enemy the character is coming free (signal 4). */
        ((CharPairedGrabView *)partner)->grabSignal = 4;
        /* set two options on the first animation layer (bits 2 and 0x80; not known yet) */
        or_primary_motion_track_flags_82(o);
        o->act[2]++; /* on to the next piece */
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD7B0[cg->sex * 2 + 1]);
        break;
    case 6:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF: /* the end: one second safe from hits, then back to standing */
        cg->hitOffTimer = gOptions.halfRate ? 30 : 60;
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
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


/* Action 5, grab kind 23: the character's side.

   What the player sees: the grab's animation and offset depend on whether the enemy is in front of the character or
   behind; the character is eased into place and let go when the enemy signals.
   When the game runs it: once a frame while the character is held in this kind of grab.
   In: o, the character. Out: nothing; at the end it is back on its feet (safe from hits for one second), knocked down,
   or dead.

   Games: File 1 only.
   Versions: Japanese. */
void Char_StepPairedGrab23(DrawObjFull *o) {
    CharPairedGrabView *cg = (CharPairedGrabView *)o;
    Thing *partner = NULL;
    u8 prevStep = o->act[2];
    CharPairedGrabView *grabber;
    PairedGrabVec3 localOfs;

    /* Every frame: nothing can hit it, and its animation moves it unscaled. */
    cg->moveFlags |= 0xC;
    cg->hitOffTimer = 0xFF;
    /* A change of animation ordered from outside ends the grab: back to standing. */
    if (Char_TakeMotionChange(o)) {
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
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
    /* After the first frame, check on the enemy: if it is gone, has another victim, or is no longer in its grab, jump
       to the end (0xFF) or to the letting-go piece. */
    if (o->act[2] != 0) {
        partner = &gEnemyPool[gEnemySets[cg->grabEnemySet].obj];
        if (partner == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == ACTOR_TYPE_PLAYER && ((EnemyGrabSlotView *)partner)->targetSlot != o->kind) {
            o->act[2] = 0xFF;
        }
        if (!Enemy_HasActionTwoFlag(partner) || cg->grabSignal == 6) {
            if (o->act[2] < 5) {
                o->act[2] = 0xFF;
            }
        }
    }
    /* (Online) tell the other players when the piece changed. */
    if (o->act[2] != prevStep) {
        Char_SendUpdate(o, 1); /* (online) tell the other players' machines (update kind 1) */
    }
    switch (o->act[2]) {
    default:
        return;
    case 0:
        o->act[2]++; /* on to the next piece */
        cg->grabLock = 0xB0;
        cg->grabInitFlag = 1;
        Char_SaveStart(o); /* remember where it stands as this begins */
        cg->grabTimer = 0;
        cg->grabSignal = 0;
        cg->grabSubFlag = 0;
        /* Find the enemy that asked for this grab. If there is none, back to standing. */
        grabber = (CharPairedGrabView *)Char_Get(cg->grabReqType, cg->grabReqSlot);
        if (grabber == NULL) {
            cg->grabLock = 0;
            cg->hurtFlags &= ~1;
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
        /* Tie the two together: each notes the other; the enemy is told the grab has started (signal 1) and which kind
           it is. */
        cg->grabPartner = grabber;
        cg->grabEnemySet = grabber->charId;
        grabber->grabActive = 1;
        grabber->grabSignal = 1;
        grabber->grabEnemySet = o->kind;
        grabber->grabPartner = o;
        grabber->grabResponseKind = 0x17;
        o->act[3] = Char_IsInFrontOf(o, (DrawObjFull *)grabber, 0) != 0;
        grabber->grabDir = o->act[3];
        cg->vel[0] = 0.0f;
        cg->vel[1] = 0.0f;
        cg->vel[2] = 0.0f;
        break;
    case 1:
        o->act[2]++; /* on to the next piece */
    case 2:
        o->act[2]++; /* on to the next piece */
        o->timer1 = 0;
        o->timer2 = 0;
        /* set two options on the first animation layer (bits 2 and 0x80; not known yet) */
        or_primary_motion_track_flags_82(o);
        if (o->act[3] == 0) {
            Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD830[cg->sex * 2 + 1]);
        } else {
            Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD830[cg->sex * 2]);
        }
        localOfs = *(PairedGrabVec3 *)&D_006DD910[o->act[3] & 1];
        flvecApplyMat33_2(localOfs.v, ((CharPairedGrabView *)partner)->mtx);
        localOfs.v[0] += ((CharPairedGrabView *)partner)->mtx[3][0];
        localOfs.v[1] += ((CharPairedGrabView *)partner)->mtx[3][1];
        localOfs.v[2] += ((CharPairedGrabView *)partner)->mtx[3][2];
        cg->easeStartPos = *(PairedGrabVec3 *)o->pos;
        cg->easeGoalPos = localOfs;
        o->timer2 = 8;
        interpolate_position_smooth(o->pos, cg->easeStartPos.v, cg->easeGoalPos.v, (f32)(8 - o->timer2), 8.0f);
        if (o->timer2 != 0) {
            o->timer2--;
        }
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 3:
        interpolate_position_smooth(o->pos, cg->easeStartPos.v, cg->easeGoalPos.v, (f32)(8 - o->timer2), 8.0f);
        if (o->timer2 != 0) {
            o->timer2--;
        }
        if (o->timer1 != 0) {
            o->timer1--;
            o->rot[1] += cg->easeStepYaw;
        } else if (Motion_PassesFrame(o, 0, 0.0f, 1.0f)) {
            o->timer1 = (s16)(gOptions.halfRate ? D_0023AC8C / 2.0f : D_0023AC8C);
            if (o->act[3] == 0) {
                cg->easeStepYaw = (s16)((u16)(partner->rot[1] + 0x8000) - (u16)o->rot[1]) / o->timer1;
            } else {
                cg->easeStepYaw = (s16)((u16)partner->rot[1] - (u16)o->rot[1]) / o->timer1;
            }
        }
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 0x28); /* the grab hurts: take the damage for this kind of hit */
            o->act[2]++;
        }
        break;
    case 4:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 0x29); /* the grab hurts: take the damage for this kind of hit */
        }
        /* The enemy lets go (signal 0x63). */
        if (cg->grabSignal == 0x63) {
            cg->grabSignal = 0;
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 5:
        /* Tell the enemy the character is coming free (signal 4). */
        ((CharPairedGrabView *)partner)->grabSignal = 4;
        /* set two options on the first animation layer (bits 2 and 0x80; not known yet) */
        or_primary_motion_track_flags_82(o);
        o->act[2] = 0xFF;
        break;
    case 0xFF: /* the end: one second safe from hits, then back to standing */
        cg->hitOffTimer = gOptions.halfRate ? 30 : 60;
        cg->grabLock = 0;
        cg->hurtFlags &= ~1;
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











