// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 1 ONLY | game > not sorted yet > room_puzzle_jobs_f1.c */
/* File 1's two puzzle jobs for Decisions, Decisions (scenario 41; jobs 10 and 12 of its list, D_00708230): three pieces
   that open something once all are in their places, and a dial that must be turned to two numbers in turn. A job is a
   small program a room's script starts; it runs every frame (30 a second) until it ends. The room models these jobs
   show and hide are numbered as the room lists them (resolve_resource_byte_id_table32 turns the number into the model).
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "room_puzzle_jobs_f1.h"
#include "world_state.h"

/* Hides a room model, given by its number in the room, or shows it.
   File 1 only. */
#define HIDE_MODEL(n)                                        \
    w->slot = (u8)resolve_resource_byte_id_table32(n);       \
    models->flags[w->slot] |= 0x80
#define SHOW_MODEL(n)                                        \
    w->slot = (u8)resolve_resource_byte_id_table32(n);       \
    models->flags[w->slot] &= 0x7F

/* Decisions, Decisions (job 10 of its list, D_00708230): the puzzle of the three pieces. Each piece the players put in
   its place shows there, with a sound (0xB0 of sound table 2), and sets its event flag (0xA5, 0xA6, 0xA7; a piece whose
   flag is already set just shows). With all three in place the room's camera 3 watches while the thing they work turns
   and its first part is lifted, and event flag 0x81 (first part open) is set. When event flag 0x82 is set later (by the
   room's script), it turns again and the second part is lifted. On its first frame the job sets the room's models up by
   the flags: unsolved; solved with the second part still to come (flag 0x81 set and flag 0x2D not, so it starts the
   turn and the first lift again); or waiting for flag 0x82 (flags 0x81 and 0x2D set). Step map: 0 set the models up by
   the flags; 1 watch the three places; 2 a short wait (15 frames, half a second); 3 start the turn and the first lift;
   4 wait 120 frames (4 seconds), then set event flag 0x81; 5 a piece was just put in: show it for 30 frames (1 second),
   then back to 1; 6 wait for event flag 0x82; 7 start the turn and the second lift; 8 wait 300 frames (10 seconds),
   then show two more models (9 and 11); 9 and 10 done (the job stays, doing nothing).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_RunThreePieces(PiecesJob *j) {
    PiecesWork *w = &j->w;
    PuzzleModels *models = &D_00470090;
    s16 placed = 0;
    s16 seen = 0;
    PartMoveTask *part;

    switch (j->step) {
    /* set the models up by the flags: already solved, or not */
    case 0:
        HIDE_MODEL(7);
        if (gEventFlags[4] & 2) {
            if (gEventFlags[1] & 0x2000) {
                j->step = 6;
            } else {
                j->step = 3;
            }
            HIDE_MODEL(3);
            HIDE_MODEL(2);
            HIDE_MODEL(1);
            HIDE_MODEL(4);
            SHOW_MODEL(5);
            HIDE_MODEL(6);
            SHOW_MODEL(7);
            HIDE_MODEL(8);
            HIDE_MODEL(9);
            HIDE_MODEL(10);
            HIDE_MODEL(11);
            HIDE_MODEL(12);
            SHOW_MODEL(13);
        } else {
            j->step = 1;
            HIDE_MODEL(3);
            HIDE_MODEL(2);
            HIDE_MODEL(1);
            SHOW_MODEL(4);
            HIDE_MODEL(5);
            HIDE_MODEL(6);
            SHOW_MODEL(7);
            SHOW_MODEL(8);
            HIDE_MODEL(9);
            SHOW_MODEL(10);
            HIDE_MODEL(11);
            SHOW_MODEL(12);
            HIDE_MODEL(13);
        }
        break;
    /* watch the three places: a piece put in plays sound 0xB0 and sets its flag */
    case 1:
        if (gEventFlags[5] & 0x20) {
            placed++;
            seen++;
            SHOW_MODEL(3);
        } else if (gEventFlags[1] & 0x200) {
            SHOW_MODEL(3);
            request_bank2_sound_remapped(0, 0xB0);
            EvFlag_PutAsOurs(0xA5, 1);
            if (gWorldState.flags[2] & 0x40000) {
                placed++;
            }
        }
        if (gEventFlags[5] & 0x40) {
            placed++;
            seen++;
            SHOW_MODEL(2);
        } else if (gEventFlags[1] & 0x400) {
            SHOW_MODEL(2);
            request_bank2_sound_remapped(0, 0xB0);
            EvFlag_PutAsOurs(0xA6, 1);
            if (gWorldState.flags[2] & 0x80000) {
                placed++;
            }
        }
        if (gEventFlags[5] & 0x80) {
            placed++;
            seen++;
            SHOW_MODEL(1);
        } else if (gEventFlags[1] & 0x800) {
            SHOW_MODEL(1);
            request_bank2_sound_remapped(0, 0xB0);
            EvFlag_PutAsOurs(0xA7, 1);
            if (gWorldState.flags[2] & 0x100000) {
                placed++;
            }
        }
        if (gEventFlags[4] & 2) {
            j->step = 2;
            break;
        }
        if (placed == 3) {
            j->step = 2;
            Camera_ForceRoomCamera(3, 0xFFFF);
            w->wait = 15;
            HIDE_MODEL(3);
            HIDE_MODEL(2);
            HIDE_MODEL(1);
            HIDE_MODEL(4);
            SHOW_MODEL(5);
        } else if (seen != placed) {
            j->step = 5;
            Camera_ForceRoomCamera(3, 0xFFFF);
            w->wait = 30;
        }
        break;
    /* all three in: a short wait */
    case 2:
        if (--w->wait == 0) {
            j->step = 3;
        }
        break;
    /* turn the thing and lift the first part */
    case 3:
        j->step = 4;
        w->wait = 120;
        if ((part = create_callback_task(j, Task_TurnRoomModelAboutY)) != NULL) {
            part->model = resolve_resource_byte_id_table32(5);
            request_bank2_sound_remapped(0, 0xC0);
        }
        if ((part = create_callback_task(j, Task_LiftRoomModelByCurve)) != NULL) {
            part->model = resolve_resource_byte_id_table32(12);
            part->curve = 0;
        }
        break;
    /* after 4 seconds: solved (event flag 0x81) */
    case 4:
        if (--w->wait == 0) {
            j->step = 10;
            EvFlag_PutAsOurs(0x81, 1);
        }
        break;
    /* one piece just put in: let the camera show it, then watch again */
    case 5:
        if (--w->wait == 0) {
            j->step = 1;
            RoomCamera_ReleaseForced();
        }
        break;
    /* wait for event flag 0x82 */
    case 6:
        if (gEventFlags[4] & 4) {
            j->step = 7;
            HIDE_MODEL(3);
            HIDE_MODEL(2);
            HIDE_MODEL(1);
            HIDE_MODEL(4);
            SHOW_MODEL(5);
            HIDE_MODEL(6);
            SHOW_MODEL(7);
            SHOW_MODEL(8);
            HIDE_MODEL(9);
            SHOW_MODEL(10);
            HIDE_MODEL(11);
            HIDE_MODEL(12);
            SHOW_MODEL(13);
        }
        break;
    /* turn the thing again and lift the other part */
    case 7:
        j->step = 8;
        w->wait = 300;
        if ((part = create_callback_task(j, Task_TurnRoomModelAboutY)) != NULL) {
            part->model = resolve_resource_byte_id_table32(5);
            request_bank2_sound_remapped(0, 0xC0);
        }
        if ((part = create_callback_task(j, Task_LiftRoomModelByCurve)) != NULL) {
            part->model = resolve_resource_byte_id_table32(13);
            part->curve = 1;
        }
        break;
    /* wait 10 seconds */
    case 8:
        if (--w->wait == 0) {
            j->step = 9;
            SHOW_MODEL(9);
            SHOW_MODEL(11);
        }
        break;
    case 9:
    case 10:
        break;
    }
}

/* The player at this machine.
   File 1 only. */
#define OUR_PLAYER ((DrawObjFull *)((u8 *)gPlayers + gGamePlayerNo[0] * 0x10E0))

/* Puts the dial's own matrix where the model stands, but not turned.
   File 1 only. */
#define TAKE_PLACE_OF(slot)                                  \
    j->pose.m[3][0] = models->pose[slot].m[3][0];            \
    j->pose.m[3][1] = models->pose[slot].m[3][1];            \
    j->pose.m[3][2] = models->pose[slot].m[3][2];            \
    j->pose.m[3][3] = models->pose[slot].m[3][3]

/* Gives the player and the camera back and ends the job.
   File 1 only. */
#define LEAVE_DIAL()                                         \
    if (gRoomCamerasCurrent[0] == 3 || gRoomCamerasCurrent[0] == 4) { \
        RoomCamera_ReleaseForced();                          \
    }                                                        \
    Actor_QueueReaction(OUR_PLAYER, 0);                      \
    Job_Clear(j)

#ifdef NON_MATCHING /* 27 words differ, all in step 5's angle: the game loads 65536.0f before it works out
   the dial's place times 30, this draft loads it after. The original's order came only with the line put in a
   loop that runs once, and nothing shows the original had one: that would be a trick, so the function stays a
   draft. No other way of writing the line tried so far gives the original's order */
/* Decisions, Decisions (job 12 of its list, D_00708230): the puzzle of the dial. Our player stands at the dial
   (reaction 0x28) with the room seen from camera 3 and turns it to one of twelve places (the two turn buttons, with a
   click, sound 0xA9), then presses confirm; twice. The pair of numbers wanted is one of two for the game's difficulty
   (8 pairs in all, set on its first frame). When both are right and event flag 0x84 was set,
   event flags 0x85 and 0x8F and player flag 0x47 are set, the camera moves to camera 4, the lock turns and the thing it
   holds slides open, and then event flags 0x23 and 0x87 (opened) are set. The job also ends after 18000 frames (10
   minutes) at the dial, on cancel, when our player is busy (status bit 0x20000), or when another player has
   opened it (event flag 0x87). When it ends early with player flag 0x34 set, it clears 0x34 and sets 0x35. It then
   gives our player and the camera back.
   Not finished: a first draft that does not rebuild the original yet (27 instructions differ, all in the dial's angle),
   so the game uses the original's code.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_RunDialPuzzle(DialJob *j) {
    DialWork *w = &j->w;
    PuzzleModels *models = &D_00470090;
    PartMoveTask *part;
    Mat44 turn;
    s16 k;
    s16 n;
    u16 deg;
    s16 angle;

    if ((D_00477970[gGamePlayerNo[0]].status & 0x20000) || Player_IsBusy()) {
        if (j->step < 4) {
            j->step = 14;
        } else {
            j->step = 7;
        }
    }
    /* The dial is already open (event flag 0x87) and player flag 0x47 is not set: end the job (step 13 or 14).
       match: (kept this way to rebuild the original exactly) both flags are read as words of the whole flag list. */
    if ((gWorldState.flags[0x64] & 0x80) && !(gWorldState.flags[2] & 0x80)) {
        if (j->step < 4) {
            j->step = 14;
        } else {
            j->step = 13;
        }
    }
    switch (j->step) {
    case 0:
        j->step = 1;
        Actor_QueueReaction(OUR_PLAYER, 0x28);
        OUR_PLAYER->reactionPending = 2;
        Camera_ForceRoomCamera(3, 0xFFFF);
        w->codes[0][0] = 3;
        w->codes[0][1] = 5;
        w->codes[1][0] = 3;
        w->codes[1][1] = 5;
        w->codes[2][0] = 10;
        w->codes[2][1] = 1;
        w->codes[3][0] = 10;
        w->codes[3][1] = 1;
        w->codes[4][0] = 7;
        w->codes[4][1] = 8;
        w->codes[5][0] = 7;
        w->codes[5][1] = 8;
        w->codes[6][0] = 2;
        w->codes[6][1] = 10;
        w->codes[7][0] = 2;
        w->codes[7][1] = 10;
        w->at = 0;
        w->solved = 0;
        w->opening = 0;
        break;
    case 1:
        j->step = 3;
        if (gEventFlags[4] & 0x10) {
            w->dial = 4;
            w->solved = 1;
        } else {
            w->dial = 6;
        }
        break;
    case 3:
        j->step = 4;
        k = gGameDifficulty[0] * 2;
        n = k + (random_number(0) & 1);
        w->code[0] = w->codes[n][0];
        w->code[1] = w->codes[n][1];
        w->at = 0;
        w->timeLeft = 18000;
        flmatInit(&j->pose);
        w->slot = (u8)resolve_resource_byte_id_table32(w->dial + 1);
        TAKE_PLACE_OF(w->slot);
        models->pose[w->slot] = j->pose;
        flmatInit(&j->pose);
        w->slot = (u8)resolve_resource_byte_id_table32(w->dial);
        TAKE_PLACE_OF(w->slot);
        models->pose[w->slot] = j->pose;
        bind_model_slot_to_pose(w->slot, &j->pose);
        Prompt_ShowMessage(0xE5, 0x28);
        w->wait = 45;
        break;
    case 4:
        if (--w->wait <= 0) {
            j->step = 5;
        }
        break;
    case 5:
        if (--w->timeLeft == 0) {
            j->step = 7;
            break;
        }
        if (w->tries == 2) {
            if (w->solved == 1) {
                if (w->right == 2) {
                    j->step = 8;
                    EvFlag_PutAsOurs(0x85, 1);
                    EvFlag_PutAsOurs(0x8F, 1);
                    PlayerFlag_Put(0x47, 1, j->player);
                    w->wait = 60;
                } else {
                    j->step = 7;
                }
            } else {
                j->step = 7;
            }
            break;
        }
        if (gMenuPad.pressed & 4) {
            if (--w->at >= 12) {
                w->at = 11;
            }
            request_bank2_sound_remapped(0, 0xA9);
        } else if (gMenuPad.pressed & 8) {
            if (++w->at >= 12) {
                w->at = 0;
            }
            request_bank2_sound_remapped(0, 0xA9);
        }
        if (D_0048C020[0] & 0x20) {
            j->step = 9;
            if (w->code[w->tries] == w->at) {
                w->right++;
            }
            w->tries++;
            play_bank_sound_default(0xC, 0);
        }
        if (D_0048C020[0] & 0x10) {
            j->step = 7;
        }
        deg = w->at * 30;
        angle = (s32)(0.5f + 65536.0f * deg / 360.0f);
        Mtx_SetAngles((u16)angle, 0, 0, &turn);
        flmatMul33(&j->pose, &models->pose[w->slot], &turn);
        TAKE_PLACE_OF(w->slot);
        break;
    case 6:
        Prompt_StepChoice(j, 7, 5);
        Prompt_ShowMessageAndConfirm(0, 1);
        break;
    case 7:
        j->step = 12;
        if (gWorldState.flags[1] & 0x100000) {
            PlayerFlag_Put(0x34, 0, j->player);
            PlayerFlag_Put(0x35, 1, j->player);
        }
        break;
    case 8:
        if (--w->wait <= 0) {
            j->step = 10;
            w->wait = 18;
            w->opening = 1;
            Camera_ForceRoomCamera(4, 0xFFFF);
        }
        break;
    case 9:
        j->step = 4;
        if (w->tries == 2) {
            w->wait = 1;
            break;
        }
        w->at = 0;
        models->pose[w->slot] = j->pose;
        Model_ClearSlotFlag(w->slot);
        w->dial++;
        w->slot = (u8)resolve_resource_byte_id_table32(w->dial);
        j->pose = models->pose[w->slot];
        bind_model_slot_to_pose(w->slot, &j->pose);
        Prompt_ShowMessage(0x92, 0x28);
        w->wait = 45;
        break;
    case 10:
        if (--w->wait <= 0) {
            j->step = 11;
            w->wait = 80;
            if ((part = create_callback_task(j, Task_TurnRoomModelByCurve)) != NULL) {
                part->model = resolve_resource_byte_id_table32(0);
            }
            if ((part = create_callback_task(j, Task_SlideRoomModelAlongX)) != NULL) {
                part->model = resolve_resource_byte_id_table32(2);
            }
        }
        break;
    case 11:
        if (--w->wait <= 0) {
            j->step = 12;
            EvFlag_PutAsOurs(0x23, 1);
        }
        break;
    case 12:
        j->step = 0;
        w->tries = 0;
        w->right = 0;
        models->pose[w->slot] = j->pose;
        Model_ClearSlotFlag(w->slot);
        if (w->opening == 1) {
            EvFlag_PutAsOurs(0x87, 1);
        }
        LEAVE_DIAL();
        break;
    case 13:
        j->step = 0;
        w->tries = 0;
        w->right = 0;
        models->pose[w->slot] = j->pose;
        Model_ClearSlotFlag(w->slot);
        LEAVE_DIAL();
        break;
    case 14:
        if (gWorldState.flags[1] & 0x100000) {
            PlayerFlag_Put(0x34, 0, j->player);
            PlayerFlag_Put(0x35, 1, j->player);
        }
        LEAVE_DIAL();
        break;
    }
}
#endif
