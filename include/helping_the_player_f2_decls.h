/* BOTH GAMES | include > helping_the_player_f2_decls.h */
#ifndef HELPING_THE_PLAYER_F2_DECLS_H
#define HELPING_THE_PLAYER_F2_DECLS_H

#include "common.h"

s32 func_005C5EC0(DrawObjFull *o, u8 item);
s32 ItemSlot_TestFlags(u8 item, s32 flag);
u8 pick_partner_item_for_request(DrawObjFull *o, u8 item, u8 *out);
extern f32 D_00728774[];
extern Vec3 D_008055E0[]; /* by character: the lead's place the partner walks to */
typedef struct {
    s8 v[8][3];
} ChoiceOrder;
extern ChoiceOrder D_007EFFE0;

#endif
