/* BOTH GAMES | include > player_22_f2_decls.h */
#ifndef PLAYER_22_F2_DECLS_H
#define PLAYER_22_F2_DECLS_H

#include "common.h"
#include "actor_f2.h"

extern s8 gCharacterCount;
void start_motion_on_unmarked_tracks(Thing *t, s16 motion,
s32 blend, f32 start);

extern u8 D_0024B2F0;

extern s16 D_0024B2F8;

extern u8 D_00750280[][4];

extern u8 D_00750283[];

extern s16 D_0024A5D0[4];

s32 Player_OwnsActorRoom(Thing *t);

s16 draw_signed_byte_row_value_divide_clock(u8 row);

#endif
