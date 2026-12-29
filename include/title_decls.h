/* BOTH GAMES | include > title_decls.h */
#ifndef TITLE_DECLS_H
#define TITLE_DECLS_H

#include "common.h"
#include "boot_info.h"
#include "cri.h"
#include "menus_title_screen_types.h"
#include "options.h"
#include "sprite2d.h"
#include "syssave.h"
#include "ctrl.h"

extern u8 *gScreenWorkMem[]; /* (Options) work memory for the title */
/* The four pads' 0x30-byte records (12 words each, pads 1 to 3 at D_00306500, D_00306530, D_00306560): word 0
   pressed, word 2 held, word 6 repeating. Sized: run_title_frame reads them again after each store into the title's
   work area, as the original does, only with their size known. */
extern s32 gCtrl[4][12];      /* pressed */
extern s32 gCtrlCur[4][12]; /* held */
extern s32 gCtrlRepeat[4][12]; /* repeating */
s32 Sprite2D_DrawTexRectScreen(Sprite2D *s);
void unregister_render_callback(void (*fn)(void));
void Frame_RunSystemFrames(s32 frames);
void set_font_square_size(s32 size);
void set_active_font_cursor_xy(s32 x, s32 y);
void set_active_font_packed_rgba(u32 color);
extern SelectWork *D_003065FC[]; /* (Options) */
extern u32 gOptionsWorkMemory[]; /* (Options) work buffer */
s32 Archive_ReadFile(const char *name, void *buf, s32 flags, s32 byNumber);
extern s32 gMenuPadHeld[]; /* menu controls: held */
extern u16 gMenuPadRepeat[]; /* repeating: the low half of the 32-bit word, which is all this code reads */
s32 request_stream_or_prior_transition(s32 a, s32 b, s32 c);
s32 flPS2psAddQueue(u32 *pkt);
extern u8 gNpcIdRecords[]; /* SUBMAIN: the extra characters, 12 bytes each */
extern void *gAdxt[3]; /* ADXT handles */
#ifdef VERSION_F2
void load_overlay_4_or_6(s32 on);     /* File 2's load_netdnas_overlay takes a flag */
void func_001DAC60(void);       /* File 2's load_start_sound_bank */
#endif
#ifdef VERSION_F2   /* File 2 draws this screen from a render callback */
void Title_RunSelectTask(TitleWork *w);
void func_00550C90(TitleWork *w);
void Title_DrawMenuParts(void);
#endif
#ifdef VERSION_F2
extern f32 gMenuBgScrollStrip1, gMenuBgScrollStrip2;      /* the sideways scroll of the background's two strips */
extern f32 D_00249198, D_002491EC;      /* its speeds */
s32 load_event_list_to_addr(u32 addr);
s32 Item_LoadSpecialMessagesF2(u32 addr);
void Records_RunScreenF2(void *w, u16 pressed, u16 any);
#endif
#ifdef VERSION_F2
void func_0054FAA0(void); /* File 2's start_opening_movie_if_enabled */
#endif
#ifdef VERSION_F2
void Render_EmptyCallbackF2(void);
#endif
#ifdef VERSION_F2
void prepare_stream_channel_afs_start(s32 stream, s32 a, s32 name, s32 b);
void conditionally_release_stream_start_wait(s32 stream);
extern u32 gShopPoints[];
#endif
#ifdef VERSION_F2
void register_unique_render_callback_up(void (*fn)(void));
#endif
#ifdef VERSION_F2
void Title_DrawPictureB(void);
#endif
#ifdef VERSION_F2
void Movie_StartOpeningOnce(void); /* SUBMAIN: File 2's first movie */
s32 Movie_IsRunning(void);
#endif
#ifdef VERSION_F2
s32 Title_TestPlainMenuSwitch();
#endif
#ifdef VERSION_F2
void CardMessageBox_Draw();
#endif
#ifdef VERSION_F2
void CollectionChoice_RunTask();
#endif

#endif
