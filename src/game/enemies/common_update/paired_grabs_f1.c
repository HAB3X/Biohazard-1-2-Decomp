/* FILE 1 ONLY | game > enemies > common update > paired_grabs_f1.c */
/* A character grabbed by an enemy, File 1: the character's side of twelve kinds of grab. The enemy and its victim move
   through a grab together, so each tells the other how it is going through one byte, the "grab signal":
        1     the grab has started (or: the victim is still held)
        4, 5  the victim breaks free, or throws the enemy off
        6     the grab was broken from outside (the enemy was hit)
        0x62  the enemy has reached the next stage of the hold
        0x63  the enemy lets go
   Each function below is one step of the character's action 5 (being held); a "piece" is a part of the step (each step
   does its work over several frames, one piece at a time).

   Words and numbers used below:
     - grabLock is what other characters and enemies see the character doing (motionKind in actor_fields.h): 0xB0
       held by an enemy (enemies leave it alone), 0xA0 dying, 0 nothing special.
     - Each grab has a table of its animations for the character, one row for each sex (the character's sex picks
       it).
     - Numbers written 0x... (animation, sound and signal numbers) are in hexadecimal (counting in sixteens), as
       the game stores them. Action 1, step 74 (0x4A) is a File 1 step whose use is not known yet.
     - Char_TakeHitByKind(o, N): the grab hurts; N is the row of damage the hit takes (in player.c).
     - "Blend" is how many frames the change from the old pose to the new animation takes. A few grabs pass a negative
       blend (-8, -32); what that does is not known yet.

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



/* Action 5, the licker's grab: the character's side. The step list uses it twice (steps 0 and 12).

   What the player sees: the character is held and hurt each time its held animation loops. At frame 12 it is turned,
   over a few frames, to face the way the licker wants. When the licker lets go, the character pulls free: with more
   than 1 health point it recovers and stands; with 1 or less it falls dead.
   When the game runs it: once a frame while the character is held in this grab.
   In: o, the character. Out: nothing. It ends back on its feet (safe from hits for one second) or dead.

   The pieces, in the order the step runs them:
     0      tie the character and the licker together (signal 1 to the licker)
     1, 2   start the held animation
     3      the first hurt
     4      held: turned at frame 12, hurt at each loop, until the licker lets go (signal 0x63), or until the
            grab is broken from outside (signal 6) once the held animation has ended
     5      tell the licker it is coming free (signal 4); start pulling free
     6      at frame 21: more than 1 health point, recover (7); else at the end, fall dead (8)
     7      when the recovery ends, the end (0xFF)
     8, 9   fall dead (animation 0x1043); a computer-run partner drops its items and is dead, a player goes to its
            ending
     0xFF   the end: one second safe from hits, then standing
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Char_StepPairedGrab3(DrawObjFull *o) {
    CharPairedGrabView *cg = (CharPairedGrabView *)o;
    Thing *partner = NULL;
    u8 prevStep = o->act[2];
    CharPairedGrabView *grabber;
    s32 rem;

    /* Every frame: nothing can hit it, and it moves as far as its animation does. */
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
    /* After the first frame, check on the enemy. Gone or holding someone else: the end piece (0xFF). No longer in its
       grab: from the letting-go piece (5). (The enemy is found by its place in the enemy table, so the test for no
       enemy never fires; the original has it too.) */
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
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
    }
    switch (o->act[2]) {
    default:
        return;
    case 0:
        o->act[2]++; /* on to the next piece */
        cg->grabLock = 0xB0; /* seen as held */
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
        /* put two marks on the main animation (what they do is not known yet) */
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
        /* put two marks on the main animation (what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        o->act[2]++; /* on to the next piece */
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD1E0[cg->sex * 3 + 1]);
        break;
    case 6:
        if (cg->hp > 1 && Motion_PassesFrame(o, 0, 21.0f, 1.0f)) {
            o->act[2]++; /* on to the next piece */
            /* put two marks on the main animation (what they do is not known yet) */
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
        /* put two marks on the main animation (what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, 0x1043, 0.0f, 10.0f);
        break;
    case 9:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            cg->netStatusFlags &= ~0x40000;
            /* Dead: a partner drops its items and goes to action 4; a player goes to its ending. */
            if (o->type == ACTOR_TYPE_NPC) {
                Char_DropHeldItems(o, 0); /* drop what it holds */
                cg->grabLock = 0xA0; /* seen as dying */
                o->act[0] = 4;
                o->act[1] = 0;
                o->act[2] = 10;
                o->act[3] = 0;
                Char_SaveStart(o); /* remember where it stands as this begins */
                Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
            } else {
                Char_PickEndAction(o, 10);
            }
        }
        break;
    case 0xFF: /* the end: one second safe from hits, then standing */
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


/* Action 5, grab kind 8: the character's side. Which enemy holds this way is not known yet.

   What the player sees: the character is held, turned to the opposite of the enemy's heading (half a turn round from
   the way the enemy faces), and hurt each time the held animation loops.
   When the enemy lets go it plays the letting-go animation; when the player breaks free by pressing buttons it throws
   the enemy off.
   When the game runs it: once a frame while the character is held in this grab.
   In: o, the character. Out: nothing. It always ends back on its feet, safe from hits for one second.

   The pieces, in the order the step runs them:
     0      tie the character and the enemy together (signal 1 to the enemy)
     1, 2   start the held animation
     3, 4   held, hurt at each loop, until the enemy lets go (signal 0x63)
     5, 6   tell the enemy it is coming free (signal 4); play the letting-go animation; then the end
     10, 11  the player broke free by pressing buttons (the struggle code puts the grab here): tell the enemy it is
            thrown off (signal 5); play the breaking-free animation; then the end
     0xFF   the end: one second safe from hits, then standing
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Char_StepPairedGrab8(DrawObjFull *o) {
    CharPairedGrabView *cg = (CharPairedGrabView *)o;
    Thing *partner = NULL;
    u8 prevStep = o->act[2];
    CharPairedGrabView *grabber;
    f32 total;

    /* Every frame: nothing can hit it, and it moves as far as its animation does. */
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
    /* After the first frame, check on the enemy. Gone or holding someone else: the end piece (0xFF). No longer in its
       grab: from the letting-go piece (5). (The enemy is found by its place in the enemy table, so the test for no
       enemy never fires; the original has it too.) */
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
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
    }
    switch (o->act[2]) {
    default:
        return;
    case 0:
        o->act[2]++; /* on to the next piece */
        cg->grabLock = 0xB0; /* seen as held */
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
        /* put two marks on the main animation (what they do is not known yet) */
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
        /* put two marks on the main animation (what they do is not known yet) */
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
        /* put two marks on the main animation (what they do is not known yet) */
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
    case 0xFF: /* the end: one second safe from hits, then standing */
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


/* Action 5, grab kind 7: the character's side. Which enemy holds this way is not known yet.

   What the player sees: the character is held where it stands and hurt each time the held animation loops. When the
   enemy lets go, or the player breaks free, it plays the letting-go animation and stands.
   When the game runs it: once a frame while the character is held in this grab.
   In: o, the character. Out: nothing. It always ends back on its feet, safe from hits for one second.

   The pieces, in the order the step runs them:
     0      tie the character and the enemy together (signal 1 to the enemy)
     1, 2   start the held animation; the first hurt
     3, 4   held, hurt at each loop, until the enemy lets go (signal 0x63, on to 6)
     5      the player broke free (the struggle code puts the grab here): tell the enemy (signal 4)
     6      let the held animation end
     7, 8   the letting-go animation; then the end
     0xFF   the end: one second safe from hits, then standing
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Char_StepPairedGrab7(DrawObjFull *o) {
    CharPairedGrabView *cg = (CharPairedGrabView *)o;
    Thing *partner = NULL;
    u8 prevStep = o->act[2];
    CharPairedGrabView *grabber;

    /* Every frame: nothing can hit it, and it moves as far as its animation does. */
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
    /* After the first frame, check on the enemy. Gone, holding someone else, or no longer in its grab: the end piece
       (0xFF). (The enemy is found by its place in the enemy table, so the test for no enemy never fires; the original
       has it too.) */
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
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
    }
    switch (o->act[2]) {
    default:
        return;
    case 0:
        o->act[2]++; /* on to the next piece */
        cg->grabLock = 0xB0; /* seen as held */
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
        /* put two marks on the main animation (what they do is not known yet) */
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
        /* put two marks on the main animation (what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        o->act[2] = 6;
    case 6:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 7:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD440[cg->sex * 2 + 1]);
        break;
    case 8:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF: /* the end: one second safe from hits, then standing */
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


/* Action 5, grab kind 17: the character's side. Which enemy holds this way is not known yet.

   What the player sees: the character is lifted off the floor, beside the enemy, and hurt while held. When the enemy
   lets go, or the player breaks free, it drops, lands (animation 0x1048) and is dead.
   When the game runs it: once a frame while the character is held in this grab.
   In: o, the character. Out: nothing. After the drop it is dead (action 4, step 6: dies and is hidden). A grab cut
   short (the enemy is gone, or another animation was ordered) ends in action 1, step 0x4A instead; what that step is in
   File 1 is not known yet.

   The pieces, in the order the step runs them:
     0      tie the character and the enemy together (signal 1 to the enemy)
     1, 2   start the held animation, at its place beside the enemy
     3, 4   held, hurt, until the enemy lets go (signal 0x63, on to 6)
     5      the player broke free (the struggle code puts the grab here): tell the enemy (signal 4)
     6      fall until it reaches the deep water (floor kind 3)
     7, 8   land (animation 0x1048); then dead
     0xFF   cut short: one second safe from hits, then action 1, step 0x4A
   Name: worked out from what it does.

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

    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    cg->moveFlags |= 0x1F;
    cg->hitOffTimer = 0xFF;
    /* A change of animation ordered from outside ends the grab: action 1, step 0x4A. */
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return;
    }
    /* After the first frame, check on the enemy. Gone, holding someone else, or no longer in its grab: the end piece
       (0xFF). (The enemy is found by its place in the enemy table, so the test for no enemy never fires; the original
       has it too.) */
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
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
    }
    switch (o->act[2]) {
    default:
        return;
    case 0:
        o->act[2]++; /* on to the next piece */
        cg->grabLock = 0xB0; /* seen as held */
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
        /* put two marks on the main animation (what they do is not known yet) */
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
            /* put two marks on the main animation (what they do is not known yet) */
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
        /* put two marks on the main animation (what they do is not known yet) */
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
        /* put two marks on the main animation (what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, 0x1048, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 8:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            cg->netStatusFlags |= 0x120;
            Char_DropHeldItems(o, 0); /* drop what it holds */
            cg->grabLock = 0xA0; /* seen as dying */
            o->act[0] = 4;
            o->act[1] = 6;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            cg->netStatusFlags |= 0x1000;
            Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
            cg->vel[0] = 0.0f;
            cg->vel[1] = 0.0f;
            cg->vel[2] = 0.0f;
        }
        break;
    case 0xFF: /* the end: one second safe from hits, then action 1, step 0x4A */
        cg->hitOffTimer = gOptions.halfRate ? 30 : 60;
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        break;
    }
}


/* Action 5, grab kind 19: the character's side. Which enemy holds this way is not known yet.

   What the player sees: the character is held at a set place beside the enemy and hurt while held. When the enemy lets
   go, or the player breaks free, it drops, lands (animation 0x1048) and is dead.
   When the game runs it: once a frame while the character is held in this grab.
   In: o, the character. Out: nothing. After the drop it is dead (action 4, step 4). A grab cut short ends on its feet,
   safe from hits for one second; in deep water (floor kind 3) it goes to action 1, step 74 (0x4A) instead.

   The pieces, in the order the step runs them:
     0      tie the character and the enemy together (signal 1 to the enemy)
     1, 2   start the held animation, at its place beside the enemy
     3, 4   held, hurt, until the enemy lets go (signal 0x63, on to 6)
     5      the player broke free (the struggle code puts the grab here): tell the enemy (signal 4)
     6      fall until it reaches the deep water (floor kind 3)
     7, 8   land (animation 0x1048); then dead
     0xFF   cut short: one second safe from hits, then standing (or step 0x4A in deep water, floor kind 3)
   Name: worked out from what it does.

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

    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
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
    /* After the first frame, check on the enemy. Gone, holding someone else, or no longer in its grab: the end piece
       (0xFF). (The enemy is found by its place in the enemy table, so the test for no enemy never fires; the original
       has it too.) */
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
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
    }
    switch (o->act[2]) {
    default:
        return;
    case 0:
        o->act[2]++; /* on to the next piece */
        cg->grabLock = 0xB0; /* seen as held */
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
        /* put two marks on the main animation (what they do is not known yet) */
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
            /* put two marks on the main animation (what they do is not known yet) */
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
        /* put two marks on the main animation (what they do is not known yet) */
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
        /* put two marks on the main animation (what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, 0x1048, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 8:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            cg->netStatusFlags |= 0x120;
            Char_DropHeldItems(o, 0); /* drop what it holds */
            cg->grabLock = 0xA0; /* seen as dying */
            o->act[0] = 4;
            o->act[1] = 4;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
            cg->vel[0] = 0.0f;
            cg->vel[1] = 0.0f;
            cg->vel[2] = 0.0f;
        }
        break;
    case 0xFF: /* the end: one second safe from hits, then standing (step 0x4A in deep water, floor kind 3) */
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


/* Action 5, grab kind 11: the character's side. Which enemy holds this way is not known yet.

   What the player sees: the character faces the way the enemy faces and goes through two stages of the hold, each
   started by the enemy (signal 0x62), and is hurt from the second stage on. With 1 health point or less it falls dead;
   when the enemy lets go it pulls free; when the player breaks free it throws the enemy off.
   When the game runs it: once a frame while the character is held in this grab.
   In: o, the character. Out: nothing. It ends back on its feet (safe from hits for one second) or dead.

   The pieces, in the order the step runs them (the grab's table holds six animations for each sex):
     0      tie the character and the enemy together (signal 1 to the enemy)
     1      the first stage; wait for signal 0x62
     2      the second stage; wait for signal 0x62; the first hurt
     3      the last stage, hurt at each loop: 1 health point or less, fall dead (8); signal 0x63, pull free (4)
     4, 5   tell the enemy it is coming free (signal 4); the letting-go animation; then the end
     6, 7   the player broke free (the struggle code puts the grab here): tell the enemy it is thrown off (signal 5);
            the breaking-free animation; then the end
     8, 9   tell the enemy (signal 4); fall dead; a computer-run partner is dead, a player goes to its ending
     0xFF   the end: one second safe from hits, then standing
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Char_StepPairedGrab11(DrawObjFull *o) {
    CharPairedGrabView *cg = (CharPairedGrabView *)o;
    Thing *partner = NULL;
    u8 prevStep = o->act[2];

    /* Every frame: nothing can hit it, and it moves as far as its animation does. */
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
    /* After the first frame, check on the enemy. Gone, holding someone else, or no longer in its grab: the end piece
       (0xFF). (The enemy is found by its place in the enemy table, so the test for no enemy never fires; the original
       has it too.) */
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
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        cg->grabLock = 0xB0; /* seen as held */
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
        /* put two marks on the main animation (what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD530[cg->sex * 6]);
        break;
    case 1:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        /* The enemy has reached the next stage of the hold (signal 0x62). */
        if (cg->grabSignal == 0x62) {
            cg->grabSignal = 0;
            o->act[2]++; /* on to the next piece */
            /* put two marks on the main animation (what they do is not known yet) */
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
            /* put two marks on the main animation (what they do is not known yet) */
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
        /* put two marks on the main animation (what they do is not known yet) */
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
        /* put two marks on the main animation (what they do is not known yet) */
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
        /* put two marks on the main animation (what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD530[cg->sex * 6 + 3]);
        break;
    case 9:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            cg->netStatusFlags &= ~0x40000;
            /* Dead: a partner drops its items and goes to action 4; a player goes to its ending. */
            if (o->type == ACTOR_TYPE_NPC) {
                Char_DropHeldItems(o, 0); /* drop what it holds */
                cg->grabLock = 0xA0; /* seen as dying */
                o->act[0] = 4;
                o->act[1] = 0;
                o->act[2] = 10;
                o->act[3] = 0;
                Char_SaveStart(o); /* remember where it stands as this begins */
                Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
            } else {
                Char_PickEndAction(o, 10);
            }
        }
        break;
    case 0xFF: /* the end: one second safe from hits, then standing */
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


/* Action 5, grab kind 12: the character's side. Which enemy holds this way is not known yet.

   What the player sees: the character is turned to the opposite of the enemy's heading (half a turn round from the
   way the enemy faces) and goes through the two stages of the hold (the enemy moves it on with signal 0x62), hurt
   while held. If the hold runs to its end (the enemy finishes, signal 0x63), the character has no
   health left and falls dead. If the player breaks free first, it pulls free or throws the enemy off and stands.
   When the game runs it: once a frame while the character is held in this grab.
   In: o, the character. Out: nothing. It ends dead, or back on its feet (safe from hits for one second).

   The pieces, in the order the step runs them (the grab's table holds five animations for each sex):
     0      tie the character and the enemy together (signal 1 to the enemy)
     1      the first stage; wait for signal 0x62; the first hurt
     2      the second stage, hurt at each loop, until the enemy finishes (signal 0x63, on to 7)
     3, 4   pulling free (the struggle code puts the grab here): tell the enemy (signal 4); then the end
     5, 6   thrown off (the struggle code puts the grab here): tell the enemy (signal 5); then the end
     7, 8   no health left; tell the enemy (signal 4); fall dead: a computer-run partner is dead, a player goes to its
            ending
     0xFF   the end: one second safe from hits, then standing
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Char_StepPairedGrab12(DrawObjFull *o) {
    CharPairedGrabView *cg = (CharPairedGrabView *)o;
    Thing *partner = NULL;
    u8 prevStep = o->act[2];

    /* Every frame: nothing can hit it, and it moves as far as its animation does. */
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
    /* After the first frame, check on the enemy. Gone, holding someone else, or no longer in its grab: the end piece
       (0xFF). (The enemy is found by its place in the enemy table, so the test for no enemy never fires; the original
       has it too.) */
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
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        cg->grabLock = 0xB0; /* seen as held */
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
        /* put two marks on the main animation (what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DD590[cg->sex * 5]);
        break;
    case 1:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        /* The enemy has reached the next stage of the hold (signal 0x62). */
        if (cg->grabSignal == 0x62) {
            cg->grabSignal = 0;
            o->act[2]++; /* on to the next piece */
            /* put two marks on the main animation (what they do is not known yet) */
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
        /* The enemy finishes the hold (signal 0x63): the character falls dead (piece 7). */
        if (cg->grabSignal == 0x63) {
            cg->grabSignal = 0;
            o->act[2] = 7;
        }
        break;
    case 3:
        o->act[2]++; /* on to the next piece */
        /* Tell the enemy the character is coming free (signal 4). */
        ((CharPairedGrabView *)partner)->grabSignal = 4;
        /* put two marks on the main animation (what they do is not known yet) */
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
        /* put two marks on the main animation (what they do is not known yet) */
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
        /* put two marks on the main animation (what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD590[cg->sex * 5 + 2]);
        break;
    case 8:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            cg->netStatusFlags &= ~0x40000;
            /* Dead: a partner drops its items and goes to action 4; a player goes to its ending. */
            if (o->type == ACTOR_TYPE_NPC) {
                Char_DropHeldItems(o, 0); /* drop what it holds */
                cg->grabLock = 0xA0; /* seen as dying */
                o->act[0] = 4;
                o->act[1] = 0;
                o->act[2] = 10;
                o->act[3] = 0;
                Char_SaveStart(o); /* remember where it stands as this begins */
                Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
            } else {
                Char_PickEndAction(o, 10);
            }
        }
        break;
    case 0xFF: /* the end: one second safe from hits, then standing */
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


/* Action 5, grab kind 18: the character's side. Which enemy holds this way is not known yet.

   What the player sees: the character is pulled to one point of the enemy's body (bone 29 of its skeleton), turned to
   the opposite of the enemy's heading (half a turn round from the way the enemy faces), and hurt while held. When the
   enemy lets go it is thrown (animation 0x1042, with sound 0xCB and a dust effect), sinks 16 units over two thirds of a
   second, and is knocked down.
   When the game runs it: once a frame while the character is held in this grab.
   In: o, the character. Out: nothing. It always ends knocked down (Char_KnockDown), safe from hits for one second.

   The pieces, in the order the step runs them:
     0      tie the character and the enemy together (signal 1 to the enemy)
     1, 2   pull it to the enemy: two held animations mixed by distance, all of the near one when it stands on the
            enemy, sliding evenly to all of the far one at 150 game units or more
     3, 4   held at the point, hurt, until the enemy lets go (signal 0x63)
     5, 6   tell the enemy it is coming free (signal 4); the letting-go animation
     7, 8   thrown: animation 0x1042, the dust, and the sink
     0xFF   the end: one second safe from hits, then knocked down
   Name: worked out from what it does.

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

    /* Every frame: nothing can hit it, and it moves as far as its animation does. */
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
    /* After the first frame, check on the enemy. Gone or holding someone else: the end piece (0xFF). No longer in its
       grab: from the letting-go piece (5). (The enemy is found by its place in the enemy table, so the test for no
       enemy never fires; the original has it too.) */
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
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        cg->grabLock = 0xB0; /* seen as held */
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
        /* put two marks on the main animation (what they do is not known yet) */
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
        /* put two marks on the main animation (what they do is not known yet) */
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
    case 0xFF: /* the end: one second safe from hits, then knocked down */
        cg->hitOffTimer = gOptions.halfRate ? 30 : 60;
        Char_KnockDown(o);
        break;
    }
}


/* Action 5, grab kind 21: the character's side. Which enemy holds this way is not known yet.

   What the player sees: the character plays the grab's animation facing the way the enemy faces. Then it is put 160
   units below the floor and plays the second animation, which brings it up again.
   When the game runs it: once a frame while the character is held in this grab.
   In: o, the character. Out: nothing. At the end of the grab it goes to action 1, step 74 (0x4A; what that step is in
   File 1 is not known yet). Unlike the other grabs it never asks whether the enemy is still in its grab: only the enemy
   being gone or holding someone else cuts it short. A grab cut short ends on its feet, safe from hits for one second;
   in deep water (floor kind 3) in step 0x4A.

   The pieces, in the order the step runs them:
     0      tie the character and the enemy together (signal 1 to the enemy)
     1, 2   start the first animation, facing the enemy's way
     3, 4   play it to its end
     5, 6   160 units below the floor, the second animation; at its end, step 0x4A
     0xFF   cut short: one second safe from hits, then standing (or step 0x4A in deep water, floor kind 3)
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Char_StepPairedGrab21(DrawObjFull *o) {
    CharPairedGrabView *cg = (CharPairedGrabView *)o;
    Thing *partner = NULL;
    u8 floorKind = 0;
    u8 prevStep = o->act[2];

    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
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
    /* After the first frame, check on the enemy. Gone, holding someone else, or no longer in its grab: the end piece
       (0xFF). (The enemy is found by its place in the enemy table, so the test for no enemy never fires; the original
       has it too.) */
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
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
    }
    switch (o->act[2]) {
    default:
        return;
    case 0:
        o->act[2]++; /* on to the next piece */
        cg->grabLock = 0xB0; /* seen as held */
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
        /* put two marks on the main animation (what they do is not known yet) */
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
        /* put two marks on the main animation (what they do is not known yet) */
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
    case 0xFF: /* the end: one second safe from hits, then standing (step 0x4A in deep water, floor kind 3) */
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


/* Action 5, grab kind 26: the character's side. Which enemy holds this way is not known yet.

   What the player sees: the character plays a held animation (0x1010). When the enemy reaches the next stage (signal
   0x62) it is held at the enemy's own place, turned with it, and plays the last animation; then it is dead.
   When the game runs it: once a frame while the character is held in this grab.
   In: o, the character. Out: nothing. At the end it is dead (action 4, step 8: dies and is hidden). A grab cut short
   ends on its feet, safe from hits for one second; in deep water (floor kind 3) it goes to action 1, step 74
   (0x4A).

   The pieces, in the order the step runs them:
     0      tie the character and the enemy together (signal 1 to the enemy)
     1      start the held animation
     2      wait for signal 0x62; then start the last animation (from frame 1, or 2 at 30 frames a second)
     3      held at the enemy's place until the animation ends; then no health left and dead
     0xFF   cut short: one second safe from hits, then standing (or step 0x4A in deep water, floor kind 3)
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Char_StepPairedGrab26(DrawObjFull *o) {
    CharPairedGrabView *cg = (CharPairedGrabView *)o;
    Thing *partner = NULL;
    u8 floorKind = 0;
    u8 prevStep = o->act[2];
    CharPairedGrabView *grabber;

    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    cg->moveFlags |= 0x1F;
    cg->hitOffTimer = 0xFF;
    /* A change of animation ordered from outside ends the grab: action 1, step 0x4A. */
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return;
    }
    /* After the first frame, check on the enemy. Gone, holding someone else, or no longer in its grab: the end piece
       (0xFF). (The enemy is found by its place in the enemy table, so the test for no enemy never fires; the original
       has it too.) */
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
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
    }
    switch (o->act[2]) {
    default:
        return;
    case 0:
        o->act[2]++; /* on to the next piece */
        cg->grabLock = 0xB0; /* seen as held */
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
        /* put two marks on the main animation (what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, 0x1010, 0.0f, 2.0f);
        break;
    case 2:
        cg->active1 = 0;
        /* The enemy has reached the next stage of the hold (signal 0x62). */
        if (cg->grabSignal == 0x62) {
            o->act[2]++; /* on to the next piece */
            cg->active1 = 1;
            /* put two marks on the main animation (what they do is not known yet) */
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
            cg->grabLock = 0xA0; /* seen as dying */
            o->act[0] = 4;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            cg->netStatusFlags |= 0x1000;
            Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
            cg->vel[0] = 0.0f;
            cg->vel[1] = 0.0f;
            cg->vel[2] = 0.0f;
        } else {
            *(PairedGrabVec3 *)o->pos = *(PairedGrabVec3 *)partner->pos;
            o->rot[1] = partner->rot[1];
        }
        break;
    case 0xFF: /* the end: one second safe from hits, then standing (step 0x4A in deep water, floor kind 3) */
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


/* Action 5, grab kind 6: the character's side. Which enemy holds this way is not known yet.

   What the player sees: the character is eased over 8 frames to a place 140 units from the enemy and turned to match
   it, and is hurt while held. When the enemy lets go, or the player breaks free, it plays the letting-go animation.
   When the game runs it: once a frame while the character is held in this grab.
   In: o, the character. Out: nothing. It always ends back on its feet, safe from hits for one second.

   The pieces, in the order the step runs them:
     0      tie the character and the enemy together (signal 1 to the enemy)
     1, 2   start the held animation and work out where it must stand
     3, 4   eased into place and turned; hurt at each loop, until the enemy lets go (signal 0x63)
     5, 6   tell the enemy it is coming free (signal 4); the letting-go animation; then the end
     0xFF   the end: one second safe from hits, then standing
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Char_StepPairedGrab6(DrawObjFull *o) {
    CharPairedGrabView *cg = (CharPairedGrabView *)o;
    Thing *partner = NULL;
    u8 prevStep = o->act[2];
    CharPairedGrabView *grabber;
    PairedGrabVec3 localOfs;

    /* Every frame: nothing can hit it, and it moves as far as its animation does. */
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
    /* After the first frame, check on the enemy. Gone, holding someone else, or no longer in its grab: the end piece
       (0xFF). (The enemy is found by its place in the enemy table, so the test for no enemy never fires; the original
       has it too.) */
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
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
    }
    switch (o->act[2]) {
    default:
        return;
    case 0:
        o->act[2]++; /* on to the next piece */
        cg->grabLock = 0xB0; /* seen as held */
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
        /* put two marks on the main animation (what they do is not known yet) */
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
        /* put two marks on the main animation (what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        o->act[2]++; /* on to the next piece */
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DD7B0[cg->sex * 2 + 1]);
        break;
    case 6:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF: /* the end: one second safe from hits, then standing */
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


/* Action 5, grab kind 23: the character's side. Which enemy holds this way is not known yet.

   What the player sees: the grab's animation and where the character is held depend on whether the enemy is in front of
   it or behind (two places beside it, from a table). It is eased into place and hurt while held, and let go when the
   enemy signals.
   When the game runs it: once a frame while the character is held in this grab.
   In: o, the character. Out: nothing. It always ends back on its feet, safe from hits for one second.

   The pieces, in the order the step runs them:
     0      tie the character and the enemy together (signal 1 to the enemy)
     1, 2   in front or behind (the step keeps which): start that animation
     3, 4   eased into place; hurt at each loop, until the enemy lets go (signal 0x63)
     5      tell the enemy it is coming free (signal 4); then the end
     0xFF   the end: one second safe from hits, then standing
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Char_StepPairedGrab23(DrawObjFull *o) {
    CharPairedGrabView *cg = (CharPairedGrabView *)o;
    Thing *partner = NULL;
    u8 prevStep = o->act[2];
    CharPairedGrabView *grabber;
    PairedGrabVec3 localOfs;

    /* Every frame: nothing can hit it, and it moves as far as its animation does. */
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
    /* After the first frame, check on the enemy. Gone, holding someone else, or no longer in its grab: the end piece
       (0xFF). (The enemy is found by its place in the enemy table, so the test for no enemy never fires; the original
       has it too.) */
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
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
    }
    switch (o->act[2]) {
    default:
        return;
    case 0:
        o->act[2]++; /* on to the next piece */
        cg->grabLock = 0xB0; /* seen as held */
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
        /* put two marks on the main animation (what they do is not known yet) */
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
        /* put two marks on the main animation (what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        o->act[2] = 0xFF;
        break;
    case 0xFF: /* the end: one second safe from hits, then standing */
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











