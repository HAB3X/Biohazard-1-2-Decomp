/* BOTH GAMES | include > game_player_struggle_decls.h */
#ifndef GAME_PLAYER_STRUGGLE_DECLS_H
#define GAME_PLAYER_STRUGGLE_DECLS_H

#include "common.h"

extern s8 D_006E7840[];
s32 actor_action_three_default_zero_stub(DrawObjFull *o);
s32 service_struggle_table_006E7890(DrawObjFull *o);
s32 service_struggle_table_006E78C0(DrawObjFull *o);
s32 func_00564DC0(void);
s32 func_00567830(void);
s32 func_00568030(void);
s32 service_struggle_table_006E7860(DrawObjFull *o);
s32 service_struggle_table_006E7888(DrawObjFull *o);
s32 service_struggle_table_006E7858(DrawObjFull *o);
s32 service_struggle_table_006E78D0(DrawObjFull *o);
s32 service_struggle_table_006E78E0(DrawObjFull *o);
s32 service_struggle_table_006E7898(DrawObjFull *o);
extern s8 D_006E7858[];
extern s8 D_006E7860[];
extern s8 D_006E7888[];
extern s8 D_006E7890[];
extern s8 D_006E7898[];
extern s8 D_006E78C0[];
extern s8 D_006E78D0[];
extern s8 D_006E78E0[];

s32 Char_TakeMotionChange(DrawObjFull *o);

s32 Char_TransformHeldItem();

#endif
