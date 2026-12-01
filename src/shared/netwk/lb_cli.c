/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_cli.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define CallBack_Event_PlazaName func_0054DE40
#define cnLBS_Read_PlazaName cnLBS_Get_RoomProperty
#define RoomInfo PlazaInfo
#define Lbs_MatchStart Lbs_MatchStart_hdr
#include "mh1/g_alias.h"
#include "mh1/lbsys_g.h"
#include "mh1/lobby_b.h"
#undef Lbs_MatchStart
typedef struct CNET_W5D4 { s32 w[0x175]; } CNET_W5D4;
extern char D_4E36F4[];
extern s32 netr_ret;
extern int lpSKey;
extern u8 BsLbsErrNum;
extern char network_lobby_client_main_jmp_207[];
typedef struct { u8 pad0[0x2C08]; s8 x2C08; u8 pad2C09[5]; s8 x2C0E; u8 pad2C0F[0x22]; u8 x2C31; u8 pad2C32[0x12]; u8 x2C44; u8 pad2C45[0x9AF]; s32 x35F4; s32 x35F8; } CWS_ila;
#define CWX ((CWS_ila *)cw)
extern u8 COM_R_No_1;
extern int connect_jmp_tbl_270[];
extern int dial_jmp_tbl_540[2];
extern int dial_jmp_tbl_558[];
extern int lobby_client_login_jmp_324[];
extern int lbc_user_regist_jmp_939[];
extern int lobby_client_top_menu_jmp_1131[1];
extern int lobby_client_top_menu_jmp_1136[];
extern int lobby_client_matching_failed_jmp_2996[];
extern int lobby_client_logout_jmp_3078[];
extern int lbc_in_lobby_03_jmp_2430[];
extern char lb_prim[];
extern char D_3EBC90[];
extern char D_3EBCB0[];
extern char ot5[4];
extern char ot6[4];
extern char ot7[4];
extern char ot2[];
typedef struct { u8 pad0000[0x14]; int x0014; int x0018; int x001C; int x0020; } ARG_lbc_text_lobby_trans_arg0;
extern char CnetWork[];
extern char textLobbyTbl[];
typedef struct { u8 pad0000[0x2C31]; u8 x2C31; u8 pad2C32[0x1]; u8 x2C33; } CWS_text_lobby_trans_ot0;
typedef struct { u8 pad0000[0x18]; s32 x0018; } ARG_text_lobby_trans_ot0_arg0;
extern u8 * pNet_c7;
extern u8 dod_new_reguration_agree_type;
extern char first_url[];
extern char lit_452_0065E820[];
typedef struct { u8 pad0[0x2C34]; u8 x2C34; u8 pad2C35[0xF]; u8 x2C44; } CWS_reg;
#define CWX_c8 ((CWS_reg *)cw)
typedef struct { u8 pad0[5]; u8 x05; u8 pad06[0x26]; } CNW5;
extern CNW5 CnetWork_c9;
extern u16 Get_sw2();
extern char lit_547_0065E850[];
typedef struct { u8 pad0[0x2C34]; u8 step; u8 pad2C35[0x17]; s32 x2C4C; s32 x2C50; u8 pad2C54[0x9AA]; u8 x35FE; u8 pad35FF; u16 x3600; u8 x3602[4]; } CWS_lw;
#define CWX_c10 ((CWS_lw *)cw)
void cnWrap_FontDisp(f32, f32, f32, char *);
extern char jtbl_575_0065E890[];
extern char D_3C6FC8[];
typedef struct { u8 pad00[0x5]; u8 x05; u8 padEND[0x2A]; } CNW;
extern CNW CnetWork_c12;
void cnetGet_Login_UserID(u8, u8 *);
void cnetGet_Login_UserHandle(u8, u8 *);
void cnetGet_Login_UserMiniData(u8, u8 *);
typedef struct { u8 b[0x1D0]; } PD;
extern PD BrPersonalData;
extern PD tmpPersonalData;
extern char lit_707_0065E8D0[];
extern char CallBack_Result_LoginPersonalDataRegist_o[];
typedef struct { u8 pad0[0x2C33]; u8 x2C33; u8 step; u8 pad2C35[0x9]; u8 x2C3E[6]; u8 x2C44; s8 x2C45; u8 pad2C46[6]; s32 x2C4C; u8 pad2C50[0x681]; u8 x32D1[1]; } CWS_pd;
#define CWX_c14 ((CWS_pd *)cw)
extern char text_lobby_trans_ot0_o[];
typedef struct { u8 pad0[0x2C33]; s8 x2C33; u8 x2C34; u8 pad2C35[0x17]; s32 x2C4C; } CWS_le;
#define CWX_c16 ((CWS_le *)cw)
extern u8 BsLbsCount;
extern char D_3E5326[];
extern char CallBack_SendMiniData_o[];
typedef struct { u8 pad0[2]; u8 x02; u8 pad03[0x12]; u8 x15; u8 pad16[0x2A]; } MINI40;
#define MYMINI ((MINI40 *)&my_user_mini_data)
extern CNW5 CnetWork_c17;
typedef struct { u8 pad0000[0x2C33]; s8 x2C33; u8 x2C34; u8 pad2C35[0x10]; s8 x2C45; u8 pad2C46[0x98C]; u8 x35D2; u8 pad35D3[3]; s8 x35D6; s8 x35D7; } CWS_lbc_login_finish;
#define CWX_c17 ((CWS_lbc_login_finish *)cw)
extern CNW5 CnetWork_c18;
extern char CallBack_Result_LoginTopInformation_o[];
typedef struct { u8 pad0[0x2C33]; s8 x2C33; u8 step; u8 pad2C35[0x17]; s32 x2C4C; s32 x2C50; u8 pad2C54[0x19AE]; u8 x4602; u8 pad4603[3]; u8 x4606[4]; } CWS_lt;
#define CWX_c19 ((CWS_lt *)cw)
extern CNW5 CnetWork_c21;
typedef struct { u8 pad0[0x2C34]; u8 x2C34; u8 pad2C35[0x17]; s32 x2C4C; u8 pad2C50[0x982]; s8 x35D2; } CWS_lfa;
#define CWX_c21 ((CWS_lfa *)cw)
extern s8 BsLbsErrNum_c23;
extern s8 net_char_change;
extern s8 BS_MODE_R_NO;
extern char FirstURL[];
typedef struct BRPD { unsigned __int128 q[29]; } BRPD;
extern BRPD BrPersonalData_c24;
extern BRPD tmpPersonalData_c24;
typedef struct { u8 pad2C08[0x2C08]; s8 x2C08; u8 pad2C09[0x2C43 - 0x2C09]; u8 x2C43; } CWS_b3;
extern u8 sendDat_c24[];
extern u8 D_3C73B4[];
void CallBack_Result_netComment();
void CallBack_Result_netCommentSend();
int cnLBS_Get_RoomMemberList();
extern u8 * pNet_c25;
extern char tmpPersonalData_c25[];
extern char BrPersonalData_c25[];
typedef struct { u8 pad0000[0x2C43]; u8 x2C43; } CWS_lbc_browser_04;
extern s8 BsLbsErrNum_c26;
extern char BrPersonalData_c27[];
extern char CallBack_Result_LoginPersonalDataRegist2_o[];
extern char CallBack_ReadCurrentPlace_o[];
extern char CallBack_Result_Plaza_ReadAllocation2_o[];
extern char CallBack_Result_Plaza_ReadLobbyAllocation2_o[];
typedef struct { u8 pad0[0x2C08]; s8 x2C08; u8 pad2C09[0x29]; u8 x2C32; u8 pad2C33[0x12]; s8 x2C45; u8 pad2C46[0x98F]; s8 x35D5; } CWS_rl2;
#define CWX_c30 ((CWS_rl2 *)cw)
int cnLBS_Get_LobbyStatus(u16 id, void *p);
int cnLBS_Get_mhLobbyJoinUser(u16 id, void *a, void *b);
int cnLBS_Get_LobbyName(u16 id, void *p);
typedef struct { s8 x0; u8 pad1[5]; u16 x6; u8 pad8[0x18]; } CLSI;
extern CLSI ClassInfo;
typedef struct { s16 x0; u8 pad2[0x15A]; } PLZ;
extern PLZ LobbyInfo[];
typedef struct { u8 x0; u8 pad1[3]; u8 x4; u8 pad5[0x1B]; } CLSI_c32;
extern CLSI_c32 ClassInfo_c32;
typedef struct { u8 pad0[0x2C31]; u8 x2C31; u8 x2C32; u8 pad2C33[0x12]; u8 x2C45; u8 pad2C46[0x98C]; s8 x35D2; } CWS_cp;
#define CWX_c32 ((CWS_cp *)cw)
extern char CallBack_Result_SendUserMiniData_o[];
extern char ClassInfo_c36[];
extern char PlazaInfo[];
typedef struct { s8 x0; u8 pad1; u16 x2; u8 pad4[0x1C]; } CLSI_c37;
extern CLSI_c37 ClassInfo_c37;
typedef struct { u8 pad0[0x10]; u8 st; u8 pad11[0x14B]; } PLI;
extern PLI PlazaInfo_c37[];
typedef struct { u8 pad0[0x2C08]; s8 x2C08; u8 pad2C09[0x2A]; s8 x2C33; s8 x2C34; } CWS_tm1;
#define CWX_c37 ((CWS_tm1 *)cw)
extern char CallBack_Result_Plaza_PlazaEntry_o[];
typedef struct { u8 pad0000[0x2C31]; u8 x2C31; u8 pad2C32[0x13]; u8 x2C45; } CWS_CallBack_Result_Plaza_PlazaEntry;
extern char CallBack_Result_Plaza_ReadAllocation_o[];
int cnLBS_Get_PlazaStatus(u16 id, void *p);
int cnLBS_Get_mhPlazaJoinUser(u16 id, void *a, void *b);
int cnLBS_Get_PlazaName(u16 id, void *p);
typedef struct { s8 x0; u8 pad1; u16 x2; u8 pad4[0x1C]; } CLSI_c43;
extern CLSI_c43 ClassInfo_c43;
extern PLZ PlazaInfo_c43[];
typedef struct { u8 pad0[0x2C31]; u8 x2C31; u8 pad2C32[1]; s8 x2C33; s8 x2C34; u8 pad2C35[0x10]; u8 x2C45; } CWS_ra;
#define CWX_c43 ((CWS_ra *)cw)
extern u8 * pNet_c44;
extern char ClassInfo_c44[];
extern char lbc_in_plaza_jmp_1345[];
extern char ClassInfo_c46[];
extern char LobbyInfo_c46[];
extern char put_back[];
typedef struct { s8 x0; u8 pad1; u16 x2; u8 pad4[0x1C]; } CLSI_c47;
extern CLSI_c47 ClassInfo_c47;
extern PLZ PlazaInfo_c47[];
extern char CallBack_Result_Plaza_ReadLobbyAllocation_o[];
extern char D_3EBCD0[];
extern char text_lobby_trans_ot3_o[];
typedef struct FRIENDENT { f32 f[12]; } FRIENDENT;
typedef struct { u8 pad0000[0x2C08]; s8 x2C08; u8 pad2C09[0x2C34 - 0x2C09]; u8 x2C34; } CWS_ip1;
int Lbs_plaza();
extern char CallBack_Result_Plaza_LobbyEntry_o[];
extern char CallBack_Result_Plaza_LobbyMember_o[];

typedef struct { char id[8]; char name[0x10]; u8 pad18[4]; char mini[0x40]; } LUSER;
int cnLBS_Read_LobbyMemberList(u16 id, void *cb);
extern char CallBack_Result_Plaza_LobbyMember2_o[];
typedef struct { u8 pad0[0x2C45]; s8 x2C45; } CWS_gl;
#define CWX_c56 ((CWS_gl *)cw)
extern char tl_member_buff[];
typedef struct { u8 pad0000[0x2C31]; u8 x2C31; u8 pad2C32[0x13]; u8 x2C45; } CWS_LobbyMember2;
extern char CallBack_Result_Plaza_PlazaExit_o[];
typedef struct { u8 pad0000[0x2C31]; u8 x2C31; u8 pad2C32[0x13]; u8 x2C45; } CWS_CallBack_Result_Plaza_PlazaExit;
typedef struct { u8 pad0[0x2C33]; s8 x2C33; s8 x2C34; u8 pad2C35[7]; s8 x2C3C; u8 pad2C3D[0xF]; s32 x2C4C; } CWS_p4;
#define CWX_c60 ((CWS_p4 *)cw)
typedef struct { u8 pad0[0x2C31]; u8 x2C31; u8 pad2C32[2]; u8 x2C34; u8 pad2C35[0x10]; u8 x2C45; } CWS_rl;
#define CWX_c61 ((CWS_rl *)cw)
extern char CallBack_Result_SearchUserPlace_o[];
extern char lbc_in_lobby_jmp_1826[];
extern char lbc_in_lobby_00_jmp_1842[];
extern char RoomInfo[];
extern char ClassInfo_c67[];
extern char CallBack_Result_Lobby_JoinUser_o[];
typedef struct { u8 pad[0x15C]; } LINFO;
extern LINFO LobbyInfo_c68[];
extern char D_3A14C6[];
extern s32 mission_area_c70;
extern char CallBack_Result_ReadFileDownload_o[];
extern char CallBack_Result_Lobby_ReadRoomAllocation_o[];
int cnLBS_Get_RoomStatus(u16 id, void *p);
int cnLBS_Get_mhRoomJoinUser(u16 id, void *a, void *b);
int cnLBS_Get_RoomJoinInfo(u16 id, void *a, void *b, void *c, void *d, void *e);
int cnLBS_Get_RoomPasswordInfo(u16 id, void *p);
int cnLBS_Get_RoomProperty(u16 id, void *p);
int cnLBS_Get_RoomExplain(u16 id, void *p);
typedef struct { s8 x0; u8 pad1[9]; u16 xA; u8 padC[0x14]; } CLSI_c73;
extern CLSI_c73 ClassInfo_c73;
extern PLZ RoomInfo_c73[];
typedef struct { u8 pad0[0x2C31]; u8 x2C31; u8 pad2C32[3]; u8 x2C35; u8 pad2C36[0xF]; u8 x2C45; } CWS_rr2;
#define CWX_c73 ((CWS_rr2 *)cw)
extern char ClassInfo_c74[];
typedef struct { u16 x0; u8 pad2[0xE]; u8 x10; u8 pad11[0x14B]; } RINFO;
extern RINFO RoomInfo_c76[];
extern char ClassInfo_c76[];
typedef struct { u8 pad0[0x2C33]; s8 x2C33; s8 x2C34; s8 x2C35; s8 x2C36; u8 pad2C37[0x15]; s32 x2C4C; u8 pad2C50[0x673]; s8 x32C3; s8 x32C4; u8 pad32C5[0xD]; s8 x32D1_; } CWS_l005;
#define CWX_c76 ((CWS_l005 *)cw)
extern char CallBack_GetDate_o[];
extern char ClassInfo_c79[];
extern char CallBack_Result_Lobby_RoomCreate_o[];
typedef struct { u16 x0; u8 pad2[0xE]; u8 st; u8 pad11[0x14B]; } RINF;
extern RINF RoomInfo_c79[];
typedef struct { u8 pad0[0x2C35]; u8 x2C35; u8 pad2C36[0xF]; s8 x2C45; } CWS_rr;
#define CWX_c79 ((CWS_rr *)cw)
typedef struct { u8 pad0[0x54]; u8 n; } RRH;
extern RRH RoomRule;
extern char CallBack_Result_Lobby_SetRoomRule_o[];
typedef struct { u8 pad0[0x2C35]; u8 step; } CWS_sr;
#define CWX_c82 ((CWS_sr *)cw)
typedef struct { u8 pad0000[0x2C31]; u8 x2C31; u8 pad2C32[0x3]; u8 x2C35; u8 pad2C36[0xF]; u8 x2C45; } CWS_CallBack_Result_Lobby_SetRoomRule;
#pragma readonly_strings on

typedef struct { s16 x; s16 y; s16 w; s16 h; u8 pad08[4]; s16 u0; s16 v0; s16 u1; s16 v1; } DLGSPR;
typedef struct { f32 f[5]; } DLGF5;
void Put_sprite_rotate();

void Paint_square();

void put_button_help(int a, int b, int c, u16 d);
extern u8 RoomInfo_c85[];
extern u8 join_member[];
extern char CallBack_Result_Lobby_GuestRoomMember_o[];
extern char CallBack_Result_Lobby_GuestRuleAllocation_o[];
typedef struct { u8 pad0[0x2C35]; u8 step; } CWS_gr;
#define CWX_c85 ((CWS_gr *)cw)
int cnLBS_Get_RoomRuleAllocation(u16, u8 *);
int cnLBS_Read_RoomMemberList(u16, void *);
typedef struct { u8 pad0000[0x2C31]; u8 x2C31; u8 pad2C32[0x3]; u8 x2C35; u8 pad2C36[0xF]; u8 x2C45; } CWS_CallBack_Result_Lobby_GuestRoomMember;
extern char ClassInfo_c88[];
extern char RoomRule_c88[];
extern char CallBack_Result_Lobby_RoomEntry_o[];
typedef struct { u8 pad0[0x2C31]; s8 x2C31; s8 x2C32; s8 x2C33; s8 x2C34; u8 x2C35; u8 pad2C36[0x16]; s32 x2C4C; u8 pad2C50[0x66F]; u8 x32BF; } CWS_l300;
#define CWX_c92 ((CWS_l300 *)cw)
extern char jtbl_2502[];
extern char CallBack_Result_Lobby_LobbyExit_o[];
typedef struct { u8 pad0[0x2C35]; u8 x2C35; u8 pad2C36[0xF]; s8 x2C45; u8 pad2C46[6]; s32 x2C4C; u8 pad2C50[0x985]; s8 x35D5; } CWS_l301;
#define CWX_c93 ((CWS_l301 *)cw)
typedef struct { u8 pad0000[0x2C35]; u8 x2C35; } CWS_Lbs_LobbyExit;
typedef struct { u8 pad0000[0x2C31]; u8 x2C31; u8 pad2C32[0x3]; u8 x2C35; u8 pad2C36[0xF]; u8 x2C45; } CWS_CallBack_Result_Lobby_LobbyExit;
extern char CallBack_Result_Lobby_RoomExit_o[];
typedef struct { u8 pad0[0x2C35]; u8 x2C35; u8 pad2C36[0xF]; s8 x2C45; u8 pad2C46[6]; s32 x2C4C; } CWS_l302;
#define CWX_c99 ((CWS_l302 *)cw)
typedef struct { u8 pad0000[0x2C31]; u8 x2C31; u8 pad2C32[0x3]; u8 x2C35; u8 pad2C36[0xF]; u8 x2C45; } CWS_CallBack_Result_Lobby_RoomExit;
int cnLBS_Read_RoomJoinUser(u16 id, void *cb);
int cnLBS_Read_MatchEntryJoinUser(u16 id, void *cb);
extern char ClassInfo_c103[];
extern char CallBack_Result_InRoom00_Member_o[];
extern char CallBack_Result_InRoom00_JoinUser_o[];
extern char CallBack_Result_InRoom00_EntryJoinUser_o[];
extern BRPD BrPersonalData_c104;
extern BRPD tmpPersonalData_c104;
extern u8 sendDat_c104[];
typedef struct { u8 pad0000[0x2C31]; u8 x2C31; } CWS_im;
extern LINFO RoomInfo_c105[];
extern char RoomRule_c105[];
extern u8 ClassInfo_c105[];
extern char ClassInfo_c106[];
extern char CallBack_Result_InRoom_MatchEntryCancel_o[];
extern char CallBack_Result_InRoom_MatchEntry_o[];
#pragma readonly_strings on

extern char lobby_client_game_ready_jmp_2838[];
extern u8 USER_PL_ID;
extern char room_member_id[];
extern char room_member_handle[];
extern char room_member_mini_data[];
extern char CallBack_Result_Match_MatchInformation_o[];
typedef struct { u8 pad0[0x2C33]; u8 x2C33; u8 x2C34; u8 pad2C35[0x10]; s8 x2C45; u8 pad2C46; u8 x2C47; } CWS_gr_c115;
#define CWX_c115 ((CWS_gr_c115 *)cw)
extern s8 COM_R_No_0;
extern s8 COM_R_No_1_c120;
extern s8 COM_R_No_2;
extern s8 COM_R_No_3;
extern s8 COM_R_No_4;
extern s8 COM_R_No_5;
extern s8 COM_R_No_6;
extern s8 net_game_invalid_flag;
extern u16 System_timer;
extern char CallBack_Result_Match_Logout_o[];
extern char jtbl_2977[];
typedef struct { u8 pad[0x2C31]; u8 x31; u8 x32; u8 x33; u8 x34; u8 x35; u8 pad2[0x2C45-0x2C36]; u8 x45; } CWS;
#define CWX_c121 ((CWS *)cw)
extern u8 * pNet_c126;
extern u8 * pNet_c127;
extern u8 net_char_change_c127;
extern s8 COM_R_No_1_c132;
extern s8 MMBB_LOGIN;
extern char jtbl_3160[];
extern char D_3E4C05[];
typedef struct { u8 pad0[0x2C34]; u8 x2C34; u8 pad2C35[0x11]; u8 x2C46; } CWS_lo0;
#define CWX_c132 ((CWS_lo0 *)cw)
extern s8 COM_R_No_1_c133;
extern u8 net_char_change_c133;
extern char jtbl_3219[];
typedef struct { u8 pad0[0x2C08]; s8 x2C08; u8 pad2C09[0x29]; u8 x2C32; u8 x2C33; u8 x2C34; u8 pad2C35[0x11]; u8 x2C46; u8 pad2C47[5]; s32 x2C4C; } CWS_lo1;
#define CWX_c133 ((CWS_lo1 *)cw)
extern char CallBack_Result_GotoTop_o[];
typedef struct { u8 pad0000[0x2C31]; u8 x2C31; u8 pad2C32[0x13]; u8 x2C45; } CWS_CallBack_Result_GotoTop;
extern char lit_3323[];
void cnWrap_SetFontSize(f32);
typedef struct { u8 pad0[0x2F6E]; u8 x2F6E; u8 x2F6F; u8 pad2F70[4]; s16 x2F74; s8 x2F76; } CWS_am1;
#define CWX_c138 ((CWS_am1 *)cw)
extern s8 COM_R_No_Disconnect;
extern s8 COM_R_No_Logout;
extern u8 COM_R_No_Logout_c142;
extern u8 COM_R_No_Logout_t;
s32 internet_connect_minimum_cleanup();
void CallBackWaitInit();
s32 Check_CallBackWait();
s32 internet_lobby_act();
void Lbc_connect();
void lobby_client_login();
void Lbc_set_prim(s32 arg0, s32 arg1, s32 arg2);
void lbc_text_lobby_trans(ARG_lbc_text_lobby_trans_arg0 *arg0);
void text_lobby_trans_ot0(ARG_text_lobby_trans_ot0_arg0 *arg0);
void text_lobby_trans_ot3(u8 *arg0);
void lbc_login_reguration();
s32 check_warning_level(s32 arg0);
void lbc_login_warning_message();
void lbc_login_patch();
void lbc_login_id_select();
void CallBack_SendMiniData(CNET_RES res);
void lbc_login_users_personal_data();
void CallBack_Result_LoginPersonalDataRegist(CNET_RES res);
void lbc_login_error();
void lbc_login_finish();
s32 check_top_information_level(s32 arg0);
void lbc_login_top_information();
void CallBack_Result_LoginTopInformation(CNET_RES res);
void lbc_login_finish_after();
void lbc_browser();
void To_BootUpBrowser();
void lbc_browser_00();
void lbc_browser_01();
void lbc_browser_02();
void lbc_browser_03();
void lbc_browser_04();
void lbc_browser_05();
s32 Lbc_SendBrowserResult();
void CallBack_Result_LoginPersonalDataRegist2(CNET_RES res);
void To_MyLobby();
void lobby_return_to_lobby();
void CallBack_Result_Plaza_ReadLobbyAllocation2(CNET_RES res);
void CallBack_ReadCurrentPlace(CNET_RES res);
void MH_lobbyClear();
void lobby_client_top_menu();
void lbc_top_menu();
void To_TopMenu();
void lbc_top_menu_00();
void lbc_top_menu_01();
void lbc_top_menu_02();
void CallBack_Result_Plaza_PlazaEntry(CNET_RES res);
void CallBack_Result_Plaza_PlazaExit2(CNET_RES res);
void CallBack_Result_Plaza_PlazaEntry2(CNET_RES res);
void lbc_top_menu_03();
void lbc_top_menu_04();
void lbc_top_menu_05();
void CallBack_Result_Plaza_ReadAllocation(CNET_RES res);
void lbc_top_menu_06();
void lobby_client_game_in_plaza();
void To_EnterPlaza();
void To_EnterPlaza2Lobby();
void CallBack_Result_Plaza_ReadAllocation2(CNET_RES res);
void lbc_in_plaza_00();
void Lbc_init_network_work();
void lbc_in_plaza_01();
void lbc_in_plaza_02();
s32 Lbs_request_enter_lobby();
s32 Lbs_request_enter_lobby2();
void CallBack_Result_Plaza_LobbyEntry(CNET_RES res);
void CallBack_Result_Plaza_LobbyMember(CNET_RES res);
s32 Lbs_GetLobbyMemberList();
void CallBack_Result_Plaza_LobbyMember2(CNET_RES res);
void lbc_in_plaza_03();
void CallBack_Result_Plaza_PlazaExit(CNET_RES res);
void lbc_in_plaza_04();
void CallBack_Result_Plaza_ReadLobbyAllocation(CNET_RES res);
void CallBack_Result_ConditionSearchUser(CNET_RES res);
s32 Lbs_SeekId();
void CallBack_Result_SearchUserPlace(CNET_RES res);
void To_PlazaExit(s32 arg0);
void lobby_client_game_in_lobby();
void lbc_in_lobby_00();
void To_EnterLobby();
void CallBack_Result_Lobby_JoinUser(CNET_RES res);
void lbc_in_lobby_00_00();
s32 Lbc_DownloadQuest();
void CallBack_Result_ReadFileDownload(CNET_RES res);
s32 Lbc_ReadRoomInfo();
void CallBack_Result_Lobby_ReadRoomAllocation(CNET_RES res);
u16 Lbs_GetClassAdd();
int Lbs_GetRoomInfo(int arg0);
void lbc_in_lobby_00_05();
s32 Lbc_getDate();
void CallBack_GetDate(CNET_RES res);
s32 Lbc_ReserveRoom();
void CallBack_Result_Lobby_RoomCreate(CNET_RES res);
void CallBack_Result_RuleAllocation(CNET_RES res);
s32 Lbc_SetRoomRule();
void CallBack_Result_Lobby_SetRoomRule();
char * GetRoomRule();
s32 Lbc_GuestReadRoom(s32 arg0);
void CallBack_Result_Lobby_GuestRuleAllocation(CNET_RES res);
void CallBack_Result_Lobby_GuestRoomMember();
s32 Lbs_GuestEnterRoom();
void CallBack_Result_Lobby_RoomEntry(CNET_RES res);
void lbc_in_lobby_03();
void To_LobbyExit(s32 arg0);
void lbc_in_lobby_03_00();
void lbc_in_lobby_03_01();
s32 Lbc_SendMiniData();
void CallBack_Result_SendUserMiniData();
void CallBack_NoticeUserMiniData(CNET_RES res);
s32 Lbs_LobbyExit();
void CallBack_Result_Lobby_LobbyExit(CNET_RES res);
void lbc_in_lobby_03_02();
s32 Lbs_InRoomCheck();
s32 Lbs_RoomExit();
void CallBack_Result_Lobby_RoomExit(CNET_RES res);
void To_EnterRoom();
void CallBack_Result_InRoom00_Member(CNET_RES res);
void CallBack_Result_InRoom00_JoinUser(CNET_RES res);
void CallBack_Result_InRoom00_EntryJoinUser(CNET_RES res);
s32 Lbs_MatchEntryCancel();
void CallBack_Result_InRoom_MatchEntryCancel(CNET_RES res);
s32 Lbs_MatchEntry();
void CallBack_Result_InRoom_MatchEntry(CNET_RES res);
void CallBack_Result_SetRoomPropaty(CNET_RES res);
int Lbs_MatchStart();
void lobby_client_game_ready();
void To_ReadyBattle();
void lbc_game_ready_00();
void CallBack_Result_Match_MatchInformation(CNET_RES res);
void lbc_game_ready_01();
void lbc_game_ready_02(int arg0, int arg1, s32 arg2);
void lbc_game_ready_03();
void lbc_game_ready_04();
void CallBack_Result_Match_Logout();
void lobby_client_matching_failed();
void To_MatchingFailed();
void lbc_matching_failed_00();
void lbc_matching_failed_01();
void lbc_matching_failed_02();
void lbc_matching_failed_03();
void lbc_matching_failed_04();
void lbc_matching_failed_05();
void To_LogOut();
void Lbs_LogOutRequest();
void Set_ErrorDialog(int arg0);
void lobby_client_logout();
void lbc_logout_00();
void lbc_logout_01();
void To_GoToTop();
void lobby_client_goto_top();
void CallBack_Result_GotoTop(CNET_RES res);
void lbc_admin_message_00();
void lbc_admin_message_01();
void lbc_admin_message_02();
void Init_InterruptFlag();
s32 Lbs_CheckMatchingFlag();
s32 Check_InterruptFlag();
void tk_logout_init();
void CallBack_Logout_ShutDown();
int Lbc_set_prim_k();
int Set_ErrorDialog_k();
int To_LobbyExit_k();
int To_PlazaExit_k();
int check_top_information_level_k();
int check_warning_level_k();
int lbc_text_lobby_trans_k();
s32 internet_connect_minimum_cleanup();

void CallBackWaitInit();

s32 Check_CallBackWait();

s32 internet_lobby_act();

void Lbc_connect();

void lobby_client_login();

void Lbc_set_prim(s32 arg0, s32 arg1, s32 arg2);

int lbc_login_init();

void lbc_text_lobby_trans(ARG_lbc_text_lobby_trans_arg0 *arg0);

void text_lobby_trans_ot0(ARG_text_lobby_trans_ot0_arg0 *arg0);

void text_lobby_trans_ot3(u8 *arg0);

void lbc_login_reguration();

s32 check_warning_level(s32 arg0);

void lbc_login_warning_message();

void lbc_login_patch();

void lbc_login_id_select();

void CallBack_SendMiniData(CNET_RES res);

void lbc_login_users_personal_data();

void CallBack_Result_LoginPersonalDataRegist(CNET_RES res);

void lbc_login_error();

void lbc_login_finish();

s32 check_top_information_level(s32 arg0);

void lbc_login_top_information();

void CallBack_Result_LoginTopInformation(CNET_RES res);

void lbc_login_finish_after();

extern u8 my_user_id[];
void CallBack_Result_LoginLobbyServer(CNET_RES res);

void lbc_browser();

void To_BootUpBrowser();

void lbc_browser_00();

void lbc_browser_01();

void lbc_browser_02();

void lbc_browser_03();

void lbc_browser_04();

void lbc_browser_05();

s32 Lbc_SendBrowserResult();

void CallBack_Result_LoginPersonalDataRegist2(CNET_RES res);

void To_MyLobby();

void lobby_return_to_lobby();

void CallBack_Result_Plaza_ReadLobbyAllocation2(CNET_RES res);

void CallBack_ReadCurrentPlace(CNET_RES res);

void MH_lobbyClear();

void lobby_client_top_menu();

void lbc_top_menu();

void To_TopMenu();

void lbc_top_menu_00();

void lbc_top_menu_01();

void lbc_top_menu_02();

void CallBack_Result_Plaza_PlazaEntry(CNET_RES res);

s32 Lbs_ExitAndEnterPlaza();

void CallBack_Result_Plaza_PlazaExit2(CNET_RES res);

void CallBack_Result_Plaza_PlazaEntry2(CNET_RES res);

void lbc_top_menu_03();

void lbc_top_menu_04();

void lbc_top_menu_05();

void CallBack_Result_Plaza_ReadAllocation(CNET_RES res);

void lbc_top_menu_06();

void lobby_client_game_in_plaza();

void To_EnterPlaza();

void To_EnterPlaza2Lobby();

void CallBack_Result_Plaza_ReadAllocation2(CNET_RES res);

void lbc_in_plaza_00();

void Lbc_init_network_work();

void lbc_in_plaza_01();

void lbc_in_plaza_02();

s32 Lbs_request_enter_lobby();

s32 Lbs_request_enter_lobby2();

void CallBack_Result_Plaza_LobbyEntry(CNET_RES res);

void CallBack_Result_Plaza_LobbyMember(CNET_RES res);

s32 Lbs_GetLobbyMemberList();

void CallBack_Result_Plaza_LobbyMember2(CNET_RES res);

void lbc_in_plaza_03();

void CallBack_Result_Plaza_PlazaExit(CNET_RES res);

void lbc_in_plaza_04();

void CallBack_Result_Plaza_ReadLobbyAllocation(CNET_RES res);

typedef struct { char c[0x44]; } CSI;
s32 Lbc_ConditionSearch();

void CallBack_Result_ConditionSearchUser(CNET_RES res);

s32 Lbs_SeekId();

void CallBack_Result_SearchUserPlace(CNET_RES res);

void To_PlazaExit(s32 arg0);

void lobby_client_game_in_lobby();

void lbc_in_lobby_00();

void To_EnterLobby();

void CallBack_Result_Lobby_JoinUser(CNET_RES res);

void lbc_in_lobby_00_00();

s32 Lbc_DownloadQuest();

void CallBack_Result_ReadFileDownload(CNET_RES res);

s32 Lbc_ReadRoomInfo();

void CallBack_Result_Lobby_ReadRoomAllocation(CNET_RES res);

u16 Lbs_GetClassAdd();

int Lbs_GetRoomInfo(int arg0);

void lbc_in_lobby_00_05();

s32 Lbc_getDate();

void CallBack_GetDate(CNET_RES res);

s32 Lbc_ReserveRoom();

void CallBack_Result_Lobby_RoomCreate(CNET_RES res);

int Lbc_GetRoomRule();

void CallBack_Result_RuleAllocation(CNET_RES res);

s32 Lbc_SetRoomRule();

void CallBack_Result_Lobby_SetRoomRule();

char *GetRoomRule();

s32 Lbc_GuestReadRoom(s32 arg0);

void CallBack_Result_Lobby_GuestRuleAllocation(CNET_RES res);

void CallBack_Result_Lobby_GuestRoomMember();

s32 Lbs_GuestEnterRoom();

void CallBack_Result_Lobby_RoomEntry(CNET_RES res);

void lbc_in_lobby_03();

void To_LobbyExit(s32 arg0);

void lbc_in_lobby_03_00();

void lbc_in_lobby_03_01();

s32 Lbc_SendMiniData();

void CallBack_Result_SendUserMiniData();

void CallBack_NoticeUserMiniData(CNET_RES res);

s32 Lbs_LobbyExit();

void CallBack_Result_Lobby_LobbyExit(CNET_RES res);

void lbc_in_lobby_03_02();

s32 Lbs_InRoomCheck();

s32 Lbs_RoomExit();

void CallBack_Result_Lobby_RoomExit(CNET_RES res);

void To_EnterRoom();

void CallBack_Result_InRoom00_Member(CNET_RES res);

void CallBack_Result_InRoom00_JoinUser(CNET_RES res);

void CallBack_Result_InRoom00_EntryJoinUser(CNET_RES res);

s32 Lbs_MatchEntryCancel();

void CallBack_Result_InRoom_MatchEntryCancel(CNET_RES res);

s32 Lbs_MatchEntry();

void CallBack_Result_InRoom_MatchEntry(CNET_RES res);

s32 Lbc_SetPropaty();

void CallBack_Result_SetRoomPropaty(CNET_RES res);

int Lbs_MatchStart();

void lobby_client_game_ready();

void To_ReadyBattle();

void lbc_game_ready_00();

void CallBack_Result_Match_MatchInformation(CNET_RES res);

void lbc_game_ready_01();

void lbc_game_ready_02(int arg0, int arg1, s32 arg2);

void lbc_game_ready_03();

void lbc_game_ready_04();

void CallBack_Result_Match_Logout();

void lobby_client_matching_failed();

void To_MatchingFailed();

void lbc_matching_failed_00();

void lbc_matching_failed_01();

void lbc_matching_failed_02();

void lbc_matching_failed_03();

void lbc_matching_failed_04();

void lbc_matching_failed_05();

void To_LogOut();

void Lbs_LogOutRequest();

void Set_ErrorDialog(int arg0);

void lobby_client_logout();

void lbc_logout_00();

void lbc_logout_01();

void To_GoToTop();

void lobby_client_goto_top();

void CallBack_Result_GotoTop(CNET_RES res);

extern char lbc_admin_message_jmp_3260[];
s32 lobby_client_admin_message();

void lbc_admin_message_00();

void lbc_admin_message_01();

void lbc_admin_message_02();

void Init_InterruptFlag();

s32 Lbs_CheckMatchingFlag();

s32 Check_InterruptFlag();

void tk_logout_init();

int tk_logout_message_sub();

typedef struct { u8 pad0000[0x2C45]; s8 x2C45; u8 pad2C46[6]; s32 x2C4C; } CWS_tk_logout;
#define TKCW ((CWS_tk_logout *)cw)

s32 tk_logout();

void CallBack_Logout_ShutDown();

typedef struct {
    char *str;      /* 0x0 first byte of the run's text */
    u32 flags;      /* 0x4 tag bits: 1 BODY, 2 SIZE, 4 COLOR, 8 BR, 0x10 CENTER, 0x20 LEFT, 0x40 RIGHT, 0x80 END, 0x100 LF */
    u8 color;       /* 0x8 COLOR / C value (index into color_tbl) */
    u8 size;        /* 0x9 SIZE value (index into font_size_tbl) */
    u8 lf;          /* 0xA LF value (lines to feed) */
    u8 len;         /* 0xB text bytes in the run */
} HTML_RUN;

inline static int html_iskanji(u8 c) {
    return (c >= 0x80 && c < 0xA0) || (c >= 0xE0 && c < 0x100);
}
#define HTML_ISKANJI(c) html_iskanji(c)

extern char lit_3529_0065EB18[];
extern u32 tag_flag;
extern u8 html_layout;
extern u16 html_line_len;
extern u8 html_tag_flag;
extern u8 html_end_flag;
extern u8 html_start_flag;
extern char *html_string_ptr;
extern s32 html_size;
extern s32 html_color;
extern f32 html_default_y;
extern f32 html_default_x;
extern f32 html_z;
extern f32 html_y;
extern f32 html_x;
extern HTML_RUN *dp_before;
extern HTML_RUN *dp;
extern char tag_buffer[30];
extern char disp_buffer[0x300];
extern HTML_RUN display_buffer[50];
extern char *check_tag_table_3534[11];
extern u8 color_tbl_3745[16];
extern f32 font_size_tbl_3746[16];
char *strstr();
void cnWrap_FontDisp(f32, f32, f32, char *);
void Split_TagCode();
void Analysis_TagCode();
void check_halfcode();
void Analysis_StringData();
void Display_StringData(f32 size, f32 line_h);

void Split_TagCode();

void Analysis_TagCode();

void check_halfcode();

void Analysis_StringData();

void Display_StringData(f32 size, f32 line_h);

void nwDispStr_Html(f32 x, f32 y, f32 z, u8 *str);

typedef struct { u8 pad0[0x2C0E]; s8 x2C0E; u8 pad2C0F[0x22]; s8 x2C31; s8 x2C32; s8 x2C33; s8 x2C34; s8 x2C35; s8 x2C36; s8 x2C37; s8 x2C38; u8 pad2C39[0xB]; s8 x2C44; u8 pad2C45[0x339]; u8 x2F7E; u8 pad2F7F[0x656]; s8 x35D5; } CWS_nn_by95;
extern u8 RecvMailInfo_by95[];
extern s8 BsLbsErrNum_by95;
#define CWX_by95 ((CWS_nn_by95 *)cw)

void net_ToNetworkLobby(void);

void CallBack_Result_Mail_SendMail(CNET_RES res);

s32 Lbc_SendMail(void);

void CallBack_Result_Mail_SendMail(CNET_RES res);

typedef struct { u8 pad2C08[0x2C08]; s8 x2C08; u8 pad2C09[0x2C43 - 0x2C09]; u8 x2C43; } CWS_b3_bz160;
extern u8 sendDat[];
extern u8 D_3C73B4[];
void CallBack_Result_netComment();
void CallBack_Result_netCommentSend();
int cnLBS_Get_RoomMemberList();

int Lbc_RequestNetComment(int a);

void CallBack_Result_netComment(void);

typedef struct { u8 pad2C08[0x2C08]; s8 x2C08; u8 pad2C09[0x2C43 - 0x2C09]; u8 x2C43; } CWS_b3_bz161;
extern u8 sendDat[];
extern u8 D_3C73B4[];
void CallBack_Result_netComment();
void CallBack_Result_netCommentSend();
int cnLBS_Get_RoomMemberList();

void Lbc_SendNetComment(int a);

void CallBack_Result_netCommentSend(void);

extern u8 ClassInfo_by39[];


// src: MH1 0x005C09B0
s32 cnLbc_CheckInFloorOrder(s32 arg0) {
    s32 r;
    switch (arg0 & 0xFF) {
    case 0:
        r = ClassInfo_by39[0];
        break;
    case 1:
        r = ClassInfo_by39[4];
        break;
    case 2:
        r = ClassInfo_by39[8];
        break;
    }
    return r;
}

void CallBack_Event_System_ShutDown(CNET_RES res);

void CallBack_Event_LobbyFull(CNET_RES res);

void CallBack_Event_ShutDownOpponent(void);

void CallBack_Event_MatchCancel(CNET_RES res);

typedef struct { u8 pad[0x11D]; u8 b, c, d; } CHATL_cb05;

extern s8 D_35C7B1[];
extern u8 color_tbl[8];

s32 get_font_col(s32 arg0);

void CallBack_Event_ChatMessage(CNET_RES res);

void CallBack_Event_ChatMessageTU(CNET_RES res);

void CallBack_Event_PlazaRemove(CNET_RES res);

void CallBack_Event_LobbyRemove(CNET_RES res);

void CallBack_Event_RoomRemove(CNET_RES res);

extern char room_member_id[];
extern char room_member_handle[];
extern char room_member_mini_data[];
void CallBack_Event_MatchStart(CNET_RES res);

typedef struct { u8 flag; char id[8]; char name[0x11]; char body[0x80]; } MAIL_rm01;
extern MAIL_rm01 RecvMailInfo[8];
typedef struct { char id[8]; char name[0x14]; char body[0x80]; } RMSG_rm01;
void CallBack_Event_RecvMail(CNET_RES res);

void CallBack_Event_AdminMessage(CNET_RES res);

extern char PlazaInfo[];


// src: MH1 0x005C1180
void CallBack_Event_PlazaName(void) {
    u16 sp1E;

    cnetGet_Room_LastRecvNumber(&sp1E);
    cnLBS_Read_PlazaName(sp1E, (u8 *)&PlazaInfo + ((sp1E - 1) * 0x15C) + 0x14);
}

extern char PlazaInfo[];

void CallBack_Event_PlazaJoinUser(void);

extern char LobbyInfo_bz54[];

void CallBack_Event_LobbyJoinUser(void);

extern char lit_4327[];
typedef struct { u8 pad[0x1C]; char msg[0x100]; u8 a, b, c, d; } CHATM_cb02;
typedef struct { char id[8]; char name[0x10]; u8 pad[0x5C - 0x18]; } LUSER_cb02;
void CallBack_Event_LobbyCommer(CNET_RES res);

typedef struct { u8 pad0[3]; s8 x03; } CWS_ll_cb01;
#define CWX_cb01 ((CWS_ll_cb01 *)cw)
void CallBack_Event_LobbyLeaver(CNET_RES res);

extern char RoomInfo[];

void CallBack_Event_RoomName(void);

extern char RoomInfo[];

void CallBack_Event_RoomStatus(void);

extern char RoomInfo[];

void CallBack_Event_RoomProperty(void);

extern char RoomInfo[];

void CallBack_Event_RoomJoinUser(void);

extern char RoomInfo[];


// src: MH1 0x005C1600
void CallBack_Event_RoomCapacity(CNET_RES res) {
    u16 sp1E;
    int temp_v0;

    cnetGet_Room_LastRecvNumber(&sp1E);
    temp_v0 = (int)&RoomInfo + ((sp1E - 1) * 0x15C);
    cnLBS_Get_RoomJoinInfo(sp1E, (void *)(temp_v0 + 4), (void *)(temp_v0 + 6), (void *)(temp_v0 + 8), (void *)(temp_v0 + 10), (void *)(temp_v0 + 12));
}

extern char RoomInfo[];

void CallBack_Event_RoomPasswordInfo(void);

void CallBack_Event_MatchEntryUser(CNET_RES res);

extern char lit_4548[];
typedef struct { u8 pad[0x1C]; char msg[0x100]; u8 a, b, c, d; } CHATM_cb03;
typedef struct { char id[8]; char name[0x10]; u8 pad18[4]; char mini[0x40]; } LUSER_cb03;
void CallBack_Event_RoomCommer(CNET_RES res);

void CallBack_Event_RoomLeaver(CNET_RES res);

typedef struct { u8 pad0000[0x2C0C]; s8 x2C0C; u8 pad2C0D[0x24]; u8 x2C31; } CWS_CallBack_Event_LbsBinary_by06;

void CallBack_Event_LbsBinary(CNET_RES res);
