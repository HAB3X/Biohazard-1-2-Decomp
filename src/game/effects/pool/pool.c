// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > effects > pool > pool.c */
/* The pool of effects (the visual effects on screen): its two lists, taking an effect from it and starting one from
   its definition.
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
#include "effect_pool.h"
#include "collection_f2.h"
#include "dog_f1.h"
#include "game_types.h"
#include "game_effects_shared_types.h"

#ifdef VERSION_F2   /* File 2 names the things' draw function by its code address */
void Actor_DrawByKind(void *obj);
#define D_00341EB0 Actor_DrawByKind
#endif


typedef struct {
    u8 unk0;
    u8 unk1;            /* 0x1 */
    s16 unk2;           /* 0x2 */
    s32 unk4;           /* 0x4 */
    void *owner;        /* 0x8 */
    f32 colour[4];      /* 0x0C: its effect's */
    u8 unk1C[0x24 - 0x1C];
    f32 pos[3];         /* 0x24 */
} EffectPart;

/* partIds and parts as one table (the original walks both from one base register). */
typedef struct {
    s16 ids[16];
    EffectPart *parts[16];
} PoolEffectPartTab;

/* An effect part as its pool holds it (EffectPart is its start). */
typedef struct {
    s8 used;
    u8 unk1[0x6F];
} EffectPartSlot;

extern Obj250L *D_0023BDC8;     /* the free list */
extern Obj250L *D_0023BDC4;
extern Obj250L *gRenderWorkTail[2];  /* each list's last */
extern Obj250L *gRenderWorkHead[2];  /* each list's first */
extern u8 D_00363950[];
extern u8 Effect_DrawQueuedPart[];

/* Written this way so it rebuilds the original exactly; the game plays the same. match: s32, because callers extend
   their s16 id for the call. */
s16 Effect_FindModelIndex();
#ifdef VERSION_F2   /* File 2 has its own, which also sets the matrix */
#define Effect_ResetScaleAndColour Effect_ResetModelAndScale
#else
#endif
EffectPart *Effect_TakePart(void);
void Effect_FreePart(EffectPart *e);
void Effect_FindDefinition(s32 unused, void **out, s32 n);
void Effect_UpdateStandard(Obj250L *p);

/* Takes a free effect from the pool and puts it in list 0 or 1 (where: 0 first, 1 last, 2 after at, 3 before at),
   cleared and numbered. Every effect starter calls it. Returns NULL when the pool is empty.
   An effect is one visual effect on screen, made of parts (each a small model or picture).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
Obj250L *Effect_Alloc(Obj250L *at, u8 list, s8 where) {
    Obj250L *p = NULL;

    /* D_0023BDC0 counts the free effects; D_0023BDC8 is the first of them. Each list also has a running number
       (D_0023BDCC) that the new effect takes, and the effect notes 6 or 7 by its list (what reads that is not known
       yet). */
    if (D_0023BDC0 != 0) {
        p = D_0023BDC8;
        D_0023BDC8 = p->prev;
        if (--D_0023BDC0 == 0) {
            D_0023BDC4 = NULL;
        }
        memset(p, 0, sizeof(Obj250L));
        p->unk6 = D_0023BDCC[list];
        p->unk2 = list + 6;
        p->list = list;
        D_0023BDCC[list]++;
        switch (where) {
        case 0:
            Effect_LinkAtHead(p, list);
            break;
        case 1:
            Effect_LinkAtTail(p, list);
            break;
        case 2:
            Effect_LinkAfter(at, p, list);
            break;
        case 3:
            Effect_LinkBefore(at, p, list);
            break;
        }
    }
    return p;
}

#pragma push
#pragma optimization_level 4

/* Puts effect p first in list (Effect_Alloc, where 0).
   Code note: built with the compiler's optimisation set to level 4 (the #pragma lines), as the original was; at the
   file's usual setting this and the next function come out 2 steps longer. match: optimization level 4.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Effect_LinkAtHead(Obj250L *p, u8 list) {
    if (gRenderWorkHead[list] == NULL && gRenderWorkTail[list] == NULL) {
        gRenderWorkTail[list] = p;
        gRenderWorkHead[list] = p;
        return;
    }
    p->prev = NULL;
    p->next = gRenderWorkHead[list];
    gRenderWorkHead[list]->prev = p;
    gRenderWorkHead[list] = p;
}

#pragma pop

#pragma push
#pragma optimization_level 4

/* Puts effect p last in list (Effect_Alloc, where 1).
   Code note: built at optimisation level 4, as Effect_LinkAtHead is. match: optimization level 4.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Effect_LinkAtTail(Obj250L *p, u8 list) {
    if (gRenderWorkHead[list] == NULL && gRenderWorkTail[list] == NULL) {
        gRenderWorkTail[list] = p;
        gRenderWorkHead[list] = p;
        return;
    }
    p->next = NULL;
    p->prev = gRenderWorkTail[list];
    gRenderWorkTail[list]->next = p;
    gRenderWorkTail[list] = p;
}

#pragma pop

/* Puts effect p just before effect at in list (Effect_Alloc, where 3).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Effect_LinkBefore(Obj250L *at, Obj250L *p, u8 list) {
    if (at->prev == NULL) {
        p->prev = NULL;
        p->next = at;
        at->prev = p;
        gRenderWorkHead[list] = p;
    } else {
        p->prev = at->prev;
        p->next = at;
        at->prev->next = p;
        at->prev = p;
    }
}

/* Puts effect p just after effect at in list (Effect_Alloc, where 2).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Effect_LinkAfter(Obj250L *at, Obj250L *p, u8 list) {
    if (at->next == NULL) {
        p->next = NULL;
        p->prev = at;
        at->next = p;
        gRenderWorkTail[list] = p;
    } else {
        p->prev = at;
        p->next = at->next;
        at->next->prev = p;
        at->next = p;
    }
}

/* Takes a new effect of model id, last in list 0, with its scale and colour reset. Returns NULL when that model is
   not loaded or the pool is empty. The effect starters call it.
   Name: worked out from what it does.
   How the games differ: File 2's reset (Effect_ResetModelAndScale) also sets the matrix.
   Games: Both games.
   Versions: Japanese. */
Obj250L *Effect_AllocForId(s16 id) {
    Obj250L *p;
    s16 k = Effect_FindModelIndex(id);

    if (k != -1) {
        if ((p = Effect_Alloc(NULL, 0, 1)) != NULL) {
            Effect_ResetScaleAndColour(p, k);
        }
        return p;
    }
    return NULL;
}

/* Starts effect p from its definition as it appears: sets its timers and makes a part for each part the definition
   lists, while free parts last. mask has one on/off bit for each part: a part whose bit is off is hidden (the part's
   switch 0x800 is set). The effect starters call it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Effect_InitParts(Obj250L *p, EffectDef *def, EffectPartDef *parts, s32 mask) {
    PoolEffectPartTab *tab = (PoolEffectPartTab *)p->partIds;
    EffectPart *e;
    s32 i;

    p->active = 1;
    p->timer0 = 0;
    p->unk240 = p->timer1 = def->unk12;
    p->timer2 = 0;
    p->timer3 = 0;
    p->nparts = 0;
    /* End mode 1: the effect frees itself when its time runs out (a starter may change it). Then note the effect data
       block all effects are read from (D_00363950) and where its animation data starts. */
    p->unk1FF = 1;
    p->unk1F4 = D_00363950;
    p->unk1F8 = *(s32 *)((u8 *)p->unk1F4 + 0x18);
    for (i = 0; i < def->nparts; i++, parts++) {
        if ((e = Effect_TakePart()) != NULL) {
            e->owner = p;
            e->unk2 = Effect_FindModelIndex(parts->unk4);
            e->unk1 = parts->unk5;
            e->unk4 = p->flags;
            if (!(mask & (1 << i))) {
                e->unk4 |= 0x800;
            }
            tab->ids[i] = parts->unk6;
            p->nparts++;
        } else {
            tab->ids[i] = -1;
        }
        tab->parts[i] = e;
    }
}

/* Gives effect p's parts back to the pool when the effect ends. The effect updates call it on their last frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Effect_ReleaseParts(Obj250L *p) {
    PoolEffectPartTab *tab = (PoolEffectPartTab *)p->partIds;
    s32 i;

    for (i = 0; i < p->nparts; i++) {
        Effect_FreePart(tab->parts[i]);
    }
}

#pragma push
#pragma opt_common_subs off

/* NOT USED BY FILE 2: its own is in game/effects/pool/pool_f2.c. */
/* Moves part e of effect o by s game units toward the camera, and keeps that as where the effect is drawn, so it
   shows in front of what it sits on. The delayed-effect updates call it once a frame.
   Code note: built with one of the compiler's shortcuts switched off (the #pragma lines), as the original was, so it
   rebuilds exactly. match: common-subexpression removal off.
   Name: worked out from what it does.
   How the games differ: File 2 uses its own copy in pool_f2.c.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_PushPartTowardCamera(Obj250L *o, EffectPart *e, f32 s) {
    f32 dir[4];

    PointToPoint(dir, gCameraPos, e->pos);
    Vec3_AddScaledDirection(s, dir, e->pos, o->unk1E4);
    e->pos[0] = o->unk1E4[0];
    e->pos[1] = o->unk1E4[1];
    e->pos[2] = o->unk1E4[2];
}

#pragma pop

/* NOT USED BY FILE 2: its own is in game/effects/pool/pool_create_child_f2.c. */
/* Starts a new effect id (variant variant) with flags and its own update: at ofs, or at ofs measured from a turned
   and placed starting point m when one is given (m is a matrix, a grid of numbers that holds a turn and a place; the
   effect keeps a copy). mask says which of its parts show. It always adds the switches 0x8000 (drawn in the 3D world,
   not as a flat picture) and 0x2000 (its parts are drawn, and freed at the end, one by one). Returns the effect, or
   NULL when it cannot be made. The effect starters for items, characters and rooms call it.
   Name: worked out from what it does.
   How the games differ: File 2 uses its own copy in pool_create_child_f2.c.
   Games: File 1 only.
   Versions: Japanese. */
Obj250L *Effect_Spawn(Mat44 *m, f32 *ofs, s32 mask, s16 id,
    s32 variant, s32 flags, void *update) {
    void *def[2];
    EffectDef *d;
    EffectPartDef *parts;
    Obj250L *p;

    if ((p = Effect_AllocForId(id)) != NULL) {
        Effect_SelectVariant(p, id, variant);
        Effect_FindDefinition((s32)p, def, (u16)p->unk206);
        d = def[0];
        parts = def[1];
        p->update = update;
        p->unk4 = 0;
        p->draw = Effect_DrawQueuedPart;
        p->ofs[0] = ofs[0];
        p->ofs[1] = ofs[1];
        p->ofs[2] = ofs[2];
        p->mtx = NULL;
        if (m != NULL) {
            flmatCopy(&p->mtxCopy, m);
            p->mtx = &p->mtxCopy;
        }
        p->flags = flags | 0xA000;
        Effect_InitParts(p, d, parts, mask);
    }
    return p;
}

/* Starts an effect as Effect_Spawn does, with the standard update (Effect_UpdateStandard). The effect starters for
   items, characters and floors call it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
Obj250L *Effect_SpawnStandard(Mat44 *m, f32 *ofs, s32 mask, s16 id,
    s32 variant, s32 flags) {
    return Effect_Spawn(m, ofs, mask, id, variant, flags,
        Effect_UpdateStandard);
}

/* Runs one frame of every effect in list (Effect_UpdateAll runs lists 0 and 1 once a frame).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Effect_UpdateList(u8 list) {
    Obj250L *p;

    for (p = gRenderWorkHead[list]; p != NULL; p = p->next) {
        ((void (*)(Obj250L *))p->update)(p);
    }
}

/* Takes a free effect part from the pool of 256 parts; NULL when none is free. Effect_InitParts calls it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
EffectPart *Effect_TakePart(void) {
    EffectPartSlot *p;
    s32 i;

    if (D_0023BDBC == 0) {
        return NULL;
    }
#ifdef VERSION_F2
    p = FIELD(&gOptions, EffectPartSlot *, 0x90);
#else
    p = (EffectPartSlot *)gOptions.unk84;
#endif
    for (i = 0; i < 256; i++, p++) {
        if (p->used == 0) {
            p->used = 1;
            D_0023BDBC--;
            return (EffectPart *)p;
        }
    }
    return NULL;
}

/* Starts an effect last in list, with update, its kind number b and owner. It is drawn as a whole by
   Actor_DrawByKind (the code that draws one actor by its kind; D_00341EB0 here) instead of part by part. The room's
   colour and texture effects start this way (Room_StartColourEffects, Room_StartTextureEffects).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Effect_SpawnWithOwner(void *owner, void *update, s32 b, u8 list) {
    Obj250L *e = Effect_Alloc(NULL, list, 1);

    if (e != NULL) {
        e->active = 1;
        e->update = update;
        e->unk4 = b;
        e->draw = D_00341EB0;
        /* The owner goes in the effect's owner slot (0x28 of its record). */
        FIELD(e, void *, 0x28) = owner;
    }
}
