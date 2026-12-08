/* GAME.BIN (File 1): the job that follows a model of kind 0x10 in the room's list and requests its sound. */

#include "common.h"
#include "gamedecl.h"

/* A model in the room's list of models: whether it is in use, which kind it is and where, and the parameters its sound
   jobs watch. */
typedef struct ListedModel {
    s8 active;              /* 0x000 */
    u8 pad1[0x1C - 1];
    struct ListedModel *next;   /* 0x01C */
    u8 pad20[0x30 - 0x20];
    u8 kind;                /* 0x030 */
    u8 pad31[0x38 - 0x31];
    f32 pos[3];             /* 0x038 */
    u8 pad44[0x92 - 0x44];
    s16 yaw;                /* 0x092 */
    u8 pad94[0x1F0 - 0x94];
    f32 *anchor;            /* 0x1F0: the matrix its sound comes from */
    u8 pad1F4[0x214 - 0x1F4];
    f32 param[3];           /* 0x214 */
} ListedModel;

/* A job that follows one model and requests its sound (step 0 finds the model, 1 watches it, 2 ends). */
typedef struct {
    u8 pad0[4];
    u8 variant;             /* 0x04: which kind of model it looks for */
    u8 pad5[3];
    u8 step;                /* 0x08 */
    u8 pad9[3];
    s16 time;               /* 0x0C: frames until it may request again */
    s16 flip;               /* 0x0E */
    u8 pad10[0x24 - 0x10];
    ListedModel *model;     /* 0x24 */
} ModelSoundJob;

extern ListedModel *D_0023BDDC;
void flmatGetTrans(f32 *out, const f32 *m);
void request_scenario_remapped_bank_two_sound_with_optional_position_candidate(f32 *pos, s32 sound);

/* Where the model's sound comes from: its anchor matrix's position moved by the model's own position. */
#define MODEL_SOUND_POS(pos, m) \
    do { \
        flmatGetTrans(pos, (m)->anchor); \
        (pos)[0] += (m)->pos[0]; \
        (pos)[1] += (m)->pos[1]; \
        (pos)[2] += (m)->pos[2]; \
    } while (0)

/* Follows the first model of kind 0x10 and, once, requests a sound at its position when its first parameter is not
   positive, then waits and ends. */
void task_request_model_type10_sound_when_parameter_nonpositive_candidate(ModelSoundJob *job) {
    ListedModel *m;
    f32 pos[3];

    switch (job->step) {
    case 0:
        for (m = D_0023BDDC; m != NULL; m = m->next) {
            if (m->active != 0 && m->kind == 0x10) {
                break;
            }
        }
        if (m == NULL) {
            job->step = 2;
            return;
        }
        job->model = m;
        job->time = 8;
        job->step++;
        /* fall through */
    case 1:
        m = job->model;
        MODEL_SOUND_POS(pos, m);
        if (job->time == 0) {
            if (m->param[0] <= 0.0f) {
                request_scenario_remapped_bank_two_sound_with_optional_position_candidate(pos, 0x44);
                job->time = 0x14;
            }
        } else {
            job->time--;
        }
        break;
    case 2:
        func_005436F0(job);
        break;
    }
}

