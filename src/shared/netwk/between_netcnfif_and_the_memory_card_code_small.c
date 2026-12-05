/* NETWK.BIN: short functions between the netcnfif library and the memory card code. */
#include "common.h"
#include "mh1/types.h"
#include "netwk_front.h"
#include "netwk_ver.h"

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
extern s8 D_008B90A3[];
void func_00542840(u8 *);
void clear_task_busy_flag(u8 *);
void func_00551170(s32);
void SoftKeyboard_exit(void);
void *memset(void *, int, unsigned int);

void func_005CF510(u8 *w) {
    w[0] = 5;
    w[1] = 0;
    if (D_008B90A3[0] == 0) {
        w[0xE] = 0xA;
    } else {
        w[0xE] = 0;
    }
    w[0xF] = 0;
    w[0x10] = 0;
    w[0x11] = 0;
    func_00542840(w);
    w[0x443] = 2;
    clear_task_busy_flag(w);
    func_00551170(0x4C);
    SoftKeyboard_exit();
    memset(w + 0x1B04, 0, 0xEA0);
}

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

void func_00552740(void);
void func_00550EC0();
void func_005510F0();
void ui_sound_play_a(s32, s32);

void func_00549860(void *);
void ui_sound_play_b(s32, s32);

void modeB_state0_enter(u8 *w) {
    (*(s8 *)(w + 0xE))++;
    func_00549860(w);
    ui_sound_play_b(0, 1);
}

void func_005CFFB0(NetFrontWork *w) {
    w->unkE++;
    w->unk16 = 0;
    func_00548020();
    func_00552740();
    if (w->unk11 == 0) {
        func_00550EC0(0x4A);
    } else {
        func_005510F0(0x14, (u8 *)w + BY_GAME(0x5C8, 0x5E4));
    }
    w->unk16 = 0xA;
    ui_sound_play_a(0, 0xA);
}

s32 input_pressed(s32);

void modeB_state2_timeout_tick(NetFrontWork *w) {
    s16 n = w->unk16++;

    if (n < 0x12C) {
        if (w->unk16 < 0x4C) {
            return;
        }
        if (input_pressed(0x30) == 0) {
            return;
        }
    }
    w->unkE++;
    w->unk16 = 0xA;
    ui_sound_play_b(0, 0xA);
}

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

void mode8_object_init(u8 *w, u8 arg) {
    w[0] = 8;
    w[0xE] = 0;
    w[0xF] = 0;
    w[0x10] = 0;
    w[0x11] = arg;
    func_00542840(w);
}

void func_005D0110(NetFrontWork *w) {
    SoftKeyboard_exit();
    w->unk0 = 0xB;
    w->unk1 = 0;
#ifdef VERSION_F2
    w->unkF = 0;
#else
    if (D_008B90A3[0] == 0) {
        w->unkF = 2;
    } else {
        w->unkF = 0;
    }
#endif
    w->unkE = 0;
    w->unk10 = 0;
    w->unk11 = 0;
    w->unk12 = 0;
    w->unk13 = 0;
    func_00542840((u8 *)w);
}

s32 func_00542890(u8 *);
void timeout_counter_reset(void);
void timeout_counter_tick(void);
void LobbyReq_EnterLevels(u16, u16, u16, void (*)(NetResult));
void func_005D0870(NetResult);
void ui_sound_play_b(s32, s32);
void func_001AD680(s32, s32, s32);
void func_001AD470(void);
void net_action_if_link_ready(s32);
void enter_screen_mode(s32);

/* Screen 11: enters the lobby's levels (the answer in unk967 from func_005D0870), fades out for 16 frames, then
   returns to the mode 1 entry (1) or leaves to screen mode 4 (2). Waits while func_00542890 holds it. */
void func_005D0180(NetFrontWork *w) {
    if (func_00542890((u8 *)w) != 0) {
        return;
    }
    switch (w->unkF) {
    case 0:
        w->unkF++;
        timeout_counter_reset();
        w->unk42B = BY_GAME(0x1B, 0x1C);
        w->unk967 = 0;
        LobbyReq_EnterLevels(0, 0, 0, func_005D0870);
        break;
    case 1:
        timeout_counter_tick();
        break;
    case 2:
        ui_sound_play_b(0, 0xA);
        func_001AD680(0, 0, 0x10);
        w->unkF++;
        w->unk16 = 0x10;
        break;
    case 3:
        if (--w->unk16 < 0) {
            func_001AD470();
            net_action_if_link_ready(BY_GAME(0x3D, 3));
            w->unkF = 0;
        }
        break;
    case 4:
        if ((s8)w->unk967 == 1) {
            w->unk0 = 1;
            w->unk1 = 0;
            w->unkE = 0;
            w->unkF = 0;
            w->unk10 = 0;
            w->unk11 = 0;
            w->unk12 = 0;
        } else if ((s8)w->unk967 == 2) {
            enter_screen_mode(4);
        }
        break;
    }
}

void func_005D02E0(void) {
    ObWidgetDef *d;

    for (d = D_005ECB80; d->unk0 >= 0; d++) {
#ifdef VERSION_F2
        u8 *o = (u8 *)alloc_menu_widget_obj(d);

        if (o == 0) {
            return;
        }
        if (*(u16 *)(o + 0x22) == 0xAD) {
            *(s32 *)(o + 0x34) = -0xA;
            *(s32 *)(o + 0x30) = 2;
        } else {
            *(s32 *)(o + 0x30) = 1;
        }
#else
        if (alloc_menu_widget_obj(d) == 0) {
            return;
        }
#endif
    }
    func_00552740();
}

extern s8 D_0062E230[];
extern s8 D_0062E23F[];
extern u8 D_0062E65B[];
extern u8 D_0062E7F8[];
extern u8 D_0062EB91[];
void cnLBS_Get_ServerMessage(void *);

void func_005D07A0(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == BY_GAME(0x19, 0x1A)) {
        D_0062E65B[0] = 0;
        if (res.val == 0) {
            D_0062E23F[0]++;
        } else {
            D_0062EB91[0] = 1;
            cnLBS_Get_ServerMessage(D_0062E7F8);
        }
    }
}

s32 func_00542890(u8 *w);
void func_005CF690(u8 *w);
void room_phase01_intro_tick(s8 *w);
void func_005CF950(u8 *w);
void func_005CFA90(u8 *w);
void func_005CFBF0(u8 *w);
void func_005CFD90(u8 *w);
void func_0034AAE0(void);
/* The room scene's phases, by s[0xE]. */
void room_scene_state_dispatch(u8 *w) {
    if (func_00542890(w) == 0) {
        switch ((s8)w[0xE]) {
        case 0:
            func_005CF690(w);
            break;
        case 1:
            room_phase01_intro_tick((s8 *)w);
            break;
        case 2:
            func_005CF950(w);
            break;
        case 3:
            room_phase03_wait_tick(w);
            break;
        case 4:
            func_005CFA90(w);
            break;
        case 10:
            func_005CFBF0(w);
            break;
        case 11:
            func_005CFD90(w);
            break;
        }
    }
}

/* Waits a moment, closes the message and waits again before the next phase. */
void room_phase01_intro_tick(s8 *w) {
    switch (w[0xF]) {
    case 0:
        w[0xF]++;
        *(s16 *)(w + 0x16) = 0xA;
        ui_sound_play_b(0, 0xA);
        break;
    case 1:
        if (--*(s16 *)(w + 0x16) < 0) {
            func_00548020();
            w[0xF]++;
            *(s16 *)(w + 0x16) = 2;
            func_0034AAE0();
        }
        break;
    case 2:
        if (--*(s16 *)(w + 0x16) < 0) {
            w[0xE]++;
            w[0xF] = 0;
        }
        break;
    }
}
