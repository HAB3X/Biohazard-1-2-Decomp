// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > room_door_and_choice_jobs_f2.c */
/* File 2's jobs of the rooms: a door that breaks, questions to a player with a camera or a claim, and a model that
   turns with a switch. */

#include "common.h"
#include "room_door_and_choice_jobs_f2.h"

/* Whether event flag n is set.
   File 2 only. */
static inline s32 EvFlag_IsSet(u32 n) {
    u32 word = gEventFlags[n >> 5];
    return word & (1 << (n & 0x1F));
}

/* Shows a door being damaged: fragments and a sound at each blow, by the room, and its flag once it is broken.
   Runs as entry 8 of the table that RoomJob_RunByKind reads. */
void Job_ShowDoorDamage(Job *j) {
    Vec3 crack = D_0074E458;
    Vec3 chips = D_0074E468;
    Vec3 dust = D_0074E478;

    if (gRoomCountersF2[j->args[1]][j->args[2]] <= 0) {
        EvFlag_PutAsOurs(j->args[0], 1);
        if (gOptionsRoom[0] == 45) {
            Door_SpawnSplinters(&dust.x, 1.0f, 0, 3, 1);
        }
    } else if (gOptionsRoom[0] == 16 || gOptionsRoom[0] == 45) {
        if (j->step == 0) {
            j->step = 1;
            j->unkC = gRoomCountersF2[j->args[1]][j->args[2]];
        }
        if (j->unkC > gRoomCountersF2[j->args[1]][j->args[2]]) {
            j->unkC = gRoomCountersF2[j->args[1]][j->args[2]];
            /* match: gOptionsScenario[1] is gOptionsRoom[0]; by the same name as above the room is not read again. */
            switch (gOptionsScenario[1]) {
            case 16:
                Effect_SpawnWithCounter(0x62, 0, &chips, 0);
                break;
            case 45:
                request_bank2_sound_remapped(&crack, 0x76);
                Door_SpawnSplinters(&dust.x, 1.0f, 0, 3, 0);
                break;
            }
        }
    }
    if (EvFlag_IsSet(j->args[0])) {
        Job_Clear(j);
    }
}

/* Asks the player and sets a flag with a sound for a yes. A computer-controlled partner says yes at once; a player who
   is hit ends it.
   Runs as entry 2 of the table that RoomJob_RunByKind reads. */
void Job_AskToSetFlag(Job *j) {
    Vec3 at = D_0074E448;
    DrawObjFull *who = &gPlayers[j->player];
    s32 bank;

    if (Player_IsBusyOrFlagged() != 0) {
        j->step = 3;
    } else if (((ActorF2 *)who)->unkBB4 != 0) {
        j->step = 2;
        D_00491359[0] = 2;
    } else {
        D_00491359[0] = 3;
    }
    if (EvFlag_IsSet(j->args[0])) {
        j->step = 3;
    }
    switch (j->step) {
    case 0:
        j->step = 1;
        Prompt_StartChoice(j, 1);
        Prompt_ShowMessageAndConfirm(j->args[2], 1);
    case 1:
        Prompt_StepChoice(j, 2, 3);
        Prompt_ShowMessageAndConfirm(j->args[2], 1);
        break;
    case 2:
        EvFlag_PutAsOurs(j->args[0], 1);
        request_bank2_sound_remapped(&at, 0x37);
    default:
    case 3:
        bank = is_session_offline() == 1 ? j->player : 0;
        ((FlagBank *)&gWorldState)[bank].flags[(u32)j->args[1] >> 5] &= ~(1 << (j->args[1] & 0x1F));
        ((FlagBank *)D_0048ACD0)[bank].flags[(u32)j->args[1] >> 5] &= ~(1 << (j->args[1] & 0x1F));
        Actor_QueueReaction(who, 0);
        Job_Clear(j);
        break;
    }
}

/* Asks the player, and for a yes claims the thing: its flag is set, or a line says that someone else has it. A player
   who is hit ends it.
   Runs as entry 12 of the table that RoomJob_RunByKind reads. */
void Job_AskAndClaim(Job *j) {
    DrawObjFull *me = &gPlayers[gGame.playerNo];

    if (Player_IsBusyOrFlagged() != 0 || EvFlag_IsSet(j->args[0]) || (me->status & 0x1B0)) {
        j->step = 3;
    } else {
        D_00491359[0] = 3;
    }
    switch (j->step) {
    case 0:
        j->step = 1;
        Actor_QueueReaction(me, 5);
        ((ActorF2 *)me)->reactionPending = 2;
        Prompt_StartChoice(j, 1);
        Prompt_ShowMessageAndConfirm(j->args[3], 1);
        j->unk3 = 4;
        break;
    case 1:
        Prompt_StepChoice(j, 2, 3);
        Prompt_ShowMessageAndConfirm(j->args[3], 1);
        if (j->step == 2) {
            Claim_RequestOrRelease(j->args[2], 1, 300);
        }
        break;
    case 2:
        switch (classify_timed_claim_slot_against_local(j->args[2])) {
        case 0:
            j->step = 3;
            EvFlag_PutAsOurs(j->args[0], 1);
            break;
        case 1:
            j->step = 3;
            TimedText_ShowMode0WithPriority(*(u16 *)&j->args[4], 60, 4);
            break;
        case 2:
            break;
        }
        break;
    case 3:
        if (!EvFlag_IsSet(j->args[0]) || (me->status & 0x1B0)) {
            Claim_RequestOrRelease(j->args[2], 0, 0);
        }
        Actor_QueueReaction(me, 0);
        Job_Clear(j);
        break;
    }
}

/* Asks the player with a camera of the room on, and sets a flag with a sound for a yes. A player who is hit ends it.
   Runs as entry 13 of the table that ScenarioTask_RunTypeHandlerA reads. */
void Job_AskWithCamera(Job *j) {
    s32 cam;

    if (Player_IsBusyOrFlagged() != 0) {
        j->step = 3;
    } else {
        D_00491359[0] = 3;
    }
    if (EvFlag_IsSet(j->args[1])) {
        j->step = 3;
    }
    switch (j->step) {
    case 0:
        j->step++;
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 5);
        gPlayers[gGame.playerNo].reactionPending = 2;
        if (j->args[3] != 0xFFFF) {
            Camera_ForceRoomCamera(j->args[3], 0xFFFF);
        }
        Prompt_StartChoice(j, 1);
        Prompt_ShowMessageAndConfirm(j->args[4], 1);
        break;
    case 1:
        if ((s8)Prompt_StepChoice(j, 2, 3) == 2) {
            EvFlag_PutAsOurs(j->args[1], 1);
            PlayerFlag_Put(0x81, 1, j->player);
            if (j->args[2] != 0xFFFF) {
                request_bank2_sound_remapped(NULL, 0x7D);
            }
        }
        Prompt_ShowMessageAndConfirm(j->args[4], 1);
        break;
    case 2:
        j->step++;
    case 3:
        PlayerFlag_Put(j->args[0], 0, j->player);
        cam = gRoomCamerasCurrent[0];
        if (cam == j->args[3]) {
            gForcedCameraTime[0] = 0;
            gRoomCameraUse[cam].v = 0;
        }
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
        Job_Clear(j);
        break;
    }
}

/* Shows a camera and a prompt for a second, the player still. A player who is out, or a flag, ends it.
   Runs as entry 2 of the table that ScenarioTask_RunTypeHandlerA reads. */
void Job_ShowCameraUntilFlag(Job *j) {
    CameraWaitWork *w = (CameraWaitWork *)j->args;
    u8 cam;

    if (gPlayers[gGame.playerNo].status & 0x4000000) {
        j->step = 2;
    }
    if (j->args[1] != 0xFF && EvFlag_IsSet(j->args[1])) {
        j->step = 2;
    }
    switch (j->step) {
    case 0:
        j->step++;
        if (j->args[2] != 0xFF) {
            Camera_ForceRoomCamera(j->args[2], 0xFFFF);
        }
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 5);
        gPlayers[gGame.playerNo].reactionPending = 2;
        if (w->args[4] != 0xFF) {
            Prompt_ShowMessage(w->args[4], 0x3C);
        }
        w->left = 60;
        break;
    case 1:
        if (--w->left == 0) {
            j->step++;
        }
        break;
    case 2:
        if (j->args[0] != 0xFF) {
            PlayerFlag_Put(j->args[0], 0, j->player);
        }
        cam = gRoomCamerasCurrent[0];
        if (cam == j->args[2]) {
            gForcedCameraTime[0] = 0;
            gRoomCameraUse[cam].v = 0;
        }
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
        Job_Clear(j);
        break;
    }
}

/* Turns a model of the room one way while a flag is set and back when it is not, over 10 frames. Mark 0x80 of its flags
   turns it the other way and plays a sound.
   Runs as entry 1 of the table that resolve_scenario_callback_pointer reads. */
void Room_TurnModelByFlag(TurningPart *t) {
    switch (t->step) {
    case 0:
        t->step = 1;
        t->part = gScreenWorkMem[0]->models[t->flags & 0x7F];
        bind_model_slot_to_pose(t->part, &t->mtx);
        t->mtx = D_00470BB0[t->part];
    case 1:
        if (!(gWorldState.flagBanks[0][t->flag >> 5] & (1 << (t->flag & 0x1F)))) {
            break;
        }
        t->step = 2;
        t->timer = 0;
        if (t->flags & 0x80) {
            request_bank2_sound_remapped(&t->mtx.m[3][0], 0x9F);
        }
    case 2:
        if (t->timer < 10) {
            t->timer++;
            RoomPart_TurnByTimer(t);
        }
        if (!(gWorldState.flagBanks[0][t->flag >> 5] & (1 << (t->flag & 0x1F)))) {
            t->step = 3;
            if ((t->flags & 0x80) && t->timer >= 10) {
                request_bank2_sound_remapped(&t->mtx.m[3][0], 0x9F);
            }
        }
        break;
    case 3:
        if (gWorldState.flagBanks[0][t->flag >> 5] & (1 << (t->flag & 0x1F))) {
            t->step = 2;
        } else if (t->timer <= 0) {
            t->step = 1;
        } else {
            t->timer--;
            RoomPart_TurnByTimer(t);
        }
        break;
    }
}
