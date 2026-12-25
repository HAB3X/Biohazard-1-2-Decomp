/* BOTH GAMES | game > not sorted yet > job_spawn_effect_list_then_sound.c */
/* Spawns an effect at a table spot for each of the job's five numbers that is set (1 based), plays sound 165 and
   ends the job. */

#include "job_spawn_effect_list_then_sound_decls.h"

/* Spawns an effect at a table spot for each of the job's five numbers that is set (1 based), plays sound 165 and
   ends the job.
   Both games. */
void Job_SpawnEffectListThenSound(Job *j) {
    s32 i;

    for (i = 0; i < 5; i++) {
        s32 n = j->args[i];

        if (n != 0) {
            n--;
            Effect_SpawnTurned5CAndBurst(&D_00708420[n], D_0023B378[n]);
#ifdef VERSION_F2
            if (n == 0) {
                s32 k;

                for (k = 0; k < 4; k++) {
                    Effect_StartTurnedDelayed(&D_0074E090[k], random_number(1) & 0x1F, 1.0f);
                }
            }
#endif
        }
    }
    request_bank2_sound_remapped(NULL, VER(0xA5, 0x174));
    Job_Clear(j);
}
