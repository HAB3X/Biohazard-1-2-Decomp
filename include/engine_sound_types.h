/* BOTH GAMES | include > engine_sound_types.h */
#ifndef ENGINE_SOUND_TYPES_H
#define ENGINE_SOUND_TYPES_H

#include "common.h"

typedef struct {
    s32 id;
    s32 a;
    s32 b;
} SdrSlot;

/* The queue's request fields, each reached from its own address. */
typedef struct {
    s8 v;
    u8 pad[11];
} SdrQueueByte;

typedef struct {
    s16 v;
    u8 pad[10];
} SdrQueueHalf;

typedef struct {
    u8 b0;
    u8 pad1;
    s16 h2;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 b7;
    u8 b8;
    u8 b9;
    u8 bA;
    u8 bB;
} SeInfo;               /* 0x0C */

typedef struct {
    s32 count; /* pieces */
    u8 *seqs[4]; /* each piece's sequences */
    s32 seqSize; /* sequence bytes so far */
    s32 waveSize; /* wave bytes so far */
    u8 *seqBase; /* where the sequences go */
    u8 *waveBase; /* where the waves go */
} SeMerge;

typedef struct {
    u8 *base; /* the piece */
    u8 *base2;
    u8 *hdr; /* base + 0x10 */
    u8 *c24; /* its chunks (or (u8 *)-1) */
    u8 *c14;
    u8 *c18;
    u8 *c1C;
    u8 *c20;
} SePiece;

#endif
