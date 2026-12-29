/* FILE 1 ONLY | include > results_f1_decls.h */
#ifndef RESULTS_F1_DECLS_H
#define RESULTS_F1_DECLS_H

#include "common.h"
#include "world_state.h"

extern DrawObjFull gPlayers[];
extern s32 gCharacterCount;
extern u8 D_00389694[];
extern s32 D_00306500[];
char **get_results_heading_group(s32 a);
s32 start_ADXT_archive_member(s32 ch, s32 member, s32 c);

#if defined(VERSION_F1_US_V2_00) || defined(VERSION_F1_PAL)
void register_unique_render_callback_up(void (*fn)(void));
void unregister_render_callback(void (*fn)(void));
#endif

#endif
