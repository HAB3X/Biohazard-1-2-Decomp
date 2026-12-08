/* File 2's own small functions (no File 1 twin): empty ones, ones returning a constant, ones that only
   pass their arguments on to another function, and global getters and setters. */

#include "common.h"
#include "gamedecl.h"

extern s32 D_0076A6E0[];

s32 restore_channel_level_and_unpause();
s32 stop_stream_channel_after_backend_noop();
s32 finish_actor_interaction_and_clear_room_flags_candidate();
s32 collect_unowned_flagged_item_positions();
s32 Job_Clear();
s32 func_0059D490();
s32 func_005A7D80();
s32 set_actor_60f710_primary_one_secondary_three_and_reseed_candidate();
s32 func_005E6790();
s32 poll_actor_command_transition_and_route_primary_state_candidate();
s32 tick_actor_saved_transform_restore_sequence_candidate();
s32 func_00600A70();
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate();
s32 func_00620530();
void advance_face_motion_weights_and_apply_node_matrices_candidate();
void func_006EF170();
s32 func_0054D870(void);
s32 func_0054D880(void);
s32 func_00554C10(void);
s32 func_0055BA30(void);
s32 func_0055BA40(void);
s32 func_0055BA50(void);
s32 func_0055BA60(void);
s32 func_0055BB50(void);
s32 func_0055BCA0(void);
s32 func_0055BCB0(void);
s32 func_0055BED0(void);
s32 func_0055BEE0(void);
s32 func_0055BEF0(void);
s32 func_00563710(s32 arg0);
s32 func_00567830(void);
s32 func_00568030(void);
void func_00576B10(void);
s32 func_005870D0(void);
s32 func_005870E0(void);
s32 func_005871D0(void);
s32 func_0058E210(s32 arg0);
s32 func_0058E220(s32 arg0);
s32 func_005905F0(s32 arg0);
void func_0059BBC0(void);
s32 func_0059F680(s32 arg0);
s32 func_005A90B0(s32 arg0);
s32 func_005C0800(void);
s32 func_005C0810(void);
void func_005C25E0(void);
void func_005C5670(void);
s32 func_005C6CD0(void);
s32 func_005CDB80(void);
void func_005CE9A0(void);
s32 func_005E6890(s32 arg0);
s32 func_005ED630(s32 arg0);
void func_005EF360(void);
void func_005F18F0(void);
void func_005FBE90(void);
void func_005FBEA0(void);
void func_005FBEB0(void);
s32 func_00601D60(void);
s32 func_00601D70(void);
s32 func_00601E60(void);
s32 func_00601E70(void);
s32 func_00601E80(void);
s32 func_00601E90(void);
s32 func_00601EA0(void);
s32 func_00602590(void);
s32 func_006025A0(void);
s32 func_006025B0(void);
s32 func_00602600(void);
s32 func_006028B0(void);
s32 func_00602910(void);
s32 func_00602970(void);
s32 func_00602980(void);
s32 func_00602990(void);
s32 func_00602AC0(void);
s32 func_00604230(void);
s32 func_00604240(void);
s32 func_00604B80(void);
void func_00612140(void);
s32 func_00620110(void);
void func_00640860(void);
void func_006448A0(void);
void func_00652CA0(void);
void func_00652D20(void);
s32 func_0066B480(void);
s32 func_0066C200(void);
void func_00675C80(void);
void func_00675C90(void);
void func_006762D0(void);
void func_006762E0(void);
void func_00677170(void);
void func_00677180(void);
void func_0067FE80(void);
void func_0067FE90(void);
void func_00693D30(void);
s32 func_0069F620(void);
s32 func_006A09C0(s32 arg0);
s32 func_006A09D0(s32 arg0);
s32 func_006A09E0(s32 arg0);
void func_006A0A00(void);
s32 func_006A3F90(void);
s32 func_006A4650(s32 arg0);
s32 func_006A4660(s32 arg0);
s32 func_006A4670(s32 arg0);
void func_006A4690(void);
s32 func_006A4BA0(s32 arg0);
s32 func_006A4BB0(s32 arg0);
s32 func_006A4BC0(s32 arg0);
void func_006A4BE0(void);
s32 func_006A5610(s32 arg0);
s32 func_006A5620(s32 arg0);
s32 func_006A5630(s32 arg0);
void func_006A5650(void);
s32 func_006B37F0(void);
s32 func_006B4560(s32 arg0);
s32 func_006B4570(s32 arg0);
s32 func_006B4580(s32 arg0);
void func_006B45A0(void);
s32 func_006BA8B0(void);
void func_006C9480(void);
s32 func_006C9810(s32 arg0);
s32 func_006CA690(s32 arg0);
s32 func_006CA6A0(s32 arg0);
s32 func_006CA6B0(s32 arg0);
void func_006CA6D0(void);
s32 func_006D4BB0(void);
void func_006D6CB0(void);
s32 func_006DE5A0(void);
s32 func_006DEF60(void);
s32 func_006E6F10(s32 arg0);
void func_006EFC10(s32 arg0, s32 arg1);
s32 func_006F0460(void);
void func_006F0470(void);
s32 func_006F8340(s32 arg0);
s32 func_006F8350(s32 arg0);
void func_006F8370(void);
s32 func_00701F00(void);
s32 func_007036F0(s32 arg0);
s32 func_00703700(s32 arg0);
s32 func_00703710(s32 arg0);
s32 func_00708350(void);
s32 func_007120D0(s32 arg0);
s32 func_00712780(s32 arg0);
s32 func_00712FB0(s32 arg0);
s32 func_00712FC0(s32 arg0);
void func_00712FE0(void);
s32 func_00713CB0(s32 arg0);
s32 func_00713CD0(s32 arg0);
void func_00713CF0(void);
void func_007147F0(void);

/* Calls finish_actor_interaction_and_clear_room_flags_candidate with its arguments and returns the result. */
s32 func_005438E0(s32 arg0) {
    return finish_actor_interaction_and_clear_room_flags_candidate(arg0);
}

/* Returns 0. */
s32 func_0054D870(void) {
    return 0;
}

/* Returns 0. */
s32 func_0054D880(void) {
    return 0;
}

/* Returns 0. */
s32 func_00554C10(void) {
    return 0;
}

/* Returns 0. */
s32 func_0055BA30(void) {
    return 0;
}

/* Returns 0. */
s32 func_0055BA40(void) {
    return 0;
}

/* Returns 0. */
s32 func_0055BA50(void) {
    return 0;
}

/* Returns 0. */
s32 func_0055BA60(void) {
    return 0;
}

/* Returns 0. */
s32 func_0055BB50(void) {
    return 0;
}

/* Returns 0. */
s32 func_0055BCA0(void) {
    return 0;
}

/* Returns 0. */
s32 func_0055BCB0(void) {
    return 0;
}

/* Returns 0. */
s32 func_0055BED0(void) {
    return 0;
}

/* Returns 0. */
s32 func_0055BEE0(void) {
    return 0;
}

/* Returns 0. */
s32 func_0055BEF0(void) {
    return 0;
}

/* Calls func_00620530 with its arguments and returns the result. */
s32 func_00563710(s32 arg0) {
    return func_00620530(arg0);
}

/* Empty function. */
void func_00566D90(void) {
}

/* Returns 0. */
s32 func_00567830(void) {
    return 0;
}

/* Returns 0. */
s32 func_00568030(void) {
    return 0;
}

/* Empty function. */
void func_00576B10(void) {
}

/* Returns 1. */
s32 func_005870D0(void) {
    return 1;
}

/* Returns 1. */
s32 func_005870E0(void) {
    return 1;
}

/* Returns 1. */
s32 func_005871D0(void) {
    return 1;
}

/* Calls Job_Clear with its arguments and returns the result. */
s32 func_0058E210(s32 arg0) {
    return Job_Clear(arg0);
}

/* Calls Job_Clear with its arguments and returns the result. */
s32 func_0058E220(s32 arg0) {
    return Job_Clear(arg0);
}

/* Calls Job_Clear with its arguments and returns the result. */
s32 func_005905F0(s32 arg0) {
    return Job_Clear(arg0);
}

/* Empty function. */
void func_0059BBC0(void) {
}

/* Calls func_0059D490 with its arguments and returns the result. */
s32 func_0059F680(s32 arg0) {
    return func_0059D490(arg0);
}

/* Calls func_005A7D80 with its arguments and returns the result. */
s32 func_005A90B0(s32 arg0) {
    return func_005A7D80(arg0);
}

/* Calls restore_channel_level_and_unpause with channel 0 and returns the result. */
s32 func_005C0800(void) {
    return restore_channel_level_and_unpause(0);
}

/* Calls stop_stream_channel_after_backend_noop with channel 0 and returns the result. */
s32 func_005C0810(void) {
    return stop_stream_channel_after_backend_noop(0);
}

/* Empty function. */
void func_005C25E0(void) {
}

/* Empty function. */
void func_005C5670(void) {
}

/* Returns 1. */
s32 func_005C6CD0(void) {
    return 1;
}

/* Returns 0. */
s32 func_005CDB80(void) {
    return 0;
}

/* Empty function. */
void func_005CE9A0(void) {
}

/* Calls func_005E6790 with its arguments and returns the result. */
s32 func_005E6890(s32 arg0) {
    return func_005E6790(arg0);
}

/* Calls set_actor_60f710_primary_one_secondary_three_and_reseed_candidate with its arguments and returns the
   result. */
s32 func_005ED630(s32 arg0) {
    return set_actor_60f710_primary_one_secondary_three_and_reseed_candidate(arg0);
}

/* Empty function. */
void func_005EF360(void) {
}

/* Empty function. */
void func_005F18F0(void) {
}

/* Empty function. */
void func_005FBE90(void) {
}

/* Empty function. */
void func_005FBEA0(void) {
}

/* Empty function. */
void func_005FBEB0(void) {
}

/* Returns 0. */
s32 func_00601D60(void) {
    return 0;
}

/* Returns 0. */
s32 func_00601D70(void) {
    return 0;
}

/* Returns 0. */
s32 func_00601E60(void) {
    return 0;
}

/* Returns 0. */
s32 func_00601E70(void) {
    return 0;
}

/* Returns 0. */
s32 func_00601E80(void) {
    return 0;
}

/* Returns 0. */
s32 func_00601E90(void) {
    return 0;
}

/* Returns 0. */
s32 func_00601EA0(void) {
    return 0;
}

/* Returns 0. */
s32 func_00602590(void) {
    return 0;
}

/* Returns 0. */
s32 func_006025A0(void) {
    return 0;
}

/* Returns 0. */
s32 func_006025B0(void) {
    return 0;
}

/* Returns 0. */
s32 func_00602600(void) {
    return 0;
}

/* Returns 0. */
s32 func_006028B0(void) {
    return 0;
}

/* Returns 0. */
s32 func_00602910(void) {
    return 0;
}

/* Returns 0. */
s32 func_00602970(void) {
    return 0;
}

/* Returns 0. */
s32 func_00602980(void) {
    return 0;
}

/* Returns 0. */
s32 func_00602990(void) {
    return 0;
}

/* Returns 0. */
s32 func_00602AC0(void) {
    return 0;
}

/* Returns 0. */
s32 func_00604230(void) {
    return 0;
}

/* Returns 0. */
s32 func_00604240(void) {
    return 0;
}

/* Returns 0. */
s32 func_00604B80(void) {
    return 0;
}

/* Empty function. */
void func_00612140(void) {
}

/* Returns 0. */
s32 func_00620110(void) {
    return 0;
}

/* Empty function. */
void func_00640860(void) {
}

/* Empty function. */
void func_006448A0(void) {
}

/* Empty function. */
void func_00652CA0(void) {
}

/* Calls advance_face_motion_weights_and_apply_node_matrices_candidate. */
void func_00652D20(void) {
    advance_face_motion_weights_and_apply_node_matrices_candidate();
}

/* Returns 0. */
s32 func_0066B480(void) {
    return 0;
}

/* Returns 0. */
s32 func_0066C200(void) {
    return 0;
}

/* Empty function. */
void func_00675C80(void) {
}

/* Empty function. */
void func_00675C90(void) {
}

/* Empty function. */
void func_006762D0(void) {
}

/* Empty function. */
void func_006762E0(void) {
}

/* Empty function. */
void func_00677170(void) {
}

/* Empty function. */
void func_00677180(void) {
}

/* Empty function. */
void func_0067FE80(void) {
}

/* Empty function. */
void func_0067FE90(void) {
}

/* Empty function. */
void func_00693D30(void) {
}

/* Calls test_actor_room_owner_authority_when_session_submode_requires_it_candidate and returns its result. */
s32 func_0069F620(void) {
    return test_actor_room_owner_authority_when_session_submode_requires_it_candidate();
}

/* Calls tick_actor_saved_transform_restore_sequence_candidate with its arguments and returns the result. */
s32 func_006A09C0(s32 arg0) {
    return tick_actor_saved_transform_restore_sequence_candidate(arg0);
}

/* Calls func_00600A70 with its arguments and returns the result. */
s32 func_006A09D0(s32 arg0) {
    return func_00600A70(arg0);
}

/* Calls poll_actor_command_transition_and_route_primary_state_candidate with its arguments and returns the result. */
s32 func_006A09E0(s32 arg0) {
    return poll_actor_command_transition_and_route_primary_state_candidate(arg0);
}

/* Empty function. */
void func_006A0A00(void) {
}

/* Returns 0. */
s32 func_006A3F90(void) {
    return 0;
}

/* Calls tick_actor_saved_transform_restore_sequence_candidate with its arguments and returns the result. */
s32 func_006A4650(s32 arg0) {
    return tick_actor_saved_transform_restore_sequence_candidate(arg0);
}

/* Calls func_00600A70 with its arguments and returns the result. */
s32 func_006A4660(s32 arg0) {
    return func_00600A70(arg0);
}

/* Calls poll_actor_command_transition_and_route_primary_state_candidate with its arguments and returns the result. */
s32 func_006A4670(s32 arg0) {
    return poll_actor_command_transition_and_route_primary_state_candidate(arg0);
}

/* Empty function. */
void func_006A4690(void) {
}

/* Calls tick_actor_saved_transform_restore_sequence_candidate with its arguments and returns the result. */
s32 func_006A4BA0(s32 arg0) {
    return tick_actor_saved_transform_restore_sequence_candidate(arg0);
}

/* Calls func_00600A70 with its arguments and returns the result. */
s32 func_006A4BB0(s32 arg0) {
    return func_00600A70(arg0);
}

/* Calls poll_actor_command_transition_and_route_primary_state_candidate with its arguments and returns the result. */
s32 func_006A4BC0(s32 arg0) {
    return poll_actor_command_transition_and_route_primary_state_candidate(arg0);
}

/* Empty function. */
void func_006A4BE0(void) {
}

/* Calls tick_actor_saved_transform_restore_sequence_candidate with its arguments and returns the result. */
s32 func_006A5610(s32 arg0) {
    return tick_actor_saved_transform_restore_sequence_candidate(arg0);
}

/* Calls func_00600A70 with its arguments and returns the result. */
s32 func_006A5620(s32 arg0) {
    return func_00600A70(arg0);
}

/* Calls poll_actor_command_transition_and_route_primary_state_candidate with its arguments and returns the result. */
s32 func_006A5630(s32 arg0) {
    return poll_actor_command_transition_and_route_primary_state_candidate(arg0);
}

/* Empty function. */
void func_006A5650(void) {
}

/* Calls test_actor_room_owner_authority_when_session_submode_requires_it_candidate and returns its result. */
s32 func_006B37F0(void) {
    return test_actor_room_owner_authority_when_session_submode_requires_it_candidate();
}

/* Calls tick_actor_saved_transform_restore_sequence_candidate with its arguments and returns the result. */
s32 func_006B4560(s32 arg0) {
    return tick_actor_saved_transform_restore_sequence_candidate(arg0);
}

/* Calls func_00600A70 with its arguments and returns the result. */
s32 func_006B4570(s32 arg0) {
    return func_00600A70(arg0);
}

/* Calls poll_actor_command_transition_and_route_primary_state_candidate with its arguments and returns the result. */
s32 func_006B4580(s32 arg0) {
    return poll_actor_command_transition_and_route_primary_state_candidate(arg0);
}

/* Empty function. */
void func_006B45A0(void) {
}

/* Returns the first word of a global table. */
s32 func_006BA8B0(void) {
    return D_0076A6E0[0];
}

/* Empty function. */
void func_006C9480(void) {
}

/* Calls collect_unowned_flagged_item_positions with its arguments and returns the result. */
s32 func_006C9810(s32 arg0) {
    return collect_unowned_flagged_item_positions(arg0);
}

/* Calls tick_actor_saved_transform_restore_sequence_candidate with its arguments and returns the result. */
s32 func_006CA690(s32 arg0) {
    return tick_actor_saved_transform_restore_sequence_candidate(arg0);
}

/* Calls func_00600A70 with its arguments and returns the result. */
s32 func_006CA6A0(s32 arg0) {
    return func_00600A70(arg0);
}

/* Calls poll_actor_command_transition_and_route_primary_state_candidate with its arguments and returns the result. */
s32 func_006CA6B0(s32 arg0) {
    return poll_actor_command_transition_and_route_primary_state_candidate(arg0);
}

/* Empty function. */
void func_006CA6D0(void) {
}

/* Calls test_actor_room_owner_authority_when_session_submode_requires_it_candidate and returns its result. */
s32 func_006D4BB0(void) {
    return test_actor_room_owner_authority_when_session_submode_requires_it_candidate();
}

/* Empty function. */
void func_006D6CB0(void) {
}

/* Calls test_actor_room_owner_authority_when_session_submode_requires_it_candidate and returns its result. */
s32 func_006DE5A0(void) {
    return test_actor_room_owner_authority_when_session_submode_requires_it_candidate();
}

/* Returns 0. */
s32 func_006DEF60(void) {
    return 0;
}

/* Calls Job_Clear with its arguments and returns the result. */
s32 func_006E6F10(s32 arg0) {
    return Job_Clear(arg0);
}

/* Calls func_006EF170 with its arguments. */
void func_006EFC10(s32 arg0, s32 arg1) {
    func_006EF170(arg0, arg1);
}

/* Returns 0. */
s32 func_006F0460(void) {
    return 0;
}

/* Empty function. */
void func_006F0470(void) {
}

/* Calls func_00600A70 with its arguments and returns the result. */
s32 func_006F8340(s32 arg0) {
    return func_00600A70(arg0);
}

/* Calls poll_actor_command_transition_and_route_primary_state_candidate with its arguments and returns the result. */
s32 func_006F8350(s32 arg0) {
    return poll_actor_command_transition_and_route_primary_state_candidate(arg0);
}

/* Empty function. */
void func_006F8370(void) {
}

/* Calls test_actor_room_owner_authority_when_session_submode_requires_it_candidate and returns its result. */
s32 func_00701F00(void) {
    return test_actor_room_owner_authority_when_session_submode_requires_it_candidate();
}

/* Calls tick_actor_saved_transform_restore_sequence_candidate with its arguments and returns the result. */
s32 func_007036F0(s32 arg0) {
    return tick_actor_saved_transform_restore_sequence_candidate(arg0);
}

/* Calls func_00600A70 with its arguments and returns the result. */
s32 func_00703700(s32 arg0) {
    return func_00600A70(arg0);
}

/* Calls poll_actor_command_transition_and_route_primary_state_candidate with its arguments and returns the result. */
s32 func_00703710(s32 arg0) {
    return poll_actor_command_transition_and_route_primary_state_candidate(arg0);
}

/* Calls test_actor_room_owner_authority_when_session_submode_requires_it_candidate and returns its result. */
s32 func_00708350(void) {
    return test_actor_room_owner_authority_when_session_submode_requires_it_candidate();
}

/* Calls Job_Clear with its arguments and returns the result. */
s32 func_007120D0(s32 arg0) {
    return Job_Clear(arg0);
}

/* Calls Job_Clear with its arguments and returns the result. */
s32 func_00712780(s32 arg0) {
    return Job_Clear(arg0);
}

/* Calls func_00600A70 with its arguments and returns the result. */
s32 func_00712FB0(s32 arg0) {
    return func_00600A70(arg0);
}

/* Calls poll_actor_command_transition_and_route_primary_state_candidate with its arguments and returns the result. */
s32 func_00712FC0(s32 arg0) {
    return poll_actor_command_transition_and_route_primary_state_candidate(arg0);
}

/* Empty function. */
void func_00712FE0(void) {
}

/* Calls tick_actor_saved_transform_restore_sequence_candidate with its arguments and returns the result. */
s32 func_00713CB0(s32 arg0) {
    return tick_actor_saved_transform_restore_sequence_candidate(arg0);
}

/* Calls poll_actor_command_transition_and_route_primary_state_candidate with its arguments and returns the result. */
s32 func_00713CD0(s32 arg0) {
    return poll_actor_command_transition_and_route_primary_state_candidate(arg0);
}

/* Empty function. */
void func_00713CF0(void) {
}

/* Empty function. */
void func_007147F0(void) {
}
