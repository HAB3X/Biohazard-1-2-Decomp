// cc: mwcps2-3.0b38-030307 -O3 -str readonly
#include "common.h"
#include "options.h"
#include "task.h"
#include "game.h"
#include "object.h"
#include "message.h"
#include "gamedecl.h"

void route_enabled_session_operation_to_810200_or_811DE0(void);
void route_enabled_session_operation_to_810840_or_812920(void);
void advance_queued_text_lifetimes_fades_and_gameplay_ui_gate_candidate(void);
void sequence_scenario_initial_primary_zero_mode_and_restore_admission_candidate(void);
void load_scenario_stage_resources_then_enter_active_primary_two_candidate(void);
void finish_scenario_primary_five_cleanup_and_request_primary_seven_candidate(void);
void request_scenario_exit_primary_c_when_control_byte_f9_set_candidate(void);
void func_005CE900(void);
s32 func_1AC0A0(void);
void func_1AC0F0(void);
void func_005CEED0(void);
void sequence_eight_phase_scenario_room_destination_resource_transition_candidate_005CF3D0(void);
void func_005CF640(void);
void func_005CEB70(void);
void func_005CFFF0(void);
void func_005D3A00(void);
void func_005D3D80(void);
void f2_func_005CE900(void);

/* Runs one frame of the current scenario state (setup, play, shutdown and so on) between the two session operation hooks. */
void dispatch_scenario_phase(void) {
    route_enabled_session_operation_to_810200_or_811DE0();
    if (func_1AC0A0() == 0) {
        advance_queued_text_lifetimes_fades_and_gameplay_ui_gate_candidate();
        switch (D_0048BF60.state) {
        case 0:
            sequence_scenario_initial_primary_zero_mode_and_restore_admission_candidate();
            break;
        case 1:
            load_scenario_stage_resources_then_enter_active_primary_two_candidate();
            break;
        case 2:
            func_005CEED0();
            break;
        case 3:
            sequence_eight_phase_scenario_room_destination_resource_transition_candidate_005CF3D0();
            break;
        case 4:
            func_005CF640();
            break;
        case 5:
            finish_scenario_primary_five_cleanup_and_request_primary_seven_candidate();
            break;
        case 6:
            request_scenario_exit_primary_c_when_control_byte_f9_set_candidate();
            break;
        case 7:
            func_005CE900();
            break;
        case 8:
            func_005CEB70();
            break;
        case 12:
            func_005CFFF0();
            break;
        case 13:
            func_005D3A00();
            break;
        case 14:
            func_005D3D80();
            break;
        case 15:
            f2_func_005CE900();
            return;
        }
    }
    func_1AC0F0();
    route_enabled_session_operation_to_810840_or_812920();
}
