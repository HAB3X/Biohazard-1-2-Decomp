// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > scripts > room_script_instructions.c */
/* The room script's interpreter helpers and the jobs it starts: the scenario jobs of Outbreak and Hellfire (File 1),
   finding door zones, the "is our player busy" tests, the job hooks that draw a job's question or timer, and two
   zone jobs. Room script instructions return 0 to go on, 1 when they set the next instruction, 2 when they jumped.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "script.h"
#include "object.h"
#include "item.h"
#include "message.h"
#include "job.h"
#include "zone.h"
#include "gamedecl.h"
#include "prompt_wait_step.h"
#include "model_slot_curve.h"
#include "game_types.h"
#include "shared_types.h"
#include "game_setup.h"
#include "partner_ai_file2.h"
#include "room_model_turn.h"
#include "room_script_instructions_decls.h"
#include "enums/character.h"
#include "enums/actor_type.h"
#define BIT_TEST(a, n) ((1 << ((n) & 0x1F)) & (a)[(u32)(n) >> 5])

/* What the scenario jobs of Outbreak and Hellfire keep in their args. */
typedef struct {
    u8 unk0[8];
    u8 part;            /* 0x08: (args[2]) */
    u8 unk9[0x18 - 9];
    u8 *task;           /* 0x18 */
    u8 unk1C[0x28 - 0x1C];
    u8 n;               /* 0x28: tasks started */
    u8 n2;              /* 0x29 */
} JobRoom1;

/* The players' status words (gPlayers's unkBA0) seen through their own symbol. */
typedef struct {
    s32 status;
    u8 pad[0x10E0 - 4];
} PlayerStatusView;

/* Two hooks: a job and the per-frame function (register_unique_render_callback_up) it runs. */
typedef struct {
    s32 unk0;
    Job *j;
    void (*fn)(Job *j);
} JobHook;





extern void (*D_006D5CD0[])(Job *j);   /* the scenario's jobs, by kind (File 1: Outbreak and Hellfire) */
extern void (*D_006D5D30[])(Job *j);   /* the same, for a partner's job offline */
extern PlayerStatusView D_00477970[];
extern JobHook gJobHooks[];
u8 resolve_resource_byte_id_table32(u8 model);
void Job_Clear(Job *j);
void render_registered_timer_digits_or_pulsing_status_glyph_candidate(Job *j);
void Job_Hook(s32 a, Job *j, void (*fn)(Job *j));
void register_unique_render_callback_up(void (*fn)(Job *j));
void unregister_render_callback(void (*fn)(Job *j));

/* Every frame: clears our player's flag args[1], then sets it again while our player is Mark in motion 0x16 holding
   the NPC of model 0x1D. In Outbreak and Hellfire (scenarios 1 and 2) room script op 0xD0 (Scr_StartEvent) starts it
   as job kind 7 (D_006D5CD0); it then runs every frame until it ends.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void refresh_session_flag(Job *j) {
    s32 *args = j->args;
    DrawObjFull *h;
    s16 i;
    DrawObjFull *o;

    for (i = 0; i < 8; i++) {
        o = &gPlayers[i];
        h = Char_GetLinked(o);
        if (o->active == 0 || o->kind != gGame.playerNo) {
            continue;
        }
        PlayerFlag_Put(args[1], 0, j->player);
        if (o->character == CHARACTER_MARK && o->motionKind == 0x16 && h->type == ACTOR_TYPE_NPC &&
            h->npcModel == 0x1D) {
            PlayerFlag_Put(args[1], 1, j->player);
        }
    }
}

/* Starts ModelSlot_TurnYByFixedCurve on room part args[2], then every 90 frames (3 seconds at 30 a second) nudges it
   and plays sound 0x73 or 0x74 at random. In Outbreak and Hellfire (scenarios 1 and 2) room script op 0xD0
   (Scr_StartEvent) starts it as job kind 18 (D_006D5CD0); it then runs every frame until it ends. @bug: its end
   test, (event word & 2) == 1, is never true, so the job never moves to its end step by itself.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void ScriptJob_SpinModelWithSound(Job *j) {
    JobRoom1 *d = (JobRoom1 *)j->args;
    u8 *t;

    switch (j->step) {
    case 0:
        j->step++;
        d->n = 0;
        d->n2 = 0;
        if ((t = create_callback_task(j,
                ModelSlot_TurnYByFixedCurve)) != NULL) {
            t[6] = resolve_resource_byte_id_table32(d->part);
            t[4] = 0;
            d->task = t;
            d->n++;
        }
        break;
    case 1:
        if ((gWorldState.flagBanks[6][0] & 2) == 1) {
            j->step++;
            break;
        }
        if (++j->count == 0x5A) {
            j->count = 0;
            *(u16 *)(d->task + 0x10) = 1;
            request_bank2_sound_remapped(NULL, (random_number(1) & 0xFFFF & 1) + 0x73);
        }
        break;
    case 2:
        Job_Clear(j);
        break;
    }
}

/* Runs a scenario job's handler by its kind: offline, a partner's job (any player but the first) from the second
   table (D_006D5D30), every other job from the first (D_006D5CD0). Scr_StartEvent installs it for the jobs of
   Outbreak and Hellfire (scenarios 1 and 2) in File 1 and of End of the Road (scenario 6) in File 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void RoomJob_RunByKind(Job *j) {
    if (is_session_offline() == 1 && j->player != 0) {
        D_006D5D30[j->kind](j);
        return;
    }
    D_006D5CD0[j->kind](j);
}

/* Clears the timer-running bit (TimerRunningBit_Clear) of each kind-11 zone whose unk4C is 1. Script_Update calls it
   each frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zones_ClearKind11Bits(void) {
    Zone *z;

    if (gFreeZoneCount != 0x80) {
        for (z = gZoneList; z != NULL; z = z->next) {
            if (z->kind == 11 && z->unk4C == 1) {
                TimerRunningBit_Clear(z->unk48);
            }
        }
    }
}

/* Answers the door zone (kind 0 or 2) with id id, searching from the newest; NULL when none. The door flags, door
   walks and room scripts call it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void *Zone_FindDoor(u8 id) {
    Zone *z;

    if (gFreeZoneCount == 0x80) {
        return NULL;
    }
    z = gZoneList;
    while (z != NULL) {
        if (z->kind == 0) {
            if (z->u.id == id) {
                return z;
            }
            z = z->next;
        } else if (z->kind == 2) {
            if (z->u.id == id) {
                return z;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return NULL;
}

/* As Zone_FindDoor, but a kind-2 door zone must also have sub-number sub (its unk50). Door lights and room script
   ops call it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
Zone *Zone_FindDoorSub(u8 id, u8 sub) {
    Zone *z;

    if (gFreeZoneCount == 0x80) {
        return NULL;
    }
    z = gZoneList;
    while (z != NULL) {
        if (z->kind == 0) {
            if (z->u.id == id) {
                return z;
            }
            z = z->next;
        } else if (z->kind == 2) {
            if (z->u.id == id && *(s32 *)&z->unk50 == sub) {
                return z;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return NULL;
}

/* Answers 1 when our player is busy and cannot take a question: D_0048BF7E is set (gGame.unk1E) or its status has
   bit 0x80000. The jobs ask it before they show a question.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 Player_IsBusy(void) {
    if (D_0048BF7E[0] != 0 || (D_00477970[gGame.playerNo].status & 0x80000)) {
        return 1;
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/enter_steps_and_enemy_frames_f2.c. */
/* Answers 1 when Player_IsBusy does or our player's status has bit 0x20000. Every yes/no job asks it each frame.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Player_IsBusyOrFlagged(void) {
    DrawObjFull *p = &gPlayers[gGame.playerNo];

    if ((p->status & 0x20000) || Player_IsBusy()) {
        return 1;
    }
    return 0;
}

/* The status bit and the test that say our player is busy: File 2 has its own of both. */
#ifdef VERSION_F2
#define BUSY_STATUS 0x4000000
#define IS_BUSY func_0058EBD0
#else
#define BUSY_STATUS 0x20000
#define IS_BUSY Player_IsBusy
#endif

/* When our player is busy (as Player_IsBusyOrFlagged tests): sets job j's step to v and, with mode 1, frees our
   player (reaction 0); answers 1. Otherwise answers 0. The yes/no jobs call it each frame.
   Name: worked out from what it does.
   How the games differ: File 2 tests status bit 0x4000000 and its own busy test (func_0058EBD0).
   Games: Both games.
   Versions: Japanese. */
s32 Job_WaitIfPlayerBusy(u8 *j, u8 v, s32 mode) {
    DrawObjFull *p = &gPlayers[gGame.playerNo];

    if ((p->status & BUSY_STATUS) || IS_BUSY()) {
        j[4] = v;
        if (mode == 1) {
            Actor_QueueReaction(p, 0);
        }
        return 1;
    }
    return 0;
}

/* While flag args[2] (player 0's flags) is set and no menu is up, draws the timer on screen through job hook 1; once
   the flag is cleared the job ends. A zone interaction starts it as zone job 2 (gZoneKind3Jobs); it then runs every
   frame until it ends.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void admit_flag68_timer_callback(Job *j) {
    if (!BIT_TEST(gWorldState.flags, j->args[2])) {
        Job_Clear(j);
        return;
    }
    switch (j->step) {
    case 0:
        j->unk3 = 2;
        j->step = 1;
    case 1:
        if (D_0048BF7E[0] != 0) {
            break;
        }
        gJobHooks[1].unk0 = 1;
        Job_Hook(1, j, render_registered_timer_digits_or_pulsing_status_glyph_candidate);
    case 2:
        j->step = 1;
        break;
    }
}

/* Draws small picture pic of D_006D6820 at column col (x from D_006D6800, 24 pixels down) in color.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Hud_DrawSmallPic(s8 col, s8 pic, u32 color) {
    PicRects t;
    SpriteQuad q;

    t = D_006D6820;
    q.x = D_006D6800[col];
    q.y = 0x18;
    q.w = t.r[pic].w;
    q.h = t.r[pic].h;
    q.color = color;
    q.u0 = t.r[pic].u;
    q.v0 = t.r[pic].v;
    q.u1 = q.u0 + q.w;
    q.v1 = q.v0 + q.h;
    Sprite2D_DrawTexRectScreen(&q);
}

/* Ends a job: takes its draw hook away if it has one and clears it. Every job calls it when it is done.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Job_Clear(Job *j) {
    if (gJobHooks[0].j == j) {
        Job_Unhook(0);
    } else if (gJobHooks[1].j == j) {
        Job_Unhook(1);
    }
    memset(j, 0, sizeof(Job));
}

/* Gives job j hook slot a and starts fn as the job's drawing each frame (the question box, the cursor, a timer).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Job_Hook(s32 a, Job *j, void (*fn)(Job *j)) {
    JobHook *h = &gJobHooks[a];

    h->j = j;
    h->fn = fn;
    register_unique_render_callback_up(fn);
}

/* Stops hook slot a's drawing and clears the slot.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Job_Unhook(s32 a) {
    JobHook *h = &gJobHooks[a];

    if (h->fn != NULL) {
        unregister_render_callback(h->fn);
    }
    memset(h, 0, sizeof(JobHook));
}

/* Forces room camera args[2] (unless it is 0xFF) and shows message args[3] for up to 60 frames (2 seconds), or until
   the player presses confirm; then asks yes/no (message args[4]). Yes sets player flag args[1] and clears args[0];
   no sets args[0]. The camera is let go either way. A zone interaction starts it as zone job 1 (gZoneKind3Jobs); it
   then runs every frame until it ends. @bug: it calls Prompt_ShowMessage without its colour.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Job_StepPromptWait(Job *j) {
    PromptWaitTimer *wj = (PromptWaitTimer *)j;
    s32 id;

    Job_WaitIfPlayerBusy((u8 *)j, 4, 1);
    switch (j->step) {
    case 0:
        id = j->args[2];
        if (id != 0xFF) {
            Camera_ForceRoomCamera(id, 0xFFFF);
        }
        wj->timer = 60;
        j->step++;
        break;
    case 1:
        if (VER(gCtrl, D_0048C020)[0] & 0x20) {
            Prompt_StartChoice((SideJob *)j, 1);
            Prompt_ShowMessageAndConfirm(j->args[4], 1);
            j->step++;
        } else if (--wj->timer == 0) {
            Prompt_StartChoice((SideJob *)j, 1);
            Prompt_ShowMessageAndConfirm(j->args[4], 1);
            j->step++;
        } else {
            Prompt_ShowMessage(j->args[3]);
        }
        break;
    case 2:
        Prompt_StepChoice((SideJob *)j, 3, 4);
        Prompt_ShowMessageAndConfirm(j->args[4], 1);
        break;
    case 3:
        PlayerFlag_Put(j->args[1], 1, j->player);
        if (gRoomCamerasCurrent[0] == j->args[2]) {
            gForcedCameraTime[0] = 0;
            gRoomCameraUse[gRoomCamerasCurrent[0]].used = 0;
        }
        PlayerFlag_Put(j->args[0], 0, j->player);
        Job_Clear(j);
        break;
    case 4:
        if (gRoomCamerasCurrent[0] == j->args[2]) {
            gForcedCameraTime[0] = 0;
            gRoomCameraUse[gRoomCamerasCurrent[0]].used = 0;
        }
        PlayerFlag_Put(j->args[0], 1, j->player);
        Job_Clear(j);
        break;
    }
}
