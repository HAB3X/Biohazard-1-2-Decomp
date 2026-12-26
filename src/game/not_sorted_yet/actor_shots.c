/* BOTH GAMES | game > not sorted yet > actor_shots.c */
/* Shots a room job or an actor makes: one from the shot table at a position with its matrix, and one of a given
   kind, item, start and life.
   A "shot" here is any thrown or flying thing the game moves on its own each frame (a bullet, a thrown object). Its
   type number is always 9, the mark the game's shot code uses. A "matrix" is the 16 numbers
   that hold a thing's position and turn together.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "zone.h"
#include "item.h"
#include "shot.h"
#include "effect.h"
#include "options.h"
#include "thing.h"
#include "vu0.h"
#include "shot_pose.h"
#include "alpha_hunter_actions.h"
#include "batch_gameplay_step.h"
#include "enemy_update.h"
#include "enemy_ai.h"
#include "low_detail_zombie.h"
#include "game_effects_decls.h"
#include "game_effects_pool_decls.h"
#include "neptune_shark.h"
#include "game_not_sorted_yet_decls.h"
#include "zone_proxy_and_fixed_pose_decls.h"

#ifdef VERSION_F2
#define D_00341EB0 Actor_DrawByKind
#endif
extern u8 D_00341EB0[];
void Sound_StartFromBank(DrawObjFull *o, s32 a, s32 b);
Shot *Shot_Alloc(s32 last);
void Shot_Update(Shot *s);

/* Makes a shot (type 9, run by Shot_Update every frame) for an owner at a position, with the position and turn it
   moves by and no end to its life: entry item of the program's shot table (D_006D56E8) gives its kind, a second
   number kept at its byte 0x30 (what that does is not known yet) and the sound it starts (Sound_StartFromBank). Room
   jobs that place a thing call it (Job_SpawnPoseShot, Job_SpawnShotAndEffectsFromTables,
   Job_SpawnShotEffectAndLight); which thing the player sees depends on the table entry.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Shot_CreateFromItem(DrawObjFull *owner, f32 *matrix, f32 *pos, s32 item) {
    Shot *s;

    if ((s = Shot_Alloc(1)) != NULL) {
        s->active = 1;
        s->type = 9;
        s->item = item;
        s->kind = D_006D56E8[(u8)item][0];
        s->unk30 = D_006D56E9[(u8)item][0];
        s->update = Shot_Update;
        s->draw = D_00341EB0;
        s->owner = owner;
        s->unk31 = 0x40 - gFreeShotCount;
        s->life = -1;
        *(Vec3 *)s->pos = *(Vec3 *)pos;
        s->mtx = *(Mat44 *)matrix;
        s->unkC4 = 0;
        s->unkC0 = 0;
        s->unkC8 = 0;
        Sound_StartFromBank((DrawObjFull *)s, D_006D56EA[(u8)item][0], 2);
    }
}

/* Makes a shot (type 9, run by Shot_Update every frame) of the given kind for an owner, from an optional position
   and position-and-turn, living life frames (30 a second), and passes item and mode to Sound_StartFromBank to start
   its sound. Answers the shot, or nothing (NULL) when none is free. One routine of each game not yet turned into C
   calls it (File 1's func_005539F0, File 2's Shot_UpdateThrownItem), so what the player sees is not worked out yet.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
Shot *create_shot(DrawObjFull *owner, s32 mode, s32 kind, s32 item, f32 *matrix, f32 *pos, s32 life) {
    Shot *s;

    if ((s = Shot_Alloc(1)) != NULL) {
        s->active = 1;
        s->type = 9;
        s->item = item;
        s->kind = kind;
        s->unk30 = 0xFF;
        s->update = Shot_Update;
        s->draw = D_00341EB0;
        s->owner = owner;
        s->unk31 = 0x40 - gFreeShotCount;
        s->life = life;
        if (pos != NULL) {
            *(Vec3 *)s->pos = *(Vec3 *)pos;
        }
        if (matrix != NULL) {
            s->mtx = *(Mat44 *)matrix;
        }
        Sound_StartFromBank((DrawObjFull *)s, (u8)item, mode);
    }
    return s;
}
