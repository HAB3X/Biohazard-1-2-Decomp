/* FILE 2 ONLY | include > switch_run_motion_f2.h */
#ifndef SWITCH_RUN_MOTION_F2_H
#define SWITCH_RUN_MOTION_F2_H

#include "common.h"
#include "vu0.h"

/* The place and turn of a switch. */
typedef struct {
    f32 m[4][4];
} SwitchMatrix;

/* How far the switch is at a time. */
typedef struct {
    f32 v;
    s32 t;
} SwitchMoveKey;

/* A sound of the switch and when it comes. */
typedef struct {
    u16 snd;
    u16 unk2;
    s32 t;
} SwitchCue;

/* A switch that moves. */
typedef struct {
    u8 unk0[3];
    u8 state;           /* 0x03 */
    u8 runStep;         /* 0x04 */
    u8 unk5;
    u8 model;           /* 0x06 */
    u8 unk7;
    u8 unk8;
    u8 curve;           /* 0x09 */
    u8 moveKind;        /* 0x0A */
    u8 unkB;
    s16 frame;          /* 0x0C */
    s16 key;            /* 0x0E */
    s16 cue;            /* 0x10 */
    u8 unk12[0x20-0x12];
    SwitchMatrix mtx;             /* 0x40 */
} SwitchNow;

/* The room, as far as its switches. */
typedef struct {
    u8 unk0[0xB20];
    SwitchMatrix rest[0x80];      /* 0xB40 */
    u8 unk2B20[0x2E80-0x2B20];
    u8 slot[0x4F40-0x2E80];/* 0x2EA0 */
    SwitchNow sw[16];          /* 0x4F80 */
} SwitchTable;

extern SwitchTable D_00470090;
extern u8 D_003137AC[];
extern SwitchMoveKey *D_006ED8D0[];
extern SwitchCue *D_006EDD70[];

void Mtx_SetAngles();
void Scenario_PlaySoundAtPosition();

void Switch_RunMotion(u8 i);

#endif
