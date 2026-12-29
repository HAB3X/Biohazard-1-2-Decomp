/* BOTH GAMES | include > lobby_client_cnet_small_decls.h */
#ifndef LOBBY_CLIENT_CNET_SMALL_DECLS_H
#define LOBBY_CLIENT_CNET_SMALL_DECLS_H

#include "common.h"

/* The record of the match just played, as words for the copy. */
#if defined(VERSION_F1_US) || defined(NETFRONT_REGIONAL)
typedef struct { u32 a[0x27]; } NetBlock84;
#else
typedef struct { u32 a[0x21]; } NetBlock84;
#endif
extern NetBlock84 D_0064CA94[];

#endif
