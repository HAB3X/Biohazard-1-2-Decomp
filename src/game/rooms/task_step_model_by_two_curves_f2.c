// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > task_step_model_by_two_curves_f2.c */
/* A part of a room of File 2 that moves two ways at once. */

#include "common.h"
#include "task_step_model_by_two_curves_f2.h"

/* Moves a part of the room along two curves at once, one across and one up, both as the part faces. Step 0 notes the
   part's place and starts bank 2's sound 0x70; step 1 moves it until the curve across ends; step 2 makes that its place
   for good and ends the task. Job_StartCallbackAndRelease starts it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Task_StepModelByTwoCurves(struct TwoCurveTask *t) {
    s8 i;
    RoomModelMats *base = &D_00470090;
    ModelCurveKey *key;
    f32 across;
    f32 up;
    f32 move[3];
    f32 out[3];

    switch (t->step) {
    case 0:
        t->step++;
        t->time = 0;
        t->key = 0;
        t->pose = base->at[t->slot];
        bind_model_slot_to_pose(t->slot, &t->pose);
        request_bank2_sound_remapped(NULL, 0x70);
        break;
    case 1:
        for (i = 0; i < gOptionsHalfRate[0] + 1; i++) {
            key = &D_0024A5EC[t->key];
            across = (key[1].value - key[0].value) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame);
            across += key[0].value;
            t->time++;
            if (key[1].frame <= t->time) {
                key++;
                t->key++;
            }
            if (key[1].frame < 0) {
                t->step++;
            }
            key = &D_0024A5E8[t->upKey];
            up = (key[1].value - key[0].value) * (f32)(t->upTime - key[0].frame) /
                (f32)(key[1].frame - key[0].frame);
            up += key[0].value;
            t->upTime++;
            if (key[1].frame <= t->upTime) {
                t->upKey++;
            }
            move[0] = across;
            move[1] = up;
            move[2] = 0.0f;
            flvecApplyMat33(out, move, t->pose.m);
            t->pose.m[3][0] = base->at[t->slot].m[3][0] + out[0];
            t->pose.m[3][1] = base->at[t->slot].m[3][1] + out[1];
            t->pose.m[3][2] = base->at[t->slot].m[3][2] + out[2];
            t->pose.m[3][3] = base->at[t->slot].m[3][3];
        }
        break;
    case 2:
        Model_ClearSlotFlag(t->slot);
        base->at[t->slot] = t->pose;
        Task_Free(t);
        break;
    }
}
