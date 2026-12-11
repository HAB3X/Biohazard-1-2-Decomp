/* GAME.BIN: each player's motion data (slots 0-3; 4: shared), and which slot each character
   kind uses. */

#include "common.h"
#include "object.h"
#include "gamedecl.h"

extern u8 *D_00719EB8[5];
extern u8 *D_00719ECC[5];
extern u8 *D_00719EE0[5];
extern s8 D_00719EF4[];
extern DrawObjFull D_00476DD0[];

/* Player slot's motion file p (kind 0: its two parts by the offsets at 0x10 and 0x14). */
void bind_actor_or_common_spk_subtables(u8 *p, s32 kind, s32 slot) {
    if (kind == 0) {
        D_00719ECC[slot] = p + *(s32 *)(p + 0x10);
        D_00719EB8[slot] = p + *(s32 *)(p + 0x14);
    } else {
        D_00719EE0[slot] = p;
    }
    if (slot != 4) {
        D_00719EF4[D_00476DD0[slot].unkB98] = slot;
    }
}

extern u8 D_00470090[];
void flmatInit(f32 *m);
void flmatMul33(f32 *out, const f32 *a, const f32 *b);
void build_matrix_basis_yxz_rotation_candidate(f32 rx, f32 ry, f32 rz, f32 *m);
void unbind_model_slot_and_clear_external_pose_pointer(s32 slot);
s32 func_005436F0(void *t);

/* A curve task that drives a model slot's matrix from ten channels of keyframes (three angles, three offsets, and a
   sound id): one channel's keyframes and the task. */
typedef struct {
    f32 value;          /* 0x00 */
    s32 time;           /* 0x04: the frame it is reached at; -1 ends the list */
} CurveKey;

typedef struct {
    CurveKey *keys;     /* 0x00: NULL when the channel has no keys */
    s32 commit;         /* 0x04: (channel 0) copy the matrix back to the slot at the end */
} CurveChannel;

typedef struct {
    u8 pad0[0x6 - 0x0];
    u8 slot;                /* 0x6 */
    u8 pad7[0x8 - 0x7];
    u8 step;                /* 0x8 */
    u8 pad9[0xC - 0x9];
    s16 time;               /* 0xC */
    s16 unkE;               /* 0xE */
    s16 delay;              /* 0x10 */
    u8 pad12[0x24 - 0x12];
    CurveChannel *channels; /* 0x24 */
    u8 pad28[0x30 - 0x28];
    Mat44 pose;             /* 0x30 */
} CurveTask;

/* The scene's block at D_00470090: each model slot's pose matrix from 0xB20. */
typedef struct {
    u8 pad0[0xB20];
    Mat44 pose[8];
} SlotPoses;

#define SLOT_POSE(i) (&base->pose[i])

#ifdef NON_MATCHING /* 208 against 207 words: the original fills the delay slot after the null-keys test with the counter increment, ours leaves a nop; the key pointer sits in a3 there and a2 here */
/* After a delay, steps ten keyframe channels one frame at a time to turn and move a model slot's matrix; when every
   channel is past its last key it ends, writing the matrix back to the slot if asked. */
void tick_delayed_ten_channel_matrix_curve_task_and_conditional_commit_candidate(CurveTask *t) {
    f32 rot[16];
    SlotPoses *base = (SlotPoses *)D_00470090;
    CurveChannel *ch;
    s32 i;
    s8 finished;
    CurveKey *k;
    s32 next;

    switch (t->step) {
    case 0:
        if (--t->delay >= 0) {
            return;
        }
        t->time = 0;
        t->unkE = 0;
        t->delay = 0;
        t->step++;
        t->pose = *SLOT_POSE(t->slot);
        /* fall through */
    case 1:
        ch = t->channels;
        finished = 0;
    {
        f32 chan[10] = {0};
        f32 *snd = &chan[9];
        for (i = 0; i < 10; i++, ch++) {
            k = ch->keys;
            if (k == NULL) {
                finished++;
            } else {
                while ((next = k[1].time) != -1 && t->time >= next) {
                    k++;
                }
                if (next == -1) {
                    finished++;
                    chan[i] = k->value;
                } else {
                    chan[i] = (k[1].value - k->value) * (f32)(t->time - k->time) / (f32)(next - k->time) + k->value;
                }
                if (i == 9 && t->time == k->time) {
                    request_bank2_sound_remapped(&t->pose.m[3][0], (s32)*snd);
                }
            }
        }
        t->time++;
        flmatInit(rot);
        build_matrix_basis_yxz_rotation_candidate(chan[0], chan[1], chan[2], rot);
        flmatInit(&t->pose.m[0][0]);
        flmatMul33(&t->pose.m[0][0], rot, &SLOT_POSE(t->slot)->m[0][0]);
        t->pose.m[3][0] = SLOT_POSE(t->slot)->m[3][0] + chan[3];
        t->pose.m[3][1] = SLOT_POSE(t->slot)->m[3][1] + chan[4];
        t->pose.m[3][2] = SLOT_POSE(t->slot)->m[3][2] + chan[5];
        t->pose.m[3][3] = SLOT_POSE(t->slot)->m[3][3];
        if (finished == 10) {
            t->step = 2;
        }
        return;
    }
    case 2:
        if (t->channels[0].commit != 0) {
            *SLOT_POSE(t->slot) = t->pose;
        }
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        func_005436F0(t);
        return;
    }
}
#endif
