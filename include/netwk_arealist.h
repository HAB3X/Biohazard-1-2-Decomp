/* BOTH GAMES | include > netwk_arealist.h */
#ifndef NETWK_AREALIST_H
#define NETWK_AREALIST_H
/* NETWK.BIN: a room's rules, each with its choices (the "area lists"). */
#include "common.h"

/* A link from one rule's choice to another rule: the choices the other rule is narrowed to. */
typedef struct {
    u8 row;                         /* 0x0: the rule it narrows */
    u8 lo;                          /* 0x1 */
    u8 hi;                          /* 0x2 */
} NetAreaLink;

/* One rule of the table gRoomRules (0x14A8 bytes each, 0x20 of them; gRoomRuleCount says how many are in use).
   The table's first byte (in list 0's unk0) is the first byte of the rule data the server sent. */
typedef struct {
    u8 unk0[0x56];
    char name[0x41];                /* 0x56: the rule's name, shown on its row */
    u8 count;                       /* 0x97: how many choices */
    u8 enabled;                     /* 0x98: the cursor can move */
    u8 unk99;
    u8 cur;                         /* 0x9A: the choice made */
    u8 lo;                          /* 0x9B: the first choice it may take */
    u8 hi;                          /* 0x9C: the last */
    u8 unk9D[0xBD - 0x9D];
    char choice[0x20][0x41];        /* 0xBD: the choices' names */
    u8 linkCount[0x20];             /* 0x8DD: per cursor place, how many links */
    NetAreaLink link[0x1F][0x20];   /* 0x8FD: per cursor place, its links */
    u8 unk149D[0x14A8 - 0x8FD - 0x1F * 0x60];
} NetRoomRule;

extern NetRoomRule gRoomRules[];
extern u8 gRoomRuleCount[];

#endif
