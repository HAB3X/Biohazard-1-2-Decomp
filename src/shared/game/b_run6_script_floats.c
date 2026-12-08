/* GAME.BIN: callback task and actor target transform script ops */

#include "common.h"
#include "ver.h"
#include "thing.h"

void *create_callback_task(s32 a, void *fn);
void request_positional_sound_and_smooth_gain_pan_changes_over_four_updates_candidate(void);

typedef struct {
    u8 pad0[0xC];
    s16 id;
    u8 pad0E[0x70 - 0xE];
    f32 x;
    f32 y;
    f32 z;
} CallbackTask;

/* Script command: starts a positional sound task at the given position; returns 0. */
s32 script_op_create_callback_task_5d93f0(u32 *args) {
    CallbackTask *task;

    task = create_callback_task(0, request_positional_sound_and_smooth_gain_pan_changes_over_four_updates_candidate);
    if (task != NULL) {
        task->id = args[0];
        task->x = (f32)args[1];
        task->y = (f32)args[2];
        task->z = (f32)args[3];
    }
    return 0;
}
