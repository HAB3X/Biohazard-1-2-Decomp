/* BOTH GAMES | include > online_lobby_keyboard_decls.h */
#ifndef ONLINE_LOBBY_KEYBOARD_DECLS_H
#define ONLINE_LOBBY_KEYBOARD_DECLS_H

#include "common.h"

void UsbKbd_Poll(void);
s32 softkbd_stub_check_zero(void);
s32 softkbd_try_open(void);

#endif
