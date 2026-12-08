/* Small functions of this part of netwk, m2c drafts cleaned up until byte-identical (map/online-map.csv: unknown, end of netwk). */
#include "mh1/types.h"
#include "netwk_ver.h"
typedef long long s64;
typedef unsigned long long u64;

void skip_joined_room_phase2(void) {

}

extern u8 D_0062E230[];
extern u8 D_0062E23E[], D_0062E23F[], D_0062E240[], D_0062E241[];
void func_00542840(void *);

void init_auto_frontend_mode12(void) {
    D_0062E23E[0] = 0;
    D_0062E23F[0] = 0;
    D_0062E230[0] = 0xC;
    D_0062E240[0] = 0;
    D_0062E241[0] = 0;
    func_00542840(D_0062E230);
}

void request_lobby_cleanup_phase_ninety_nine(void) {

}

void clear_overlay_callback_pool(void);
void enable_special_black_overlay_pass(void);
void ui_sound_play_a(s32, s32);

s32 collect_contact_identities();
s32 upsert_pending_contact_rows();
s32 presence_list_delay_sfx();
s32 presence_list_net_tick();
/* The friend list: runs the step held in its work (D_0062E230). */
s32 dispatch_contact_reconcile(void) {
    s8 *step = (s8 *)&D_0062E230[BY_GAME(0x8D0, 0x8F8)];

    switch (*step) {
    case 0:
        return presence_list_reset(D_0062E230, step);
    case 1:
        return collect_contact_identities(D_0062E230, step);
    case 2:
        return upsert_pending_contact_rows(D_0062E230, step);
    case 3:
        return presence_list_delay_sfx(D_0062E230, step);
    case 4:
        return presence_list_net_tick(D_0062E230, step);
    }
    return 0;
}

s32 presence_list_reset(void *w, s8 *step) {
    clear_overlay_callback_pool();
    (*step)++;
    enable_special_black_overlay_pass();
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
void clear_lobby_avatar_slots(void);
/* Waits for the sound, asks the server for the lobby's rooms, then moves to them. */
void leave_joined_room_after_fade(s8 *w) {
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
        clear_overlay_callback_pool();
        clear_lobby_avatar_slots();
        ui_sound_play_a(0, 1);
        break;
    }
}
