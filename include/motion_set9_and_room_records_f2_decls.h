/* FILE 2 ONLY | include > motion_set9_and_room_records_f2_decls.h */
#ifndef MOTION_SET9_AND_ROOM_RECORDS_F2_DECLS_H
#define MOTION_SET9_AND_ROOM_RECORDS_F2_DECLS_H

#include "common.h"
#include "game_not_sorted_yet_types.h"

void Switch_UpdateAll(void);
extern Tbl8 D_007198F0;
s32 start_object_stream();

s32 Enemy_ApplyHitDamage(Thing *t, void *src, s16 cap);

#endif
