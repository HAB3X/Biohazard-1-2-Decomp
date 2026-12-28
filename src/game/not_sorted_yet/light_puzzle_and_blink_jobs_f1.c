/* FILE 1 ONLY | game > not sorted yet > light_puzzle_and_blink_jobs_f1.c */
/* File 1's 4 by 4 light puzzle job, a job that blinks pairs of room models, and two small helpers. The three jobs are
   rows of D_00708230, the job table of the scenario "Decisions, Decisions" (scenario 41; Char_RunHandlerForType runs
   it).
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "gamedecl.h"
#include "object.h"
#include "crow_actions.h"
#include "engine_sound_decls.h"
#include "actor_step.h"
#include "ctrl.h"
#include "world_state.h"

void Job_Clear(void *j);
void bind_model_slot_to_pose(u8 slot, void *pose);
void Room_ResetModelStyles(void);
void set_remapped_model_slot_style_word(u8 i, s32 v);
void Prompt_ShowMessage(s32 msg, u16 color);
void Prompt_StartChoice(void *task, s8 side);
void Prompt_ShowMessageAndConfirm(s32 message, u16 color);
s8 Prompt_StepChoice(void *task, s8 yes, s8 no);

/* The 4x4 light puzzle's work area (task + 0x60): which lights each press flips and the lit state. */
typedef struct MaskPuzzleWork {
    s16 start[8];       /* 0x00: the starting patterns */
    u16 toggle[16];     /* 0x10: the lights a press of each cell flips */
    u8 order[4][4];     /* 0x30: cell number of each cursor position */
    s16 unk40;          /* 0x40 */
    u16 lit;            /* 0x42: the lit lights, one bit each */
    u16 prevLit;        /* 0x44 */
    u16 flip;           /* 0x46: the lights the cell under the cursor flips */
    u16 unk48;          /* 0x48 */
    u8 unk4A[2];
    u8 model;           /* 0x4C */
    u8 unk4D[3];
    s32 slot;           /* 0x50 */
    u16 timer;          /* 0x54 */
} MaskPuzzleWork;

typedef struct MaskPuzzleTask {
    u8 unk0[3];
    u8 kind;            /* 0x03 */
    s8 step;            /* 0x04 */
    u8 unk5[3];
    s8 timer;           /* 0x08 */
    s8 col;             /* 0x09 */
    s8 row;             /* 0x0A */
    u8 unkB[0x15];
    f32 mtx[16];        /* 0x20 */
    MaskPuzzleWork w;   /* 0x60 */
    u8 unkB8[0x100 - 0xB8];
    u8 player;          /* 0x100 */
} MaskPuzzleTask;

typedef struct {
    f32 m[16];
} Mtx64;

typedef struct {
    u32 status;         /* 0x00 (a player's 0xBA0) */
    u8 unk4[CHARACTER_SIZE - 4];
} PlayerStatus;

extern PlayerStatus D_00477970[];
typedef struct {
    u8 unk0[0xB20];
    Mtx64 pose[0x80];   /* 0xB20: per model slot */
} RoomWork;
extern RoomWork D_00470090;
extern u32 D_0048C020[];

/* Online, when another machine sends where a zombie (enemy type 1) is: Enemy_StartSlideToSavedPose runs this from the
   slide-start table (gEnemySlideStarts, row 1). It puts the zombie into action 1, step 0x25 (37, the number in the
   name), where it slides back to the sent place (Zombie_SlideBackToSavedPlace), from its first piece.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Char_StartAction1Step37(Thing *t) {
    t->act[0] = 1;
    t->act[1] = 0x25;
    t->act[2] = 0;
}

/* Job kind 2 of Decisions, Decisions' job table (D_00708230): it ends the job at once (Job_Clear), so this kind does
   nothing.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_ClearViaTableEntry(void *j) {
    Job_Clear(j);
}

typedef struct {
    u8 pad0[4];
    s8 step;            /* 0x04 */
    u8 pad5[0x60 - 5];
    u32 args[0x14];     /* 0x60 */
} BlinkPairsJob;


/* A room job of Decisions, Decisions (kind 3 of its job table D_00708230), every frame while it lives: it works on
   args[2] pairs of the room's models (numbered from args[3], two each). Until world flag 0xC0F is set (word 0x60, bit
   0x8000) it keeps mark 0x80 on in each model's style byte (the byte that sets how the model is drawn; by what the
   job does with it, the mark hides the model, not confirmed). Then it clears the mark, gives each pair a random start
   of 0 to 7 frames, and from then on the second model of each pair blinks: 4 frames with the mark off and 4 with it
   on, about four blinks a second at 30 frames a second. Which models those are in the room is not known yet.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_BlinkModelPairs(BlinkPairsJob *j) {
    u32 *a = j->args;
    RoomWork *rw = &D_00470090;
    u32 i;

    switch (j->step) {
    case 0:
        if (!(gWorldState.flags[0x60] & 0x8000)) {
            for (i = 0; i < a[2]; i++) {
                a[0x13] = (u8)resolve_resource_byte_id_table32(a[3] + i * 2);
                rw->unk0[0x8A0 + a[0x13]] |= 0x80;
                a[0x13] = (u8)resolve_resource_byte_id_table32(a[3] + 1 + i * 2);
                rw->unk0[0x8A0 + a[0x13]] |= 0x80;
            }
        } else {
            for (i = 0; i < a[2]; i++) {
                a[0x13] = (u8)resolve_resource_byte_id_table32(a[3] + i * 2);
                rw->unk0[0x8A0 + a[0x13]] &= 0x7F;
                a[0x13] = (u8)resolve_resource_byte_id_table32(a[3] + 1 + i * 2);
                rw->unk0[0x8A0 + a[0x13]] &= 0x7F;
                *(s16 *)((u8 *)a + i * 6 + 0x10) = random_number(1) % 8;
            }
            j->step = 1;
        }
        break;
    case 1:
        for (i = 0; i < a[2]; i++) {
            s16 *c = &*(s16 *)((u8 *)a + i * 6 + 0x10);
            if (*c == 0) {
                *c = 8;
            }
            a[0x13] = (u8)resolve_resource_byte_id_table32(a[3] + 1 + i * 2);
            if (*c < 5) {
                rw->unk0[0x8A0 + a[0x13]] &= 0x7F;
                (*c)--;
            } else if (*c < 9) {
                rw->unk0[0x8A0 + a[0x13]] |= 0x80;
                (*c)--;
            }
        }
        break;
    }
}

/* The 4 by 4 light puzzle of Decisions, Decisions (kind 4 of its job table D_00708230), every frame while the job
   lives: 16 lights on a room model (style slots 3 to 18). The player moves a cursor over the grid with the direction
   buttons; the confirm button flips the light under the cursor and the lights diagonally next to it (the toggle
   table), and the cancel button asks whether to give up. When all 16 are lit, event flag 0x5E is set. The start
   pattern is one of two for the difficulty. The player has 900 frames (30 seconds at 30 a second).
   Step map: 0-1 set the lights up; 2 wait for world flag 29 (word 0, bit 0x20000000); 3 show the start pattern fading
   in (15 frames); 4 the puzzle starts; 5 the player plays; 6 the give-up question; 7 reset to the start; 8 solved:
   wait, then set event flag 0x5E; 9 a flip fading over 8 frames; 10 end; 11 time is up: wait, then reset; 12 already
   solved: all lit, end; 13 reset.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_RunLightPuzzle(MaskPuzzleTask *t) {
    MaskPuzzleWork *w = &t->w;
    RoomWork *rw = &D_00470090;
    s16 i;
    s16 k;
    u16 m;
    u16 p;
    u32 pad;
    f32 dy;
    f32 dz;

    /* our player is busy (status 0x20000): reset the puzzle */
    if (D_00477970[gGamePlayerNo[0]].status & 0x20000) {
        t->step = 7;
    }
    /* already solved (event flag 0x5E): show it lit */
    if (gWorldState.flagBanks[6][2] & 0x40000000) {
        t->step = 0xC;
    }
    switch (t->step) {
    /* steps 0-1: the start patterns, what each press flips, the grid order; all lights off */
    case 0:
        t->step = 1;
        t->kind = 0xD;
        w->start[0] = 0x33CC;
        w->start[1] = -0x661;
        w->start[2] = -0x6FF7;
        w->start[3] = 0x4422;
        w->start[4] = 0x300C;
        w->start[5] = 0xE22;
        w->start[6] = 0;
        w->start[7] = 0x810;
        w->toggle[0] = 0x21;
        w->toggle[1] = 0x52;
        w->toggle[2] = 0xA4;
        w->toggle[3] = 0x48;
        w->toggle[4] = 0x212;
        w->toggle[5] = 0x525;
        w->toggle[6] = 0xA4A;
        w->toggle[7] = 0x484;
        w->toggle[8] = 0x2120;
        w->toggle[9] = 0x5250;
        w->toggle[10] = 0xA4A0;
        w->toggle[11] = 0x4840;
        w->toggle[12] = 0x1200;
        w->toggle[13] = 0x2500;
        w->toggle[14] = 0x4A00;
        w->toggle[15] = 0x8400;
        w->order[0][0] = 0;
        w->order[0][1] = 1;
        w->order[0][2] = 2;
        w->order[0][3] = 3;
        w->order[1][0] = 4;
        w->order[1][1] = 5;
        w->order[1][2] = 6;
        w->order[1][3] = 7;
        w->order[2][0] = 8;
        w->order[2][1] = 9;
        w->order[2][2] = 0xA;
        w->order[2][3] = 0xB;
        w->order[3][0] = 0xC;
        w->order[3][1] = 0xD;
        w->order[3][2] = 0xE;
        w->order[3][3] = 0xF;
        Room_ResetModelStyles();
        set_remapped_model_slot_style_word(1, -1);
        set_remapped_model_slot_style_word(2, 0x88888888);
        break;
    case 1:
        t->step = 2;
        for (i = 0; i < 16; i++) {
            set_remapped_model_slot_style_word(i + 3, 0x88888888);
        }
        break;
    /* wait for world flag 29 (word 0, bit 0x20000000) */
    case 2:
        if (gWorldState.flags[0] & 0x20000000) {
            t->step = 3;
            t->timer = 0;
        }
        break;
    /* show the start pattern, fading in over 15 frames (half a second) */
    case 3:
        k = gGameDifficulty[0] * 2;
        i = k + (random_number(0) & 1);
        w->lit = w->start[i];
        m = w->lit;
        if (++t->timer < 0xF) {
            for (i = 0; i < 16; m = m >> 1, i++) {
                if ((m & 1) == 1) {
                    set_remapped_model_slot_style_word(i + 3, (s32)(t->timer * 0x1111111111111111LL
                            + 0x1111111111111111LL));
                } else {
                    set_remapped_model_slot_style_word(i + 3, 0x88888888);
                }
            }
        } else {
            t->step = 4;
        }
        break;
    /* the puzzle starts: the start pattern lit, 900 frames (30 seconds) to solve it */
    case 4:
        t->step = 5;
        w->unk40 = 0;
        w->lit = 0;
        w->prevLit = 0;
        w->flip = w->toggle[w->order[t->row][t->col]];
        k = gGameDifficulty[0] * 2;
        i = k + (random_number(0) & 1);
        w->lit = w->start[i];
        w->unk48 = w->flip;
        w->timer = 0x384;
        m = w->lit;
        for (i = 0; i < 16; m = m >> 1, i++) {
            if ((m & 1) == 1) {
                set_remapped_model_slot_style_word(i + 3, -1);
            } else {
                set_remapped_model_slot_style_word(i + 3, 0x88888888);
            }
        }
        w->slot = resolve_resource_byte_id_table32(w->model) & 0xFF;
        *(Mtx64 *)t->mtx = rw->pose[w->slot];
        bind_model_slot_to_pose(w->slot, t->mtx);
        break;
    /* the player plays: time, the solved test, the cursor, a flip, giving up */
    case 5:
        if (--w->timer <= 0) {
            t->step = 0xB;
            request_bank2_sound_remapped(0, 0xCE);
            Prompt_ShowMessage(0x17, 0x28);
            w->timer = 0x3C;
            break;
        }
        if (w->lit == 0xFFFF) {
            t->step = 8;
            set_remapped_model_slot_style_word(1, 0x88888888);
            set_remapped_model_slot_style_word(2, -1);
            w->timer = 0x3C;
            request_bank2_sound_remapped(0, 0x9E);
            break;
        }
        pad = gMenuPad.pressed;
        if (pad & 1) {
            if (--t->row <= -1) {
                t->row = 0;
            } else {
                play_bank_sound_default(0xB, 0);
            }
            w->flip = w->toggle[w->order[t->row][t->col]];
        } else if (pad & 2) {
            if (++t->row >= 4) {
                t->row = 3;
            } else {
                play_bank_sound_default(0xB, 0);
            }
            w->flip = w->toggle[w->order[t->row][t->col]];
        } else if (pad & 4) {
            if (--t->col <= -1) {
                t->col = 0;
            } else {
                play_bank_sound_default(0xB, 0);
            }
            w->flip = w->toggle[w->order[t->row][t->col]];
        } else if (pad & 8) {
            if (++t->col >= 4) {
                t->col = 3;
            } else {
                play_bank_sound_default(0xB, 0);
            }
            w->flip = w->toggle[w->order[t->row][t->col]];
        }
        if (D_0048C020[0] & 0x20) { /* the confirm button: flip */
            t->step = 9;
            t->timer = 0;
            w->prevLit = w->lit;
            w->lit = w->lit ^ w->flip;
            request_bank2_sound_remapped(0, 0x9D);
        }
        if (D_0048C020[0] & 0x10) { /* the cancel button: ask whether to give up */
            t->step = 6;
            Prompt_StartChoice(t, 1);
        }
        /* the cursor's model sits over the cell: 8 game units down a row, 12 across a column */
        dy = t->row * 8;
        dz = t->col * -12;
        t->mtx[12] = rw->pose[w->slot].m[12];
        t->mtx[13] = rw->pose[w->slot].m[13] - dy;
        t->mtx[14] = rw->pose[w->slot].m[14] + dz;
        t->mtx[15] = rw->pose[w->slot].m[15];
        break;
    /* the yes/no question: give up (step 7) or go on (step 5) */
    case 6:
        Prompt_StepChoice(t, 7, 5);
        Prompt_ShowMessageAndConfirm(0x46, 1);
        break;
    /* reset to the start */
    case 7:
        t->step = 0;
        t->timer = 0;
        t->col = 0;
        t->row = 0;
        /* once the puzzle has been reached (world flag 29): player flag 0x1D off and 0x1E on (what the room's script
           does with them is not known yet) */
        if (gWorldState.flags[0] & 0x20000000) {
            PlayerFlag_Put(0x1D, 0, t->player);
            PlayerFlag_Put(0x1E, 1, t->player);
        }
        w->slot = resolve_resource_byte_id_table32(w->model) & 0xFF;
        *(Mtx64 *)t->mtx = rw->pose[w->slot];
        bind_model_slot_to_pose(w->slot, t->mtx);
        break;
    /* solved: wait 60 frames (2 seconds), then set event flag 0x5E */
    case 8:
        if (--w->timer <= 0) {
            t->step = 0xA;
            EvFlag_PutAsOurs(0x5E, 1);
        }
        break;
    /* a flip: the changed lights fade over 8 frames */
    case 9:
        if (++t->timer < 8) {
            m = w->lit;
            p = w->prevLit;
            for (i = 0; i < 16; i++) {
                if ((m & 1) == 1) {
                    if ((p & 1) == 1) {
                        set_remapped_model_slot_style_word(i + 3, -1);
                    } else {
                        set_remapped_model_slot_style_word(i + 3, (s32)(t->timer * 0x1111111111111111LL
                                + 0x8888888888888888ULL));
                    }
                } else if ((p & 1) == 1) {
                    set_remapped_model_slot_style_word(i + 3, (s32)(-1ULL - t->timer * 0x1111111111111111LL));
                } else {
                    set_remapped_model_slot_style_word(i + 3, 0x88888888);
                }
                m = m >> 1;
                p = p >> 1;
            }
        } else {
            t->step = 5;
        }
        break;
    case 10:
        Job_Clear(t);
        break;
    /* time is up: wait 60 frames (2 seconds), then reset */
    case 11:
        if (--w->timer <= 0) {
            t->step = 7;
        }
        break;
    /* already solved: all lights on, then end */
    case 12:
        t->step = 0xA;
        Room_ResetModelStyles();
        set_remapped_model_slot_style_word(1, 0x88888888);
        set_remapped_model_slot_style_word(2, -1);
        for (i = 0; i < 16; i++) {
            set_remapped_model_slot_style_word(i + 3, -1);
        }
        break;
    case 13:
        t->step = 7;
        break;
    }
}
