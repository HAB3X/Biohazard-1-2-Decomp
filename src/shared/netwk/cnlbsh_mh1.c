/* NETWK.BIN: lobby server logout and match replies.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/cnet/cnlbsh.c.
 * MH1's names stay in the code; the game's
 * symbol lists give the asm the same names; a #define below maps a name to the one the asm uses. */
#define encrypt_str D_0023B810
#define seq_no D_0023C054
#include "common.h"
#include "mh1/lbnet_proto.h"
#include "netwk_ver.h"

int GetRecvDataOption3();

// src: MH1 0x005ADCE0
void __cnet_Recv_ServerMessage(void) {
    memset(CnetSys_w.srvmsg, 0, 0x300);
    GetRecvDataOption3(CnetSys_w.srvmsg, 0x300, recv_work);
}

// src: MH1 0x005ADEE0
u16 SetSendCommand(w, cmd)
SEND_WORK *w;
int cmd; {
    int c;

    memset(w->data, 0, 0x300);
    c = cmd & 0xFFFF;
    w->cmd_h = lbs_command_tbl_h[c];
    w->cmd_l = lbs_command_tbl_l[c];
    w->cat = lbs_category_tbl[c];
    w->total = 0;
    w->len = 0;
    w->magic = 0x81;
    if (w->cat == 2) {
        send_work.seq_h = recv_header[6];
        send_work.seq_l = recv_header[7];
    } else {
        seq_no++;
        w->seq_h = (int)seq_no >> 8;
        w->seq_l = seq_no;
    }
    w->x0D = 0xFF;
    w->x0E = 0xFF;
    w->x0F = 0xFF;
    w->x0C = 0;
    return seq_no;
}

// src: MH1 0x005AE320
int lbs_encode_ex(out, in, key, len, extra)
u8 *out;
u8 *in;
int key;
int len;
int extra; {
    u8 c;
    int i;
    int sum = 0;

    if (out == 0 || in == 0) {
        return -1;
    }
    for (i = 0; i < len; i++) {
        c = *in;
        *out = c ^ encrypt_str[i & 7] ^ (extra + ((key & 0xFF) + i));
        sum += c;
        in++;
        out++;
    }
    return sum & 0x7FFF;
}

void func_005BF760();
void func_005BF7B0();
/* Runs the step byte 0xe of o selects. */
void func_005BF710(u8 *o) {
    switch (*(s8 *)(o + 0xe)) {
    case 0:
        func_005BF760(o);
        break;
    case 1:
        func_005BF7B0(o);
        break;
    }
}

void clear_sixty_four_slot_overlay_callback_pool_and_ui_flags(void);

void func_005BF760(u8 *w) {
    (*(s8 *)(w + 0xE))++;
    clear_sixty_four_slot_overlay_callback_pool_and_ui_flags();
    memset(w + BY_GAME(0x8D0, 0x8F8), 0, 0x20);
    func_005BF800(w);
}

void func_005BFC60(void *, s32);
void spawn_menu_widgets_from_table(s32, s32, void *, s32);

s32 func_005BF880(void *, s8 *);
s32 func_005BF8E0(void *, s8 *);
s32 func_005BF9A0(void *, s8 *);
s32 func_005BF9E0(void *, s8 *);

s32 func_005BF800(u8 *);
void func_005AB5C0(void);

void func_005BF7B0(u8 *w) {
    w[BY_GAME(0x456, 0x45A)] = 1;
    switch (func_005BF800(w)) {
    case 1:
        break;
    case -1:
        break;
    case -2:
        func_005AB5C0();
        break;
    }
}

#ifdef VERSION_F2
s32 func_005BF800(u8 *w) {
    s8 *step = (s8 *)(w + 0x8F8);

    switch (*step) {
    case 0:
        return func_005BF880(w, step);
    case 1:
        return func_005BF8E0(w, step);
    }
    return -1;
}
#else
s32 func_005BF800(u8 *w) {
    s8 *step = (s8 *)(w + 0x8D0);

    switch (*step) {
    case 0:
        return func_005BF880(w, step);
    case 1:
        return func_005BF8E0(w, step);
    case 2:
        return func_005BF9A0(w, step);
    case 3:
        return func_005BF9E0(w, step);
    }
    return -1;
}
#endif

s32 func_005BF880(void *a, s8 *p) {
    p[0]++;
    p[6] = p[4];
    func_005BFC60(a, 0);
    spawn_menu_widgets_from_table(0x1F, 1, p + 6, 4);
    return 1;
}

s32 cursor_nav_byte(s8 *, s32, s32);
s32 input_pressed(s32);
void request_bank_twelve_sound_by_event_second_entry_candidate(s32);

s32 func_005BF8E0(void *w, s8 *step) {
    switch (step[1]) {
    case 0:
        if (cursor_nav_byte(step + 6, 3, 2) == 0) {
            if (input_pressed(0x20) != 0) {
                step[1]++;
                step[2] = 0;
                step[4] = step[6];
                request_bank_twelve_sound_by_event_second_entry_candidate(1);
            } else if (input_pressed(0x10) != 0) {
                request_bank_twelve_sound_by_event_second_entry_candidate(2);
                return -2;
            }
        }
        break;
    case 1:
        step[0]++;
        step[1] = 0;
        break;
    }
    return 1;
}
