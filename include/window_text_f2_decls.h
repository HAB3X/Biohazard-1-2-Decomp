/* BOTH GAMES | include > window_text_f2_decls.h */
#ifndef WINDOW_TEXT_F2_DECLS_H
#define WINDOW_TEXT_F2_DECLS_H

#include "common.h"
#include "thing.h"
#include "engine_text_decls.h"

extern void *gMapData[];
extern void *D_00767018[];
extern u8 gPositionRecords[];
void decode_ff_xor_message_string(u8 *s, char *out);
extern u8 gEventFlagOwners[];
extern s32 D_00360010[];
extern u8 gGamePlayerNo[];
char * strchr(const char *, s32);
#endif
