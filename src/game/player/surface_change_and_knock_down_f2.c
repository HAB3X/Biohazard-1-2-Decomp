// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > player > surface_change_and_knock_down_f2.c */
/* Characters, File 2: walking between dry floor and deep water, and being knocked down.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "doormot.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "face_bones.h"
#include "vu0.h"
#include "thing.h"
#include "relation.h"
#include "zone.h"
#include "item.h"
#include "gamedecl.h"
#include "surface_change_and_knock_down_f2_decls.h"
#include "enums/actor_type.h"

/* Swaps a character's walking step when it walks from dry floor into deep water, or out of it.

   What the player sees: the character changes between its normal walk and its wading walk at the water's edge.
   When the game runs it: once a frame for a character in the normal action (action 1).
   In: enemy (the name the code gives it), the character. Out: nothing. Each walking step has a wading twin: the table
   gWalkStepSets holds the 12 steps of each set in the same order (set 0 dry, set 1 for floor kind 3, deep water). The
   floor is looked up afresh from 50 game units above the character and compared with the kind it had (it is skipped
   while the character keeps its floor, movement mark 2):
        dry to water, or water to dry: take the twin step; a step with no twin becomes the first of the set
        no change of kind, but the step belongs to the other set: take the twin step
   Name: worked out from what it does.

   How the games differ: File 1's copy has fewer steps a set, and steps a character with status flags 0x88 back onto its
   old spot.

   Games: File 2 only.
   Versions: Japanese. */
void Char_SwapWadingWalkF2(void *enemy) {
    DrawObjFull *o = (DrawObjFull *)enemy;
    Vec3 p;
    u8 kind;
    u8 was;
    u8 i;

    /* not while it keeps its floor (movement mark 2), and only in the normal action */
    if (!(o->moveFlags & 2) && o->act[0] == 1) {
        p = *(Vec3 *)o->pos;
        p.y += 50.0f;
        was = o->floorKind;
        Coll_GetFloorHeight(&p.x, &kind, 0xFF);
        switch (was) {
        case 2:
        case 0:
        case 1:
            switch (kind) {
            case 2:
            case 0:
            case 1:
                for (i = 0; i < N_WALK_STEPS; i++) {
                    if (gWalkStepSets[1].s[i] == o->act[1]) {
                        break;
                    }
                }
                if (i == N_WALK_STEPS) {
                    break;
                }
                o->act[0] = 1;
                o->act[1] = gWalkStepSets[0].s[i];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o); /* remember where it stands as this begins */
                o->motionPassed |= 0x20; /* mark 0x20: the old animation was cut short */
                break;
            case 3:
                for (i = 0; i < N_WALK_STEPS; i++) {
                    if (o->act[1] == gWalkStepSets[0].s[i]) {
                        break;
                    }
                }
                if (i == N_WALK_STEPS) {
                    i = 0;
                }
                o->act[0] = 1;
                o->act[1] = gWalkStepSets[1].s[i];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o); /* remember where it stands as this begins */
                o->motionPassed |= 0x20; /* mark 0x20: the old animation was cut short */
                break;
            }
            break;
        case 3:
            switch (kind) {
            case 2:
            case 0:
            case 1:
                for (i = 0; i < N_WALK_STEPS; i++) {
                    if (gWalkStepSets[1].s[i] == o->act[1]) {
                        break;
                    }
                }
                if (i == N_WALK_STEPS) {
                    i = 0;
                }
                o->act[0] = 1;
                o->act[1] = gWalkStepSets[0].s[i];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o); /* remember where it stands as this begins */
                o->motionPassed |= 0x20; /* mark 0x20: the old animation was cut short */
                break;
            case 3:
                for (i = 0; i < N_WALK_STEPS; i++) {
                    if (o->act[1] == gWalkStepSets[0].s[i]) {
                        break;
                    }
                }
                if (i == N_WALK_STEPS) {
                    break;
                }
                o->act[0] = 1;
                o->act[1] = gWalkStepSets[1].s[i];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o); /* remember where it stands as this begins */
                o->motionPassed |= 0x20; /* mark 0x20: the old animation was cut short */
                break;
            }
        }
    }
}

/* Knocks a character down (File 2): it ends up lying on the ground and, with health left, gets up through the hurt
   action.

   What the player sees: the character lands on the ground; one with no health left dies there.
   When the game runs it: at the end of the hurt steps that floor a character (the shoves, Char_StepFallAndKnockDown,
   Char_StepBlownAway and others).
   In: o, the character; quick, not 0 to start the lying animation with no blend (straight into the new pose). Out:
   nothing; (online) the other players are told. act[3] keeps whether quick was set. Which way it lies: "front" when
   its head (bone 0x15, the head's point in the body's skeleton) is ahead of where it stands, within a quarter turn of
   its heading (0x10000 is a full turn).
     no health, and not already dead (mark 0x20 of its status): a person who is not a player drops its items and dies
     (action 4, piece 10); a player starts its dying ending (Char_PickEndAction, 10). Lying animation: 0x1043 (lying on
     its front, head ahead) or 0x1044 (lying on its back), kept going if already playing
     otherwise: the getting-up step of the hurt action (action 3, step 0x11 with its head in front, else 0x10)
   Name: worked out from what it does.

   How the games differ: File 1's is Char_KnockDown, with no quick argument.

   Games: File 2 only.
   Versions: Japanese. */
void Char_KnockDownF2(DrawObjFull *o, s32 quick) {
    s32 front = (u16)((s16)Geom_HeadingTo(o->pos, ((FlBone **)((Slot1468 *)o->model)->blockTable)[21]->world[3]) -
                      o->rot[1] + 0x4000) < 0x8000;

    if (o->hp == 0 && !(o->status & 0x20)) {
        if (o->type == ACTOR_TYPE_NPC) {
            Char_DropHeldItems(o, 0); /* drop what it holds */
            o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
            o->act[0] = 4;
            o->act[1] = 0;
            o->act[2] = 10;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
        } else {
            Char_PickEndAction(o, 10);
        }
        switch (o->motion) {
        case 0x1043:
            Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
            break;
        case 0x1044:
            Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
            break;
        default:
            /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
            or_primary_motion_track_flags_82(o);
            if (front) {
                Char_StartMotion(o, 0x1043, 0.0f, quick ? 0.0f : 10.0f);
            } else {
                Char_StartMotion(o, 0x1044, 0.0f, quick ? 0.0f : 10.0f);
            }
            break;
        }
    } else {
        o->act[0] = 3;
        o->act[1] = front ? 0x11 : 0x10;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
    }
    o->act[3] = quick != 0;
    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
}
