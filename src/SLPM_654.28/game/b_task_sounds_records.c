/* GAME.BIN (File 1 only): tasks that request a sound and delete themselves, and an actor record flag initialiser. */

#include "common.h"
#include "thing.h"

typedef struct {
    f32 v[3];
} Pos3;

extern Pos3 D_006FD788;
extern u32 D_0048AD90[];

void request_bank1_sound_at_pos(f32 *pos, s32 id);
void request_bank1_sound_no_owner(f32 *pos, s32 id);
void func_005436F0(void *task);

/* Task step: plays sound 8 of bank 1 at a fixed position and ends the task. */
void task_request_fixed_position_bank_one(void *task) {
    Pos3 p = D_006FD788;

    request_bank1_sound_at_pos(p.v, 8);
    func_005436F0(task);
}

/* Task step: waits for flag 0x100000 and then plays sound 0x20 of bank 1 and ends the task. */
void task_wait_flag100000(void *task) {
    if (D_0048AD90[0] & 0x100000) {
        request_bank1_sound_no_owner(NULL, 0x20);
        func_005436F0(task);
    }
}
