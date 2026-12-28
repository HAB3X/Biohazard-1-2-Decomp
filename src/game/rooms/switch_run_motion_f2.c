// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > switch_run_motion_f2.c */
/* How File 2 moves a switch. */

#include "common.h"
#include "switch_run_motion_f2.h"

/* Moves the model of a switch by its keys: turns it, slides it to a side, up or ahead, with its sounds, until the last
   key.
   File 2 only. */
void Switch_RunMotion(u8 i) {
    SwitchCue *c;
    SwitchMoveKey *k;
    SwitchCue *due;
    SwitchTable *tab = &D_00470090;
    SwitchNow *e = &tab->sw[i];
    s32 j;
    s32 n;
    f32 f;
    SwitchMatrix m;
    Vec3 v;
    Vec3 out;

    switch (e->runStep) {
    case 0:
        break;
    case 1:
        e->frame = 0;
        e->key = 0;
        e->cue = 0;
        e->runStep++;
        e->mtx = tab->rest[e->model];
    case 2:
        n = D_003137AC[0] ? 2 : 1;
        for (j = 0; j < n; j++) {
            k = &D_006ED8D0[e->curve][e->key];
            f = (k[1].v - k[0].v) * (e->frame - k[0].t) / (k[1].t - k[0].t);
            f += k[0].v;
            switch (e->moveKind) {
            case 0:
                Mtx_SetAngles(0, (u16)flConvertRtoS(f), 0, &m);
                flmatInit(&e->mtx);
                flmatMul33(&e->mtx, &m, &tab->rest[e->model]);
                e->mtx.m[3][0] = tab->rest[e->model].m[3][0];
                e->mtx.m[3][1] = tab->rest[e->model].m[3][1];
                e->mtx.m[3][2] = tab->rest[e->model].m[3][2];
                e->mtx.m[3][3] = tab->rest[e->model].m[3][3];
                break;
            case 1:
                e->mtx = tab->rest[e->model];
                ((f32 *)&v)[0] = f;
                ((f32 *)&v)[2] = 0.0f;
                ((f32 *)&v)[1] = 0.0f;
                flvecApplyMat33((f32 *)&out, (f32 *)&v, &e->mtx);
                e->mtx.m[3][0] = tab->rest[e->model].m[3][0] + ((f32 *)&out)[0];
                e->mtx.m[3][2] = tab->rest[e->model].m[3][2] + ((f32 *)&out)[2];
                break;
            case 2:
                e->mtx = tab->rest[e->model];
                e->mtx.m[3][1] = tab->rest[e->model].m[3][1] + f;
                break;
            case 3:
                e->mtx = tab->rest[e->model];
                ((f32 *)&v)[2] = f;
                ((f32 *)&v)[1] = 0.0f;
                ((f32 *)&v)[0] = 0.0f;
                flvecApplyMat33((f32 *)&out, (f32 *)&v, &e->mtx);
                e->mtx.m[3][0] = tab->rest[e->model].m[3][0] + ((f32 *)&out)[0];
                e->mtx.m[3][2] = tab->rest[e->model].m[3][2] + ((f32 *)&out)[2];
                break;
            }
            e->frame++;
            c = D_006EDD70[e->curve];
            if (c != NULL && e->cue != -1 && (due = &c[e->cue])->t < e->frame) {
                Scenario_PlaySoundAtPosition(e->mtx.m[3], tab->slot[e->model], due->snd);
                if (due[1].t == -1) {
                    e->cue = -1;
                } else {
                    e->cue++;
                }
            }
            if (k[1].t < e->frame) {
                e->key++;
                if (k[2].t == -1) {
                    e->runStep = 0;
                    e->state = 2;
                    return;
                }
            }
        }
        break;
    }
}
