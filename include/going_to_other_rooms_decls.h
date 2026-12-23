/* BOTH GAMES | include > going_to_other_rooms_decls.h */
#ifndef GOING_TO_OTHER_ROOMS_DECLS_H
#define GOING_TO_OTHER_ROOMS_DECLS_H

#include "common.h"

#ifdef VERSION_F2
s32 Char_ChangeHealthIfOurs(DrawObjFull *o, s16 dmg, s32 a);
#else
s32 Char_ChangeHealthIfOurs(DrawObjFull *o, u16 dmg, s32 a);
#endif
#ifdef VERSION_F2
void func_00635950(DrawObjFull *obj);
#endif
typedef struct {
    u8 a;
    u8 b;
#ifdef VERSION_F2
    u8 f2_unk2;
#endif
    u8 val[4];
} WayRow;
typedef struct {
    s32 key;
    WayRow *rows;
} WayTable;
extern WayTable D_008391A0[];

#endif
