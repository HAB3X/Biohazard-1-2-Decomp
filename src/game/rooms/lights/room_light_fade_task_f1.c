/* FILE 1 ONLY | game > rooms > lights > room_light_fade_task_f1.c */
/* The task that fades out a short-lived light of the room (File 1). */

#include "common.h"
#include "clearbytes.h"
#include "room_light_fade_task_f1_decls.h"

/* The task the transient lights above make: it fades its two lights (primary at 0x28, auxiliary at 0x24) over three
   frames along a curve (bezier_point_xz through D_0023A8F8 and D_0023A900), frees each one when its time is up, and
   ends when both are gone.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Task_FadeOutRoomLights(LightFadeTask *task) {
    FadeLight *primary = task->primary;
    FadeLight *aux = task->aux;
    f32 start[2];
    Point2 mid;
    Point2 end;
    f32 at[2];

    ClearBytes(start, 8);
    mid = D_0023A8F8;
    end = D_0023A900;
    switch (task->state) {
    case 0:
        task->timeA = 3;
        task->timeB = 3;
        task->state++;
        /* fall through */
    case 1:
        if (primary != NULL) {
            if (--task->timeA > 0) {
                bezier_point_xz((f32)(3 - task->timeA) / 3.0f, start, mid.v, end.v, at);
                primary->range = D_00239CA8 + at[1];
            } else {
                Light_FreeSlot(primary);
                task->primary = NULL;
                primary = NULL;
            }
        }
        if (aux != NULL) {
            if (--task->timeB > 0) {
                bezier_point_xz((f32)(3 - task->timeB) / 3.0f, start, mid.v, end.v, at);
                aux->range = D_00239CA8 + at[1];
            } else {
                func_006808F0((u8 *)aux);
                task->aux = NULL;
                aux = NULL;
            }
        }
        if (primary == NULL && aux == NULL) {
            task->state++;
        }
        break;
    case 2:
        Task_Free(task);
        break;
    }
}
