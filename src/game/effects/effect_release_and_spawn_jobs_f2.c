/* FILE 2 ONLY | game > effects > effect_release_and_spawn_jobs_f2.c */
/* Effects (File 2): ending an effect, and three scenario jobs of End of the Road that start effects at fixed places.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "effect.h"
#include "vu0.h"
#include "effect_parts.h"
#include "game_effects_pool_decls.h"
#include "game_effects_decls.h"

/* A job that starts effects: the values it was given. */
typedef struct {
    u8 pad00[0x60];
    s32 w[6];               /* 0x60 */
} EffectJob;

extern Vec3 D_0074E580[];
void Job_Clear(void *j);
Obj250L *func_005521C0(s32 a, f32 *m, Vec3 *pos, s32 id);
void func_005B14E0(Vec3 *pos, s32 a, s32 b);

/* Ends an effect: frees its parts' records and gives its slot back to the effect pool. Many effects' end steps use
   it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Effect_Release(Obj250L *e) {
    Effect_ReleaseParts(e);
    Effect_Free(e);
}

/* Starts up to four room effects at once: for each of the job's values 1 to 4 that is not 0xFF, the effect at that
   number of the room's effect lists (position D_0074E490, D_24A3D8, D_0074E4C0). It is a job of End of the Road's
   scenario job table (D_006D5CD0, number 9), which a room script starts (op 0xD0); the job ends as soon as it has
   run once.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void EffectJob_StartListedEffects(EffectJob *job) {
    s32 i;
    s32 id;

    for (i = 1; i < 5; i++) {
        id = job->w[i];
        if (id != 0xFF) {
            func_005B14E0(&D_0074E490[id], D_24A3D8[id], D_0074E4C0[id]);
        }
    }
    Job_Clear(job);
}

/* Starts effect 5 at every place of the list the job's first value picks (D_0074E570, with D_24A3E0 places). It is a
   job of End of the Road's scenario job table (D_006D5CD0, number 11), which a room script starts (op 0xD0); the job
   ends as soon as it has run once.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void EffectJob_SpawnEffectsAtList(EffectJob *job) {
    f32 m[16];
    Vec3 *list;
    s32 i;

    list = D_0074E570[job->w[0]];
    flmatInit(m);
    for (i = 0; i < D_24A3E0[job->w[0]]; i++) {
        func_005521C0(0, m, &list[i], 5);
    }
    Job_Clear(job);
}

/* Starts effect 7 at two fixed places (D_0074E580), each waiting the job's second value in frames (30 a second)
   before it shows. It is a job of End of the Road's scenario job table (D_006D5CD0, number 13), which a room script
   starts (op 0xD0); the job ends as soon as it has run once.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void EffectJob_SpawnTwoDelayedEffects(EffectJob *job) {
    f32 m[16];
    s32 i;
    Obj250L *e;

    flmatInit(m);
    for (i = 0; i < 2; i++) {
        e = func_005521C0(0, m, &D_0074E580[i], 7);
        if (e != NULL) {
            e->timer0 = job->w[1];
        }
    }
    Job_Clear(job);
}
