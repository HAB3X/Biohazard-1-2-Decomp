/* FILE 1 ONLY | include > net_recv_flag_msg_f1_decls.h */
#ifndef NET_RECV_FLAG_MSG_F1_DECLS_H
#define NET_RECV_FLAG_MSG_F1_DECLS_H

#include "common.h"
#include "thing.h"
#include "enemy.h"

typedef struct {
    u8 room;
    u8 slot;
    s16 amount;
} DoorHitF1;

typedef struct {
    u8 claim;
    u8 holder;
    u8 refused;         /* 1: someone else holds the claim */
    u8 unk3;
    s16 value;
} ClaimAnswerF1;

typedef struct {
    u8 claim;
    u8 take;
    s16 value;
} ClaimTakeF1;

typedef struct {
    u8 kind;
    u8 unk1;
    u8 from;
    u8 unk3;
    union {
        struct {
            u16 flag;
            u8 on;
        } event;
        struct {
            u8 row;
            u8 bit;
            u8 on;
            u8 col;
        } word;
        ClaimTakeF1 take;
        ClaimAnswerF1 answer;
        struct {
            u8 count;
            u8 unk1[3];
            DoorHitF1 hits[1];
        } doors;
        struct {
            u8 set;
            u8 value;
        } released;
        struct {
            u8 room;
            u8 bit;
            u8 on;
        } lock;
        struct {
            u16 slot;
            u8 who;
            u8 op;
            u8 pos[1];
        } item;
        struct {
            u8 a;
            u8 idx;
            u8 b;
            u8 unk3;
            u16 c;
        } tbl;
    } u;
} RoomNetMsgF1;

extern EnemySet gEnemySets[];
#endif
