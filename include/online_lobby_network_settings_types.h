/* BOTH GAMES | include > online_lobby_network_settings_types.h */
#ifndef ONLINE_LOBBY_NETWORK_SETTINGS_TYPES_H
#define ONLINE_LOBBY_NETWORK_SETTINGS_TYPES_H

#include "common.h"

typedef struct DEVW {
    s32 state;          /* -1: no device in this slot; 1: ready */
    u8 unk04[0x10];
    char *vendor;
    char *product;
} DEVW;

typedef struct { u32 a[0x82]; } NetYnProxy;

#endif
