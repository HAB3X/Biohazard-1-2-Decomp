/* Small functions of this part of netwk, m2c drafts cleaned up until byte-identical (map/online-map.csv: unknown, end of netwk). */
#include "mh1/types.h"
#include "netwk_ver.h"
typedef long long s64;
typedef unsigned long long u64;

void func_005D2620(void) {

}

extern u8 D_0062E230[];
extern u8 D_0062E23E[], D_0062E23F[], D_0062E240[], D_0062E241[];
void func_00542840(void *);

void func_005D2740(void) {
    D_0062E23E[0] = 0;
    D_0062E23F[0] = 0;
    D_0062E230[0] = 0xC;
    D_0062E240[0] = 0;
    D_0062E241[0] = 0;
    func_00542840(D_0062E230);
}

void func_005D5B60(void) {

}

void func_00548020(void);
void func_00552740(void);
void ui_sound_play_a(s32, s32);

s32 func_005D5C70();
s32 func_005D5DF0();
s32 presence_list_delay_sfx();
s32 presence_list_net_tick();
/* The friend list: runs the step held in its work (D_0062E230). */
s32 func_005D5B70(void) {
    s8 *step = (s8 *)&D_0062E230[BY_GAME(0x8D0, 0x8F8)];

    switch (*step) {
    case 0:
        return presence_list_reset(D_0062E230, step);
    case 1:
        return func_005D5C70(D_0062E230, step);
    case 2:
        return func_005D5DF0(D_0062E230, step);
    case 3:
        return presence_list_delay_sfx(D_0062E230, step);
    case 4:
        return presence_list_net_tick(D_0062E230, step);
    }
    return 0;
}

s32 presence_list_reset(void *w, s8 *step) {
    func_00548020();
    (*step)++;
    func_00552740();
    ui_sound_play_a(0, 0xA);
    return 0;
}

void ui_sound_play_b(s32, s32);
s32 ui_sound_is_idle(void);
void timeout_counter_reset(void);
void func_0055B020(void (*)());
void func_005D3450();
void timeout_counter_tick();
extern s32 D_0062EBA0[];
void func_00544090(void);
/* Waits for the sound, asks the server for the lobby's rooms, then moves to them. */
void func_005D2630(s8 *w) {
    switch (w[0x10]) {
    case 0:
        ui_sound_play_b(0, 0xA);
        w[0x10]++;
        break;
    case 1:
        if (ui_sound_is_idle() != 0) {
            w[0x10]++;
            timeout_counter_reset();
            w[0x42B] = 0x18;
            func_0055B020(func_005D3450);
        }
        break;
    case 2:
        timeout_counter_tick();
        break;
    case 3:
        D_0062E240[0] = 0;
        D_0062E23E[0] = 1;
        D_0062E23F[0] = 1;
        D_0062EBA0[0] = 0x708;
        D_0062E241[0] = 0;
        func_00542840((u8 *)w);
        func_00548020();
        func_00544090();
        ui_sound_play_a(0, 1);
        break;
    }
}
