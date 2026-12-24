// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > scripts > room_script_instructions.c */
/* The room script's instructions (the table at gScriptOpHandlers, by opcode). Each gets the words after
   the opcode and returns 0 to go on to the next instruction, 1 when it set the pc itself, or 2
   when it jumped (the interpreter re-reads the instruction at the new pc). An if-instruction
   counts a level in unk78 and, when false, skips to the matching else/endif (Script_SkipFalseIf). */

#include "common.h"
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

/* Sets bit args[1] of entry args[0]'s flags. */

/* What room 1's jobs keep in their args. */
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




/* The scene's bit arrays (inside D_0048AC10). */
extern u32 D_0048AC10[];

extern void (*D_006D5CD0[])(Job *j);   /* room 1's jobs, by kind */
extern void (*D_006D5D30[])(Job *j);   /* the same, another player's online */
extern PlayerStatusView D_00477970[];
extern JobHook gJobHooks[];
u8 resolve_resource_byte_id_table32(u8 model);
void Job_Clear(Job *j);
void render_registered_timer_digits_or_pulsing_status_glyph_candidate(Job *j);
void Job_Hook(s32 a, Job *j, void (*fn)(Job *j));
void register_unique_render_callback_up(void (*fn)(Job *j));
void unregister_render_callback(void (*fn)(Job *j));

/* Room 1's job kind 7: clears our player's flag args[1], set again while Kevin (0xB98 1) is in
   action 0x16 with object 0x1D (of type 1).
   File 1 only. */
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

/* Room 1's job kind 0x12: starts ModelSlot_TurnYByFixedCurve for room part
   args[2], then every 90 frames
   pokes it (0x10) and plays sound 0x73 or 0x74; step 2 ends the job.
   File 1 only. */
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
        if ((gEventFlags[0] & 2) == 1) {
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

/* Room 1's (and 2's) job: runs its kind's handler. Offline, a partner's job (any player but the first) takes it from
   the second table (D_006D5D30); every other job from the first (D_006D5CD0).
   Both games. */
void RoomJob_RunByKind(Job *j) {
    if (is_session_offline() == 1 && j->player != 0) {
        D_006D5D30[j->kind](j);
        return;
    }
    D_006D5CD0[j->kind](j);
}

/* Clears the bit (clear_bit_in_719628) of each kind-11 zone whose unk4C is 1.
   Both games. */
void Zones_ClearKind11Bits(void) {
    Zone *z;

    if (gFreeZoneCount != 0x80) {
        for (z = gZoneList; z != NULL; z = z->next) {
            if (z->kind == 11 && z->unk4C == 1) {
                clear_bit_in_719628(z->unk48);
            }
        }
    }
}

/* The zone of kind 0 or 2 with id `id` (the last one first), or NULL.
   Both games. */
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

/* The zone of kind 0 with id `id`, or of kind 2 with id `id` and sub-id `sub` (the last one
   first), or NULL.
   Both games. */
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

/* Whether our player is busy: D_0048BF7E is set or its status has bit 0x80000.
   File 1 only. */
s32 Player_IsBusy(void) {
    if (D_0048BF7E[0] != 0 || (D_00477970[gGame.playerNo].status & 0x80000)) {
        return 1;
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/enter_steps_and_enemy_frames_f2.c. */
/* Whether our player is busy, or its status has bit 0x20000.
   File 1 only. */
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

/* When our player is busy (Player_IsBusyOrFlagged's test), stores v in j[4] and with mode 1
   Actor_QueueReaction; returns whether it was.
   Both games. */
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

/* Room job: once scene bit args[2] is set (and no menu is up), hands over to
   render_registered_timer_digits_or_pulsing_status_glyph_candidate.
   Both games. */
void admit_flag68_timer_callback(Job *j) {
    if (!BIT_TEST(D_0048AC10, j->args[2])) {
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

/* Draws picture pic of D_006D6820 at column col (D_006D6800) in color.
   File 1 only. */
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

/* Clears a job, unhooking it first.
   Both games. */
void Job_Clear(Job *j) {
    if (gJobHooks[0].j == j) {
        Job_Unhook(0);
    } else if (gJobHooks[1].j == j) {
        Job_Unhook(1);
    }
    memset(j, 0, sizeof(Job));
}

/* Registers a job's draw callback in its hook slot.
   Both games. */
void Job_Hook(s32 a, Job *j, void (*fn)(Job *j)) {
    JobHook *h = &gJobHooks[a];

    h->j = j;
    h->fn = fn;
    register_unique_render_callback_up(fn);
}

/* Removes a hook slot's draw callback and clears the slot.
   Both games. */
void Job_Unhook(s32 a) {
    JobHook *h = &gJobHooks[a];

    if (h->fn != NULL) {
        unregister_render_callback(h->fn);
    }
    memset(h, 0, sizeof(JobHook));
}

/* Shows message args[3] for up to 60 frames before a yes/no prompt (args[4]) that updates player flags. */
/* @bug: calls Prompt_ShowMessage without its second color argument.
   Both games. */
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
