/* BOTH GAMES | game > effects > effect_room_lights_and_followers.c */
/* Effects: the keyframes of a room's light effects, effects that show only in some scenarios or rooms, surface
   effects, and effects that follow a character or wait before they start.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "object.h"
#include "enemy.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "room.h"
#include "savedtarget.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "vu0.h"
#include "talkcond.h"
#include "job.h"
#include "effect_pool.h"
#include "enemy_ai.h"
#include "game_effects_pool_decls.h"
#include "game_types.h"
#include "game_effects_decls.h"
#include "game_effects_shared_types.h"
#include "enums/actor_type.h"
#include "effect_room_lights_and_followers_decls.h"

extern u8 Effect_DrawQueuedPart[];
Obj250L *Effect_AllocForId(s16 id);
u16 RoomSound_FindAtPoint(const f32 *pos);
void Effect_FindDefinition(s32 unused, void **out, s32 n);
void Effect_InitParts();
void Effect_UpdateStandard(Obj250L *p);

typedef struct {
    u8 kind;            /* 0x00 */
    u8 flags;           /* 0x01: 1 ..., 2 ..., 4 ..., 8 a blink, 0x10 its own matrix */
    u8 mtx;             /* 0x02: the room matrix it follows */
    u8 unk3;            /* 0x03 */
    u8 unk4;
    u8 blink[2];        /* 0x05 */
    u8 unk7;            /* 0x07 */
    u16 unk8;           /* 0x08 */
    u16 unkA;           /* 0x0A */
    u8 unkC[0x1C - 0xC];
    s32 unk1C;          /* 0x1C */
    f32 unk20[2];       /* 0x20 */
    f32 range[2];       /* 0x28: (flag 0x20) its fade by distance (camera_halfspace_ramp) */
} EffectRoomLight;            /* 0x30 */

/* A part of a light, a group of parts and a key of one of its channels (a value and its frame). */

typedef struct {
    s16 a;
    s16 b;              /* 0x2: (the last of a run) its frames */
} LightKey;

typedef struct {
    u8 unk0[8];
    LightGroup *groups; /* 0x08 */
    LightPart *parts;   /* 0x0C */
    LightKey *keys;     /* 0x10 */
    u8 unk14[0x18 - 0x14];
    s32 unk18;          /* 0x18 */
} LightDef;

/* A light effect as RoomLight_StartEffect sets it up (an Obj250L). */
typedef struct {
    s8 active;          /* 0x000 */
    s8 visible;         /* 0x001 */
    u8 unk2[2];
    u8 unk4;
    u8 index;           /* 0x005: its number among the room's lights */
    u8 unk6[2];
    u8 state;           /* 0x008 */
    u8 step;            /* 0x009 */
    u8 unkA[2];
    s16 timer;          /* 0x00C: the blink's */
    s16 period;         /* 0x00E */
    s16 blinkA;         /* 0x010 */
    s16 blinkB;         /* 0x012 */
    void *update;       /* 0x014 */
    void *draw;         /* 0x018 */
    u8 unk1C[0x24 - 0x1C];
    EffectRoomLight *light;   /* 0x024 */
    u8 unk28[0x30 - 0x28];
    u8 mtxId;           /* 0x030 */
    u8 unk31;
    u8 group;           /* 0x032: its group in def + 1 (0: none) */
    u8 unk33[5];
    f32 pos[3];         /* 0x038 */
    f32 ofs[3];         /* 0x044 */
    Mat44 own;          /* 0x050 */
    s16 rot[3];         /* 0x090 */
    u8 unk96[0xB4 - 0x96];
    f32 scale[3];       /* 0x0B4 */
    f32 unkC0[3];       /* 0x0C0 */
    u8 unkCC[0xF0 - 0xCC];
    s16 frames[0x12];   /* 0x0F0: per channel (Effect_StepKeyedChannel) */
    u8 unk114[0x130 - 0x114];
    f32 stepA;          /* 0x130 */
    f32 stepB;          /* 0x134 */
    u8 countA;          /* 0x138 */
    u8 countB;          /* 0x139 */
    s8 blink;           /* 0x13A */
    u8 unk13B[0x18C - 0x13B];
    s32 delay;          /* 0x18C */
    u8 unk190[0x198 - 0x190];
    f32 unk198;         /* 0x198 */
    f32 unk19C;         /* 0x19C */
    u8 unk1A0[0x1F0 - 0x1A0];
    Mat44 *mtx;         /* 0x1F0 */
    LightDef *def;      /* 0x1F4 */
    s32 unk1F8;         /* 0x1F8 */
    u8 unk1FC[4];
    u32 flags;          /* 0x200 */
    u8 unk204[4];
    f32 col[4];         /* 0x208 */
    f32 unk218;         /* 0x218 */
    f32 unk21C;         /* 0x21C */
    f32 unk220;         /* 0x220 */
    f32 unk224;         /* 0x224 */
    f32 unk228;         /* 0x228 */
    f32 unk22C;         /* 0x22C */
    f32 unk230;         /* 0x230 */
    s32 unk234;         /* 0x234 */
    s16 kind;           /* 0x238 */
    s16 unk23A;         /* 0x23A: 1 ..., 0x10 its own matrix at the camera */
    s16 unk23C;         /* 0x23C */
    s16 unk23E;         /* 0x23E */
} LightFx;

void Effect_StepKeyedChannel(LightFx *p, LightDef *d, s32 ch, s32 n, s32 k);
f32 Key_Interpolate(LightKey *keys, s32 frame, s32 n);

/* Gives a light key's value. Key_Interpolate reads keys through it each time a room light or effect channel is moved
   one frame.
   Code note: a tiny helper the compiler copies into Key_Interpolate. Going through it makes Key_Interpolate read the
   later key's value before the earlier one's, as the original does, so it rebuilds exactly.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline s16 key_value(LightKey *k) {
    return k->a;
}

Obj250L *Effect_Spawn();
void Effect_UpdateSimple(Obj250L *e);

void Effect_PushPartTowardCamera(Obj250L *e, f32 s, void *part);
void Effect_ReleaseParts(Obj250L *e);
s32 Effect_SamplePartPose(Obj250L *e, void *part, s32 id);

/* The parent actor an effect follows: its anchor position at 0x1F0. */
typedef struct {
    u8 pad0[0x1F0];
    f32 anchor[3];
} EffectAnchorView;

/* The members of a following effect that effect.h does not name yet. */
typedef struct {
    u8 pad0[0x28];
    EffectAnchorView *parent;
} FollowView;
void Effect_UpdateWithSound(Obj250L *e, void *parent);

/* Starts effect number 34 (0x22; what it looks like is not known yet) at point at. It does so only in scenario 24
   (0x18; a number not in the game's list of scenario names) and only inside a room sound area (a part of the room
   with its own sounds) of kind 0x43 or 0x44: the kind is the top half of the area's two-byte number. A character's
   motion events call it (an attack or an effect event), so the effect shows only in those parts of that scenario.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_SpawnInZone(const f32 *at) {
    Obj250L *e;
    void *table[2];
    void *def;
    void *parts;

    if (gOptions.scenario == 0x18 && (u32)(((RoomSound_FindAtPoint(at) & 0xFFFF) >> 8) - 0x43) < 2) {
        if ((e = Effect_AllocForId(0x22)) != NULL) {
            Effect_SelectVariant(e, 0x22, 0);
            Effect_FindDefinition((s32)e, table, (u16)e->unk206);
            def = table[0];
            parts = table[1];
            /* Its every-frame update, its kind number 12 (0xC) and its draw step; then its place, no turn of its own,
               and its switches 0x1A393 (what each switch does is not known yet). */
            e->update = Effect_UpdateStandard;
            e->kind = 0xC;
            e->draw = Effect_DrawQueuedPart;
            e->ofs[0] = at[0];
            e->ofs[1] = at[1];
            e->ofs[2] = at[2];
            e->mtx = NULL;
            e->flags = 0x1A393;
            Effect_InitParts(e, def, parts, 0);
            e->unk1FF = 1;
        }
    }
}

/* Runs one frame of a drifting spark by the step it is on (0 start, 1 fly, 2 end), from the spark's list of steps.
   No code calls it directly: Eff_SpawnAtItemSlotOffset, which makes sparks at a spot on a room item, stores it as
   the spark's every-frame update.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_RunSparkStep(Thing *t) {
    jtbl_006D5BE8[t->act[0]](t);
}

/* Moves channel ch of light effect p one frame along its n keys from key k: Key_Interpolate gives the value at the
   channel's frame, which becomes a size (channels 0-2, sixteenths), the see-through level (3, out of 255), a turn (4-6,
   degrees turned into 0x10000 a full turn), a place (7-9, sixteenths of a game unit off its start), four more numbers
   in sixteenths whose use is not known yet (10-13), an angle in degrees turned into radians (14: times 0.017453, pi
   over 180, held in the word D_00239D44) or a colour (15-17, out of 255). The frame loops back to 0 after the last key.
   The room light updates call it once a frame for each channel.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Effect_StepKeyedChannel(LightFx *p, LightDef *d, s32 ch, s32 n, s32 k) {
    f32 f = Key_Interpolate(&d->keys[k], p->frames[ch], n);
    LightKey *key;

    switch (ch) {
    case 0:
        p->scale[0] = f / 16.0f;
        break;
    case 1:
        p->scale[1] = f / 16.0f;
        break;
    case 2:
        p->scale[2] = f / 16.0f;
        break;
    case 3:
        p->col[3] = f / 255.0f;
        break;
    case 15:
        p->col[0] = f / 255.0f;
        break;
    case 16:
        p->col[1] = f / 255.0f;
        break;
    case 17:
        p->col[2] = f / 255.0f;
        break;
    case 4:
        if (f < 0.0f) {
            f += 360.0f;
        }
        p->rot[0] = (u32)(0.5f + 65536.0f * f / 360.0f);
        break;
    case 5:
        if (f < 0.0f) {
            f += 360.0f;
        }
        p->rot[1] = (u32)(0.5f + 65536.0f * f / 360.0f);
        break;
    case 6:
        if (f < 0.0f) {
            f += 360.0f;
        }
        p->rot[2] = (u32)(0.5f + 65536.0f * f / 360.0f);
        break;
    case 7:
        p->pos[0] = p->ofs[0] + f / 16.0f;
        break;
    case 8:
        p->pos[1] = p->ofs[1] + f / 16.0f;
        break;
    case 9:
        p->pos[2] = p->ofs[2] + f / 16.0f;
        break;
    case 10:
        p->unk218 = f / 16.0f;
        break;
    case 11:
        p->unk21C = f / 16.0f;
        break;
    case 12:
        p->unk220 = f / 16.0f;
        break;
    case 13:
        p->unk224 = f / 16.0f;
        break;
    case 14:
        p->unk230 = D_00239D44 * (f / 16.0f);
        break;
    default:
        return;
    }
    p->frames[ch]++;
    if (n != 0) {
        n--;
    }
    key = &(&d->keys[k])[n];
    if (key->b <= p->frames[ch]) {
        p->frames[ch] = 0;
    }
}

/* Gives the value at frame of n keys (each a value and the frame it is reached at), on a straight line between the
   two keys either side; before the first key the first value, after the last the last. The light and part track
   readers call it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
f32 Key_Interpolate(LightKey *keys, s32 frame, s32 n) {
    s32 i;
    LightKey *lo;
    LightKey *hi;

    for (i = 0; i < n; i++) {
        if (keys[i].b > frame) {
            break;
        }
    }
    if (i == n) {
        return keys[i - 1].a;
    }
    if (i == 0) {
        return keys[0].a;
    }
    lo = &keys[i - 1];
    hi = &keys[i];
    return lo->a + (f32)(key_value(hi) - key_value(lo)) * ((f32)(frame - lo->b) / (f32)(hi->b - lo->b));
}

/* Runs one frame of an effect that shows only in some rooms of Below Freezing Point, by the step it is on (0 start,
   1 run, 2 end) from the effect's list of steps. What it looks like is not known yet. Effect_StartOwnerEffect sets
   it as the effect's every-frame update.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_RunOwnerEffectStep(Thing *t) {
    jtbl_006D81B8[t->act[0]](t);
}

/* Shows effect e only in scenario 35 (0x23, Below Freezing Point), while one story flag is still off and the room has
   a height in a table of one height for each room (D_006D8190; 0 is none). The story flag is flag 18 of bank 7 (the
   bit 0x40000); the game keeps the story's progress as banks of on/off flags, and which event this one marks is not
   known yet. Otherwise it hides the effect and moves it to step 2, its end. Returns the height (game units); the
   caller raises the effect by it. Effect_PlaceOnOwnerJoint calls it every frame.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
f32 Effect_ShowIfRoomAllows(Obj250L *e) {
    f32 h = D_006D8190[gOptionsRoom[0]];

    if (gOptionsScenario[0] != 0x23 || (gWorldState.flagBanks[7][0] & 0x40000) || h == 0.0f) {
        e->visible = 0; /* not drawn */
        e->act[0] = 2;
    } else {
        e->visible = 1; /* drawn */
        e->act[0] = 1;
    }
    return h;
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_f2.c. */
/* Starts the effect the surface table gives for kind (a splash and the like). The table is two lists in the game's
   data, read side by side: an effect number and an every-frame update for each kind. The effect is placed offset by
   ofs from the owner, turned as the owner is when there is one (the owner's matrix: a grid of numbers that holds its
   turn and place). Returns the effect, or NULL when none was free. The floor effect code calls it
   (Eff_SpawnWaterSplash).
   Name: worked out from what it does.
   How the games differ: File 2 uses its own copy in not_sorted_yet_f2.c.
   Games: File 1 only.
   Versions: Japanese. */
Obj250L *Effect_SpawnSurfaceEffect(DrawObjFull *owner, s32 kind, f32 *ofs) {
    Obj250L *p;
    Mat44 *m;
    s32 id;
    void *update;

    id = D_006D81E0[kind * 2];
    m = NULL;
    update = D_006D81E4[kind * 2];
    if (owner != NULL) {
        m = (Mat44 *)owner->unk50;
    }
    /* 0x1A193: the switches standard effects are started with (what each does is not known yet). Then: note the kind,
       clear the place held in its copy of the matrix (only the turn is kept), clear its own switches, note the owner
       and give it the normal colour. */
    p = Effect_Spawn(m, ofs, gEffectMasks[id], id, 0, 0x1A193, update);
    if (p != NULL) {
        p->unk4 = kind;
        p->mtxCopy.m[3][2] = 0.0f;
        p->mtxCopy.m[3][1] = 0.0f;
        p->mtxCopy.m[3][0] = 0.0f;
        p->mtxCopy.m[3][3] = 1.0f;
        p->unk23E = 0;
        p->owner = owner;
        Effect_SetDefaultTint(p);
    }
    return p;
}

/* Gives a new effect its model and resets its three sizes, its colour (red, green, blue and see-through level, kept
   at 0x208 to 0x214 of the effect's record) and two more values (at 0x220 and 0x224; light channels 12 and 13 set
   them, and their use is not known yet) to 1. Effect_AllocForId calls it as an effect is made.
   Name: worked out from what it does.
   How the games differ: File 2 uses Effect_ResetModelAndScale (effects_f2.c), which also sets the matrix.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_ResetScaleAndColour(Obj250L *e, s16 model) {
    e->unk23A = model;
    e->velocity[2] = 1.0f;
    e->velocity[1] = 1.0f;
    e->velocity[0] = 1.0f;
    FIELD(e, f32, 0x214) = 1.0f;
    FIELD(e, f32, 0x210) = 1.0f;
    FIELD(e, f32, 0x20C) = 1.0f;
    FIELD(e, f32, 0x208) = 1.0f;
    FIELD(e, f32, 0x224) = 1.0f;
    FIELD(e, f32, 0x220) = 1.0f;
}

/* NOT USED BY FILE 2: its own is in game/effects/effect_random_angle_and_follow_f2.c. */
/* Runs one frame of an effect that waits before it shows: hidden for its delay (timer0, frames), then each frame its
   parts' poses are read and the changed ones moved toward the camera by a distance the effect keeps (game units),
   which draws them in front of anything at the same place; until its life (timer1, in 60ths of a second, 2 a frame)
   runs out and it is freed. Glints and ceiling debris use it.
   Name: worked out from what it does.
   How the games differ: File 2 uses its own copy in effect_random_angle_and_follow_f2.c.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_UpdateDelayed(Obj250L *e) {
    EffectPartTab *tab;
    u8 changed;
    void *part;
    s32 frames;
    s32 i;

    if (e->act[0] == 0) {
        frames = e->timer0 - 1;
        e->timer0 = frames;
        if ((s16)frames > 0) {
            e->visible = 0; /* not drawn */
            return;
        }
        e->act[0]++;
        e->visible = 1; /* drawn */
    }
    e->timer1 -= 2;
    tab = (EffectPartTab *)e->partIds;
    if (e->timer1 < 0) {
        Effect_ReleaseParts(e);
        Effect_Free(e);
        return;
    }
    for (i = 0; i < e->nparts; i++) {
        part = tab->parts[i];
        changed = Effect_SamplePartPose(e, part, tab->ids[i]);
        e->unkF4[i] = changed;
        if (changed) {
            Effect_PushPartTowardCamera(e, e->unkF0, part);
        }
    }
    e->timer2 += 2;
}

/* NOT USED BY FILE 2: its own is in game/effects/effect_random_angle_and_follow_f2.c. */
/* Runs one frame of an effect that follows a character: on its first frame it picks its sound by whether the target
   is a player, or frees itself when it has no parent. A player gets sound 4 played at the character (variant 1); any
   other character gets sound 7 from sound bank 13 (variant 3; a bank is one of the game's numbered sets of sounds).
   Then each frame it moves to the parent's anchor point (a place the character's record keeps for effects to stick
   to) and runs the sound update. A motion's effect event starts it.
   Name: worked out from what it does.
   How the games differ: File 2 uses its own copy in effect_random_angle_and_follow_f2.c.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_FollowParentAndPlaySound(Obj250L *e) {
    FollowView *v = (FollowView *)e;
    EffectAnchorView *parent = v->parent;

    if (e->act[3] == 0) {
        if (parent != NULL) {
            e->act[3] = 1;
            if (((DrawObjFull *)e->target)->type == ACTOR_TYPE_PLAYER) {
                e->unk4 = 1;
                e->unk23C = 4;
            } else {
                e->unk4 = 3;
                e->unk23C = 7;
            }
            /* The sound waits 24 frames (0.8 of a second at 30 a second). The first frame also counts as time run:
               2 sixtieths off the time left, 2 onto the time so far, on top of the sound update's own step. */
            e->timer3 = 0x18;
            e->timer1 -= 2;
            e->timer2 += 2;
        } else {
            Effect_ReleaseParts(e);
            Effect_Free(e);
            return;
        }
    }
    *(Vec3 *)e->ofs = *(Vec3 *)parent->anchor;
    Effect_UpdateWithSound(e, parent);
}

/* Runs one frame of an effect's start delay: counts timer0 (frames) down, then switches to its simple update
   (Effect_UpdateSimple) and runs it at once. The delayed effect starters use it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Effect_WaitThenStart(Obj250L *e) {
    /* Count the delay down by one. Code note: the count is kept in a short number first, as the original does, so it
       rebuilds exactly. */
    s16 t = e->timer0 - 1;

    e->timer0 = t;
    if (t < 0) {
        e->timer0 = 0;
        e->update = Effect_UpdateSimple;
        Effect_UpdateSimple(e);
    }
}

#ifndef VERSION_F2
/* Effect_RunSparkStep's steps: start, move, end. */
void (*jtbl_006D5BE8[3])(Thing *t) = {
    (void (*)(Thing *t))Effect_InitSpark, (void (*)(Thing *t))Effect_UpdateDriftingFragment,
    (void (*)(Thing *t))Effect_ReleaseCopyB,
};

/* Effect_RunOwnerEffectStep's steps: place it on its owner's joint, move, end. */
void (*jtbl_006D81B8[3])(Thing *t) = {
    (void (*)(Thing *t))Effect_PlaceOnOwnerJoint, (void (*)(Thing *t))Effect_UpdateParts,
    (void (*)(Thing *t))Effect_ReleaseCopyC,
};
#endif
