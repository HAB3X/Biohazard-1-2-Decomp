/* FILE 2 ONLY | game > not sorted yet > effect_drops_and_sound_tasks_f2.c */
/* File 2's effect starters (on the water, at a bone, at a point, around a point, scaled and tinted) and the small
   shot steps and room sound tasks that drop a thing or play a sound when triggered, when an effect drops through a
   height or reaches a stage.
   Games: File 2 only.
   Versions: Japanese. */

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

/* Drops a thing straight down 51 game units a frame from below its owner (Effect_StartBelowActor sets it there on
   its first frame). Once it is below the floor it plays bank-12 sound 1 at that spot and ends. It is a shot step:
   Shot_Update runs it every frame.
   Games: File 2 only.
   Versions: Japanese. */
void func_00553FE0(FallTask *t) {
    Thing *owner = t->owner;
    u8 kind;

    switch (t->state) {
    /* first frame: start below the owner (falls through) */
    case 0:
        t->state++;
        Effect_StartBelowActor(t);
    /* every frame: fall 51 game units; under the floor, play the sound and end */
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

/* Plays bank-2 sound 0x36 at its place each time something triggers it, at most once every 15 frames (half a second
   at 30 a second), and ends when its event flag (gWorldState.flagBanks[6]) is set. It is a shot step: Shot_Update
   runs it every frame.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Plays bank-2 sound 0x88 or 0x89, picked at random, at its place each time something triggers it, and ends when its
   timer (frames, 30 a second) runs out. It is a shot step: Shot_Update runs it every frame.
   Games: File 2 only.
   Versions: Japanese. */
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

/* A room sound task that follows an effect (found by its kind): each time the effect's height falls through the
   watched level, it plays one of two bank-2 sounds (sound or sound + 1, at random) where the effect is.
   Task_StartRoomSoundA and Task_StartRoomSoundB start it through the code at 0x005AAE20; it then runs every frame.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Task_SoundWhenEffectDrops(FollowTask *t) {
    Obj250L *fx;
    Vec3 at;

    switch (t->state) {
    /* first frame: find the effect (falls through) */
    case 0:
        fx = Effect_FindByKind(t->id);
        t->owner = fx;
        t->prevY = fx->pos.y;
        t->state++;
    /* every frame: play a sound when the effect drops through the level */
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

/* A room sound task that follows an effect (found by its kind): while the effect's stage counter (bytes 0xF6) equals
   the watched number, it plays one of two bank-2 sounds (sound or sound + 1, at random). Task_StartRoomSoundA and
   Task_StartRoomSoundB start it through the code at 0x005AAE20; it then runs every frame.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Task_SoundAtEffectStage(FollowTask *t) {
    Vec3 at;

    switch (t->state) {
    /* first frame: find the effect (falls through) */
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

/* Starts effect 0x41 under a bone of an actor: at the bone's place across the floor, at the actor's own height,
   scaled by scale unless that is 1. Actor_StartBoneEffectOnFrame (an animation event) and three other pieces of code
   (0x005EC680, 0x005ED090, 0x0067C850) call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Starts effect 0x89 on the water below a point: it looks down from 300 game units above the point for a floor of
   kind 0x81 (water) and, only if it finds water, starts the effect 2 game units above it with the default tint.
   Enemy_SpawnFloorEffectAtFrame (an animation event), RustedRods_StartDropAhead and the code at 0x0058DBF0 call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Starts a tinted effect 0x1E on the water below a point, when the character stands no higher than the water: it
   looks down from 200 game units above the point for a floor of kind 0x81 (water), starts the effect 3 game units
   above it, keeps it 300 frames (10 seconds at 30 a second) and then fades it. Character motion events call it
   (MotEvent_Effect), and so does Effect_HitOnRandomBodyPart.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Starts an effect as Effect_SpawnWithDelay does, then scales it when scale is not 1, and tints it when a tint is
   given (its fourth number, when not 1, sets the effect's size too). The code at 0x00653900, 0x0065CA90, 0x00709870
   and 0x00710D60 calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Starts effect id at an offset from a matrix's place (no offset when ofs is NULL). A life other than 0 holds the
   start back by that many frames (30 a second). Answers the effect, or NULL when the pool is full.
   Effect_StartScaledAndTinted and Effect_SpawnScaled call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Starts effect 0x6D at a point and, with it, effect 0x75 (kind 0x35, run by Effect_UpdateFragmentShower), which waits
   a random 0 to 9 frames. The code at 0x0062AF50 and 0x0062B160 calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Effect_StartPairAtPoint(f32 *pos) {
    Obj250L *fx;

    Effect_Spawn(NULL, pos, D_0071F5AD[0], 0x6D, 0, 0x1A193,
        Effect_UpdateStandard);
    if ((fx = Effect_AllocForId(0x75)) != NULL) {
        fx->active = 1;
        fx->visible = 0; /* not drawn */
        fx->update = Effect_UpdateFragmentShower;
        fx->draw = Actor_DrawByKind;
        fx->kind = 0x35;
        fx->pos = *(Vec3 *)pos;
        fx->timer0 = fx->timer1 = random_number(1) % 10;
    }
}

/* Starts three effects at a point: 0x87 30 game units above it and two of 0x92 at it, the second held back for 3
   frames (0.1 seconds). The code at 0x006825F0 calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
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
