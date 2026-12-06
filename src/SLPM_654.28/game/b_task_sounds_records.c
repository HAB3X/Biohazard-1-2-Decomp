/* GAME.BIN (File 1 only): tasks that request a sound and delete themselves, and an actor record flag initialiser. */

#include "common.h"
#include "thing.h"

typedef struct {
    f32 v[3];
} Pos3;

extern Pos3 D_006FD788;
extern u32 D_0048AD90[];

void request_bank_one_sound_with_optional_position_candidate(f32 *pos, s32 id);
void request_bank_one_sound_with_optional_position_and_zero_owner_candidate(f32 *pos, s32 id);
void func_005436F0(void *task);

void task_request_fixed_position_bank_one_sound_eight_then_delete_candidate(void *task) {
    Pos3 p = D_006FD788;

    request_bank_one_sound_with_optional_position_candidate(p.v, 8);
    func_005436F0(task);
}

void task_wait_flag100000_then_call_sound_adapter_and_delete_candidate(void *task) {
    if (D_0048AD90[0] & 0x100000) {
        request_bank_one_sound_with_optional_position_and_zero_owner_candidate(NULL, 0x20);
        func_005436F0(task);
    }
}
