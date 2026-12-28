/* BOTH GAMES | include > message_data_decls.h */
#ifndef MESSAGE_DATA_DECLS_H
#define MESSAGE_DATA_DECLS_H

#include "common.h"

/* Where the work memory holds the model load_file_list_screen_model loads. */
#define ROOM_LIST_MODEL_AT 0x2FF000

extern u8 D_00360002[];
extern u8 D_0048C070[];
extern u8 D_0048D994[];
extern u8 D_0048CD04[];
extern u8 D_0048C074[];
s32 Msg_ReadEventFile(u8 *p);
extern s32 *D_0023BE88;

extern u8 D_004B9AF4[];
extern char D_0070A1E0[];
extern char D_0070A210[];
extern u8 *gMsgData;
extern u8 D_0048D990[];
extern u8 D_0048CD00[];
void release_model_parts_and_motion(void *m);
void release_model_and_node_ownership(void *m);
s32 flReleaseMotionSetHandle(s32 h);
void release_all_motion_handles(void *p);
#endif
