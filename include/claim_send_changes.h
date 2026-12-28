/* BOTH GAMES | include > claim_send_changes.h */
#ifndef CLAIM_SEND_CHANGES_H
#define CLAIM_SEND_CHANGES_H

#include "world_state.h"
#include "object.h"
#include "game.h"
#include "gamedecl.h"
#include "game_player_types.h"
#include "player_4_decls.h"

/* A message with one queued change of a mark. */
typedef struct {
    u8 type;            /* 0x00 */
    u8 len;             /* 0x01 */
    u8 idx;             /* 0x02 */
    u8 unk3;
    u8 data[8];         /* 0x04 */
} MarkChangeMsg;

void Claim_SendChanges(void);

#endif
