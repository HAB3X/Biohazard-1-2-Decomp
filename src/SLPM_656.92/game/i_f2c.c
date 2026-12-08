#include "common.h"
#include "ver.h"
#include "actorf2.h"
#include "gamedecl.h"

extern u8 D_00361810[];
extern u8 D_00361811[];
extern u8 D_00361812[];
extern u8 D_00754FA8[];
extern u8 D_00754FB8[];
extern u8 D_00754FC8[];
extern s32 D_24A3C8[2];
extern u8 D_24A3D0[8];

typedef struct {
    u8 pad00[0x60];
    s32 w[2]; /* 0x60 */
} EffectJob;

s32 sprintf(u8 *buf, u8 *fmt, ...);
void *memset(void *dst, s32 c, u32 n);
s32 strcmp(const s8 *a, const s8 *b);
s8 *strcpy(s8 *dst, const s8 *src);
s32 lookup_scene_adx_basename_by_scenario_and_scene_key_candidate(u8 *key);
void flmatInit(f32 *m);
void Job_Clear(void *j);
s16 *func_005521C0(s32 a, f32 *m, Vec3 *pos, s32 id);

/* Starts the stream channel for the scene named by the current scenario and scene key, when it has a sound file. */
void func_006B49C0(void) {
    u8 path[0x80];
    u8 name[0x80];
    s32 id;

    sprintf(name, D_00754FA8, D_00361810[0], D_00361811[0], D_00361812[0]);
    if ((id = lookup_scene_adx_basename_by_scenario_and_scene_key_candidate(name)) != 0) {
        memset(path, 0, 0x80);
        sprintf(path, D_00754FB8, D_00754FC8, id);
        prepare_stream_channel_afs_start_with_armed_start_wait_candidate(0, 0, (s32)path, 0);
    }
}

/* Finds the first <xy> tag of the text that equals the tag given in the third argument, copies the text after it to the second argument and cuts the text there; an empty string when no tag matches. */
void func_006BC7B0(s8 *text, s8 *out, s8 *tag) {
    while (*text != 0) {
        if (*text == 0x3C) {
            out[0] = *text;
            out[1] = text[1];
            out[2] = text[2];
            out[3] = 0;
            if (strcmp(out, tag) == 0) {
                strcpy(out, text + 3);
                *text = 0;
                return;
            }
        }
        text++;
    }
    out[0] = 0;
}

/* Starts effect 4 at each position of the list chosen by the job's first value, giving each the job's second value, then ends the job. */
void func_006E6310(EffectJob *job) {
    f32 m[16];
    Vec3 *list;
    s32 i;
    s16 *e;

    flmatInit(m);
    list = (Vec3 *)D_24A3C8[job->w[0]];
    for (i = 0; i < D_24A3D0[job->w[0]]; i++) {
        e = func_005521C0(0, m, &list[i], 4);
        if (e != NULL) {
            e[6] = job->w[1];
        }
    }
    Job_Clear(job);
}
