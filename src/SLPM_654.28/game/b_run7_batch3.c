/* GAME.BIN (File 1 only) */

#include "common.h"
#include "ver.h"
#include "thing.h"

extern f32 Char_GetDistance(void *o, void *p);
void func_005F3C90(Thing *n);
void pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(void *o, u8 kind);
void advance_class64_script_phase_and_clear_local_subphase_state_candidate(Thing *n);
void publish_selected_notification_ID_duration_and_active_record_candidate(u8 n, u16 v);
void advance_demo_room_script_phase_and_clear_local_subphase_state_candidate(Thing *n);
s32 query_named_sound_bank_request_absent_pending_or_installed_candidate(s32 id);

typedef struct {
    u8 pad[0xFB7];
    u8 mode;
    s8 sub;
    u8 padFB9[0xFCC - 0xFB9];
    s8 fcc;
    s8 fcd;
    u8 padFCE[0xFD2 - 0xFCE];
    u8 phase;
    u8 padFD3[0x1024 - 0xFD3];
    Thing *other;
} PhaseView;

void select_motion_nine_and_advance_class64_phase_near_target_candidate(Thing *t) {
    PhaseView *pv = (PhaseView *)t;
    u8 phase;
    Thing *p;

    phase = pv->phase;
    switch (phase) {
    case 0:
        if (pv->mode != 9) {
            t->act[0] = 2;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            pv->sub = 0;
        }
        t->visible = 1;
        pv->mode = 9;
        pv->fcd = 8;
        pv->phase = pv->phase + 1;
    case 1:
        func_005F3C90(t);
        p = pv->other;
        if (p != NULL && !(300.0f <= Char_GetDistance(t, &p->pos[0]))) {
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(t, 1);
            advance_class64_script_phase_and_clear_local_subphase_state_candidate(t);
        }
        break;
    }
}

void start_motion_six_then_wait_fcc_and_bank_status_before_phase_advance_candidate(Thing *t) {
    PhaseView *pv = (PhaseView *)t;
    u8 phase;

    phase = pv->phase;
    switch (phase) {
    case 0:
        if (!(FIELD(t, s32, 0xBA0) & 0x80000)) {
            if (pv->mode != 6) {
                t->act[0] = 0;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                pv->sub = 0;
            }
            pv->mode = 6;
            t->visible = 1;
        }
        pv->phase = pv->phase + 1;
        pv->fcc = 1;
        t->visible = 1;
        publish_selected_notification_ID_duration_and_active_record_candidate(7, 0xFFFF);
    case 1:
        if (pv->fcc == 0 && query_named_sound_bank_request_absent_pending_or_installed_candidate(0xC) >= 0) {
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(t, 1);
            advance_demo_room_script_phase_and_clear_local_subphase_state_candidate(t);
        }
        break;
    }
}
