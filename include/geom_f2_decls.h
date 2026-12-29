/* FILE 2 ONLY | include > geom_f2_decls.h */
#ifndef GEOM_F2_DECLS_H
#define GEOM_F2_DECLS_H

#include "common.h"

typedef struct {
s32 v[0x10];
} Block64;
typedef struct {
u8 unk0[0x820];
Block64 blocks[0xC0][6];
s16 nroots;
u8 unk12822[2];
s16 nBlocks[0x60];
struct {
s16 id;
s8 set;
u8 unk3;
} root[0x60];
} RoomObjModel2;
extern RoomObjModel2 D_0039B740;

#endif
