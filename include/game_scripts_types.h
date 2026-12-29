/* BOTH GAMES | include > game_scripts_types.h */
#ifndef GAME_SCRIPTS_TYPES_H
#define GAME_SCRIPTS_TYPES_H

#include "common.h"
#include "job.h"

/* The arguments of the script op that gives an item: each value sits in the low half of a four byte slot. */
typedef struct {
    s16 player; /* 0x00: the player's slot */
    u8 pad2[2];
    s16 item;   /* 0x04 */
    u8 pad6[2];
    s16 count;  /* 0x08: how many the item holds */
    u8 padA[2];
    s16 takeArg; /* 0x0C: handed to the partner's take-item code */
} GiveItemArgs;

typedef struct {
    f32 rot[3];
    f32 off[3];
} MatrixAdjust;

typedef struct ResNode {
    u8 pad0[0x28];
    struct ResNode *next;
    u8 pad2C[4];
    u8 kind;
    u8 pad31[0xF];
    s32 recIdx;
    s16 mode;
    u16 a;
    u16 b;
    u16 c;
} ResNode;


typedef struct {
    s32 unk0;
    Job *j;
    void (*fn)(Job *j);
} JobHook;

#endif
