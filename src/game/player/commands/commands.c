/* BOTH GAMES | game > player > commands > commands.c */
/* Small pieces of a character's actions: the room's other people (NPCs) checking whether they are alive, the reaction
   table's simple starts (Char_StartReaction runs them by o->reaction, from table D_006DDA80), and the control checks
   of action 1's steps 0x6B to 0x95 (step set 2 among them).

   Step set 2 is steps 0x74 to 0x7C: the way of moving that step 0x63 leads into after a climb (standing 0x74, turning
   0x75 and 0x76, walking 0x77, turning while walking 0x78 and 0x79, backing away 0x7A, its turns 0x7B and 0x7C; there
   is no running). What it looks like in the game is not proven. Frames: the game runs 30 a second; a count written
   gOptions.halfRate ? A : B uses A then (B is the same time in sixtieths of a second).
   Words used below: "action 1" is a character's normal action and its "step" (act[1]) says which move it is in; a
   "control check" is the function the game runs once a frame for a step to see whether a button the player presses
   starts another step; "answers 1" there is "another step started". The reaction table (D_006DDA80) holds the
   moves other code can queue for a character (a door, a hit, a script).

   How the games differ: most of the control checks are File 1's; File 2 has its own copies or none.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "zonerec.h"
#include "item.h"
#include "effect.h"
#include "job.h"
#include "relation.h"
#include "thing.h"
#include "options.h"
#include "room.h"
#include "talkcond.h"
#include "vu0.h"
#include "shot.h"
#include "gamedecl.h"
#include "batch_gameplay_step.h"
#include "actor_step.h"
#include "enemy_update.h"
#include "gamma_hunter_f1.h"
#include "game_player_movement_decls.h"
#include "game_player_decls.h"
#include "engine_sound_decls.h"
#include "game_player_commands_decls.h"
#include "commands_decls.h"
#include "ctrl_bits.h"
#include "enums/actor_type.h"

s32 Npc_GetLifeStatus(void *n);
void Npc_StepConversationTurn(void *n, void *b);

typedef struct {
    s16 v[4];
} Rot4;

/* NOT USED BY FILE 2: its own is in game/other_characters/npc_table_and_talk_f2.c. */
/* One frame of a living NPC (one of the room's other people) in its "alive" state (state 2 of the NPC's states: 2
   alive, 3 hurt, 4 dead): while it lives it takes its turn in the room's talk (Npc_StepConversationTurn), its way of
   moving reset unless it is held in a pair (status bit 0x80000, the pair mark). When it is hurt it goes to the hurt
   state, when it is dead to the dead state (no health, and a room message, 0x10A4), and the other players' machines
   are told. Runs from Npc_DispatchCommandStep. You see the NPC talk, and fall when it dies.
   Name: worked out from what it does.

   How the games differ: File 2's copy is not rebuilt from C yet.

   Games: File 1 only.
   Versions: Japanese. */
void Npc_UpdateTalkAndLife(Npc *o) {
    s32 r = Npc_GetLifeStatus(o);

    if (r == 0) {
        if (!(o->status & 0x80000)) {
            if (o->way != 0) {
                o->act[0] = 0;
                o->act[1] = 0;
                o->act[2] = 0;
                o->act[3] = 0;
                o->wayStep[0] = 0;
            }
            o->way = 0;
            o->visible = 1; /* drawn */
        }
        Npc_StepConversationTurn(o, (u8 *)o + 0x10A4);
        return;
    }
    if (r == 1) {
        o->state = 3;
    } else {
        o->state = 4;
        o->hp = 0; /* no health left */
        queue_actor_message_with_zero_payload(o->slot);
    }
    Npc_SendActionToOthers(o, 0);
}

/* State 3 of an NPC (hurt): first, online, the player whose machine runs the NPC tells the others; then it waits. When
   it lives again it goes back to state 2, alive (shown, its way of moving dropped); when it dies it goes to state 4,
   dead, and the others are told (update kind 6, "dead"). Runs once a frame in state 3. You see a hurt NPC get up or
   die. Name: worked out from what it does.
   Code note: the step byte is read through its address as a plain number, which keeps the original's later reads
   (match).

   Games: Both games.
   Versions: Japanese. */
void Npc_WaitForLifeToSettle(Npc *o) {
    s32 r;

    /* by the step byte: 0 tell the others, 1 wait for its life to settle */
    switch (*(s8 *)((s32)o + VER(0x1140, 0x1158))) {
    case 0:
        if (is_session_submode_1_or_2() == 1 && Room_ActorIsOurs(1, o->slot)) {
            Npc_SendActionToOthers(o, 1);
        }
        FIELD(o, s8, VER(0x1140, 0x1158)) += 1;
        break;
    case 1:
        r = Npc_GetLifeStatus(o);
        if (r == 0) {
            FIELD(o, u8, VER(0x1140, 0x1158)) = 0;
            o->state = 2;
            if (!(o->status & VER(0x80000, 0x8000000))) {
                if (o->way != 0) {
                    o->act[0] = 0;
                    o->act[1] = 0;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    o->wayStep[0] = 0;
                }
                o->way = 0;
                o->visible = 1; /* drawn */
            }
            if (is_session_submode_1_or_2() == 1 && Room_ActorIsOurs(1, o->slot)) {
                Npc_SendActionToOthers(o, 1);
            }
        } else if (r == 2) {
            FIELD(o, u8, VER(0x1140, 0x1158)) = 0;
            o->state = 4;
            queue_actor_message_with_zero_payload(o->slot);
            Npc_SendActionToOthers(o, 6);
        }
        break;
    }
}

/* Reactions 0xD and 0xE (the reaction table D_006DDA80): start action 1 at step 0x71 (reaction 0xD) or 0x72 (0xE),
   where the character walks to a door and the door starts to move, and tell the other players' machines. You see the
   person go to a door and open it. The sel it is given is replaced in both cases. Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Npc_StartAction1AtSelectedStep(DrawObjFull *o, u8 sel) {
    switch (o->reaction) {
    case 0xD:
        sel = 0x71;
        break;
    case 0xE:
        sel = 0x72;
        break;
    }
    o->act[0] = 1;
    o->act[1] = sel;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Reaction 0x12 (the reaction table D_006DDA80; a door queues it, Door_EndInteraction, when the character's work at
   it ends): from steps 0x88 to 0x8B (working at the door) it starts step 0x8C (the last door animation, then stand),
   from any other step 0x8D (one animation, then stand). You see the character finish at the door. Name: worked out
   from what it does.

   Games: Both games.
   Versions: Japanese. */
void set_actor_secondary8c_or8d(DrawObjFull *o) {
    switch (o->act[1]) {
    case 0x88:
    case 0x89:
    case 0x8A:
    case 0x8B:
        o->act[0] = 1;
        o->act[1] = 0x8C;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        break;
    default:
        o->act[0] = 1;
        o->act[1] = 0x8D;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        break;
    }
}

/* Reaction 0x25 (the reaction table D_006DDA80): the character's health runs out. It marks it dying (status bit 8;
   condition 3, "dying", no health), takes off the other hurt marks (status bits 0xA8; File 2 0x68), puts it
   standing in action 1 with the standing animation (0x2050) at once, and tells the other players' machines. You see
   the character drop to its dying state. (File 1 sets status bits 0x18, dying and its second dying mark; File 2 bit
   8.)
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void initialize_actor_zero_health_flags(DrawObjFull *o) {
    o->status &= ~VER(0xA8, 0x68);
    o->status |= VER(0x18, 8);
    o->prevCondition = 3;
    o->condition = 3;
    o->hp = 0; /* no health left */
    o->motionKind = 0; /* what others see it doing: nothing special */
    o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
    /* Back to action 1 (moving about normally), standing. */
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 1;
    o->act[3] = 0;
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_StartMotion(o, 0x2050, 0.0f, 0.0f); /* the standing animation, blended in over 0 frames */
    Actor_SetTrackRestartMarks((Thing *)o); /* mark every animation layer to start over */
    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
}

/* Reaction 0x26 (the reaction table D_006DDA80), also used by scripts: puts the character back where it was saved
   (the position kept at byte 0xABC of the character) and on its saved heading, upright, with its tilt mark and its
   tilt amount (the number at byte 0xB90) cleared, so the animation does not move it this frame. You see the
   character jump back to its saved spot. Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void restore_actor_saved_transform(Actor *t) {
    *(Vec3 *)t->pos = *(Vec3 *)((u8 *)t + 0xABC);
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    t->rot[0] = 0;
    t->rot[1] = t->standHeading;
    t->rot[2] = 0;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    FIELD(t, s16, VER(0x548, 0x544)) = FIELD(t, s16, VER(0x548, 0x544)) & -2;
    FIELD(t, s32, VER(0xB90, 0xBA8)) = 0;
    /* The animation must not move it this frame. */
    t->rootMove[0] = 0.0f;
    t->rootMove[1] = 0.0f;
    t->rootMove[2] = 0.0f;
}

/* Reaction 0x27 (the reaction table D_006DDA80; a door queues it): the character stands (action 1, step 0) and the
   other players' machines are told. Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void set_actor_action_one_secondary_0(DrawObjFull *o) {
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
}

/* Reaction 0x29 (the reaction table D_006DDA80): the character stands (action 1, step 0) under a script's control:
   the "script's command" status mark (bit 0x200000) and unkBD0 (the script holds its controls) are put on, and the
   other players' machines are told. You see the character stop and stand while a scene plays. Name: worked out
   from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void set_actor_action_one_snapshot(DrawObjFull *o) {
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o); /* remember where it stands as this begins */
    o->status |= 0x200000;
    o->unkBD0 = 1;
    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
}

/* The control check of step 0x6B of the normal action (the character lines up at a door and plays a door animation): it
   is empty and always answers 0, so nothing the player presses changes the step. File 1's control-check table runs it
   once a frame in the step.

   Games: File 1 only.
   Versions: Japanese. */
s32 func_005F5520(void) {
    return 0;
}

/* The control check of step 0x6C of the normal action (a door animation plays with the door moving along, then the
   character turns half round): it is empty and always answers 0, so nothing the player presses changes the step. File
   1's control-check table runs it once a frame in the step.

   Games: File 1 only.
   Versions: Japanese. */
s32 func_005F5530(void) {
    return 0;
}

/* The control check of step 0x6D (the character holds a door animation, with the door moving along). Each frame it
   sets startingMotion (the animation's start mode) to 5 and plays a footstep when any button was pressed, else to 1;
   pressing confirm (CTRL_CONFIRM) starts step 0x6E (the door animation that ends it). Answers 1 when it did, else 0.
   File 1's control-check table runs it once a frame in the step. Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 Player_SetButtonModeOrStartStep6E(DrawObjFull *o) {
    if (o->ctrl.pressed != 0) {
        o->startingMotion = 5;
        play_footstep_sound(o, 0);
    } else {
        o->startingMotion = 1; /* 1 while a special animation is being started */
    }
    if (o->ctrl.pressed & CTRL_CONFIRM) {
        o->act[0] = 1;
        o->act[1] = 0x6E;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* The control check of step 0x6E of the normal action (a door animation plays with the door moving along, the character
   turns half round and stands): it is empty and always answers 0, so nothing the player presses changes the step. File
   1's control-check table runs it once a frame in the step.

   Games: File 1 only.
   Versions: Japanese. */
s32 func_005F55C0(void) {
    return 0;
}

/* The control check of step 0x6F of the normal action (a door animation plays, then the character stands): it is empty
   and always answers 0, so nothing the player presses changes the step. File 1's control-check table runs it once a
   frame in the step.

   Games: File 1 only.
   Versions: Japanese. */
s32 func_005F55D0(void) {
    return 0;
}

/* The control check of step 0x70 of the normal action (the character is put at the door's spot and holds an animation
   there): it is empty and always answers 0, so nothing the player presses changes the step. File 1's control-check
   table runs it once a frame in the step.

   Games: File 1 only.
   Versions: Japanese. */
s32 func_005F55E0(void) {
    return 0;
}

/* The control check of step 0xE0 of the normal action (a wait of 30 frames (1 second), then a door animation, a sound,
   and the character stands): it is empty and always answers 0, so nothing the player presses changes the step. File 1's
   control-check table runs it once a frame in the step.

   Games: File 1 only.
   Versions: Japanese. */
s32 func_005F55F0(void) {
    return 0;
}

/* The control check of steps 0x71 to 0x73 of the normal action (the character walks to a door and the door starts to
   move): it is empty and always answers 0, so nothing the player presses changes the step. File 1's control-check table
   runs it once a frame there.

   Games: File 1 only.
   Versions: Japanese. */
s32 func_005F5600(void) {
    return 0;
}

/* The control check of step 0x74 (standing in step set 2). For a player, and not while our own player has the map open
   (D_0048BF7E, the map-open mark, holds its number plus 1), in order: two checks that do nothing (they always answer
   0), obstacles, the action button, zones and idle; back held starts step 0xDE (an animation and a half turn); then
   walk and turn (step set 2). Answers 1 once one starts, else 0. Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Player_CheckIdleActions(DrawObjFull *o) {
    if (o->type != ACTOR_TYPE_PLAYER) {
        return 0;
    }
    if (is_locally_controlled_actor(o) == 1 && D_0048BF7E[0] == o->kind + 1) {
        return 0;
    }
    if (Char_CheckNothingAfterStickFlick(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckNothingAfterCondition(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && check_action_button_for_local_player(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->ctrl.cur & CTRL_BACK) {
        o->act[0] = 1;
        o->act[1] = 0xDE;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckWalk(o, 2)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckTurn(o, 2)) {
        return 1;
    }
    return 0;
}

/* The control check of steps 0x75 and 0x76 (turning on the spot in step set 2). For a player, in order: an empty
   check, obstacles, the action button, zones and idle, walk, a turn button pressed; with both turn buttons (left, 4,
   and right, 8) let go it stands (step 0x74). Answers 1 once one starts, else 0. Name: worked out from what it does
   (first given by a fan's label list; "preempt" there: another step can take over before the turn goes on).

   Games: Both games.
   Versions: Japanese. */
s32 preempt_actor_control_chain(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckNothingAfterCondition(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && check_action_button_for_local_player(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckWalk(o, 2)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckTurnPressed(o, 2)) {
        return 1;
    }
    if (!(o->ctrl.cur & 0xC)) {
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* The control check of step 0x77 (walking in step set 2). For a player, in order: an empty check, obstacles, the
   action button, zones and idle, turning; with forward let go, a held turn button turns on the spot while steering
   with the stick, else it stands (step 0x74). Answers 1 once one starts, else 0. Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Player_CheckUpReleasedStep74(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckNothingAfterCondition(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && check_action_button_for_local_player(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckTurn(o, 2)) {
        return 1;
    }
    if (!(o->ctrl.cur & CTRL_FORWARD)) {
        if (resume_turn_step_from_held_button(o, 2)) {
            return 1;
        }
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* The control check of steps 0x78 and 0x79 (turning while walking in step set 2). For a player, in order: an empty
   check, obstacles, the action button, zones and idle; with forward let go it turns on the spot (stick steering) or
   stands (step 0x74); then turning; with forward held it walks on (step 0x77, joining it past its start). Answers 1
   once one starts, else 0.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
s32 preempt_actor_control_chain_or_select(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckNothingAfterCondition(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && check_action_button_for_local_player(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (!(o->ctrl.cur & CTRL_FORWARD)) {
        if (resume_turn_step_from_held_button(o, 2)) {
            return 1;
        }
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckTurn(o, 2)) {
        return 1;
    }
    if (o->ctrl.cur & CTRL_FORWARD) {
        o->act[0] = 1;
        o->act[1] = 0x77;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* The control check of step 0x7A (backing away in step set 2). For a player: obstacles, zones and idle, turning; with
   back let go it stands (step 0x74). Answers 1 once one starts, else 0. Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Player_CheckDownReleasedStep74(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckTurn(o, 2)) {
        return 1;
    }
    if (!(o->ctrl.cur & CTRL_BACK)) {
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* The control check of steps 0x7B and 0x7C (turning while backing away in step set 2). For a player: obstacles, zones
   and idle; with back let go it stands (step 0x74); then turning; with back held it backs away again (step 0x7A,
   joining it past its start). Answers 1 once one starts, else 0. Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Player_CheckDownStep74Or7A(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (!(o->ctrl.cur & CTRL_BACK)) {
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckTurn(o, 2)) {
        return 1;
    }
    if (o->ctrl.cur & CTRL_BACK) {
        o->act[0] = 1;
        o->act[1] = 0x7A;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* The control check of step 0x7D of the normal action (an animation plays, then the character goes to step 0x74
   (standing in step set 2)): it is empty and always answers 0, so nothing the player presses changes the step. File 1's
   control-check table runs it once a frame in the step.

   Games: File 1 only.
   Versions: Japanese. */
s32 func_005F5CF0(void) {
    return 0;
}

/* The control check of step 0x7E of the normal action (an animation plays, then the character stands): it is empty and
   always answers 0, so nothing the player presses changes the step. File 1's control-check table runs it once a frame
   in the step.

   Games: File 1 only.
   Versions: Japanese. */
s32 func_005F5D00(void) {
    return 0;
}

/* The control check of step 0xDE of the normal action (an animation plays, the character turns half round and goes to
   step 0x74 (standing in step set 2)): it is empty and always answers 0, so nothing the player presses changes the
   step. File 1's control-check table runs it once a frame in the step.

   Games: File 1 only.
   Versions: Japanese. */
s32 func_005F5D10(void) {
    return 0;
}

/* The control check of step 0x7F (the character goes to a ledge's spot and steps onto it; then step 0x81, holding on
   to the ledge). At its first piece it sets the button-press count (struggle) to 10 and timer3 to half a second (15
   frames; 30 sixtieths), which step 0x81's check then counts down. Always answers 0. Name: worked out from what it
   does (first given by a fan's label list; "cdd" is that list's word for the press count).
   Code note: match: a one-case switch builds the original's jump over the answer.

   Games: File 1 only.
   Versions: Japanese. */
s32 seed_actor_cdd_and_edge_timer(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->struggle = 10;
        o->timer3 = gOptionsHalfRate[0] ? 0xF : 0x1E;
        break;
    }
    return 0;
}

/* The control check of step 0x80 of the normal action (two animations play with no shadow, then the character stands):
   it is empty and always answers 0, so nothing the player presses changes the step. File 1's control-check table runs
   it once a frame in the step.

   Games: File 1 only.
   Versions: Japanese. */
s32 func_005F5D60(void) {
    return 0;
}

/* The control check of step 0x88 of the normal action (the character walks to a door's spot and gets into place there):
   it is empty and always answers 0, so nothing the player presses changes the step. File 1's control-check table runs
   it once a frame in the step.

   Games: File 1 only.
   Versions: Japanese. */
s32 func_005F5FE0(void) {
    return 0;
}

/* The control check of step 0x8A of the normal action (the character leaves the zone it was using, plays an animation
   and stands): it is empty and always answers 0, so nothing the player presses changes the step. File 1's control-check
   table runs it once a frame in the step.

   Games: File 1 only.
   Versions: Japanese. */
s32 func_005F6040(void) {
    return 0;
}

/* The control check of step 0x8C of the normal action (the character plays the last animation of its door work and
   stands): it is empty and always answers 0, so nothing the player presses changes the step. File 1's control-check
   table runs it once a frame in the step.

   Games: File 1 only.
   Versions: Japanese. */
s32 func_005F60A0(void) {
    return 0;
}

/* The control check of step 0x8D of the normal action (the character plays one animation and stands): it is empty and
   always answers 0, so nothing the player presses changes the step. File 1's control-check table runs it once a frame
   in the step.

   Games: File 1 only.
   Versions: Japanese. */
s32 func_005F60B0(void) {
    return 0;
}

/* The control check of steps 0x8E and 0x8F of the normal action (the character walks to a door's spot and lines up
   there): it is empty and always answers 0, so nothing the player presses changes the step. File 1's control-check
   table runs it once a frame there.

   Games: File 1 only.
   Versions: Japanese. */
s32 func_005F60C0(void) {
    return 0;
}

/* The control check of steps 0x92 to 0x95 of the normal action (the character plays the animation that ends its work at
   a door or zone, then stands): it is empty and always answers 0, so nothing the player presses changes the step. File
   1's control-check table runs it once a frame there.

   Games: File 1 only.
   Versions: Japanese. */
s32 func_005F61B0(void) {
    return 0;
}

#ifndef VERSION_F2
/* The control check of step 0x81: the character holds on at a ledge (steps 0x7F to 0x83: it steps on, holds on, and
   edges sideways; File 2 calls step 0x82 Char_EdgeSideways). Pressing buttons fast enough (10 counted presses)
   takes it to step 0xD6 (an animation, then the next step); left or right edges it sideways.
   When the game runs it: once a frame in step 0x81, from File 1's control-check table.
   In: actor, the character. Out: 1 when another step started, else 0.
   Steps:
     1. A check that does nothing first.
     2. When the character's motion set has animation 0x304 (Char_LookUpMotionVariantEntry): while lockDir (its
        "directions locked" mark) is on, the direction buttons are ignored. At its first piece the press count (cdd)
        starts at 10 and the timer at half a second (15 frames; 30 sixtieths), unless the motion kind is 0x31. In
        pieces 1 and 2 the count goes back to 10 when the timer runs out; each press that lowers it
        (Player_ReduceMashCount) starts the timer again; at 0 the character starts step 0xD6.
     3. Right held (8) starts step 0x82, left held (4) step 0x83 (edging sideways).
   Name: worked out from what it does (first given by a fan's label list).
   The code reads the character's buttons through a small view of its own (CddActorView): pressedBtns is the
   buttons pressed this frame (ctrl.pressed) and heldBtns the buttons held (ctrl.cur).

   Games: File 1 only.
   Versions: Japanese. */
s32 Char_StepCddEdgeAction(DrawObjFull *actor) {
    CddActorView *o = (CddActorView *)actor;
    u8 prev;

    /* step 1: an empty check */
    if (Char_CheckNothingAfterStickFlick(actor) != 0) {
        return 1;
    }
    /* step 2: the mash count, with motion variant 0x304 */
    if (Char_LookUpMotionVariantEntry(actor, 0x304) != 0) {
        /* the direction buttons do not count while lockDir is set */
        if (o->lockDir != 0) {
            o->heldBtns &= ~0xF;
            o->pressedBtns &= ~0xF;
        }
        switch (o->act[2]) {
        case 0:
            if (o->motionKind != 0x31) {
                o->cdd = 10;
                o->timer = gOptions.halfRate ? 15 : 30;
            }
            break;
        case 1:
        case 2:
            prev = o->cdd;
            /* half a second with no press: the count goes back to 10 */
            if (o->timer-- <= 0) {
                o->timer = gOptions.halfRate ? 15 : 30;
                o->cdd = 10;
            }
            /* mashed down to 0: step 0xD6; a press that lowered it starts the timer again */
            if (Player_ReduceMashCount(actor) <= 0) {
                o->act[0] = 1;
                o->act[1] = 0xD6;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(actor); /* remember where it stands as this begins */
            } else if (o->cdd != prev) {
                o->timer = gOptions.halfRate ? 15 : 30;
            }
            break;
        }
    }
    /* step 3: right held starts step 0x82, left held step 0x83 */
    if (o->heldBtns & 8) {
        o->act[0] = 1;
        o->act[1] = 0x82;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(actor); /* remember where it stands as this begins */
        return 1;
    }
    if (o->heldBtns & 4) {
        o->act[0] = 1;
        o->act[1] = 0x83;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(actor); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}
#endif
