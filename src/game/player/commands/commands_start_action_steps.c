/* BOTH GAMES | game > player > commands > commands_start_action_steps.c */
/* GAME.BIN: the starts of single action steps, status and zone helpers, the button-mash control of action 5 and
   functions that only pass their arguments on. */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "enemy_update.h"
#include "game_player_commands_decls.h"
#include "player_movement.h"

#define ENTER_ACTION_ONE(o, kind) \
    (o)->act[0] = 1; \
    (o)->act[1] = (kind); \
    (o)->act[2] = 0; \
    (o)->act[3] = 0

/* Starts action 1, step 0x6C.
   File 1 only. */
void Npc_StartAction1Step6C(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x6C);
    Char_SaveStart(o); /* remember where it stands as this begins */
}

/* Starts action 1, step 0x70.
   File 1 only. */
void Npc_StartAction1Step70(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x70);
    Char_SaveStart(o); /* remember where it stands as this begins */
}

/* Starts action 1, step 0x80.
   File 1 only. */
void Npc_StartAction1Step80(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x80);
    Char_SaveStart(o); /* remember where it stands as this begins */
}

/* Gives an NPC the command sel (0x114C, 0x114D).
   File 1 only. */
void Npc_QueueCommandSelector(void *o, u8 sel) {
    FIELD(o, u8, 0x114C) = 1;
    FIELD(o, u8, 0x114D) = sel;
}

/* Marks the character (0xBD0) and sets D_0048AEA8.
   Both games. */
void Npc_MarkCommandPending(DrawObjFull *o) {
    o->unkBD0 = 1;
    gWorldState.commandPending = 1;
}

/* Sets status 0x200000.
   File 1 only. */
void Npc_SetTransientCommand(DrawObjFull *o) {
    o->status |= 0x200000;
}

/* Sets status 0x200000 and marks the character (0xBD0).
   File 1 only. */
void Npc_SetTransientCommandAndMark(DrawObjFull *o) {
    o->status |= 0x200000;
    o->unkBD0 = 1;
}

/* Starts action 1, step 0x1D and tells the others (message 3).
   File 1 only. */
void Npc_StartAction1Step1DAndTell(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x1D);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Starts action 1, step 0x1A and tells the others (message 3).
   File 1 only. */
void Npc_StartAction1Step1AAndTell(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x1A);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Starts action 1, step 0x6B and tells the others (message 3).
   File 1 only. */
void Npc_StartAction1Step6BAndTell(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x6B);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Starts action 1, step 0x61 and tells the others (message 3).
   File 1 only. */
void Npc_StartAction1Step61AndTell(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x61);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Starts action 1, step 0, marks the character (0xBD0) and tells the others (message 1).
   Both games. */
void Npc_StartAction1Step0AndTell(DrawObjFull *o) {
    o->unkBD0 = 1;
    ENTER_ACTION_ONE(o, 0);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
}

/* Starts action 1, step 0x2E, sub-step 0, and marks the character (0xBD0).
   Both games. */
void Npc_StartAction1Step2ESub0(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x2E);
    Char_SaveStart(o); /* remember where it stands as this begins */
    o->act[3] = 0;
    o->unkBD0 = 1;
}

/* Starts action 1, step 0x2E, sub-step 1, and marks the character (0xBD0).
   Both games. */
void Npc_StartAction1Step2ESub1(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x2E);
    Char_SaveStart(o); /* remember where it stands as this begins */
    o->act[3] = 1;
    o->unkBD0 = 1;
}

/* Starts action 1, step 0x2E, sub-step 2, and marks the character (0xBD0).
   File 1 only. */
void Npc_StartAction1Step2ESub2(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x2E);
    Char_SaveStart(o); /* remember where it stands as this begins */
    o->act[3] = 2;
    o->unkBD0 = 1;
}

/* Starts action 1, step 0x2E, sub-step 3, and marks the character (0xBD0).
   File 1 only. */
void Npc_StartAction1Step2ESub3(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x2E);
    Char_SaveStart(o); /* remember where it stands as this begins */
    o->act[3] = 3;
    o->unkBD0 = 1;
}

/* Starts action 1, step 0x2E, sub-step 4, and marks the character (0xBD0).
   File 1 only. */
void Npc_StartAction1Step2ESub4(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x2E);
    Char_SaveStart(o); /* remember where it stands as this begins */
    o->act[3] = 4;
    o->unkBD0 = 1;
}

/* Cancels what the character was doing and starts action 1, step 0x6F.
   Both games. */
void Npc_CancelAndStartAction1Step6F(DrawObjFull *o) {
    Player_CancelForReaction(o);
    ENTER_ACTION_ONE(o, 0x6F);
    Char_SaveStart(o); /* remember where it stands as this begins */
}

/* From step 0x6D with byte 0x54F at 0x2B, starts action 1, step 0xE0.
   Both games. */
void Npc_StartAction1StepE0From6D(DrawObjFull *o) {
    if (o->motionKind == 0x2B && o->act[1] == 0x6D) {
        ENTER_ACTION_ONE(o, 0xE0);
        Char_SaveStart(o); /* remember where it stands as this begins */
    }
}

/* Starts action 1, step 0x39 and tells the others (message 3).
   File 1 only. */
void Npc_StartAction1Step39AndTell(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x39);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Starts action 1, step 0x7F and tells the others (message 3).
   File 1 only. */
void Npc_StartAction1Step7FAndTell(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x7F);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Starts action 1, step 0xB6 and tells the others (message 1).
   File 1 only. */
void Npc_StartAction1StepB6AndTell(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xB6);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
}

/* Starts action 1, step 0xB8 and tells the others (message 1).
   File 1 only. */
void Npc_StartAction1StepB8AndTell(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xB8);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
}

/* Letting go of left starts action 1, step 0x81; returns 1 when it did.
   File 1 only. */
s32 Npc_StartStep81OnLeftReleased(DrawObjFull *o) {
    if (o->ctrl.released & 8) {
        ENTER_ACTION_ONE(o, 0x81);
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* Letting go of right starts action 1, step 0x81; returns 1 when it did.
   File 1 only. */
s32 Npc_StartStep81OnRightReleased(DrawObjFull *o) {
    if (o->ctrl.released & 4) {
        ENTER_ACTION_ONE(o, 0x81);
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* Without up held, starts action 1, step 0x8A; returns 1 when it did.
   File 1 only. */
s32 Npc_StartStep8AWithoutUp(DrawObjFull *o) {
    if (!(o->ctrl.cur & CTRL_FORWARD)) {
        ENTER_ACTION_ONE(o, 0x8A);
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* Without up held, starts action 1, step 0x8A; returns 1 when it did.
   File 1 only. */
s32 Npc_StartStep8AWithoutUpViaAdapter(DrawObjFull *o) {
    if (!(o->ctrl.cur & CTRL_FORWARD)) {
        ENTER_ACTION_ONE(o, 0x8A);
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}
