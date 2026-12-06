#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "ctrl.h"
#include "message.h"
#include "gamedecl.h"

typedef struct {
    u8 unk0[4];
    u8 open;            /* 0x04: 0 closed, 1 the menu, 2 ..., 4, 5 */
    u8 unk5[0x32C0 - 5];
    u16 pad;            /* 0x32C0: buttons pressed */
    u16 held;           /* 0x32C2: (swapped as the button setting says) */
    u16 repeat;         /* 0x32C4 */
    s16 rx;             /* 0x32C6 */
    s16 lx;             /* 0x32C8 */
    s16 ry;             /* 0x32CA */
    s16 ly;             /* 0x32CC */
    s16 rmag;           /* 0x32CE */
    s16 lmag;           /* 0x32D0 */
    u8 unk32D2[0x33C0 - 0x32D2];
    s8 unk33C0;         /* 0x33C0 */
} MapScreen;
extern DrawObjFull D_00476DD0[8];
extern MapScreen D_00720BE0;
extern f32 D_006FFCB0[12];
extern DrawObjFull D_00476DD0[];
void func_006B7020(void);
f32 Player_GetVirusPercent(void);
void func_006AA8A0(void);
void tick_actor_stat_threshold_notification_state_candidate(u8 mode);
void reset_ui_aux_flags_and_callback(void);
void tick_actor_stat_threshold_notification_state_candidate(u8 mode);

void tick_actor_stat_threshold_notification_state_candidate(u8 mode) {
    GameState *g = &D_0048BF60;
    f32 v = Player_GetVirusPercent();
    s16 pct = v;
    s32 i;
    u32 t;

    if (D_0048BF60.unkBD != 0) {
        reset_ui_aux_flags_and_callback();
        return;
    }
    t = 10.0f * v;
    switch (g->unkB1) {
    case 0:
        if (!(v < 95.0f)) {
            func_006BC0C0();
            return;
        }
        for (i = 0; i < 12; i++) {
            if (t == (u32)(10.0f * D_006FFCB0[i])) {
                if (D_00476DD0[D_0048BF60.unk1D].unkBB6 != 0 || D_00476DD0[D_0048BF60.unk1D].unkBB8 != 0 ||
                    D_00476DD0[D_0048BF60.unk1D].unkBBA != 0) {
                    return;
                }
                func_006BC0C0();
                return;
            }
        }
        break;
    case 1:
        func_006AA8A0();
        if (D_00720BE0.open == 2) {
            g->unkB2 = 1;
            return;
        } else if (D_00720BE0.open != 1 && pct < 0x5F) {
            g->unkB2--;
            if (g->unkB2 <= 0) {
                reset_ui_aux_flags_and_callback();
            }
        }
        break;
    case 2:
        func_006AA8A0();
        if (D_00720BE0.open == 2) {
            g->unkB2 = 1;
            return;
        } else if (D_00720BE0.open != 1 && pct < 0x5F) {
            if (--g->unkB2 <= 0) {
                goto close;
            }
        }
        break;
    }
    return;
close:
    unregister_first_render_callback_and_compact(func_006B7020);
    g->unkB0 = 0;
    g->unkB1 = 0;
}
