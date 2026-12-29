/* FILE 2 ONLY | game > effects > effect_falling_and_delayed_spawn_f2.c */
/* Effects (File 2): an effect that falls, the pulse of light on a character, and a
   scenario job that makes shots at a list of places. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "game.h"
#include "actor_f2.h"
#include "gamedecl.h"
#include "enemy.h"
#include "item.h"
#include "options.h"
#include "vu0.h"
#include "ver.h"
#include "effect_pool.h"
#include "alpha_hunter_actions.h"
#include "game_effects_pool_decls.h"
#include "game_types.h"
#include "game_effects_decls.h"
#include "shot.h"
#include "room_cameras_externs.h"


/* Code note: Effect_UpdateFalling reads the effect's part numbers and parts as one block (PartList), as the original
   does; read as two separate lists, its loop comes out 2 steps shorter and no longer rebuilds exactly. */

void Effect_ReleaseParts(Obj250L *e);
typedef struct ChildTrackPart ChildTrackPart;
s32 Eff_SampleChildTrack(Obj250L *e, ChildTrackPart *p, s32 id, s32 flags);
void OwnerTimer_Task(void);

typedef struct {
    u8 pad00[0x60];
    s32 w[2]; /* 0x60 */
} EffectJob;
void Job_Clear(void *j);
struct Shot *Shot_CreateAt();

/* The every-frame update of an effect that falls (Effect_WaitThenFall starts it): it moves by its speed, falls
   faster each frame and drags its parts along. It ends when the character it belongs to is hidden or it reaches that
   character's floor; while its time (60ths of a second, 2 off each frame) lasts it places its parts from their
   tracks. */
void Effect_UpdateFalling(Obj250L *e) {
    Thing *owner = e->target;
    PartList *list;
    s32 i;

    /* Move by its speed (three numbers kept in the effect's record at 0xC0, in game units a frame), then add the pull
       (the number at 0xD0) to the height part of that speed, so it falls faster each frame. */
    Vec3_Add((f32 *)&e->pos, (f32 *)&e->pos, &e->speed.x);
    e->speed.y += e->gain.y;
    *(Vec3 *)e->ofs = e->pos;
    if (owner->visible == 0 || e->pos.y <= owner->floorY) {
        Effect_ReleaseParts(e);
        Effect_Free(e);
        return;
    }
    if (e->timer1 >= 0) {
        list = (PartList *)e->partIds;
        for (i = 0; i < e->nparts; i++) {
            s32 id = list->id[i];

            /* Place part i from its track; the last value is the effect's track-reading switches. */
            e->unkF4[i] = Eff_SampleChildTrack(e, list->part[i], id,
                e->placeFlags);
        }
        e->timer1 -= 2;
        e->timer2 += 2;
    }
}

/* Starts the short pulse of light on a character that has used a healing item or taken a hit (Char_SetPulseLight):
   OwnerTimer_Task counts it down, 15 frames. `flags` (its lowest two bits) picks the colour. Not while the room camera
   has a special view, nor while a pulse is running. */
void Char_StartLightPulse(Actor *a, s32 flags) {
    if (gGame.msgPlaying == 0 && a != NULL && a->hp > 0) {
        switch (gRoomCameras.view) {
        default:
            return;
        case 0:
            break;
        }
        if (gPulseFramesLeft[a->kind] < 0 && create_callback_task(a, OwnerTimer_Task) != 0) {
            gPulseFramesLeft[a->kind] = 15;
            gPulseColour[a->kind] = flags & 3;
        }
    }
}

/* Makes a shot of kind 4 (what it looks like is not known yet) at every place of a list, each waiting the job's
   second value in frames (30 a second) before it starts. The job's first value picks the list from two tables in the
   game's data: one of lists of places, one of how many places each list has. It is job 1 of End of the Road's table
   of scenario jobs, which a room's script starts with its command number 0xD0; the job ends as soon
   as it has run once. */
void EffectJob_SpawnDelayedShotsAtList(EffectJob *job) {
    f32 m[16];
    Vec3 *list;
    s32 i;
    struct Shot *shot;

    flmatInit(m);
    list = gDelayedShotPlaces[job->w[0]];
    for (i = 0; i < gDelayedShotCounts[job->w[0]]; i++) {
        shot = Shot_CreateAt(0, m, &list[i], 4);
        if (shot != NULL) {
            shot->delay = job->w[1];
        }
    }
    Job_Clear(job);
}
