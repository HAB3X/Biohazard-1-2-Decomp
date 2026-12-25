/* BOTH GAMES | game > not sorted yet > npc_ways.c */
/* The ways a computer-run character (an NPC) moves: way 2 and ways 3 to 15 (Npc_StepWay in
   collision_and_npc_movement.c picks one by the character's way number every frame): run to a point, use a zone,
   back away, aim, fire, lower the gun, turn to a facing. Each runs a character step until the character is near
   enough, then ends the way.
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
#include "zone.h"
#include "job.h"
#include "options.h"
#include "gamedecl.h"
#include "model.h"
#include "doormot.h"
#include "vu0.h"
#include "actor_step.h"
#include "batch_gameplay_step.h"
#include "char_action_steps.h"
#include "effect_pool.h"
#include "enemy_update.h"
#include "hurt_terminal_step.h"
#include "low_detail_zombie.h"
#include "npc_script_f1.h"
#include "player_movement.h"
#include "actor_motion_step.h"
#include "room_change_decls.h"
#include "room_model_task.h"
#include "game_effects_decls.h"
#include "game_effects_pool_decls.h"
#include "game_enemies_common_update_decls.h"
#include "game_items_inventory_decls.h"
#include "game_rooms_decls.h"
#include "game_not_sorted_yet_types.h"
#include "prompt_wait_step.h"
#include "room_model_turn.h"
#include "game_talk_speech_decls.h"
#include "and_scripted_play_motion_f1_decls.h"
#include "character_steps_and_update_lists_decls.h"
#include "npc_ways_decls.h"

void Char_RunSecondaryAction(DrawObjFull *o);
s32 Item_SelectUseAction(DrawObjFull *o);
s32 Npc_ClassifyTargetYaw(DrawObjFull *o, s16 ang, s16 w);
u8 Char_GetStepToward(DrawObjFull *o, f32 *to, s16 tol);
void Char_TurnToward(DrawObjFull *o, s32 a);
#ifdef VERSION_F2
void *Actor_FindByNumber(u8 id);
void get_angles_between_bones(DrawObjFull *o, u16 bone, DrawObjFull *p, u16 pbone, s16 *ang);

/* Answers the character `o` aims at (by the number at its byte 0xCDC), or nothing (NULL) when it aims at no one
   (0xFF). Char_LeanToAim uses it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline DrawObjFull *Char_GetAimTarget(DrawObjFull *o) {
    DrawObjFull *target = NULL;

    if (o->unkCDC != 0xFF) {
        target = Actor_FindByNumber(o->unkCDC);
    }
    return target;
}

/* Tilts the character's gun up or down toward its aim target: the angle from its bone 0xB (which bone that is is not
   known yet) to the target's chosen bone, kept within 0x2000 (an eighth of a full turn, 0x10000) either way. File
   2's Npc_WayFireRepeatedly uses it every frame while a computer character fires, so the player sees the gun follow
   the target.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline void Char_LeanToAim(DrawObjFull *o) {
    s16 ang[4];
    DrawObjFull *target;

    if (o->unkCDC != 0xFF) {
        target = Char_GetAimTarget(o);
        if (target != NULL) {
            get_angles_between_bones(o, 0xB, target, target->unk550[1], ang);
            o->aimPitch = ang[0];
            if (o->aimPitch > 0x2000) {
                o->aimPitch = 0x2000;
            }
            if (o->aimPitch < -0x2000) {
                o->aimPitch = -0x2000;
            }
        }
    }
}

#endif

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_f2.c. */
/* Way 2: turns the character toward its point, then runs to it (step 6 of action 1) until it is within 20 game units,
   where it clears its goal (its byte 0xFCC), which ends the way. Char_GetStepToward picks the step: 1 or 2 turn on the
   spot, 3 walk (taken as 6, run), 0x15 turn round. Runs every frame while a computer-run character moves by way 2
   (Npc_StepWay picks it; a way is one of a computer character's ways of moving through a room).
   Way steps (wayStep): 0 and 1 choose; 2 turn on the spot; 3 turn round; 4 run to the point.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Npc_WayRunTo(DrawObjFull *o) {
    u8 before = o->act[1];

    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        o->act[0] = 1;
        o->act[1] = Char_GetStepToward(o, o->walkGoal, 0x600);
        switch (o->act[1]) {
        case 3:
            o->wayStep = 4;
            o->act[1] = 6;
            break;
        case 1:
            o->wayStep = 2;
            break;
        case 2:
            o->wayStep = 2;
            break;
        case 0x15:
            o->wayStep = 3;
            break;
        }
        if (o->act[1] != before) {
            o->act[3] = 0;
            o->act[2] = 0;
            Char_RunKindStep(o);
        }
        break;
    case 2:
        Char_RunKindStep(o);
        o->act[0] = 1;
        o->act[1] = Char_GetStepToward(o, o->walkGoal, 0x600);
        if (o->act[1] == 3) {
            o->act[1] = 6;
        }
        if (o->act[1] == 6) {
            o->wayStep = 4;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 3:
        Char_RunKindStep(o);
        if (o->act[1] != 0x15) {
            o->wayStep = 4;
            o->act[0] = 1;
            o->act[1] = 6;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 4:
        if (Char_GetFloorDistance(o, o->walkGoal) < 20.0f) {
            o->unkFCC = 0;
        }
        Char_TurnToward(o, 1);
        Char_RunKindStep(o);
        break;
    }
}

/* Ways 3 and 4: puts the character in step 0xF of action 1 (in File 1's step table, the first step of getting onto a
   lift, Player_LiftEnterA) and keeps running that step; once it is within 50 game units of its goal it clears the goal
   (ending the way) but goes on running the step. Runs every frame while a computer-run character moves by way 3 or 4
   (Npc_StepWay picks it).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void run_step_0f_until_within_50(DrawObjFull *o) {
    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        if (o->act[1] == 0xF) {
            break;
        }
        o->act[0] = 1;
        o->act[1] = 0xF;
        o->act[3] = 0;
        o->act[2] = 0;
    case 2:
        Char_RunKindStep(o);
        if (Char_GetDistance(o, (f32 *)((u8 *)o + VER(0xFDC, 0xFFC))) < 50.0f) {
            o->unkFCC = 0;
            o->wayStep++;
        }
        break;
    case 3:
        Char_RunKindStep(o);
        break;
    }
}

/* Way 5: as ways 3 and 4 with step 0x10 of action 1 (in File 1's step table, the second way of getting onto a lift,
   Player_LiftEnterB): it keeps running that step and clears its goal once it is within 50 game units of it. Runs
   every frame while a computer-run character moves by way 5 (Npc_StepWay picks it).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void run_step_10_until_within_50(DrawObjFull *o) {
    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        if (o->act[1] == 0x10) {
            break;
        }
        o->act[0] = 1;
        o->act[1] = 0x10;
        o->act[3] = 0;
        o->act[2] = 0;
    case 2:
        Char_RunKindStep(o);
        if (Char_GetDistance(o, (f32 *)((u8 *)o + VER(0xFDC, 0xFFC))) < 50.0f) {
            o->unkFCC = 0;
            o->wayStep++;
        }
        break;
    case 3:
        Char_RunKindStep(o);
        break;
    }
}

/* Way 6: uses the zone the character stands in (Char_DoZoneAction; a zone is an invisible area of the room that does
   something when touched), then runs its step until it is back at step 0 (standing) or at step 0x34 (in File 1's step
   table, standing on a lift while it moves). Runs every frame while a computer-run character moves by way 6
   (Npc_StepWay picks it).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Npc_WayUseZone(DrawObjFull *o) {
    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        Char_DoZoneAction(o, 1);
        Char_RunKindStep(o);
    case 2:
        Char_RunKindStep(o);
        switch (o->act[1]) {
        case 0:
        case 0x34:
            o->wayStep++;
            o->unkFCC = 0;
            break;
        }
        break;
    case 3:
        Char_RunKindStep(o);
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_f2.c. */
/* Way 7: turns the character's back to its point (the turns of Npc_WayRunTo swapped: a turn one way becomes the other,
   facing it becomes turn round 0x15, and its back to it becomes step 9), then moves to it facing away (step 9,
   moving backwards) until it is within 20 game units. Runs every frame while a computer-run character moves by way 7
   (Npc_StepWay picks it).
   Way steps (wayStep): 0 and 1 choose; 2 turn on the spot; 3 turn round; 4 move backwards to the point.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Npc_WayBackAwayTo(DrawObjFull *o) {
    u8 before = o->act[1];

    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        o->act[0] = 1;
        o->act[1] = Char_GetStepToward(o, o->walkGoal, 0x600);
        switch (o->act[1]) {
        case 3:
            o->wayStep = 3;
            o->act[1] = 0x15;
            break;
        case 1:
            o->wayStep = 2;
            o->act[1] = 2;
            break;
        case 2:
            o->wayStep = 2;
            o->act[1] = 1;
            break;
        case 0x15:
            o->wayStep = 4;
            o->act[1] = 9;
            break;
        }
        if (o->act[1] != before) {
            o->act[3] = 0;
            o->act[2] = 0;
            Char_RunKindStep(o);
        }
        break;
    case 2:
        Char_RunKindStep(o);
        o->act[0] = 1;
        o->act[1] = Char_GetStepToward(o, o->walkGoal, 0x600);
        switch (o->act[1]) {
        case 3:
            o->act[1] = 0x15;
            break;
        case 1:
            o->act[1] = 2;
            break;
        case 2:
            o->act[1] = 1;
            break;
        case 0x15:
            o->act[1] = 9;
            o->act[3] = 0;
            o->act[2] = 0;
            o->wayStep = 4;
            break;
        }
        break;
    case 3:
        Char_RunKindStep(o);
        if (o->act[1] != 0x15) {
            o->wayStep = 4;
            o->act[0] = 1;
            o->act[1] = 9;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 4:
        if (Char_GetFloorDistance(o, o->walkGoal) < 20.0f) {
            o->unkFCC = 0;
        }
        Char_TurnToward(o, 2);
        Char_RunKindStep(o);
        break;
    }
}

/* Way 8: puts the character in action 1, step 0x48 when its byte 0x1155 (File 2: 0x1167) is 0, else step 0x49 (both
   steps run actor_action_one_states48_49_direct; what they show is not known yet), then runs that step. Runs every
   frame while a computer-run character moves by way 8 (Npc_StepWay picks it).
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 1 first copies the character's halfword at 0xFD4 into 0x522 (what they hold is not known
   yet).
   Games: Both games.
   Versions: Japanese. */
void Npc_WayStep48Or49(DrawObjFull *o) {
    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
#ifndef VERSION_F2
        FIELD(o, s16, 0x522) = FIELD(o, s16, 0xFD4);
#endif
        if (FIELD(o, s8, VER(0x1155, 0x1167)) == 0) {
            o->act[0] = 1;
            o->act[1] = 0x48;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
        } else {
            o->act[0] = 1;
            o->act[1] = 0x49;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
        }
    case 2:
        Char_RunSecondaryAction(o);
        break;
    case 3:
        o->unkFCC = 0;
        break;
    }
}

/* Way 9: raises the gun (from action 1 to action 2, step 0: starting to aim) and runs the aim's step once. Runs every
   frame while a computer-run character moves by way 9 (Npc_StepWay picks it).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Npc_WayStartAiming(DrawObjFull *o) {
    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        if (o->act[0] != 2) {
            if (o->act[0] == 1) {
                o->act[0] = 2;
                o->act[1] = 0;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o); /* remember where it stands as this begins */
            } else {
                o->wayStep = 3;
            }
        }
        break;
    case 2:
        Char_RunSecondaryAction(o);
    case 3:
        o->unkFCC = 0;
        break;
    }
}

/* Way 10: aims (action 2) when the character is not aiming yet, fires once (the shot the fire button would start),
   and ends the way when the shot is over (its aim step comes back to step 1, holding the aim). Runs every frame while
   a computer-run character moves by way 10 (Npc_StepWay picks it).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Npc_WayAimAndFire(DrawObjFull *o) {
    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        if (o->act[0] == 2) {
            Item_SelectUseAction(o);
            o->wayStep = 3;
        } else if (o->act[0] == 1) {
            o->act[0] = 2;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
        } else {
            o->wayStep = 5;
        }
        break;
    case 2:
        Char_RunSecondaryAction(o);
        if (o->act[1] == 1) {
            Item_SelectUseAction(o);
            o->wayStep++;
        }
        break;
    case 3:
        Char_RunSecondaryAction(o);
        if (o->act[1] == 1) {
            o->wayStep++;
        }
        break;
    case 4:
        Char_RunSecondaryAction(o);
    case 5:
        o->unkFCC = 0;
        break;
    }
}

/* Way 11: lowers the gun (action 2, step 7: putting the weapon down) and runs that until the character is back in
   action 1. Runs every frame while a computer-run character moves by way 11 (Npc_StepWay picks it).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Npc_WayLowerGun(DrawObjFull *o) {
    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        if (o->act[0] == 2) {
            o->act[0] = 2;
            o->act[1] = 7;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
        } else {
            o->wayStep = 4;
        }
        break;
    case 2:
        Char_RunSecondaryAction(o);
        if (o->act[0] == 1) {
            o->wayStep++;
        }
        break;
    case 3:
        Char_RunSecondaryAction(o);
    case 4:
        o->unkFCC = 0;
        break;
    }
}

/* Ways 12 and 14: aims and fires at the target as many times as the character's shot count says (its byte 0x113C),
   then lowers the gun (step 7 of action 2). If the character drops into reloading (step 0x3F of action 1) it waits
   for the reload to end, then starts the way again. Runs every frame while a computer-run character moves by way 12
   or 14 (Npc_StepWay picks it).
   Way steps (wayStep): 0 and 1 start aiming; 2 aim, then fire; 3 wait for the shot; 4 fire again or lower the gun;
   5 wait to be back in action 1; 6 and 7 end; 8 wait out a reload.
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 2 also keeps the gun tilted toward the target (Char_LeanToAim) and turns the whole
   character to face it.
   Games: Both games.
   Versions: Japanese. */
void Npc_WayFireRepeatedly(DrawObjFull *o) {
#ifdef VERSION_F2
    DrawObjFull *target;

#endif
    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        if (o->act[0] == 2) {
            o->unk24 = Char_PickAimTarget(o);
            if (o->act[1] == 1) {
                Item_SelectUseAction(o);
                o->wayStep = 3;
            } else {
                o->act[0] = 2;
                o->act[1] = 0;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o); /* remember where it stands as this begins */
            }
        } else if (o->act[0] == 1) {
            o->act[0] = 2;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
        } else {
            o->wayStep = 7;
        }
        break;
    case 2:
#ifdef VERSION_F2
        Char_LeanToAim(o);
        target = Actor_FindByNumber(o->unkCDC);
        if (target != NULL) {
            o->rot[1] = Geom_HeadingTo(o->pos, target->pos);
        }
#endif
        Char_RunSecondaryAction(o);
        if (o->act[1] == 1) {
            Item_SelectUseAction(o);
            o->wayStep++;
        }
        break;
    case 3:
#ifdef VERSION_F2
        Char_LeanToAim(o);
#endif
        Char_RunSecondaryAction(o);
        if (o->act[1] == 1) {
            o->wayStep++;
        }
        if (o->act[0] == 1) {
            if (o->act[1] == 0x3F) {
                o->wayStep = 8;
            }
        }
        break;
    case 4:
        Char_RunSecondaryAction(o);
        if (--((Npc *)o)->unk113C != 0) {
            Item_SelectUseAction(o);
            o->wayStep = 3;
            o->unk24 = Char_PickAimTarget(o);
#ifdef VERSION_F2
            Char_LeanToAim(o);
#endif
        } else {
            o->wayStep++;
            o->act[0] = 2;
            o->act[1] = 7;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
        }
        break;
    case 5:
        Char_RunSecondaryAction(o);
        if (o->act[0] == 1) {
            o->wayStep++;
        }
        break;
    case 6:
        Char_RunSecondaryAction(o);
    case 7:
        o->unkFCC = 0;
        break;
    case 8:
        Char_RunSecondaryAction(o);
        if (o->act[1] != 0x3F) {
            o->wayStep = 0;
        }
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_f2.c. */
/* Way 13: turns the character to the facing it is given (the heading the way was given, its halfword at 0x1014;
   0x10000 a full turn), then stands and ends the way. Npc_ClassifyTargetYaw picks the turn: 1 or 2 on the spot,
   0x15 turn round, 3 facing it (within 0x400, about 22 degrees). Runs every frame while a computer-run character moves
   by way 13 (Npc_StepWay picks it).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Npc_WayTurnToFacing(DrawObjFull *o) {
    u8 before = o->act[1];

    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        o->act[0] = 1;
        o->act[1] = Npc_ClassifyTargetYaw(o, (s16)o->goal, 0x400);
        switch (o->act[1]) {
        case 3:
            o->wayStep = 4;
            break;
        case 1:
            o->wayStep = 2;
            break;
        case 2:
            o->wayStep = 2;
            break;
        case 0x15:
            o->wayStep = 3;
            break;
        }
        if (o->act[1] != before) {
            o->act[3] = 0;
            o->act[2] = 0;
            Char_RunKindStep(o);
        }
        break;
    case 2:
        Char_RunKindStep(o);
        o->act[0] = 1;
        o->act[1] = Npc_ClassifyTargetYaw(o, (s16)o->goal, 0x400);
        if (o->act[1] == 3) {
            o->wayStep = 4;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 3:
        Char_RunKindStep(o);
        if (o->act[1] != 0x15) {
            o->wayStep = 4;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 4:
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[3] = 0;
        o->act[2] = 0;
        o->unkFCC = 0;
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_f2.c. */
/* Way 15: turns the character to the facing it is given, then runs (step 6 of action 1) while it turns toward its
   point. Npc_ClassifyTargetYaw picks the turn; within 0x600 (about 34 degrees) counts as facing it. Runs every frame
   while a computer-run character moves by way 15 (Npc_StepWay picks it).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Npc_WayTurnThenRun(DrawObjFull *o) {
    u8 before = o->act[1];

    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        o->act[0] = 1;
        o->act[1] = Npc_ClassifyTargetYaw(o, (s16)o->goal, 0x600);
        switch (o->act[1]) {
        case 3:
            o->wayStep = 4;
            o->act[1] = 6;
            break;
        case 1:
            o->wayStep = 2;
            break;
        case 2:
            o->wayStep = 2;
            break;
        case 0x15:
            o->wayStep = 3;
            break;
        }
        if (o->act[1] != before) {
            o->act[3] = 0;
            o->act[2] = 0;
            Char_RunKindStep(o);
        }
        break;
    case 2:
        Char_RunKindStep(o);
        o->act[0] = 1;
        o->act[1] = Npc_ClassifyTargetYaw(o, (s16)o->goal, 0x600);
        if (o->act[1] == 3) {
            o->act[1] = 6;
        }
        if (o->act[1] == 6) {
            o->wayStep = 4;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 3:
        Char_RunKindStep(o);
        if (o->act[1] != 0x15) {
            o->wayStep = 4;
            o->act[0] = 1;
            o->act[1] = 6;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 4:
        Char_TurnToward(o, 1);
        Char_RunKindStep(o);
        break;
    }
}
