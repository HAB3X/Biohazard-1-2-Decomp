// cc: mwcps2-3.0b38-030307 -O3 -str readonly
#include "common.h"
#include "options.h"
#include "task.h"
#include "game.h"
#include "object.h"
#include "message.h"
#include "gamedecl.h"

extern s8 D_0023BE28, D_0023BE29, D_0023BE30, D_0023BE31;
extern u8 D_0047F4D0[0xA340];
extern u8 D_003F3090[0xCC10];
extern u8 D_0042A2C0[0x3FC50];
extern u8 D_00469F10[0x6180];
extern u8 D_00389750[0xA048];
extern u8 D_0039A3D0[0x15A70];
extern u8 D_004BDA30[0x60];
extern u8 D_004BD990[0xA0];
extern u8 D_00470090[0x7550];
extern u8 D_003BB520[0x2090];
extern u8 D_003B9490[0x2090];
extern u8 D_0070E4D0[0x14];
void clear_all_eight_primary_actor_slots_8700_bytes_candidate(void);
void func_00651040(void);
void func_00551DB0(void);
void func_005A9740(void);
void func_00590B60(void);
void reset_model_slot_bindings_styles_and_sixteen_interaction_records_candidate(void);
void func_006AC300(void);
void func_006200C0(void);
void func_00543580(void);
void cleanup_callback_banks_by_session_state_and_run_saved_phase_callbacks_candidate(void);
void clear_four_large_callback_records(void);
void func_0067ED70(void);
void func_00543D00(void);
void func_0067B520(void);
void func_006631B0(void);
void clear_single_room_navigation_banks(void);
void clear_sixty_four_auxiliary_actor_persistent_descriptors(void);
void func_00651E10(s32 a);
void clear_cutscene_transition_tables_and_counts_candidate(void);
void clear_all_four_room_sound_work_records_candidate(void);

/* Clears the game's data and every subsystem. */
void func_005BA390(void) {
    D_0023BE31 = 0;
    D_0023BE30 = 0;
    D_0023BE29 = 0;
    D_0023BE28 = 0;
    memset(D_0047F4D0, 0, sizeof(D_0047F4D0));
    memset(D_003F3090, 0, sizeof(D_003F3090));
    memset(D_0042A2C0, 0, sizeof(D_0042A2C0));
    memset(D_00469F10, 0, sizeof(D_00469F10));
    memset(D_00389750, 0, sizeof(D_00389750));
    memset(D_0039A3D0, 0, sizeof(D_0039A3D0));
    memset(D_004BDA30, 0, sizeof(D_004BDA30));
    memset(D_004BD990, 0, sizeof(D_004BD990));
    memset(D_00470090, 0, sizeof(D_00470090));
    memset(D_003BB520, 0, sizeof(D_003BB520));
    memset(D_003B9490, 0, sizeof(D_003B9490));
    clear_all_eight_primary_actor_slots_8700_bytes_candidate();
    func_00651040();
    func_00687E90();
    func_00560880();
    func_00551DB0();
    func_005A9740();
    func_00590B60();
    reset_model_slot_bindings_styles_and_sixteen_interaction_records_candidate();
    func_006AC300();
    func_006200C0();
    func_00543580();
    cleanup_callback_banks_by_session_state_and_run_saved_phase_callbacks_candidate();
    clear_four_large_callback_records();
    func_0067ED70();
    reset_runtime_route_point_records_and_count_candidate();
    func_00543D00();
    func_0067B520();
    func_006631B0();
    if (is_idle() == 1) {
        clear_single_room_navigation_banks();
    }
    clear_sixty_four_auxiliary_actor_persistent_descriptors();
    func_00651E10(0xFF);
    memset(D_0070E4D0, 0xFF, sizeof(D_0070E4D0));
    clear_cutscene_transition_tables_and_counts_candidate();
    clear_all_four_room_sound_work_records_candidate();
    D_0048BF60.bgm[2] = -1;
    D_0048BF60.bgm[1] = -1;
    D_0048BF60.bgm[0] = -1;
}
