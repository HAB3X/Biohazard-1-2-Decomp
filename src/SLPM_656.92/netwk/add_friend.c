/* NETWK.BIN, File 2: adding a friend by name and ID from the message screen. */
#include "common.h"
#include "mh1/types.h"
#include "netwk_front.h"
#include "netwk_f2.h"

extern char tmp_friend_data[];

s32 find_first_fixed_width_name_in_bounded_56_byte_rows(void *, s32, char *);
int strncmp(const char *, const char *, unsigned int);
void create_predefined_modal_text_callback(s32);
void create_predefined_modal_and_paired_choice_cursor(s32, void *);
void func_00543610(u8 *, s32, s32);
s32 input_pressed_L(void);
s32 input_pressed_R(void);
void request_bank_twelve_sound_by_event_second_entry_candidate(s32);
void request_modal_close_by_id_or_all_marker(s32);
s32 func_005AB210(void *, char *, char *);
void func_00542E30(void);
s32 func_00595450(void);
void func_00542E70(void);
void func_00542E50(void);
void func_005CBA20(void *);

/* Adds the sender of the message line being edited to the friend list: already there under the same name says so,
   else a yes/no question, the insert (func_005AB210), the save (func_00595450) and the new friend marks. */
s32 room_join_by_name_sm(NetF2Work *w, NetF2Dialog *d) {
    s32 i;
    s32 r;

    switch (d->step) {
    case 0:
        d->step++;
        i = find_first_fixed_width_name_in_bounded_56_byte_rows(tmp_friend_data, 0x32, w->edit.text + 1);
        if (i != -1 && strncmp(((NetF2Friend *)tmp_friend_data)[i].name, w->edit.text + 9, 0x10) == 0) {
            d->step = 9;
            d->timer = 0x88;
            create_predefined_modal_text_callback(5);
        }
        break;
    case 1:
        d->step++;
        w->unk43C = 1;
        d->timer = 0x10;
        create_predefined_modal_and_paired_choice_cursor(0x20, &w->unk43C);
        break;
    case 2:
        d->timer--;
        if (d->timer == 0) {
            d->step++;
        }
        break;
    case 3:
        func_00543610((u8 *)&w->unk43C, 1, 3);
        if (input_pressed_L() != 0) {
            d->step++;
            w->unk43F = 1;
            d->timer = 8;
            request_bank_twelve_sound_by_event_second_entry_candidate(1);
        } else if (input_pressed_R() != 0) {
            d->state = 2;
            d->step = 0;
            request_bank_twelve_sound_by_event_second_entry_candidate(2);
            request_modal_close_by_id_or_all_marker(0x20);
        }
        break;
    case 4:
        d->timer--;
        if (d->timer < 0) {
            request_modal_close_by_id_or_all_marker(0x20);
            if (w->unk43C == 0) {
                d->step++;
                d->timer = 0x10;
            } else {
                d->state = 2;
                d->step = 0;
            }
        }
        break;
    case 5:
        if (--d->timer <= 0) {
            d->step++;
            if (func_005AB210(tmp_friend_data, w->edit.text + 1, w->edit.text + 9) == -1) {
                d->step = 9;
                d->timer = 0x88;
                create_predefined_modal_text_callback(0x16);
            }
        }
        break;
    case 6:
        d->step++;
        d->sub = 0;
        func_00542E30();
        break;
    case 7:
        switch (d->sub) {
        case 0:
            r = func_00595450();
            if (r != 0) {
                if (r < 0) {
                    func_00542E70();
                    d->sub = 1;
                } else {
                    func_00542E50();
                    d->sub = 2;
                }
            }
            break;
        case 1:
            d->step = 8;
            d->sub = 0;
            w->unk45A = 1;
            func_005CBA20(tmp_friend_data);
            break;
        case 2:
            d->state = 2;
            d->step = 0;
            d->sub = 0;
            w->unk45A = 1;
            func_005CBA20(tmp_friend_data);
            break;
        }
        break;
    case 8:
        d->step++;
        d->timer = 0x88;
        create_predefined_modal_text_callback(0x15);
        break;
    case 9:
        if (--d->timer <= 0) {
            d->step++;
            d->sub = 0;
            d->timer = 0x10;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 10:
        if (--d->timer <= 0) {
            d->state = 2;
            d->step = 0;
            d->sub = 0;
            w->unk45A = 1;
        }
        break;
    }
    return -1;
}
