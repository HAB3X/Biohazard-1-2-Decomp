// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > rooms > switch_run_motion_f1.c */
/* Moves one of the room's switches (a door, a lift) a frame along its curve. */

#include "common.h"
#include "ver.h"
#include "enemy.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "savedtarget.h"
#include "options.h"
#include "job.h"
#include "zone.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "model.h"
#include "switch_run_motion_f1_decls.h"


/* Runs switch i's animation: its matrix is its model's, turned or moved by the keyframed
   value as its kind (unkA) says, once or twice a frame (gOptions.unkC).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static inline f32 Offset(f32 base, f32 by) { return base + by; }
/* Moves one of the room's switches (a door, a lift) a frame along its curve.

   When the game runs it: every frame, for each switch.
   In: i, the switch. Out: nothing. Its model's place is the room model's resting place, turned or moved by the
   curve's value for this frame. The curve's value goes in a straight line between two keys. Timed sounds play as the
   curve passes them. At the last key the switch stops (runStep 0) and is marked done (state 2).

   Pieces (runStep): 0 still, nothing to do; 1 starting: go back to the first key and frame, then on as 2;
   2 running. How the value moves it (moveKind): 0 turns it about the up-down line; 1 slides it sideways (its own
   left-right); 2 lifts it; 3 slides it forwards. On half-rate play (gOptions.halfRate) it moves twice a frame.

   Games: File 1 only.
   Versions: Japanese. */
void Switch_RunMotion(u8 i) {
    SwitchKey *k;
    SwitchEv *ev;
    SwitchEv *evs;
    u8 *r = D_00470090;
    RoomSwitch *e = (RoomSwitch *)(r + i * 0x60 + VER(0x4730, 0x4F40));
    s32 j;
    s32 n;
    f32 f;
    f32 *vz;
    f32 *vy;
    f32 *oz;
    f32 v[3];
    f32 out[4];
    Mat44 m;

    switch (e->unk4) {
    case 0:
        break;
    case 1:
        e->frame = 0;
        e->key = 0;
        e->ev = 0;
        e->unk4++;
        e->mtx = *((Mat44 *)(r + ROOM_MODEL_MATRICES) + e->model);
    case 2:
        n = gOptions.halfRate != 0 ? 2 : 1;
        for (j = 0, vz = &v[2], vy = &v[1], oz = &out[2]; j < n; j++) {
            k = D_006ED8D0[e->unk9] + e->key;
            f = (k[1].v - k[0].v) * (f32)(e->frame - k[0].t) / (f32)(k[1].t - k[0].t);
            f += k[0].v;
            switch (e->unkA) {
            case 0:
                Mtx_SetAngles(0, flConvertRtoS(f) & 0xFFFF, 0, &m);
                flmatInit((f32 *)&e->mtx);
                flmatMul33((f32 *)&e->mtx, (f32 *)&m, (f32 *)RPART(e->model));
                e->mtx.m[3][0] = RPART(e->model)->m[3][0];
                e->mtx.m[3][1] = RPART(e->model)->m[3][1];
                e->mtx.m[3][2] = RPART(e->model)->m[3][2];
                e->mtx.m[3][3] = RPART(e->model)->m[3][3];
                break;
            case 1:
                e->mtx = *RPART(e->model);
                v[0] = f;
                *vz = 0.0f;
                *vy = 0.0f;
                flvecApplyMat33(out, v, (f32 *)&e->mtx);
                e->mtx.m[3][0] = Offset(RPART(e->model)->m[3][0], out[0]);
                e->mtx.m[3][2] = Offset(RPART(e->model)->m[3][2], *oz);
                break;
            case 2:
                e->mtx = *RPART(e->model);
                e->mtx.m[3][1] = Offset(RPART(e->model)->m[3][1], f);
                break;
            case 3:
                e->mtx = *RPART(e->model);
                *vz = f;
                *vy = 0.0f;
                v[0] = 0.0f;
                flvecApplyMat33(out, v, (f32 *)&e->mtx);
                e->mtx.m[3][0] = Offset(RPART(e->model)->m[3][0], out[0]);
                e->mtx.m[3][2] = Offset(RPART(e->model)->m[3][2], *oz);
                break;
            }
            e->frame++;
            evs = D_006EDD70[e->unk9];
            if (evs != NULL && e->ev != -1) {
                ev = &evs[e->ev];
                if (ev->t < e->frame) {
                    Scenario_PlaySoundAtPosition(e->mtx.m[3], r[e->model + 0x2E80], ev->a);
                    if (ev[1].t == -1) {
                        e->ev = -1;
                    } else {
                        e->ev++;
                    }
                }
            }
            if (k[1].t < e->frame) {
                e->key++;
                if (k[2].t == -1) {
                    e->unk4 = 0;
                    e->state = 2;
                    return;
                }
            }
        }
        break;
    }
}
