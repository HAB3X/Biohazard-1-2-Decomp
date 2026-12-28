/* FILE 1 ONLY | game > not sorted yet > job_spawn_effect_on_room_players_f1.c */
/* A job of File 1 that keeps an effect going at the head of every player in the room. File 2's copy is in
   rooms/guide_and_count_jobs_f2.c. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "vu0.h"
#include "job.h"
#include "char_find_enemy_in_view_f1_decls.h"
#include "job_spawn_effect_on_room_players_f1_decls.h"

/* Every so often makes effect 0x1F at the head (model bone 21) of each player who is in the room on screen and still
   standing (none of the status bits 0x160: dead, down). Each player has a timer of their own; it starts again at half
   the effect's own time plus 0 to 15 frames at random. The effect sits 10 above and 20 ahead of the bone and follows
   the player.
   Runs as entry 3 of the table that ScenarioTask_RunTypeHandlerB reads.
   match: two of the place's numbers are reached through pointers (py, pz), and the job is copied from a plain pointer
   after them; without the first 55 instructions differ, without the second 10.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_SpawnEffectOnRoomPlayers(void *arg) {
    Vec3 at;
    f32 *py = &at.y;
    f32 *pz = &at.z;
    Job *j = arg;
    DrawObjFull *p;
    FlBone *bone;
    s32 i;
    Obj250L *e;
    s16 *timer;

    for (i = 0; i < 4; i++) {
        p = &gPlayers[i];
        if (p->room != gOptionsRoom[0]) {
            continue;
        }
        if (p->status & 0x160) {
            continue;
        }
        timer = &j->playerTimers[i];
        if (--*timer >= 0) {
            continue;
        }
        bone = ((ModelBones *)p->model)->bones[21];
        at.x = 0.0f;
        *py = -10.0f;
        *pz = 20.0f;
        flvecApplyMat33_2(&at, bone->world);
        at.x += bone->world[3][0];
        *py += bone->world[3][1];
        *pz += bone->world[3][2];
        if ((e = Effect_SpawnStandard(0, &at, 0, 0x1F, 0, 0x1A193)) != NULL) {
            e->visible = 0;
            e->target = p;
            e->kind = 0x16;
            e->unk4 = 0;
            *timer = e->unk240 / 2 + (random_number(1) & 0xF);
        }
    }
}
