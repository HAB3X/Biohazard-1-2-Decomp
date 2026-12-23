/* BOTH GAMES | include > online_front_end_short_decls.h */
#ifndef ONLINE_FRONT_END_SHORT_DECLS_H
#define ONLINE_FRONT_END_SHORT_DECLS_H

#include "common.h"

extern s32 gScreenWorkMem[];
int func_0059A740();
void load_font_and_start_text_list(u32 mode);
void load_named_assets_pair(void);
void clear_frame_callbacks(void);
extern s8 gLobbyScreenStep[];
extern s8 gNetFront[];
extern u8 D_0023C0BC;
extern s32 D_003064D8[];
extern s32 gNetPad[];
extern s32 D_0062DCD8[];
s32 cnLBS_Get_FileDownloadInfo();
extern s8 gLobbyScreenStep[], gNetFront[];
extern s8 gNetFront[], gNetFrontStep2[], gNetFrontStep3[];
typedef struct ObDlRow {
f32 f0;
f32 f1;
f32 f2;
} ObDlRow;
extern ObDlRow D_005FFEC0[];
void release_models_and_motion_caches(void);

#endif
