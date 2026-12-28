/* BOTH GAMES | include > claim_send_changes.h */
#ifndef CLAIM_SEND_CHANGES_H
#define CLAIM_SEND_CHANGES_H

#include "world_state.h"
#include "object.h"
#include "game.h"
#include "gamedecl.h"
#include "game_player_types.h"
#include "player_4_decls.h"

/* One mark's news, ready to send. */
typedef struct {
    MarkMsgHeader header;   /* 0x00 */
    u8 news[5];             /* 0x04: one of MarkQueue.msg */
} MarkNewsMsg;

void Mark_SendChanges(void);

#endif
