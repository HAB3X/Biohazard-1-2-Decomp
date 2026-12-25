/* BOTH GAMES | game > player > hurt > hurt_die_without_motion.c */
/* Characters dying: the "dead" action (action 4) and three of its steps.

   Actor_RunDeadAction below is the list of every way of dying, by step number. See hurt.c for how actions, steps and
   pieces work.

   How the games differ: File 2 keeps the "down" status flags in other bits.

   Games: Both games.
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
#include "alpha_hunter_actions.h"
#include "batch_gameplay_step.h"
#include "enemy_update.h"
#include "gamedecl.h"
#include "game_player_hurt_decls.h"
#include "game_items_item_actions_decls.h"
#include "hurt_die_without_motion_decls.h"
#include "enums/actor_type.h"
void Player_DieWithoutMotion(DrawObjFull *o);

/* Dead action, step 2: a player's character dies on the spot, with no dying animation.

   What the player sees: the character is dead where it is. The local player's character plays its sound 0, and the game
   notes that this player is out.
   When the game runs it: once a frame while the character is in action 4, step 2, and is visible; only the first call
   does anything.
   In: o, the character. Out: nothing; the character itself is changed.

   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: the "down" status marks (dead and lying down) are 0x120 in File 1 and 0x140 in File 2.

   Games: Both games.
   Versions: Japanese. */
void Player_DieWithoutMotion(DrawObjFull *o) {
    /* Every frame: all five movement flags (walls do not stop it, it keeps its floor, nothing can hit it, it moves
       as far as its animation does, and flag 0x10, not known yet). */
    o->moveFlags |= 0x1F;
    o->noHitTimer = NO_HIT_FOREVER;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    if (o->visible != 0) {
        switch (o->act[2]) {
        case 0:
            /* Piece 0: mark it dead ("dying" for others to see, the "down" status flags, no health) and stop its
               animation from moving it. */
            o->act[2]++;
            o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
            o->status |= VER(0x120, 0x140);
            o->startingMotion = 1;
            o->hp = 0;
            Char_SaveStart(o);
            o->rootMove[0] = 0;
            o->rootMove[1] = 0;
            o->rootMove[2] = 0;
            /* A player's character: tell the other machines it has left its room. */
            if (o->type == ACTOR_TYPE_PLAYER) {
                announce_own_player_left_room(o->kind);
            }
            /* The character played on this machine: note that our character is out, and play its sound 0. */
            if (is_locally_controlled_actor(o) == 1) {
                gGame.ownCharOut = 1;
                request_class0_actor_sound(o, 0);
            }
            break;
        case 1:
            break;
        }
    }
}

/* Runs a character's "dead" action (action 4): tidies its hands, then runs the step for the way it is dying.

   What the player sees: whatever it held is put away or dropped; then the dying itself, by step.
   When the game runs it: once a frame while the character is in action 4.
   In: o, the character. Out: nothing.

   The steps (o->act[1]) and the function for each:
        0   health gone: tick_action_four_zero_health_motion_then_gauge_dependent_recovery_or_terminal_state_candidate
            (a name from a fan's label list, not decompiled yet) plays the collapse and, by the virus gauge, may let the
            character recover or send it on to its last pose
        1   Char_StepTerminalMotion    lies in its final pose
        2   Player_DieWithoutMotion    dies on the spot
        3   Char_StepDeathFall         falls down and stays lying (hurt.c)
        4   Char_StepDead              (hurt_step_dead.c)
        5   Actor_DieHiddenLoud        dies and is hidden
        6   Actor_DieHiddenLoudB       the same
        7   Char_RemoveDeadFromGame    hidden, quietly
        8   Actor_DieHiddenLoudC       the same as 5
        9   Player_DieAsIfHitFromBehind (hurt.c)
        10  Actor_DieVisible           dies in view
        11  Actor_DieVisibleB          the same
        any other number: the character is put back on its feet in the normal action
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Actor_RunDeadAction(DrawObjFull *o) {
    o->status |= 0x20000; /* status flag 0x20000 (the hurt and held actions put it on too; not named yet) */
    /* Something in its hand: put it away; no weapon is out. */
    if (o->handItem != 0) {
        ItemSlot_PutAway(o->handItem);
        o->handItem = 0;
        o->weaponKind = 0;
    }
    /* Drop what it carries, unless that was done already (flag 0x2000000 notes it). */
    if (!(o->flags & 0x2000000)) {
        Char_DropHeldItems(o, 0);
    }
    /* For the character played on this machine: on the first frame of any step but 0 and 7, write event 0x26 ("our
       character died", by its use here) into the game's record of the play (the event log the results screens read). */
    if (o->act[1] != 7 && o->act[1] > 0 && o->act[2] == 0 && is_locally_controlled_actor(o) == 1) {
        Log_EventRecordWithValues(0x26, 0, 0);
    }
    switch (o->act[1]) {
    case 0:
        tick_action_four_zero_health_motion_then_gauge_dependent_recovery_or_terminal_state_candidate(o);
        break;
    case 1:
        Char_StepTerminalMotion(o);
        break;
    case 2:
        Player_DieWithoutMotion(o);
        break;
    case 3:
        Char_StepDeathFall(o);
        break;
    case 4:
        Char_StepDead(o);
        break;
    case 5:
        Actor_DieHiddenLoud(o);
        break;
    case 6:
        Actor_DieHiddenLoudB(o);
        break;
    case 7:
        Char_RemoveDeadFromGame(o);
        break;
    case 8:
        Actor_DieHiddenLoudC(o);
        break;
    case 9:
        Player_DieAsIfHitFromBehind(o);
        break;
    case 10:
        Actor_DieVisible(o);
        break;
    case 11:
        Actor_DieVisibleB(o);
        break;
    default:
        /* An unknown step: back to action 1 (normal), standing, with the standing animation. */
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

/* Dead action, step 1: the character lies in its final pose.

   What the player sees: the character lies dead on its front or on its back, and stays so.
   When the game runs it: once a frame while the character is in action 4, step 1, and is visible.
   In: o, the character. act[3] may say which pose: 1 or 2. Out: nothing; the character itself is changed.

   The pieces, by the number in o->act[2]:
        0  mark it dead (runs straight on into piece 1)
        1  start the lying animation: 0x1043 or 0x1044
        2  keep it going

   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: the status marks set are 0x160 in File 1 (dead, lying down and 0x40) and 0x1C0 in File 2
   (its dead, lying down and 0x80).

   Games: Both games.
   Versions: Japanese. */
void Char_StepTerminalMotion(Character *o) {
    /* Every frame: movement flags 4 (cannot be hit), 8 (its animation moves it its own distance) and 0x10 (not known
       yet). */
    o->moveFlags |= 0x1C;
    o->noHitTimer = NO_HIT_FOREVER;
    /* Flag 4 of the character's flags asks for a fresh start: clear it and begin at piece 0. */
    if (o->flags & 4) {
        o->flags &= ~4;
        o->act[2] = 0;
    }
    if (o->visible != 0) {
        /* It lies flat on the ground (tilt 1) and stays so. */
        o->actionFlags |= 1;
        o->tilt = 1.0f;
        o->tiltStep = 0.0f;
        switch (o->act[2]) {
        case 0:
            /* Piece 0: mark it dead. */
            o->act[2]++;
            o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
            o->status |= VER(0x160, 0x1C0);
            o->startingMotion = 1;
            o->hp = 0;
            Char_SaveStart((DrawObjFull *)o);
        case 1:
            /* No "break" above: straight on into piece 1. Which pose? If act[3] says 1 or 2, that one. If not, look
               where bone 21 of its body (one joint of its skeleton) is from its centre: within a quarter turn of
               straight ahead, lying animation 0x1043 (and note 1); otherwise lying animation 0x1044 (and note 2). */
            o->act[2]++;
            or_primary_motion_track_flags_82((DrawObjFull *)o);
            switch (o->act[3]) {
            case 1:
                Char_StartMotion((DrawObjFull *)o, 0x1043, 0.0f, 10.0f);
                break;
            case 2:
                Char_StartMotion((DrawObjFull *)o, 0x1044, 0.0f, 10.0f);
                break;
            default:
                if ((u16)(Geom_HeadingTo(o->pos, ((TerminalModelView *)o->model)->bone21->trans) - o->rot[1] + 0x4000) <
                    0x8000) {
                    Char_StartMotion((DrawObjFull *)o, 0x1043, 0.0f, 10.0f);
                    o->act[3] = 1;
                } else {
                    Char_StartMotion((DrawObjFull *)o, 0x1044, 0.0f, 10.0f);
                    o->act[3] = 2;
                }
                break;
            }
            Actor_SetTrackRestartMarks((DrawObjFull *)o);
            break;
        case 2:
            /* Piece 2: keep the lying animation going. */
            Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f);
            break;
        }
    }
}
