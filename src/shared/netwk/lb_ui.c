/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_ui.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define lb_sys D_0062E65E
#define XM_lb_sys D_0062E65E
#define flfntLocate flfntLocate_hdr
#define DispDialogData DispDialogData_hdr
#include "mh1/lbui_proto.h"
#undef flfntLocate
#undef DispDialogData
#pragma readonly_strings on

typedef struct { s16 x; s16 y; s16 w; s16 h; u8 pad08[4]; s16 u0; s16 v0; s16 u1; s16 v1; } DLGSPR;
typedef struct { f32 f[5]; } DLGF5;
void Put_sprite_rotate();

void Paint_square();

void put_button_help(int a, int b, int c, u16 d);

#define flfntLocate flfntLocate_hdr
#define DispDialogData DispDialogData_hdr
#include "mh1/lbui.h"
#undef flfntLocate
#undef DispDialogData
void flfntLocate(s16 x, s16 y);
extern char lit_902_0065DA40[];
extern void Sel_csr_disp();
extern void nwDispStr_Html(float a, float b, float c, int s);
extern void Disp_back();
extern void Lb_put_inputMsgForHTML();
extern int strlen();

void Lb_eat();
void lb_eat_set();
void Lb_eat_to_bell();
void Lb_eat_to_rcpt();
void Lb_eat_to_eat();
void Lb_eat_to_end();
int event_eat_rcpt();
void event_eat_trans_ot0();
void event_eat_set_msg();
void event_eat_trans_ot1();
void SetDialogData_HTML();
void SetDialogYesNo();
void SetDialogData();
void set_dialog_square();
void SetSceneTitle();
void SetSceneSubTitle();
void SetSceneSubTitleColor();
void SetHelpLineMsg();
void draw_dialog_square();
int Draw_menu_square();
void DispDialogData();
void DispSceneTitle();
void DispSceneSubTitle();

void Lb_eat();

void lb_eat_set();

void Lb_eat_to_bell();

void Lb_eat_to_rcpt();


// src: MH1 0x00591100
void Lb_eat_to_eat() {
    LBS8(6) = 4;
}

void Lb_eat_to_end();

int event_eat_rcpt();

void event_eat_trans_ot0();

void event_eat_set_msg();

void event_eat_trans_ot1();

void SetDialogData_HTML();

void SetDialogYesNo();

void SetDialogData();

void set_dialog_square();

void SetSceneTitle();

void SetSceneSubTitle();

void SetSceneSubTitleColor();

void SetHelpLineMsg();

void draw_dialog_square(void);

int Draw_menu_square();

void DispDialogData();

void DispSceneTitle();

void DispSceneSubTitle();

