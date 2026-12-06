/* NETWK.BIN, File 2: the class question before entering a floor. */
#include "common.h"
#include "mh1/types.h"
#include "netwk_front.h"
#include "netwk_f2.h"

extern u8 D_0062DCEA[], D_0062DCEB[];

s32 input_pressed(s32);
s32 input_pressed_L(void);
s32 input_pressed_R(void);
void request_bank_twelve_sound_by_event_second_entry_candidate(s32);
void request_modal_close_by_id_or_all_marker(s32);
void create_predefined_modal_text_callback(s32);
void create_predefined_modal_and_paired_choice_cursor(s32, void *);
void begin_deferred_disc_or_pfs_resource_root_transition(s32);
s32 service_deferred_resource_root_switch_with_twenty_call_delay_and_result_latch(void);
void net_action_if_link_ready(s32);

/* Asks the question about the floor's class (kind picks the wording) by pad or keyboard, then runs begin_deferred_disc_or_pfs_resource_root_transition and
   shows its result; returns 1 to enter, -1 to give up, 0 while asking. */
s32 func_005441A0(NetF2Work *w, s32 kind) {
    s32 r = 0;

    switch (w->unk11) {
    case 0:
        w->unk43C = 1;
        w->unk43F = 0;
        w->unk11++;
        if (kind != 0) {
            create_predefined_modal_and_paired_choice_cursor(-0x4A, &w->unk43C);
        } else {
            create_predefined_modal_and_paired_choice_cursor(-0x49, &w->unk43C);
        }
        break;
    case 1:
        if (input_pressed(0x40004) != 0 || D_0062DCEA[0] == 0x50 || (D_0062DCEA[0] == 0x2B && (D_0062DCEB[0] & 0x22))) {
            if (w->unk43C != 0) {
                request_bank_twelve_sound_by_event_second_entry_candidate(0);
            }
            w->unk43C = 0;
        } else if (input_pressed(0x80008) != 0 || D_0062DCEA[0] == 0x4F || D_0062DCEA[0] == 0x2B) {
            if (w->unk43C == 0) {
                request_bank_twelve_sound_by_event_second_entry_candidate(0);
            }
            w->unk43C = 1;
        } else if (input_pressed_L() != 0) {
            if (w->unk43C == 0) {
                w->unk11++;
                w->unk43F = 1;
                w->unk16 = 8;
                w->unk45A = 0;
            } else {
                request_modal_close_by_id_or_all_marker(0x4C);
                r = -1;
            }
            request_bank_twelve_sound_by_event_second_entry_candidate(1);
        } else if (input_pressed_R() != 0) {
            r = -1;
            request_bank_twelve_sound_by_event_second_entry_candidate(2);
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 2:
        if (--w->unk16 < 0) {
            w->unk11++;
            w->unk43F = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
            begin_deferred_disc_or_pfs_resource_root_transition(kind);
        }
        break;
    case 3:
        switch (service_deferred_resource_root_switch_with_twenty_call_delay_and_result_latch()) {
        case 1:
            w->unk98E = 0;
            break;
        case 0:
            w->unk98E = 1;
            net_action_if_link_ready(3);
            if (kind != 0) {
                create_predefined_modal_text_callback(-0x4C);
            } else {
                create_predefined_modal_text_callback(-0x4D);
            }
            w->unk11++;
            w->unk16 = 0x5A;
            break;
        case -1:
            w->unk11 = 5;
            net_action_if_link_ready(3);
            create_predefined_modal_text_callback(-0x53);
            w->unk16 = 0x1E;
            break;
        }
        break;
    case 4:
        if (--w->unk16 < 0) {
            r = 1;
            request_modal_close_by_id_or_all_marker(0x4C);
            w->unk45A = r;
        }
        break;
    case 5:
        if (--w->unk16 < 0) {
            w->unk11++;
            w->unk16 = 0x5A;
        }
        break;
    case 6:
        w->unk16--;
        if (input_pressed(0x30) != 0 || w->unk16 < 0) {
            r = -1;
            request_modal_close_by_id_or_all_marker(0x4C);
            w->unk45A = 1;
        }
        break;
    }
    return r;
}
