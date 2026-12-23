/* BOTH GAMES | include > enemy_message_send_f1_decls.h */
#ifndef ENEMY_MESSAGE_SEND_F1_DECLS_H
#define ENEMY_MESSAGE_SEND_F1_DECLS_H

#include "common.h"

void Session_SendMessage(s32 type, void *msg, s32 a, s32 b);
extern u8 gNetMsg[][0x60]; /* the message being written */
s8 Room_NextRoomOnRoute(s8 from, s8 to, s8 *next);

#endif
