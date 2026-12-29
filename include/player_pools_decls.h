/* BOTH GAMES | include > player_pools_decls.h */
#ifndef PLAYER_POOLS_DECLS_H
#define PLAYER_POOLS_DECLS_H

#include "ver.h"
#include "common.h"

extern s32 D_0023BE00;
extern s32 gNpcList;
extern s32 D_0023BDF8;
extern u8 gNpcRecords[0x1E00];
extern s32 D_003614C0[10];
#ifdef VERSION_F2
extern u8 gPlayers[0x8800];
#else
extern u8 gPlayers[0x8700];
#endif
typedef struct {
    u8 unk0[3];
    u8 id;
    u8 unk4[NPC_SIZE - 4];
} Actor1170;
extern Actor1170 gNpcPool[10];
extern Actor1170 *D_00386BA0[10];

#endif
