// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* GAME.BIN (File 2): small per-frame and setup helpers of the room's things, items and tables. */

#include "common.h"
#include "thing.h"
#include "item.h"
#include "options.h"
#include "object.h"
#include "game.h"
#include "enemy.h"

/* The parts of a thing in the room pool (0xDB0 bytes each) that the delay reset touches. */
typedef struct {
    s8 active;          /* 0x000 */
    u8 pad1[2];
    u8 kind;            /* 0x003 */
    u8 pad4[8];
    s16 delay;          /* 0x00C */
    u8 padE[0xDB0 - 0xE];
} DelaySlot;

typedef struct {
    u8 pad0[0x10];
    s16 timer;          /* 0x10 */
    u8 pad12[0xC47 - 0x12];
    u8 scale;           /* 0xC47 */
} TimerView;

typedef struct {
    u8 pad0[8];
    u16 fill;           /* 0x08 */
    u8 pad0A[0x20 - 0x0A];
} FillRow;

extern struct {
    u8 pad0[0x2F00];
    u16 cell[0x80][0x20];   /* 0x2F00 */
} D_00470090;
extern FillRow D_007253B0[];
typedef struct {
    s8 active;          /* 0x000 */
    s8 visible;         /* 0x001 */
    u8 pad2[6];
    u8 state;           /* 0x008 */
    u8 pad9[3];
    s16 index;          /* 0x00C */
    s16 wait;           /* 0x00E */
    u8 pad10[0x115 - 0x10];
    u8 flags;           /* 0x115 */
} FlagFx;

void clear_pose_work_active_and_render_flags_then_return_pool_record(void *w);
extern DrawObjFull D_00476DD0[];
extern DelaySlot D_003FFCA0[];
extern u32 D_0048FFF4[];
extern u8 D_0023BF7C;
extern EnemySet D_0071A030[];
extern u32 D_00718200[];
s32 func_0058EBD0(void);
void EvFlag_PutAsOurs(s32 id, s32 on);
s32 animation_event_crosses_frame_candidate_00543460(Thing *t, s32 layer, f32 frame, f32 speed);
void func_1B85B0(Thing *t, s32 id, s32 arg);
void request_class_zero_actor_sound_from_identity_bank_candidate(Thing *t, s32 id);
s16 func_001ADEF0(s32 n);
s16 sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(Thing *t, u8 id);

/* Clears a 12-byte local buffer; nothing reads it afterwards. */
void func_005A8840(void) {
    u8 buf[12];
    u8 *p = buf;
    u32 n = 12;

    if (p != NULL) {
        do {
            *p = 0;
            n--;
            p++;
        } while (n != 0);
    }
}

/* Writes the value of the current start row (D_0048BF60.unkBA) into every one of the 128 by 32 cells of the table at
   D_00470090 + 0x2F00. */
void func_005A8880(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 0x80; i++) {
        for (j = 0x1F; j >= 0; j--) {
            D_00470090.cell[i][j] = D_007253B0[D_0048BF60.unkBA].fill;
        }
    }
}

/* Counts the thing's timer down; when it passes zero, and unless flag 0x1000 is set in the online options word, sets
   event flag 0x2C for us. */
void func_005511A0(Thing *t) {
    s32 left;

    t->unk32 = 0xFF;
    left = ((TimerView *)t)->timer;
    left--;
    ((TimerView *)t)->timer = left;
    if ((s16)left < 0 && !(D_0048FFF4[0] & 0x1000)) {
        EvFlag_PutAsOurs(0x2C, 1);
    }
}

/* Clears the thing's delay; in action 4, step 0 it takes the difficulty-scaled timer of the byte at 0xC47. */
void func_0057A4D0(Thing *t) {
    t->unkE = 0;
    if (t->act[0] == 4 && t->act[1] == 0) {
        t->unkE = sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(t, ((TimerView *)t)->scale);
    }
}

/* Reserves item slot `slot` for the player (player + 1) when the slot is in use and the player's flags do not have
   0x2000000. */
void func_00585B80(u8 slot, u8 player) {
    ItemSlot *e = &D_003967D0[slot];

    if (e->active != 0 && !(D_00476DD0[player].unkBA4 & 0x02000000)) {
        e->unk2A = player + 1;
    }
}

/* Resets the delay of every active thing of kind 0xB or 0xE in the room pool to one second of frames. */
void func_005512F0(void) {
    s32 i;
    DelaySlot *t = D_003FFCA0;

    for (i = 0; i < 0x32; i++, t++) {
        if (t->active != 0 && (t->kind == 0xB || t->kind == 0xE)) {
            t->delay = 60 / D_0023BF7C;
        }
    }
}

/* Takes `step` - 1 off the item's count (File 2 clamps it to 1); 2 when the start byte has bit 0, 0 when the count is
   already used up, 1 otherwise. */
s32 func_00586F60(ItemSlot *e, s16 step) {
    if (D_0048BF60.unkC6 & 1) {
        return 2;
    }
    if (e->unk24 <= 0) {
        return 0;
    }
    e->unk24 -= (s16)(step - 1);
    if (e->unk24 <= 0) {
        e->unk24 = 1;
    }
    return 1;
}

/* Sets byte 0x2E of the room's enemy set whose scene flag is `id` and whose variant is `variant`. */
void func_0057D6F0(u8 id, u8 variant, s8 value) {
    s16 i;
    EnemySet *e = D_0071A030;

    for (i = 0; i < D_0048BF60.unkBE; i++, e++) {
        if (e->flag == id && e->unk2D == variant) {
            e->unk2E = value;
            return;
        }
    }
}

/* The step value for a distance: 10 up to 100 units, then 30 less the distance beyond 100 over ten (in 400 units),
   plus 10. */
s16 func_0055B610(f32 d) {
    if (d <= 100.0f) {
        return 10;
    }
    return (s16)(0x1E - (s16)((400.0f - d) / 10.0f)) + 10;
}

/* Whether id is in the room's table of flagged ids; in rooms 0x15 to 0x17 only ids 0x29 and 0x2B are. */
s32 func_0057E6D0(s32 id) {
    if (D_00306590.unk1A >= 0x15 && D_00306590.unk1A < 0x18) {
        if (id == 0x29 || id == 0x2B) {
            return 1;
        }
        return 0;
    }
    return ((1 << (id & 0x1F)) & D_00718200[id >> 5]) != 0;
}

/* Waits `wait` frames after it shows, then, once the bit for its index is set in the room's flag words (the start of D_0048AC10), flags the
   effect and releases it. */
void func_005542A0(FlagFx *e) {
    switch (e->state) {
    case 0:
        e->state++;
        e->visible = 1;
        break;
    default:
        break;
    }
    if (e->wait != 0) {
        e->wait--;
        return;
    }
    if (((u32 *)&D_0048AC10)[e->index >> 5] & (1 << (e->index & 0x1F))) {
        e->flags |= 1;
        clear_pose_work_active_and_render_flags_then_return_pool_record(e);
    }
}

/* Plays a footstep when the animation event at `frame` is crossed: runs the model's step effect, then asks for one of two
   step sounds (12 or 13) of the actor's class-zero bank at random. */
void func_0056AB70(s32 frame, Thing *t, s32 id, s32 arg, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(t, 1, (f32)frame, speed) != 0) {
        func_1B85B0(t, (s8)id, arg);
        request_class_zero_actor_sound_from_identity_bank_candidate(t, (u16)func_001ADEF0(1) % 2 + 0xC);
    }
}

/* func_0056AB70 for layer 0's animation. */
void func_0056AC10(s32 frame, Thing *t, s32 id, s32 arg, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(t, 0, (f32)frame, speed) != 0) {
        func_1B85B0(t, (s8)id, arg);
        request_class_zero_actor_sound_from_identity_bank_candidate(t, (u16)func_001ADEF0(1) % 2 + 0xC);
    }
}
