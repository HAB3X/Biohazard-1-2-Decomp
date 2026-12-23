/* BOTH GAMES | include > session_keeping_players_in_step_decls.h */
#ifndef SESSION_KEEPING_PLAYERS_IN_STEP_DECLS_H
#define SESSION_KEEPING_PLAYERS_IN_STEP_DECLS_H

#include "common.h"
#include "actor_f2.h"

void Enemy_UnusedFrameHookOne(void);
void Enemy_UnusedFrameHookTwo(void);
void Enemy_WriteActionTargetMsg47(ActorF2 *a, NetRecord *rec);
void Enemy_WriteDeadStartBytes(ActorF2 *a, NetRecord *rec);
u8 * append_low_order_integer_bits(s32 v, u8 *p, s8 bit, s8 n, s8 *end);
u8 * decode_int_xyz(s32 *out, u8 *p, s8 bit, s8 *end);
void func_0060DE80(void);
void init_sixteen_model_work_records(DrawObjFull *o);
u8 * read_low_order_integer_bits(s32 *out, u8 *p, s8 bit, s8 n, s8 *end);
s8 test_actor_c94_bit8_clear(Thing *t);

#endif
