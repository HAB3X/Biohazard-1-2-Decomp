/* BOTH GAMES | include > aq_msg_decls.h */
#ifndef AQ_MSG_DECLS_H
#define AQ_MSG_DECLS_H

#include "common.h"

extern u8 D_00825410[][4];
extern u8 D_00825610[][4];
int read_vblank_counter(void);
int get_session_mode_byte(void);
void Net_RecvFlagMsg(u8 *d);
void send_peer_action_result_message(); /* no prototype: its values pass unmasked */

#endif
