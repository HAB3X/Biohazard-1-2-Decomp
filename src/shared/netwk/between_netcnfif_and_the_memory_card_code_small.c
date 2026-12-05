/* NETWK.BIN: short functions between the netcnfif library and the memory card code. */
#include "common.h"
#include "mh1/types.h"
#include "netwk_front.h"

void func_005D0110();

/* The same code as _cnet_RecvFromLbs_NoticeLobbyLeaver, other symbols. */
void sceNetcnfifCheck(void) {
    sce_sync(1);
}

void func_005CFFB0();
void func_005D00D0();
void func_005D00E0();
void modeB_state0_enter();
void modeB_state2_timeout_tick();
void modeB_state3_exit_tick();
void room_phase03_wait_tick(u8 *w) {
    (*(s16 *)(w + 0x16))--;
    if (*(s16 *)(w + 0x16) < 0) {
        (*(s8 *)(w + 0xE))++;
        w[0xF] = 0;
        *(s16 *)(w + 0x16) = 0x96;
    }
}

/* Runs the step byte 0xe of o selects. */
void modeB_scene_state_dispatch(u8 *o) {
    switch (*(s8 *)(o + 0xe)) {
    case 0:
        modeB_state0_enter(o);
        break;
    case 1:
        func_005CFFB0(o);
        break;
    case 2:
        modeB_state2_timeout_tick(o);
        break;
    case 3:
        modeB_state3_exit_tick(o);
        break;
    case 4:
        func_005D00D0(o);
        break;
    case 5:
        func_005D00E0(o);
        break;
    }
}

void func_00548020(void);

void modeB_state3_exit_tick(u8 *w) {
    if (--*(s16 *)(w + 0x16) == 0) {
        (*(s8 *)(w + 0xE))++;
        func_00548020();
    }
}

void func_005D00D0(void) {
    func_005D0110();
}

void func_005D00E0(void) {
    func_005D0110();
}

typedef struct { s16 unk0; u8 pad2[0xA]; } ObWidgetDef;
extern ObWidgetDef D_005ECB80[];
s32 alloc_menu_widget_obj(ObWidgetDef *);
void func_00552740(void);

void SoftKeyboard_exit(void);
extern s8 D_008B90A3[];
void func_00542840(u8 *);

void func_005D0110(NetFrontWork *w) {
    SoftKeyboard_exit();
    w->unk0 = 0xB;
    w->unk1 = 0;
    if (D_008B90A3[0] == 0) {
        w->unkF = 2;
    } else {
        w->unkF = 0;
    }
    w->unkE = 0;
    w->unk10 = 0;
    w->unk11 = 0;
    w->unk12 = 0;
    w->unk13 = 0;
    func_00542840((u8 *)w);
}

void func_005D02E0(void) {
    ObWidgetDef *d;

    for (d = D_005ECB80; d->unk0 >= 0; d++) {
        if (alloc_menu_widget_obj(d) == 0) {
            return;
        }
    }
    func_00552740();
}
