/* FILE 2 ONLY | game > effects > effect_release_and_spawn_jobs_f2.c */
/* Effects (File 2): ending an effect, and three scenario jobs of End of the Road that start effects or shots at
   fixed places. */

#include "common.h"
#include "effect.h"
#include "vu0.h"
#include "effect_parts.h"
#include "game_effects_pool_decls.h"
#include "game_effects_decls.h"
#include "shot.h"

/* A job that starts effects: the values it was given. */
typedef struct {
    u8 pad00[0x60];
    s32 w[6];               /* 0x60 */
} EffectJob;

extern Vec3 gTwoShotPlaces[];
void Job_Clear(void *j);
struct Shot *Shot_CreateAt();
void Effect_SpawnWithFloorMarkFullSize(Vec3 *pos, s32 a, s32 b);

/* Ends an effect: frees its parts' records and gives its slot back to the effect pool. Many effects' end steps use
   it. */
void Effect_Release(Obj250L *e) {
    Effect_ReleaseParts(e);
    Effect_Free(e);
}

/* Starts up to four room effects at once. Each of the job's values 1 to 4 that is not 0xFF (none) is a number in three
   tables of the game's data: a place, a turn and a sound. At each place Effect_SpawnWithFloorMark starts two effects
   (0x3C and 0x3D) and a mark on the floor that fades (0x3E), at full size, and plays the sound. It is job 9 of End of
   the Road's table of scenario jobs, which a room's script starts with its command number 0xD0; the job ends as soon as
   it has run once. */
void EffectJob_StartListedEffects(EffectJob *job) {
    s32 i;
    s32 id;

    for (i = 1; i < 5; i++) {
        id = job->w[i];
        if (id != 0xFF) {
            Effect_SpawnWithFloorMarkFullSize(&gBlastPlaces[id], gBlastTurns[id], gBlastSounds[id]);
        }
    }
    Job_Clear(job);
}

/* Makes a shot of kind 5 (what it looks like is not known yet) at every place of a list. The job's first value picks
   the list from two tables in the game's data: one of lists of places, one of how many places each list has. It is
   job 11 of End of the Road's table of scenario jobs, which a room's script starts with its command number 0xD0; the
   job ends as soon as it has run once. */
void EffectJob_SpawnShotsAtList(EffectJob *job) {
    f32 m[16];
    Vec3 *list;
    s32 i;

    list = gShotPlaces[job->w[0]];
    flmatInit(m);
    for (i = 0; i < gShotPlaceCounts[job->w[0]]; i++) {
        Shot_CreateAt(0, m, &list[i], 5);
    }
    Job_Clear(job);
}

/* Makes a shot of kind 7 (what it looks like is not known yet) at two fixed places, kept in a table in the game's
   data, each waiting the job's second value in frames (30 a second) before it starts. It is job 13 of End of the
   Road's table of scenario jobs, which a room's script starts with its command number 0xD0; the job ends as soon as it
   has run once. */
void EffectJob_SpawnTwoDelayedShots(EffectJob *job) {
    f32 m[16];
    s32 i;
    struct Shot *shot;

    flmatInit(m);
    for (i = 0; i < 2; i++) {
        shot = Shot_CreateAt(0, m, &gTwoShotPlaces[i], 7);
        if (shot != NULL) {
            shot->delay = job->w[1];
        }
    }
    Job_Clear(job);
}
