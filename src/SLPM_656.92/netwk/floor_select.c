/* NETWK.BIN, File 2: the step that enters the floor list: asks the plaza for its players, then builds the list of
   floor kinds in D_0024B480. */
#include "common.h"
#include "mh1/types.h"
#include "netwk_f2.h"

extern u8 D_0024B480[8];
extern u8 D_0062B67E[], D_0062B670[], ClassInfo_by39[], D_0062DCBC[];

void clear_sixty_four_slot_overlay_callback_pool_and_ui_flags(void);
void *memset(void *, s32, u32);
void build_room_detail_display(NetF2Work *);
void timeout_counter_reset(void);
void timeout_counter_tick(void);
void func_00559DC0(s32, s32, void *);
void f2_func_005A5D90(void);
void func_005A5D70(void);
s32 cnLbc_CheckInFloorOrder(s32);
void cnLBS_Read_PlazaJoinUser(u16, void *);
void func_005AC450(NetF2Work *);
u32 func_005521F0(u16);

void f2_func_005A5B40(NetF2Work *w) {
    u32 mask;
    s32 i;
    s32 n;

    w->unk45A = 0;
    switch (w->unkF) {
    case 0:
        w->unkF++;
        w->unk16 = 10;
        D_0062DCBC[0] = 0;
        clear_sixty_four_slot_overlay_callback_pool_and_ui_flags();
        memset(D_0024B480, 0xFF, 8);
        build_room_detail_display(w);
        w->unk45A = 0;
        w->unk454 = 1;
        w->unk1043[0] = 0;
        timeout_counter_reset();
        w->unk42B = 7;
        func_00559DC0(0, 7, f2_func_005A5D90);
        break;
    case 1:
        timeout_counter_tick();
        break;
    case 2:
        if (--w->unk16 < 0) {
            cnLBS_Read_PlazaJoinUser(cnLbc_CheckInFloorOrder(0), func_005A5D70);
            w->unkE++;
            w->unkF = 0;
            func_005AC450(w);
            memset(D_0024B480, 0xFF, 8);
            if (D_0062B67E[0] != 0) {
                D_0024B480[0] = 1;
            }
            for (i = 1; i < 6; i++) {
                if (D_0062B670[i * 0x15C + 0xE] == 0) {
                    D_0024B480[i] = 0xFF;
                } else {
                    D_0024B480[i] = 0;
                }
            }
            mask = func_005521F0(ClassInfo_by39[0] - 1);
            for (i = 1, n = 1; i <= 0xB; i++) {
                if (mask & (1 << (i - 1))) {
                    if (D_0024B480[n] == 0) {
                        D_0024B480[n] = i;
                    }
                    n++;
                }
            }
            for (n = 1; n < 6; n++) {
                if (D_0024B480[n] != 0 && D_0024B480[n] != 0xFF && D_0024B480[n] == 5 && w->pick[5] == -1) {
                    D_0024B480[n] = 0;
                }
            }
        }
        break;
    }
}
