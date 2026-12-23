/* BOTH GAMES | include > lobby_server_requests_f2_decls.h */
#ifndef LOBBY_SERVER_REQUESTS_F2_DECLS_H
#define LOBBY_SERVER_REQUESTS_F2_DECLS_H

#include "common.h"

extern s32 gScreenWorkMem[];
s32 cnLBS_Get_FileDownloadInfo();
extern s32 gAnnexPlayerCount[];
extern u16 D_0064C6DC[], D_0064C6DE[], D_00638E5C[];
extern u8 D_0064C608[], D_0064C60A[];
extern u16 D_0064C696[], D_0064C69A[];
extern u32 f2_D_00671A20[], f2_D_00671A24[];
typedef struct { f32 f0, f1, f2; } F2DlRow;
extern F2DlRow gDownloadFiles[];

#endif
