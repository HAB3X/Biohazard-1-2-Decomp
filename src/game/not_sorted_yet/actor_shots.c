/* BOTH GAMES | game > not sorted yet > actor_shots.c */
/* Shots an actor makes: a shot of a weapon at a position with the matrix it flies by, and the general shot maker
   with its kind, weapon item, start and life. */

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

/* Creates a shot of weapon `item` for an owner at a position, with the matrix it flies by and no end of life: its
   kind, one byte at 0x30 and the contact descriptor come from the weapon table.
   File 1 only. */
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

/* Creates a shot of the given kind and weapon item for an owner, with the optional position and matrix to start from
   and a life in frames, and attaches its contact descriptor (item) with the given mode; returns the shot, or 0 when
   there is none free.
   Both games. */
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
