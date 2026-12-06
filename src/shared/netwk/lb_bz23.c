/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/b/lb_bz23.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define ConnectLbsId D_008B8EE0
#define LbsTryedWork D_008B8F00
#define lbs_tryed_ctr D_0023C1E0
#include "mh1/lobby_f.h"
#include "netwk_ver.h"
extern u8 lbs_tryed_ctr;
extern char LbsTryedWork[];
extern char ConnectLbsId[];

// src: MH1 0x005B5D70
void cnLbc_Set_NgServerId(void) {
    u8 temp_a0;

    temp_a0 = lbs_tryed_ctr;
    if (temp_a0 < MH2V(0xA, 0x28)) {
        memcpy((u8 *)&LbsTryedWork + (temp_a0 * 0x14), &ConnectLbsId, 0x14);
        lbs_tryed_ctr = (u8) (lbs_tryed_ctr + 1);
    }
}

void *memset(void *, int, unsigned int);
void func_005BB800(void);
void clear_sixty_four_slot_overlay_callback_pool_and_ui_flags(void);
void func_00542DD0(void);
extern u8 D_0062E230[];
extern u8 D_0062E64A[];

void func_005BC990(void) {
    func_005BB800();
    clear_sixty_four_slot_overlay_callback_pool_and_ui_flags();
    memset(D_0062E230, 0, BY_GAME(0xB8B4, 0x79F4));
    D_0062E64A[0] = 3;
    func_00542DD0();
}
