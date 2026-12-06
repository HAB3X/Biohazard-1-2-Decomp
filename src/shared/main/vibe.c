/* Controller vibration patterns, run by a task (slot 14). */
#include "sce.h"
#include "pad.h"
#include "task.h"
#include "options.h"

typedef struct {
    s16 frames;         /* 0: end */
    s16 pad2;
    u8 *motor;          /* 0x04: small on/off, large strength */
} VibStep;

typedef struct {
    u8 enabled;         /* 0x00: the pad can vibrate */
    u8 playing;         /* 0x01 */
    u8 pad2[0xC - 2];
    s16 timer;          /* 0x0C */
    s16 step;           /* 0x0E */
    VibStep *pattern;   /* 0x10 */
    u8 pad14[0x1C - 0x14];
} Vibration;

extern Vibration D_002F87D0;
extern s32 D_0023BB58;
extern s32 D_0023BB5C;
s32 sceVibSetActParam(s32 socket, s32 n, u8 *mode, s32 len, u8 *data);

extern VibStep *D_00217220[9];  /* the patterns */

void clear_singleton_controller_vibration_state_candidate(void) {
    memset(&D_002F87D0, 0, sizeof(Vibration));
}

void refresh_vibration_connection_and_clear_pattern_when_disconnected_candidate(s32 port) {
    Vibration *v = &D_002F87D0;

    if (ps2slot[port].state != 1) {
        v->enabled = 0;
        v->timer = 0;
        v->step = 0;
        v->pattern = NULL;
        v->playing = 0;
        return;
    }
    v->enabled = 1;
}

void pack_and_submit_two_actuator_vibration_bytes_for_connected_port_candidate(s32 port, u8 *motor) {
    PadPort *pp = &ps2slot[port];
    u8 mode;
    u16 d;

    if (pp->actuators != 0 && pp->state == 1) {
        mode = 3;
        d = (motor[1] << 1) | (motor[0] & 1);
        sceVibSetActParam(pp->socket, 1, &mode, 2, (u8 *)&d);
    }
}

void send_zero_vibration_payload_and_clear_active_pattern_candidate(s32 port) {
    u8 off[2];

    off[0] = 0;
    off[1] = 0;
    pack_and_submit_two_actuator_vibration_bytes_for_connected_port_candidate(port, off);
    D_002F87D0.timer = 0;
    D_002F87D0.step = 0;
    D_002F87D0.pattern = NULL;
    D_002F87D0.playing = 0;
}

#ifdef NON_MATCHING   /* the pointer to the state is set a little earlier in the original */
void advance_vibration_pattern_by_original_clock_step_candidate(s32 port) {
    Vibration *v = &D_002F87D0;

    if (D_002F87D0.enabled != 0 && v->pattern != NULL) {
        v->timer -= (s16)(1 << D_00306590.unkC);
        if (v->timer > 0) {
            return;
        }
        v->timer = v->pattern[v->step].frames;
        if (v->timer != 0) {
            pack_and_submit_two_actuator_vibration_bytes_for_connected_port_candidate(port, v->pattern[v->step].motor);
            v->step++;
            return;
        }
    }
    send_zero_vibration_payload_and_clear_active_pattern_candidate(port);
}
#endif

void func_001B8D00(Task *t) {
    switch (t->step) {
    case 0:
        clear_singleton_controller_vibration_state_candidate();
        D_0023BB5C = 0;
        D_0023BB58 = 0;
        t->step++;
    case 1:
        refresh_vibration_connection_and_clear_pattern_when_disconnected_candidate(0);
        switch (D_002F87D0.playing) {
        case 0:
            break;
        case 1:
            advance_vibration_pattern_by_original_clock_step_candidate(0);
            break;
        }
        break;
    }
}

/* Start vibration pattern n (when vibration is on and the pad has a motor). */
void start_vibration_pattern_if_saved_option_and_connection_allow_candidate(s32 port, s32 n) {
    Vibration *v = &D_002F87D0;

    if (D_00306590.vibration != 0 && v->enabled != 0 && n < 9) {
        v->pattern = D_00217220[n];
        v->step = 0;
        v->timer = 1;
        v->playing = 1;
    }
}

void start_connected_vibration_pattern_without_saved_option_gate_candidate(s32 port, s32 n) {
    Vibration *v = &D_002F87D0;

    if (D_002F87D0.enabled != 0 && n < 9) {
        v->pattern = D_00217220[n];
        v->step = 0;
        v->timer = 1;
        v->playing = 1;
    }
}

void request_port_zero_vibration_pattern_with_saved_option_gate_candidate(s32 n) {
    start_vibration_pattern_if_saved_option_and_connection_allow_candidate(0, n);
}

void stop_port_zero_controller_vibration_candidate(void) {
    send_zero_vibration_payload_and_clear_active_pattern_candidate(0);
}
