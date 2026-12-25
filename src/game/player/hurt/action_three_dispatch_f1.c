/* FILE 1 ONLY | game > player > hurt > action_three_dispatch_f1.c */
/* Characters, File 1: the "hurt" action (action 3) and the list of its steps.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "savedtarget.h"
#include "options.h"
#include "job.h"
#include "hurt_terminal_step.h"
#include "action_three_dispatch_f1_decls.h"


/* Runs a character's hurt action (action 3): being hit, knocked down, thrown, getting up.

   When the game runs it: once a frame while the character is in action 3.
   In: o, the character. Out: nothing.

   The steps (o->act[1]) and the function for each:
        0 to 8, 0xB to 0xF, 0x40   func_00596850 (the common "is hit" step: a stagger by the hit's strength;
                                   assembly, not yet in C)
        9      Actor_StartDead             starts dying
        0xA    Char_HealAndStand      back to its usual animation
        0x10, 0x11  Char_StepGetUp         gets up
        0x12   Char_StepFallAndKnockDown   falls and is knocked down
        0x13   Char_StepDoorHit            hit by a door
        0x14   Char_StepCryAndPlayMotion   cries out, plays one set animation, then step 0x81 of the normal
                                           action
        0x15   Actor_StepFall              falls
        0x41   Char_StepShoved             shoved
        0x42   Char_StepBlownAway          blown off its feet
        0x43   Actor_StepHitTurnAway       hit, turning away
        0x44   Actor_StepHitByOwner        reels from the hitter's "owner" (the second person in its hit record)
                                           and stands up
        0x45, 0x48  Actor_StepHitThenDie, Actor_StepHitThenDieB   hit, then dies
        0x46, 0x4A  the two "thrown forwards" steps
        0x47   Char_StepSideDrop           drops to the side
        0x49   Char_StepKnockedDownByHitter knocked down by its attacker
        any other number: the character is put back on its feet in the normal action
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void Char_RunActionThree(DrawObjFull *o) {
    /* Every frame: status flag 0x200 (the "being hurt or held" mark the partners test), status flag 0x20000 and
       movement flag 0x4000 (both not named yet); a script's hold on its controls (unkBD0) is let go. */
    o->unkBD0 = 0;
    o->status |= 0x20000;
    o->status |= 0x200;
    o->moveFlags |= 0x4000;
    /* The first frame: flag 0x200000; the character played on this machine stops keeping its old walking direction. */
    if (o->act[2] == 0) {
        o->flags |= 0x200000;
        if (is_locally_controlled_actor(o) == 1) {
            o->keepDirection = 0;
        }
    }
    switch (o->act[1]) {
    case 0x0:
        func_00596850(o);
        break;
    case 0x1:
        func_00596850(o);
        break;
    case 0x2:
        func_00596850(o);
        break;
    case 0x3:
        func_00596850(o);
        break;
    case 0x4:
        func_00596850(o);
        break;
    case 0x5:
        func_00596850(o);
        break;
    case 0x6:
        func_00596850(o);
        break;
    case 0x7:
        func_00596850(o);
        break;
    case 0x8:
        func_00596850(o);
        break;
    case 0x9:
        Actor_StartDead(o);
        break;
    case 0xA:
        Char_HealAndStand(o);
        break;
    case 0xB:
        func_00596850(o);
        break;
    case 0xC:
        func_00596850(o);
        break;
    case 0xD:
        func_00596850(o);
        break;
    case 0xE:
        func_00596850(o);
        break;
    case 0xF:
        func_00596850(o);
        break;
    case 0x10:
        Char_StepGetUp(o);
        break;
    case 0x11:
        Char_StepGetUp(o);
        break;
    case 0x12:
        Char_StepFallAndKnockDown(o);
        break;
    case 0x13:
        Char_StepDoorHit(o);
        break;
    case 0x14:
        Char_StepCryAndPlayMotion(o);
        break;
    case 0x15:
        Actor_StepFall(o);
        break;
    case 0x40:
        func_00596850(o);
        break;
    case 0x41:
        Char_StepShoved(o);
        break;
    case 0x42:
        Char_StepBlownAway(o);
        break;
    case 0x43:
        Actor_StepHitTurnAway(o);
        break;
    case 0x44:
        Actor_StepHitByOwner(o);
        break;
    case 0x45:
        Actor_StepHitThenDie(o);
        break;
    case 0x46:
        Char_HurtStepToStruck2(o);
        break;
    case 0x47:
        Char_StepSideDrop(o);
        break;
    case 0x48:
        Actor_StepHitThenDieB(o);
        break;
    case 0x49:
        Char_StepKnockedDownByHitter(o);
        break;
    case 0x4A:
        Char_HurtStepToStruck(o);
        break;
    default:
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
