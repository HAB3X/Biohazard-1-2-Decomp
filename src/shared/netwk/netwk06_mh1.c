/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/net/netwk06.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#include "mh1/types.h"

typedef struct NETCW {
    u8 x00;
    u8 step;            /* 0x01 */
    u8 sub;             /* 0x02 */
    u8 x03;
    s16 timer;          /* 0x04 */
    s16 x06;            /* 0x06 */
    s16 x08;            /* 0x08 */
    s16 x0A;            /* 0x0A */
    u8 x0C;
    u8 x0D;
    u8 x0E;
    u8 pad0F;
    u8 x10;
    u8 x11;             /* 0x11 */
    u8 x12;
    u8 x13;
    u8 pad14;
    u8 x15;
    u8 pad16[0x28 - 0x16];
    u8 x28;
    u8 x29;             /* 0x29 yes/no cursor (0 yes) */
    u8 pad2A[2];
    s32 x2C;            /* 0x2C sprite request mask */
    u8 x30;
    u8 pad31[3];
    u8 x34;
    u8 x35;
    u8 x36;
    u8 x37;
    u8 x38;
    u8 x39;
    u8 x3A;
    u8 x3B;
    u8 x3C;
    u8 x3D;
    u8 x3E;
    u8 x3F;
    u8 pad40[0x79 - 0x40];
    s8 x79;
    u8 pad7A[0x94 - 0x7A];
} NETCW;
extern NETCW net_common_w;
extern u8 system_w[];
extern u8 game_w[];
typedef struct PSW {
    u16 x00, x02, x04, x06, x08, x0A, x0C, x0E, x10, x12, x14, x16, x18, x1A, x1C, x1E, x20;
} PSW;
extern PSW Psw[];
extern u8 SoftKeyWork[];
extern u8 CNFile[];
extern s8 MMBB_LOGIN;
extern s32 net_sel_drive;
extern s32 Last_sel_drive;
extern u8 *data_load_ptr;
int McActSave0Set();
int McActMain();
int McActResult();
int NetFileLoad();
int NetFileCreate();
int net_yesno_operation_move(void);
int net_shot_ok_ck(int);
int net_shot_ng_ck(void);
int net_swdata(void);
int Net_fade_execute();
int func_535310();
int func_535340();
extern int (*ms_network_jp_142[])();
void cnnect_err_set();
void Net_work_move();
void Net_trans_set();
extern u8 COM_R_No_0;
extern u8 COM_R_No_1;
extern u8 COM_R_No_2;
extern u8 COM_R_No_3;
extern u8 COM_R_No_4;
extern u8 COM_R_No_5;
extern u8 COM_R_No_Disconnect;
extern s16 Vs_Cnt_0;
int dcon_task_init();
int session_connect_init();
int session_connect();
int func_5B5380();
extern u8 card_w[];
int d_close();
int Lbs_se_load();
int net_bgm_set();
int Ncm_mmbb_spr_load();
int Ncm_mmbb_spr_create();
int Ncm_mssage_disp_req();
int Ncm_menu_disp_req();
void Ncm_spr_kill(int m);
void Net_McWorkInit();
int Net_fade_execute();
void Net_work_init_all();
void Net_setBGcolor();
void Net_all_reset();
void Ncm_spr_BG_set(void);
void Ncm_spr_TITLE_set(void);
void Ncm_spr_set_diarog_m(void);
void Ncm_spr_SVAE_GAME_set(void);
void Ncm_spr_kill_all(void);
void Net_fade_kill(void);
void Ncm_spr_D_MENU_set(s8 a, s8 b);
void Ncm_spr_kill2(int m);
int Net_fade_check(void);

void *memset(void *, int, int);
char *strcpy(char *, const char *);
int se_req();
int net_connect_draw();
int Fade_busy_ck();
int fade_reset();
int fade_set();
int release_texture();
int McActInit();
int Load_overlay();
int kbdExecServer();
int SoftKeyboard_move();
int SoftKeyboard_pos_set();
int SoftKeyboard_set();
int DispSoftkeyboard();
int load_file_mdl();

void SoftKey_onoff(int on);
void Ncm_spr_kill_all(void);
void Net_fade_kill(void);
void Ncm_spr_D_MENU_set(s8 a, s8 b);
void Ncm_spr_kill2(int m);

void Ncm_spr_kill2(int m);

void Ncm_spr_BG_set(void);

void Ncm_spr_TITLE_set(void);


/* Outbreak's flag is 0x400 (MH1: 0x200) */
// src: MH1 0x0026C4F0
void Ncm_spr_set_diarog_b(void) {
    net_common_w.x30 = 0;
    net_common_w.x2C = net_common_w.x2C | 0x400;
}


/* Outbreak's flag is 0x400 (MH1: 0x200) */
// src: MH1 0x0026C510
void Ncm_spr_set_diarog_m(void) {
    net_common_w.x2C = net_common_w.x2C | 0x400;
    net_common_w.x30 = 1;
}


/* Outbreak's flag is 0x400 (MH1: 0x200) */
// src: MH1 0x0026C540
void Ncm_spr_set_diarog_s(void) {
    net_common_w.x2C = net_common_w.x2C | 0x400;
    net_common_w.x30 = 2;
}

void Ncm_spr_MESS_SET(void);

void Ncm_spr_MENU_SET(s8 a, s8 b);

void Ncm_spr_D_MENU_set(s8 a, s8 b);


/* Outbreak's flag is 0x1000 (MH1: 0x800) */
// src: MH1 0x0026C640
void Ncm_spr_CON_AN_set(void) {
    net_common_w.x38 = 0;
    net_common_w.x39 = 0;
    net_common_w.x3A = 0;
    net_common_w.x3B = 0;
    net_common_w.x3C = 0;
    net_common_w.x3D = 0;
    net_common_w.x2C = net_common_w.x2C | 0x1000;
}

void Ncm_spr_PRG_BAR_set(void);

void Ncm_spr_DNAS_set(void);

void Ncm_spr_DNAS_ERR_set(void);

void Ncm_spr_SVAE_GAME_set(void);
