// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > not sorted yet > item_and_owner_effects.c */
/* Effects on items and their owners: the poisoned player's effect, the effects some items carry where they lie, an
   effect that follows an actor, the set-up of a model-tint effect, and three small shot steps (one starts the orange
   light).
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "item.h"
#include "game.h"
#include "gamedecl.h"
#include "vu0.h"
#include "batch_gameplay_step.h"
#include "effect_pool.h"
#include "g_mutant_actions.h"
#include "engine_maths_decls.h"
#include "game_effects_pool_decls.h"
#include "game_types.h"
#include "game_weapons_decls.h"
#include "game_not_sorted_yet_decls.h"
#include "item_and_owner_effects_decls.h"
#ifdef VERSION_F2
#include "item_and_owner_effects_f2_names.h"
#endif

#ifdef VERSION_F2   /* File 2 names the things' draw function by its code address */
void Actor_DrawByKind(void *obj);
#define D_00341EB0 Actor_DrawByKind
#endif

typedef struct {
    u8 unk0[4];
    u8 unk4;            /* 0x4 */
    u8 unk5;            /* 0x5 */
    u8 unk6;            /* 0x6 */
    u8 unk7;
} EffectPartDef;        /* 0x8 */

typedef struct {
    u16 id;             /* the effect */
    u8 unk2[2];
    u32 flags;
} EffectKindF;

extern EffectKindF D_006D5660[];
void Shot_HideAndFree(Obj250L *e);
void create_orange_light_task(void *owner, Vec3 *pos);
Obj250L *Effect_AllocForId(s16 id);
void Effect_InitParts(Obj250L *p, EffectDef *def, EffectPartDef *parts, s32 mask);
void Effect_FindDefinition(s32 unused, void **out, s32 n);

/* Starts the effect a poisoned player carries (effect 7, kind 0x15): it waits 0 to 15 frames, then
   Effect_SpawnUnderOwnerPeriodically runs it every frame. set_status_bit_or_start_poison calls it when a player is
   poisoned, and Players_RoomStart when a poisoned player enters a room.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Effect_NewPoisonEffect(DrawObjFull *player) {
    Obj250L *p;

    if ((p = Effect_AllocForId(7)) != NULL) {
        Effect_SelectVariant(p, 7, -1);
        p->active = 1;
        p->visible = 0; /* not drawn */
        p->update = Effect_SpawnUnderOwnerPeriodically;
        p->draw = D_00341EB0;
        p->kind = 0x15;
        p->unk4 = 0;
        p->target = player;
        p->timer0 = (s16)random_number(1) & 0xF;
    }
}

/* Starts the effect that some items carry where they lie, on the item's model: the Firebomb (ITEM_FIREBOMB), thing
   0x3200, the Pesticide Spray, the Flame Spray (two effects), the First Aid Spray and the Stun Rod, each with its
   own effect and offset. quiet 0 starts thing 0x3200's effect at once. ItemActor_New calls it when an item's model
   is made.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Item_SpawnPickUpEffect(ItemObj *o, s8 quiet) {
    Mat44 m;
    f32 ofs[3];
    s8 kind;
    s16 n;
    Obj250L *e;
    Obj250L *e2;

    e = NULL;
    {   /* (an inlined byte-wise clear, as in many of the game's functions) */
        u8 *q = (u8 *)ofs;
        s32 k = sizeof(ofs);

        if (q != NULL) {
            do {
                *q++ = 0;
            } while (--k != 0);
        }
    }
    n = 0;
    if (o == NULL) {
        return;
    }
    flmatInit(&m);
#ifndef VERSION_F2
    flmatCopy33(&m, (Mat44 *)o->mat);
#endif
    switch (o->id) {
    case 0x72:
        ofs[1] = D_00239CE8;
        e = Effect_Spawn(
            &m, ofs, 0, 0x27, 0, 0x1A193,
            VER(update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate,
                func_00628FB0));
        kind = 0;
        n = 1;
        break;
    case VER(0x3200, 0x2B01):
        ofs[1] = -1.0f;
        e = Effect_Spawn(
            &m, ofs, 0xFFFF, 0x7F, 0, 0x1A193,
            VER(update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate,
                func_00628FB0));
        kind = 6;
        n = 1;
        if (quiet == 0) {
            e->timer2 = e->timer1;
            e->timer1 = 2;
        }
        break;
    case 0x1C:
        ofs[1] = D_00239D00;
        ofs[2] = D_00239D04;
        e = Effect_Spawn(
            &m, ofs, 0, 0x44, 0, 0x1A193,
            VER(update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate,
                func_00628FB0));
        kind = 3;
        n = 0xE;
        break;
    case 0x1D:
        ofs[1] = D_00239D08;
        ofs[2] = 3.5f;
        e2 = Effect_Spawn(
            &m, ofs, 0, 0x40, 0, 0x1A193,
            VER(update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate,
                func_00628FB0));
        if (e2 != NULL) {
            e2->target = o;
            e2->unk1FF = 4;
            e2->unk234 = o->id;
            e2->unk23C = 0x15;
        }
        ofs[1] = D_00239D00;
        ofs[2] = D_00239D04;
        e = Effect_Spawn(
            &m, ofs, 0x20, 0x3F, 0, 0x1A193,
            VER(update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate,
                func_00628FB0));
        kind = 3;
        n = 0x4E;
        break;
    case 0x135:
        ofs[1] = D_00239D00;
        ofs[2] = D_00239D04;
        e = Effect_Spawn(
            &m, ofs, 0, 0x43, 0, 0x1A193,
            VER(update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate,
                func_00628FB0));
        kind = 3;
        n = 0xE;
        break;
    case 0x75:
        ofs[0] = D_00239D0C;
        ofs[1] = D_00239D10;
        e = Effect_Spawn(
            &m, ofs, 0, 0x91, 0, 0x1A193,
            VER(update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate,
                func_00628FB0));
        kind = 5;
        if (e != NULL) {
            e->unkEC = 10.0f;
        }
        n = 0xA5;
        break;
#ifdef VERSION_F2
    case 0x1E:
        ofs[0] = -8.0f;
        e = Effect_Spawn(
            &m, ofs, 0, 0x91, 0, 0x1A193,
            VER(update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate,
                func_00628FB0));
        kind = 7;
        if (e != NULL) {
            e->unkEC = 10.0f;
        }
        n = 0xED;
        break;
    case 0xA1:
        e = Effect_Spawn(
            &m, ofs, D_0071F599[0], 0x59, 0, 0x1A193,
            VER(update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate,
                func_00628FB0));
        kind = 1;
        n = 1;
        break;
    case 0x2CF7:
        if (quiet == 1) {
            e = Effect_Spawn(
                &m, ofs, D_0071F5A0[0], 0x60, 0, 0x1A193,
                VER(update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate,
                    func_00628FB0));
            if (e != NULL) {
                e->pos.y = 5.0f;
            }
            kind = 1;
            n = 1;
        }
        break;
#endif
    }
    if (e != NULL) {
        e->kind = 0x1C;
        e->target = o;
        e->unk1FF = kind;
        e->unk234 = o->id;
        e->unk23C = n;
    }
}

/* Starts effect n that follows an actor (kind 0x32, run by Effect_SpawnCharacterSplashes), except for the forms of
   thing kind 1 flagged in their table. The start steps of zombies, the queen leech, the gamma hunter and Neptune
   call it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Actor_StartFollowEffect(Thing *t, s8 n) {
    Obj250L *p;

    if (t->kind == 1 && gThingKinds[1].defs[t->def].unk5 == 1) {
        return;
    }
    p = Effect_Alloc(NULL, 0, 1);
    if (p != NULL) {
        p->active = 1;
        p->visible = 0; /* not drawn */
        p->update = Effect_SpawnCharacterSplashes;
        p->draw = D_00341EB0;
        p->kind = 0x32;
        p->unk4 = n;
        p->target = t;
    }
}

/* Sets an effect up as one of an owner's model-tint effects (kind 0xF): row k of D_006D5660 gives the effect and its
   flags, b is its form, and JointEffect_Update runs it. create_three_model_works and Effect_UpdateModelWork call it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Effect_InitOwnerEffect(Obj250L *p, s32 k, s32 b, DrawObjFull *owner) {
    void *def[2];

    p->kind = 0xF;
    p->unk4 = k;
    p->unk5 = b;
    p->update = JointEffect_Update;
    p->draw = NULL;
    p->unk32[0] = 0;
    p->unk32[1] = owner->character;
    p->flags = D_006D5660[k].flags;
    p->target = owner;
    Effect_SelectVariant(p, D_006D5660[k].id, 0);
    Effect_FindDefinition((s32)p, def, (u16)p->unk206);
    Effect_InitParts(p, def[0], def[1], (p->flags & 0x800) ? 0 : -1);
    FIELD(p, void *, 0x98) = owner;
}

/* On its first frame it takes its owner's position as its own, then after 10 frames (a third of a second) it ends.
   It is a shot step: Shot_Update runs it every frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Effect_HoldThenFree(Obj250L *e) {
    switch (e->act[0]) {
    case 0:
        e->act[0]++;
        e->timer0 = 10;
        *(Vec3 *)e->ofs = *(Vec3 *)FIELD(e, DrawObjFull *, 0x28)->pos;
        break;
    case 1:
        if (--e->timer0 <= 0) {
            Shot_HideAndFree(e);
        }
        break;
    }
}

/* On its first frame it moves 400 game units back along z; after that its timer goes down one a frame while byte
   0x116 is clear. It is a shot step: Shot_Update runs it every frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Effect_OffsetThenCountdown(Obj250L *e) {
    switch (e->act[0]) {
    case 0:
        e->act[0]++;
        e->pos.z -= 400.0f;
        break;
    case 1:
        if (FIELD(e, u8, 0x116) == 0) {
            e->timer0--;
        }
        break;
    }
}

/* On its first frame it hides itself, starts effect 0x55 at its place and the orange light task there for its owner
   (create_orange_light_task); 75 frames later (2.5 seconds at 30 a second) it ends. It is a shot step: Shot_Update
   runs it every frame.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Effect_StepOrangeLight(Obj250L *e) {
    if (e->act[0] == 0) {
        e->act[0] = 1;
        e->visible = 0; /* not drawn */
        Effect_SpawnStandard(NULL, &e->pos.x, gEffectMasks[0x55],
                0x55, 0, 0x1A193);
        e->timer3 = 0x4B;
        e->timer0 = 0x4B;
        create_orange_light_task(FIELD(e, void *, 0x28), &e->pos);
    }
    if (e->timer0-- < 0) {
        e->act[0]++;
        FIELD(e, u8, 0x115) |= 1;
        Shot_HideAndFree(e);
    }
}
