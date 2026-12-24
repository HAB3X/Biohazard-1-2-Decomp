/* FILE 2 ONLY | game > not sorted yet > effect_drops_and_sound_tasks_f2.c */
/* File 2's effect starters (on the floor, at a point, around a point, scaled and tinted) and the small tasks that
   drop an effect or play a sound when an effect drops or reaches a stage. */

#include "common.h"
#include "world_state.h"
#include "object.h"
#include "model.h"
#include "effect.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "options.h"
#include "job.h"
#include "actor_f2.h"
#include "motion.h"
#include "motionm.h"
#include "talkcond.h"
#include "zone.h"
#include "vu0.h"
#include "task.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "gamecond.h"
#include "collection_f2.h"
#include "effect_pool.h"
#include "enemy_update.h"
#include "partner_ai_file2.h"
#include "game_effects_decls.h"
#include "game_effects_pool_decls.h"
#include "game_flow_flags_and_messages_decls.h"
#include "game_items_inventory_decls.h"
#include "shared_decls.h"
#include "game_not_sorted_yet_types.h"
#include "actor_motion_step.h"
#include "room_model_turn.h"
#include "engine_not_sorted_yet_f2_decls.h"
#include "game_talk_speech_decls.h"
#include "menus_inventory_map_and_files_decls.h"
#include "and_scripted_play_motion_f1_decls.h"
#include "game_enemies_scissortail_decls.h"
#include "game_player_decls.h"
#include "game_partner_ai_decls.h"
#include "game_items_item_actions_decls.h"
#include "game_not_sorted_yet_decls.h"
#include "enemy_frames_and_small_tasks_f2_decls.h"

Obj250L *Effect_Spawn();
Obj250L *Effect_SpawnWithDelay(s32 id, Mat44 *m, f32 *ofs, s16 life);
/* A task that plays a sound once triggered, with an event flag bit that ends it. */
typedef struct {
    s8 active;          /* 0x000 */
    s8 visible;         /* 0x001 */
    u8 pad2[6];
    u8 state;           /* 0x008 */
    u8 pad9[3];
    s16 flag;           /* 0x00C: the event flag bit that ends it */
    s16 wait;           /* 0x00E */
    u8 pad10[0x38 - 0x10];
    f32 pos[3];         /* 0x038 */
    u8 pad44[0x115 - 0x44];
    u8 flags;           /* 0x115 */
    u8 trigger;         /* 0x116 */
} FlagSoundFx;
void Shot_HideAndFree(void *w);
Obj250L *Effect_AllocForId(s16 id);
void Effect_UpdateStandard(Obj250L *e);
void Actor_DrawByKind(void *e);
/* A task that falls to the floor. */
typedef struct {
    s8 active;          /* 0x000 */
    s8 visible;         /* 0x001 */
    u8 pad2[6];
    u8 state;           /* 0x008 */
    u8 pad9[0x28 - 9];
    Thing *owner;       /* 0x028 */
    u8 pad2C[0x38 - 0x2C];
    f32 pos[3];         /* 0x038 */
    u8 pad44[0x115 - 0x44];
    u8 flags;           /* 0x115 */
    u8 pad116[0x170 - 0x116];
    f32 floor;          /* 0x170 */
} FallTask;
void Effect_StartBelowActor(FallTask *t);
void request_spatial_actor_sound_bank12(Thing *t, s32 id, s32 a);
/* A task that plays a sound when triggered. */
typedef struct {
    s8 active;          /* 0x000 */
    s8 visible;         /* 0x001 */
    u8 pad2[6];
    u8 state;           /* 0x008 */
    u8 pad9[3];
    s16 timer;          /* 0x00C */
    u8 padE[0x38 - 0xE];
    f32 pos[3];         /* 0x038 */
    u8 pad44[0x115 - 0x44];
    u8 flags;           /* 0x115 */
    u8 trigger;         /* 0x116 */
} SoundFx;
/* A callback task that follows an effect. */
typedef struct {
    u8 pad0[4];
    u8 id;              /* 0x04: which effect to follow */
    u8 sound;           /* 0x05: the first of two sounds */
    u8 pad6[2];
    u8 state;           /* 0x08 */
    u8 pad9[0x24 - 9];
    Obj250L *owner;     /* 0x24 */
    u8 pad28[0x70 - 0x28];
    f32 level;          /* 0x70: the height it watches for */
    f32 prevY;          /* 0x74: the effect's height last frame */
} FollowTask;
extern f32 D_00239CCC;

/* A task that drops an effect 51 units a frame. When it is below the floor it plays sound 1 where it landed and
   ends.
   File 2 only. */
void func_00553FE0(FallTask *t) {
    Thing *owner = t->owner;
    u8 kind;

    switch (t->state) {
    case 0:
        t->state++;
        Effect_StartBelowActor(t);
    case 1:
        t->pos[1] -= 51.0f;
        t->floor = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
        if (t->pos[1] < t->floor) {
            *(Vec3 *)owner->pos = *(Vec3 *)t->pos;
            request_spatial_actor_sound_bank12(owner, 1, 0);
            *(Vec3 *)owner->pos = *(Vec3 *)owner->prevPos;
            t->state++;
            t->flags |= 1;
            Shot_HideAndFree(t);
        }
        break;
    }
}

/* A task that plays a sound each time it is triggered, at most once every quarter of a second, and ends when its
   event flag is set.
   File 2 only. */
void func_005540D0(FlagSoundFx *fx) {
    s16 id;
    u32 word;

    switch (fx->state) {
    case 0:
        fx->state++;
        fx->visible = 1; /* drawn */
        fx->wait = 0;
        break;
    }
    if (fx->wait > 0) {
        fx->wait--;
    }
    if (fx->wait <= 0 && fx->trigger != 0) {
        fx->trigger = 0;
        request_bank2_sound_remapped(fx->pos, 0x36);
        fx->wait = 0xF;
    }
    id = fx->flag;
    word = gWorldState.flagBanks[6][id >> 5];
    if (word & (1 << (id & 0x1F))) {
        fx->flags |= 1;
        Shot_HideAndFree(fx);
    }
}

/* A task that plays one of two sounds, picked at random, each time it is triggered and ends when its time is up.
   File 2 only. */
void func_005541A0(SoundFx *fx) {
    switch (fx->state) {
    case 0:
        fx->state++;
        fx->visible = 1; /* drawn */
        break;
    }
    if (fx->trigger != 0) {
        fx->trigger = 0;
        request_bank2_sound_remapped(fx->pos, (random_number(1) & 1) + 0x88);
    }
    /* @bug: the trigger was cleared just above, so its test here never holds and only the timer ends the task. */
    if (fx->trigger != 0 || --fx->timer <= 0) {
        fx->flags |= 1;
        Shot_HideAndFree(fx);
    }
}

/* A task that follows an effect and, the first time its height falls to the watched level, plays one of two sounds
   where it is.
   File 2 only. */
void Task_SoundWhenEffectDrops(FollowTask *t) {
    Obj250L *fx;
    Vec3 at;

    switch (t->state) {
    case 0:
        fx = Effect_FindByKind(t->id);
        t->owner = fx;
        t->prevY = fx->pos.y;
        t->state++;
    case 1:
        fx = t->owner;
        flmatGetTrans((f32 *)&at, (f32 *)fx->mtx);
        at.x += fx->pos.x;
        at.y += fx->pos.y;
        at.z += fx->pos.z;
        if (fx->pos.y <= t->level && t->prevY > t->level) {
            request_bank2_sound_remapped((f32 *)&at, t->sound + (random_number(1) & 1));
        }
        t->prevY = fx->pos.y;
        break;
    default:
        Task_Free(t);
        break;
    }
}

/* A task that follows an effect and plays one of two sounds when the effect's stage counter reaches the watched
   number.
   File 2 only. */
void Task_SoundAtEffectStage(FollowTask *t) {
    Vec3 at;

    switch (t->state) {
    case 0:
        t->owner = Effect_FindByKind(t->id);
        t->state++;
    case 1:
        if (FIELD(t->owner, s16, 0xF6) == (u32)t->level) {
            /* @bug: `at` is never set, so the sound plays wherever the stack says. */
            request_bank2_sound_remapped((f32 *)&at, t->sound + (random_number(1) & 1));
        }
        break;
    default:
        Task_Free(t);
        break;
    }
}

/* Starts effect 0x41 at a bone of the actor at the actor's own height, scaled by `scale` unless that is 1.
   File 2 only. */
void Effect_Spawn41AtBone(Actor *o, s32 bone, f32 scale) {
    f32 at[3];
    Obj250L *fx;
    Slot1468 *model = o->model;

    at[0] = ((FlBone **)model->blockTable)[bone]->world[3][0];
    at[1] = o->pos[1];
    at[2] = ((FlBone **)model->blockTable)[bone]->world[3][2];
    fx = Effect_Spawn(NULL, at, -1, 0x41, 0, 0x1A193,
        Effect_UpdateSimple);
    if (fx != NULL && scale != 1.0f) {
        fx->velocity[2] = scale;
        fx->velocity[1] = scale;
        fx->velocity[0] = scale;
    }
}

/* Puts effect 0x89 just above the floor below a point, but only where that floor is of kind 0x81.
   File 2 only. */
void spawn_surface_effect89(f32 *pos) {
    Vec3 p;
    u8 kind;
    Obj250L *fx;

    p = *(Vec3 *)pos;
    p.y += 300.0f;
    p.y = Coll_GetFloorHeight((f32 *)&p, &kind, 0x81);
    if (kind == 0x81) {
        p.y += 2.0f;
        fx = Effect_Spawn(NULL, (f32 *)&p, 0xFF, 0x89, 0, 0x1A193,
            Effect_UpdateSimple);
        if (fx != NULL) {
            fx->unk23E = 0x80;
            Effect_SetDefaultTint(fx);
        }
    }
}

/* Puts a tinted effect (0x1E, 300 frames) just above the floor of kind 0x81 below a point, when the character
   stands at or below that floor.
   File 2 only. */
void Effect_SpawnTintedAtSurface(DrawObjFull *t, f32 *pos) {
    Vec3 p;
    u8 kind;
    Obj250L *fx;

    p = *(Vec3 *)pos;
    p.y += 200.0f;
    p.y = Coll_GetFloorHeight((f32 *)&p, &kind, 0x81);
    if (kind == 0x81 && t->pos[1] <= p.y) {
        p.y += 3.0f;
        fx = Effect_Spawn(NULL, (f32 *)&p, 0xFF, 0x1E, 0, 0x1A193,
            Effect_UpdateThenFadeOut);
        if (fx != NULL) {
            Effect_SetTint(fx, D_00239CF0, 0.0f, 0.0f);
            fx->scale = D_00239D80;
            fx->unk23E |= 0x100;
            fx->timer0 = 0;
            fx->timer3 = 0x12C;
            fx->unkF0 = D_00239CCC;
        }
    }
}

/* Starts an effect like Effect_SpawnWithDelay and then scales it and tints it, each only when asked.
   File 2 only. */
void Effect_StartScaledAndTinted(s32 id, Mat44 *m, f32 *ofs, s16 life, f32 scale, f32 *tint) {
    Obj250L *fx;

    fx = Effect_SpawnWithDelay(id, m, ofs, life);
    if (fx != NULL) {
        if (scale != 1.0f) {
            fx->velocity[2] = scale;
            fx->velocity[1] = scale;
            fx->velocity[0] = scale;
            fx->unk23E = 4;
        }
        if (tint != NULL) {
            Effect_SetTint(fx, tint[0], tint[1], tint[2]);
            if (tint[3] != 1.0f) {
                fx->unk23E |= 0x100;
                fx->scale = tint[3];
            }
        }
    }
}

/* Starts effect `id` at an offset from a matrix, or at the origin. A `life` other than 0 delays the start by that
   many frames. Returns the effect.
   File 2 only. */
Obj250L *Effect_SpawnWithDelay(s32 id, Mat44 *m, f32 *ofs, s16 life) {
    f32 zero[3] = {0.0f, 0.0f, 0.0f};
    Obj250L *fx;

    if (ofs == NULL) {
        ofs = zero;
    }
    fx = Effect_Spawn(m, ofs, gEffectMasks[id], id, 0, 0x1A193,
        life != 0 ? (void *)Effect_WaitThenStart : (void *)Effect_UpdateSimple);
    if (fx != NULL) {
        fx->timer0 = life;
    }
    return fx;
}

/* Starts effect 0x6D at a point and, with it, a second effect that waits a random 0 to 9 frames.
   File 2 only. */
void Effect_StartPairAtPoint(f32 *pos) {
    Obj250L *fx;

    Effect_Spawn(NULL, pos, D_0071F5AD[0], 0x6D, 0, 0x1A193,
        Effect_UpdateStandard);
    if ((fx = Effect_AllocForId(0x75)) != NULL) {
        fx->active = 1;
        fx->visible = 0; /* not drawn */
        fx->update = func_00563A60;
        fx->draw = Actor_DrawByKind;
        fx->kind = 0x35;
        fx->pos = *(Vec3 *)pos;
        fx->timer0 = fx->timer1 = random_number(1) % 10;
    }
}

/* Starts three effects around a point: one 30 units above it and two at it, the second held back for 3 frames.
   File 2 only. */
void Effect_StartThreeAroundPoint(f32 *pos) {
    Vec3 high;
    Obj250L *fx;

    high = *(Vec3 *)pos;
    high.y += 30.0f;
    Effect_SpawnStandard(NULL, (f32 *)&high, D_0071F5C7[0], 0x87, 0,
        0x1A193);
    Effect_SpawnStandard(NULL, pos, D_0071F5D2[0], 0x92, 0, 0x1A193);
    fx = Effect_SpawnStandard(NULL, pos, D_0071F5D2[0], 0x92, 0,
        0x1A193);
    if (fx != NULL) {
        fx->timer0 = 3;
    }
}
