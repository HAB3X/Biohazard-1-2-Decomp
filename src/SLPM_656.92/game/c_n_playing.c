#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "gamedecl.h"

void advance_three_phase_control_gate_and_session_notification_candidate(void);
void configure_stream_channel_level_ramp_candidate(s32 stream, s32 a, s32 frames);
s32 is_session_submode_1_or_2(void);
void func_001AF000(s32 cmd, u8 *data, s32 a, s32 size);

void advance_three_phase_control_gate_and_session_notification_candidate(void) {
    u8 msg[6];
    u8 *g;

    if (D_0023BB98 != 0) {
        return;
    }
    g = (u8 *)&D_0048BF60;
    switch (FIELD(&D_0048BF60, s8, 0xAA)) {
    case 0:
        if (FIELD(g, s8, 0xA7) == 0) {
            break;
        }
        FIELD(g, s8, 0xAA)++;
    case 1:
        func_001BA7A0(5);
        configure_stream_channel_level_ramp_candidate(0, 0, 0xA);
        configure_stream_channel_level_ramp_candidate(0, 0, 0xA);
        FIELD(g, s8, 0xAA)++;
        FIELD(g, s8, 0xAB) = 0x50;
        break;
    case 2:
        if (--FIELD(g, s8, 0xAB) <= 0) {
            D_0048BF60.unkA6 = 1;
            if (is_session_submode_1_or_2() == 1) {
                msg[0] = 4;
                msg[1] = 6;
                msg[2] = 0;
                msg[3] = 0;
                msg[5] = 0;
                msg[4] = D_0048BF60.unk1D;
                func_001AF000(6, msg, 0, 4);
                return;
            }
            D_0048BF60.unkB6 |= 1 << D_0048BF60.unk1D;
        }
        break;
    }
}
