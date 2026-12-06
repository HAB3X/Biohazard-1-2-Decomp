/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/shared/netwk/lb_cli.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_cli.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define CallBack_Event_PlazaName copy_selected_member_field_into_6cd4b4_record_candidate
#define cnLBS_Read_PlazaName cnLBS_Get_RoomProperty
#define RoomInfo PlazaInfo
#define Lbs_MatchStart Lbs_MatchStart_hdr
#include "mh1/g_alias.h"
#include "mh1/lbsys_g.h"
#include "mh1/lobby_b.h"
#undef Lbs_MatchStart
#define CWX ((CWS_ila *)cw)
#define CWX_c8 ((CWS_reg *)cw)
#define CWX_c10 ((CWS_lw *)cw)
#define CWX_c14 ((CWS_pd *)cw)
#define CWX_c16 ((CWS_le *)cw)
#define MYMINI ((MINI40 *)&my_user_mini_data)
#define CWX_c17 ((CWS_lbc_login_finish *)cw)
#define CWX_c19 ((CWS_lt *)cw)
#define CWX_c21 ((CWS_lfa *)cw)
#define CWX_c30 ((CWS_rl2 *)cw)
#define CWX_c32 ((CWS_cp *)cw)
extern char PlazaInfo[];
#define CWX_c37 ((CWS_tm1 *)cw)
#define CWX_c43 ((CWS_ra *)cw)
#define CWX_c56 ((CWS_gl *)cw)
#define CWX_c60 ((CWS_p4 *)cw)
#define CWX_c61 ((CWS_rl *)cw)
#define CWX_c73 ((CWS_rr2 *)cw)
#define CWX_c76 ((CWS_l005 *)cw)
#define CWX_c79 ((CWS_rr *)cw)
#define CWX_c82 ((CWS_sr *)cw)
#pragma readonly_strings on
#define CWX_c85 ((CWS_gr *)cw)
#define CWX_c92 ((CWS_l300 *)cw)
#define CWX_c93 ((CWS_l301 *)cw)
#define CWX_c99 ((CWS_l302 *)cw)
#pragma readonly_strings on
#define CWX_c115 ((CWS_gr_c115 *)cw)
#define CWX_c121 ((CWS *)cw)
#define CWX_c132 ((CWS_lo0 *)cw)
#define CWX_c133 ((CWS_lo1 *)cw)
#define CWX_c138 ((CWS_am1 *)cw)
#define TKCW ((CWS_tk_logout *)cw)
#define HTML_ISKANJI(c) html_iskanji(c)
#define CWX_by95 ((CWS_nn_by95 *)cw)
extern char PlazaInfo[];
extern char PlazaInfo[];
#define CWX_cb01 ((CWS_ll_cb01 *)cw)

void func_0054CEF0(void);

// src: MH1 0x005C1180
void func_0054CEF0(void) {
    u16 sp1E;

    cnetGet_Room_LastRecvNumber(&sp1E);
    cnLBS_Get_RoomProperty(sp1E, (u8 *)&PlazaInfo + ((sp1E - 1) * 0x15C) + 0x14);
}
