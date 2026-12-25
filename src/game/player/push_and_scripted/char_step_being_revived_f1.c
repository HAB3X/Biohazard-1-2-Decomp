// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > player > push and scripted > char_step_being_revived_f1.c */
/* Characters, File 1: being helped up by a partner.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "options.h"
#include "gamedecl.h"
#include "char_step_being_revived_f1_decls.h"
#include "enums/actor_type.h"
#include "enums/condition.h"


/* Normal action, steps 0xA3 to 0xAC: a character on the ground is helped up by another.

   What the player sees: the helper lifts the fallen character and holds it up while the two walk as a pair
   (Char_SteerPair in pair_steering.c steers the helper). When the helper lets it down (the helper's step 0xA2), it
   stands on its own. A dying character comes back with a little health.
   When the game runs it: once a frame while the character is in one of these steps.
   In: o, the character being helped. Its "linked" character is the helper. Out: nothing.

   What happens, in order:
        no helper any more: stand up at once
        dying (status flag 8): it is saved: condition "danger", and from no health it gets 10 to 19 points. This
        machine counts one more revival in the play record (the count D_0038968C) and, when the helper is a
        player, notes play-log event 0xE with the helper's character. (Step 0xAC waits with this while the helper
        is still in the middle of step 0xA1.)
        the helper has reached step 0xA2: go on to step 0xAD
        the helper is in its pair steps (0x98 to 0xA1: standing, turning and walking with it): stay down, safe from
        hits for 2 seconds (60 frames at 30 a second; 120 in sixtieths); on the first frame of step 0xAC, when a
        player helps, it also notes play-log event 6 with the helper's character. Step 0xAC goes on to step 0xA3
        once the help is far enough along: its own animation reached its event mark (bit 0x40 of the first
        animation layer's mark byte, at 0x1F1), or the helper finished step 0xA1 or left it
        the helper is doing anything else: step 0xAC stands up; the other steps go on to step 0xAD
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Char_StepBeingRevived(DrawObjFull *o) {
    DrawObjFull *link;

    link = Char_GetLinked(o);
        /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its
           animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->actionFlags &= ~1;
    if (link == NULL) {
        o->status &= ~0x80000;
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 0.0f); /* the standing animation, blended in over 0 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        return;
    }
    switch (o->act[1]) {
    case 0xAC:
        if (link->act[1] == 0xA1 && link->act[2] != 0xFF) {
            goto skip;
        }
    }
    {
        if (o->status & 8) {
            o->status &= ~0x18;
            o->condition = CONDITION_DANGER;
            o->prevCondition = CONDITION_DANGER;
            if (o->hp == 0) {
                Char_ChangeHealthIfOurs(o, (u16)(random_number(1) % 10 + 10), 1);
                if (is_locally_controlled_actor(o) == 1) {
                    D_0038968C[0]++;
                    if (link->type == ACTOR_TYPE_PLAYER) {
                        Log_EventRecordWithValues(0xE, link->character, 0);
                    }
                }
            }
        }
    }
skip:
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (link->act[1]) {
    case 0xA2:
        o->moveFlags &= ~1;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->act[0] = 1;
        o->act[1] = 0xAD;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        break;
    default:
        switch (o->act[1]) {
        case 0xAC:
            o->status &= ~0x80000;
            o->motionKind = 0; /* what others see it doing: nothing special */
            o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
            /* Back to action 1 (moving about normally), standing. */
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            Char_StartMotion(o, 0x2050, 0.0f, 20.0f); /* the standing animation, blended in over 20 frames */
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            break;
        default:
            o->act[0] = 1;
            o->act[1] = 0xAD;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            break;
        }
        break;
    case 0x98:
    case 0x99:
    case 0x9A:
    case 0x9B:
    case 0x9C:
    case 0x9D:
    case 0x9E:
    case 0x9F:
    case 0xA0:
    case 0xA1:
        o->status |= 0x80000;
        switch (o->act[2]) {
        case 0:
            o->motionKind = 0x3B; /* what others see it doing: number 0x3B (not named yet) */
            o->unkD10[0] = 1;
            Char_SaveStart(o); /* remember where it stands as this begins */
            o->act[2]++; /* on to the next piece */
            o->unk31[1] = gOptions.halfRate ? 60 : 120;
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            /* This machine plays the character, and a player is helping: note event 6 with the helper's character. */
            if (is_locally_controlled_actor(o) == 1 && o->act[1] == 0xAC && link->type == ACTOR_TYPE_PLAYER) {
                Log_EventRecordWithValues(6, link->character, 0);
            }
            break;
        case 1:
            if (link->act[1] == 0xA1 && link->act[2] <= 2) {
                break;
            }
            switch (o->act[1]) {
            case 0xAC:
                                /* its animation's event mark (bit 0x40 of the first layer's mark byte), or the helper
                                   is done */
                if ((((s8 *)o)[0x1F1] & 0x40) || (link->act[1] == 0xA1 && link->act[2] == 0xFF)
                    || link->act[1] != 0xA1) {
                    o->act[0] = 1;
                    o->act[1] = 0xA3;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o); /* remember where it stands as this begins */
                }
                break;
            }
            break;
        }
        break;
    }
}
