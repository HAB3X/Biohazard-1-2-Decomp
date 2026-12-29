/* FILE 1 ONLY | include > switch_run_motion_f1_decls.h */
#ifndef SWITCH_RUN_MOTION_F1_DECLS_H
#define SWITCH_RUN_MOTION_F1_DECLS_H

#include "common.h"
#include "thing.h"
#include "room_model_task.h"

typedef struct {
    u8 unk0;
    u8 unk1;            /* 0x01: (D_006ED780) */
    u8 unk2;
    u8 state;           /* 0x03: 2 running */
    u8 unk4;            /* 0x04 */
    u8 unk5;
    u8 model;           /* 0x06: its room model */
    u8 anim;            /* 0x07: D_006ED840 entry */
    u8 step;            /* 0x08: in the anim */
    u8 unk9;            /* 0x09 */
    u8 unkA;            /* 0x0A */
    u8 unkB;            /* 0x0B */
    s16 frame;          /* 0x0C */
    s16 key;            /* 0x0E: in D_006ED8D0[curve] */
    s16 ev;             /* 0x10: in D_006EDD70[curve] (-1 done) */
    u8 unk12[0x20 - 0x12];
    Mat44 mtx;          /* 0x20 */
} RoomSwitch;

typedef struct {
    u16 a;
    s32 t;
} SwitchEv;


extern u8 D_00470090[0x6D40];
extern SwitchKey *D_006ED8D0[];
#define RPART(k) ((Mat44 *)(r + (k) * 0x40 + 0xB20))
extern SwitchEv *D_006EDD70[];
#define ROOM_MODEL_MATRICES 0xB20 /* where the room models' matrices start in the room work (D_00470090) */

#endif
