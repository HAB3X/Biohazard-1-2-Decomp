/* BOTH GAMES | include > menus_collection_f1_decls.h */
#ifndef MENUS_COLLECTION_F1_DECLS_H
#define MENUS_COLLECTION_F1_DECLS_H

#include "common.h"
#include "demopages.h"
#include "menus_collection_types.h"

s32 flReloadTexture(s32 n, s32 *handles);
/* A menu's per-frame step: state gCollectionMenuState[0] 0 runs dispatch_collection_state on it, 1 advances c[1]. */
extern u8 gCollectionMenuState[];
void clear_message_queue(void);
extern u32 gSystemSaveSeen[][8]; /* gSystemSave.seen */
extern RecordLine D_005A4080[];
extern MenuPos D_0055A5A0[];
extern MenuText D_0055A660[];   /* the record page's boxes: 20, the five tabs lit, 10 more, the scroll bar's piece */
extern u32 D_0023A448; /* a box's colour, and the picked one's */
extern u32 D_0023A44C;
extern MenuPos D_0055A4A0[]; /* where each line's text goes */
extern MenuText D_0055A4B0[]; /* the boxes (6, one lit, the rest) */
extern MenuText D_0055A4F8[];
extern MenuText D_0055A504[];
extern MenuText D_0055A510[];
extern MenuText D_0055A51C[];
extern char *D_0055B1F4[][2]; /* ... and (second) */
extern DemoPages *D_0023BE44;
extern char *D_0023A780; /* the page's heading */
void clear_session_byte_3243CD(void);
extern u8 gUnsavedChanges[];
extern s16 D_005599E0[][2];
extern s16 D_00559A40[][2];
void Frame_RunSystemFrames(s32 n);
extern char *D_0055B070[];
extern u32 D_00559D50[]; /* the layout diagram's colour, per layout */
s32 request_stream_or_prior_transition(s32 a, s32 b, s32 c);
void apply_stereo_mono_option(s32 sound);
void apply_bgm_volume(s32 vol);
void apply_se_volume(s32 vol);
void Brightness_DrawTint(void);
extern char *D_0055B178[]; /* the lines */
void set_screen_adjust(s32 x, s32 y);
extern MenuPos D_0055A230[]; /* each line's place */
extern u8 gAutosaveOn[]; /* auto save is on */
extern f32 D_00239CC8;
extern PagePos D_0023A450[2];
extern char *D_0023A784;
extern char gRecordPageLines[][0x100]; /* the record page's lines */
extern char *D_002167B0[]; /* per scenario, two pieces of its name */
extern char *D_00216790[];
extern char *D_00216770[];
extern u8 D_00306645[];
extern char D_00561118[];
extern char D_00561138[];
extern char D_00561408[];
extern char D_005613A0[];
char *decode_description_name(s32 n); /* a description's name */
extern char D_005615C0[];
/* Bit `bit` of player who's (-1: the first) two 256-bit sets. */
extern u32 D_00305DF4[][8];
extern s32 gMenuPadRepeat[]; /* buttons repeating */
extern u16 gCollectionListSizes[]; /* per list: its entries */
extern RecordPage D_005A4082[];
void configure_stream_channel_level_ramp(s32 a, s32 b, s32 c);
/* A white box at D_0055FBC0[k] that shrinks to its centre as f closes (a quarter of its width per hold
step, a third of its height per wait step, 2 high at last), drawn in f's alpha. */
extern MenuRect D_0055FBC0[];
extern char D_005A3F80[]; /* the count being formatted */
extern char *D_0055FB3C[]; /* and what goes before it */
extern RecordPages D_0055C0A0[];
extern char **D_0055F610[]; /* per record: its text's lines, NULL-ended */
extern char **D_0055F880[]; /* per record: its second text */
extern char *D_0055FB28[]; /* before a line and the cost: full width spaces */
extern char **D_0055F0B0[]; /* per record bit: its text's lines, NULL ends */
void func_00552840(DemoScreenWork *work);
extern char *D_0055FAB4[];
extern char *D_0055FAD8[]; /* the cost's unit */
void clear_voice_archive_slot_bytes(void);
extern RecordList D_005A40C2[];
extern RecordGroup D_005A40C0[];
extern u8 D_0055FBA0[2][5][2]; /* dim and lit tabs */

/* A record's place in the second list's groups (0xA bytes): its group and the lines it adds. */
typedef struct {
    s16 group;              /* 0x0 */
    s16 n;                  /* 0x2 */
    s16 line[3];            /* 0x4 */
} RecordPlace;
extern u16 D_0055B2F4[];
extern RecordEntry D_0055BA50[59];      /* record_tables_f1.c */
extern RecordPlace D_0055C550[59];

#endif
