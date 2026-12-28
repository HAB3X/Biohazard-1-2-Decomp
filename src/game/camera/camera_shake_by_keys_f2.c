// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > camera > camera_shake_by_keys_f2.c */
/* The task that makes File 2's room camera bob or shake. func_00595390 starts it with four values: which list of keys,
   how long to wait, how strong the shake is and how long it lasts. A key is a height and the frame it is reached at. */

#include "common.h"
#include "camera_shake_by_keys_f2.h"

/* Moves the camera and the point it looks at up and down together, so that the picture shakes, by a list of heights
   that starts over at its end. It stops when its time is up (never, when that is -1) or when the shake is switched off,
   and it stands still while a special view has the camera.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Task_ShakeCameraByKeys(CamHeightTask *t) {
    CamHeightKey *key;
    f32 height;
    s32 view;

    if (D_3B31F7[0] == 0) {
        Task_Free(t);
        return;
    }
    view = D_3B31F5[0];
    if (view == 1 || view == 2 || view == 3) { /* a door view, or the end of a forced camera, has the camera */
        return;
    }
    switch (t->step) {
    case 0: /* the wait; age counts it down */
        if (--t->age >= 0) {
            return;
        }
        t->frame = 0;
        t->keyIdx = 0;
        t->age = 0;
        t->step++;
        /* fall through */
    case 1: /* between key[0] and key[1]; age counts up */
        key = &D_24980C[t->bank][t->keyIdx];
        height = (key[1].val - key[0].val) * (t->frame - key[0].frame) / (key[1].frame - key[0].frame);
        height += key[0].val;
        height *= t->scale;
        gCameraPos[1] += height;
        gCameraTarget[1] += height;
        t->frame++;
        if (t->maxAge != -1) {
            t->age++;
            if (t->age >= t->maxAge) {
                Task_Free(t);
                return;
            }
        }
        if (key[1].frame < t->frame) {
            t->keyIdx++;
            if (key[2].frame == -1) {
                t->frame = 0;
                t->keyIdx = 0;
            }
        }
        break;
    }
}
