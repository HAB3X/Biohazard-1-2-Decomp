/* BOTH GAMES | include > messages_knockback_and_motions_decls.h */
#ifndef MESSAGES_KNOCKBACK_AND_MOTIONS_DECLS_H
#define MESSAGES_KNOCKBACK_AND_MOTIONS_DECLS_H

#include "common.h"

extern u8 D_006F7617[][64]; /* per difficulty: the timer an enemy set starts with */
void construct_actor_state_message_by_opcode_and_update_snapshot_candidate(Thing *t, s8 se, u8 *done);

#endif
