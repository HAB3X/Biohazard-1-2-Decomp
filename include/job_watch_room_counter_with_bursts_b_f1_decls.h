/* FILE 1 ONLY | include > job_watch_room_counter_with_bursts_b_f1_decls.h */
#ifndef JOB_WATCH_ROOM_COUNTER_WITH_BURSTS_B_F1_DECLS_H
#define JOB_WATCH_ROOM_COUNTER_WITH_BURSTS_B_F1_DECLS_H

#include "common.h"
#include "thing.h"

typedef struct {
    u8 unk0[4];
    s8 step;            /* 0x04 */
    u8 unk5;
    s8 count;           /* 0x06 */
    s8 warned;          /* 0x07: the sound for the last stretch was played */
    u8 unk8[0x1A - 8];
    s16 last;           /* 0x1A: the counter at the last burst */
    u8 unk1C[0x60 - 0x1C];
    BurstTail t;
} BurstJob;

extern Vec3 D_006D5DA0;
extern s16 gRoomCounters[0x80][0x18];
#endif
