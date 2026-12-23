/* BOTH GAMES | include > game_talk_conditions_decls.h */
#ifndef GAME_TALK_CONDITIONS_DECLS_H
#define GAME_TALK_CONDITIONS_DECLS_H

#include "common.h"
#include "talkcond.h"

s32 condition_compare_active_enabled_linked(TalkCond *c);
s32 condition_compare_active_other_actor(TalkCond *c);
s32 condition_health_and_held_bit_equals(TalkCond *c, DrawObjFull *p);
s32 TalkCond_CompareTalkGap(TalkCond *c, DrawObjFull *p);
s32 condition_compare_actor_unsigned_d14(TalkCond *c, DrawObjFull *p);
s32 condition_compare_actor_unsigned_d16(TalkCond *c, DrawObjFull *p);
s32 condition_compare_actor_unsigned_d30(TalkCond *c, DrawObjFull *p);
s32 condition_other_actor_distance_800(TalkCond *c,
    DrawObjFull *me);
s32 condition_other_actor_distance_200(TalkCond *c,
    DrawObjFull *me);
s32 condition_count_others_in_room(TalkCond *c);
s32 TalkCond_CompareNumPlayers(TalkCond *c, DrawObjFull *p);
s32 condition_compare_indexed_actor_d18(TalkCond *c, DrawObjFull *p);
s32 condition_compare_indexed_actor_d34(TalkCond *c, DrawObjFull *p);
s32 condition_compare_indexed_actor_d54(TalkCond *c, DrawObjFull *p);
s32 condition_compare_indexed_actor_fb0_byte(TalkCond *c, DrawObjFull *p);
s32 condition_compare_inventory_selector(TalkCond *c, DrawObjFull *p);
s32 condition_compare_nonnegative_fixed(TalkCond *c, DrawObjFull *p);
s32 condition_compare_unbounded_byte_bank(TalkCond *c, DrawObjFull *p);
s32 condition_find_nonnegative_linked_target(TalkCond *c, DrawObjFull *p);
s32 condition_player_is_out_of_game(TalkCond *c);
s32 condition_event_flag_set(TalkCond *c);
s32 TalkCond_NpcOutOfGame(TalkCond *c);
s32 pack_health_band_by_counter_300_700(DrawObjFull *o);
s32 pack_actor_health_d14_and_hundred(DrawObjFull *o);
s32 pack_actor_health_d14_hundred(DrawObjFull *o);
s32 pack_actor_health_hundred(DrawObjFull *o);

#endif
