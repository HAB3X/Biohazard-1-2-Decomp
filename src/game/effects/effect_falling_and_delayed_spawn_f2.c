/* FILE 2 ONLY | game > effects > effect_falling_and_delayed_spawn_f2.c */
/* Effects (File 2): an effect that falls, the start of a character's owner-timer task, and a scenario job that
   starts effects at a list of places.
   Games: File 2 only.
   Versions: Japanese. */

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


/* The effect's children (Obj250L.partIds and parts) as one block.
   Written this way so it rebuilds the original exactly; the game plays the same. match: the original keeps one
   pointer to both; read as e->partIds[i] and e->parts[i] the loop is 2 instructions shorter. */

void Effect_ReleaseParts(Obj250L *e);
typedef struct ChildTrackPart ChildTrackPart;
s32 Eff_SampleChildTrack(Obj250L *e, ChildTrackPart *p, s32 id, s32 flags);
#define D_004912C8 (*(s8 *)0x4912C8)
#define D_003B31F5 (*(u8 *)0x3B31F5)
void OwnerTimer_Task(void);

typedef struct {
    u8 pad00[0x60];
    s32 w[2]; /* 0x60 */
} EffectJob;
void Job_Clear(void *j);
s16 *func_005521C0(s32 a, f32 *m, Vec3 *pos, s32 id);

/* The every-frame update of an effect that falls (Effect_WaitThenFall starts it): it moves by its speed, falls
   faster each frame and drags its parts along. It ends when the character it belongs to is hidden or it reaches that
   character's floor; while its time (60ths of a second, 2 off each frame) lasts it places its parts from their
   tracks.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Effect_UpdateFalling(Obj250L *e) {
    Thing *owner = e->target;
    PartList *list;
    s32 i;

    Vec3_Add((f32 *)&e->pos, (f32 *)&e->pos, &FIELD(e, f32, 0xC0));
    FIELD(e, f32, 0xC4) += FIELD(e, f32, 0xD0);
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

            e->unkF4[i] = Eff_SampleChildTrack(e, list->part[i], id,
                e->unk23E);
        }
        e->timer1 -= 2;
        e->timer2 += 2;
    }
}

/* Starts the owner-timer task (OwnerTimer_Task) for a living character, unless one is already running for that
   character, and notes the low two bits of flags for it; the task's counter starts at 15. Nothing happens while
   D_004912C8 is set or D_003B31F5 is not 0. Using a healing item (Item_ApplyHealing, Item_UseOnCharacter) and taking
   a hit (Char_TakePendingHit) call it.
   Games: File 2 only.
   Versions: Japanese. */
void func_0068FCB0(Actor *a, s32 flags) {
    if (D_004912C8 == 0 && a != NULL && a->hp > 0) {
        switch (D_003B31F5) {
        default:
            return;
        case 0:
            break;
        }
        if (D_3134E4[a->kind] < 0 && create_callback_task(a, OwnerTimer_Task) != 0) {
            D_3134E4[a->kind] = 0xF;
            D_3134E8[a->kind] = flags & 3;
        }
    }
}

/* Starts effect 4 at every place of the list the job's first value picks (D_24A3C8, with D_24A3D0 places), each
   waiting the job's second value in frames (30 a second) before it shows. It is job 1 of End of the Road's scenario
   job table (D_006D5CD0), which a room script starts (op 0xD0); the job ends as soon as it has run once.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void EffectJob_SpawnDelayedEffectsAtList(EffectJob *job) {
    f32 m[16];
    Vec3 *list;
    s32 i;
    s16 *e;

    flmatInit(m);
    list = D_24A3C8[job->w[0]];
    for (i = 0; i < D_24A3D0[job->w[0]]; i++) {
        e = func_005521C0(0, m, &list[i], 4);
        if (e != NULL) {
            e[6] = job->w[1];
        }
    }
    Job_Clear(job);
}
