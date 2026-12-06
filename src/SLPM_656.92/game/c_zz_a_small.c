#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"

extern u8 D_0048C01D[];
extern u8 D_0048C00E[];
extern u8 D_0048C00C[];
extern u8 D_0048C00D[];
void func_006AB4E0(s32 a);
extern u8 D_0048BF89[];
extern u8 D_0048BF8B[];
void route_session_operation_to_overlay_entry_810AC0_or_812B80(void);
void set_scenario_primary_and_clear_three_subphases_and_timer_candidate(s8 state);
void clear_control_gates_and_tail_cleanup_candidate(void);
void request_scenario_exit_primary_c_when_control_byte_f9_set_candidate(void);

void clear_control_gates_and_tail_cleanup_candidate(void) {
    D_0048C01D[0] = 0;
    D_0048C00E[0] = 0;
    D_0048C00C[0] = 0;
    D_0048C00D[0] = 0;
    func_006AB4E0(0);
}

void request_scenario_exit_primary_c_when_control_byte_f9_set_candidate(void) {
    if ((s8)D_0048BF89[0] != 0) {
        D_0048BF8B[0] = 1;
        route_session_operation_to_overlay_entry_810AC0_or_812B80();
        set_scenario_primary_and_clear_three_subphases_and_timer_candidate(0xC);
    }
}
