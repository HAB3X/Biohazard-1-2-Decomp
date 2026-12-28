/* BOTH GAMES | game > effects > effect_texture_offsets_and_spinners.c */
/* Effects: sampled texture offsets, surface effects at a bone, falling spinners, trails that follow a parent, and
   effects that fade on an event flag.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "effect_switches.h"
#include "world_state.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "enums/enemy_type.h"
#include "camera.h"
#include "vu0.h"
#include "gamedecl.h"
#include "enemy.h"
#include "item.h"
#include "thing.h"
#include "alpha_hunter_actions.h"
#include "actor_step.h"
#include "engine_maths_decls.h"
#include "game_effects_pool_decls.h"
#include "game_effects_types.h"
#include "game_types.h"
#include "game_effects_decls.h"
#include "effect_texture_offsets_and_spinners_decls.h"
#include "effect_child_pose.h"

/* A group of channels (the count is the byte at 7). */
typedef struct TrackGroup {
    s32 channels;       /* 0x00: offset from the track data */
    u8 unk4[3];
    u8 count;           /* 0x07 */
} TrackGroup;

/* A model's per-node matrices (pointers) from 0x820. */
typedef struct EffectBoneModel {
    u8 unk0[0x820];
    f32 *node[128];     /* 0x820 */
} EffectBoneModel;

/* A falling, spinning effect's own members. */
typedef struct EffectSpinFx {
    u8 unk0[0x90];
    s16 unk90;          /* 0x90 */
    s16 unk92;          /* 0x92: heading */
    s16 unk94;          /* 0x94 */
    u8 unk96[4];
    s16 spin;           /* 0x9A: turn per frame */
    u8 unk9C[0xC0 - 0x9C];
    f32 vel[3];         /* 0xC0 */
    f32 acc[3];         /* 0xCC */
} EffectSpinFx;

void Effect_UpdateStandard(Obj250L *e);
void Effect_AdjustPartFade(Obj250L *e, f32 delta);

/* Gives a scene effect its picture shift for this frame. A texture is the picture painted on a model; shifting it
   across (u) and down (v) makes the picture slide over the surface, as in flowing water. It reads the two channels
   that hold these shifts (kinds 9 and 10) of a track at the effect's time; each key value is divided by 4096 (one
   whole picture width) and only the part below one picture is kept. EnemySet_RecordRoomChangeAndTell calls it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Effect_SampleTextureOffsets(Obj250L *p, TextureOffsets *uv, u16 track, s32 group) {
    u8 *data = *(u8 **)((u8 *)p->unk1F4 + 0x1C);
    TrackGroup *g;
    TrackChannel *c;
    u8 *keys;
    s32 i;

    /* Find the track's list of groups: the animation file holds a 20-byte record for each track, and the word 8
       bytes into it says where that track's groups start. */
    g = (TrackGroup *)(data + *(s32 *)(data + track * 20 + 8));
    g = &g[group];
    c = (TrackChannel *)(data + g->channels);
    for (i = 0; i < g->count; i++, c++) {
        keys = data + c->keys;
        switch (c->kind) {
        case 9:
            uv->u = flFraction(Key_Interpolate((LightKey *)keys, p->timer2, c->count) / 4096.0f);
            break;
        case 10:
            uv->v = flFraction(Key_Interpolate((LightKey *)keys, p->timer2, c->count) / 4096.0f);
            break;
        }
    }
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/effects_npc_walk_and_room_cells_f2.c. */
/* Starts surface effect kind (dust, a splash) on the floor under one joint of a model's skeleton (a moving point of
   the model, number node). rot, when given, is not a turn but an offset from the joint, turned the way the joint
   faces. In mode 0 only on a kind 0x81 floor, in mode 1 on any floor. vel, when given, sets its speed; the effect's
   switch 4 is then set, which tells it to read those numbers as its size. An enemy's motion event starts it on the
   right frame (Enemy_SpawnFloorEffectAtFrame).
   Name: worked out from what it does.
   How the games differ: File 2 uses its own copy in effects_npc_walk_and_room_cells_f2.c.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_SpawnSurfaceEffectAtBone(Actor *o, s32 node, f32 *rot, f32 *vel, s32 kind, s32 mode) {
    EffectBoneModel *model = (EffectBoneModel *)o->model;
    f32 pos[3];
    f32 off[3];
    u8 floor;
    Obj250L *effect;

    pos[0] = model->node[node][12];
    pos[1] = model->node[node][13];
    pos[2] = model->node[node][14];
    if (rot != NULL) {
        flvecApplyMat33(off, model->node[node], rot);
        pos[0] = pos[0] + off[0];
        pos[1] = pos[1] + off[1];
        pos[2] = pos[2] + off[2];
    }
    if (mode == 0) {
        pos[1] = Coll_GetFloorHeight(pos, &floor, 0x81);
    } else {
        pos[1] = Coll_GetFloorHeight(pos, &floor, 0xFF);
    }
    if (floor == 0x81 || (mode == 1 && floor != 0xFF)) {
        effect = Effect_SpawnSurfaceEffect(0, kind, pos);
        /* @bug: the spawn returns NULL when the effect pool is full; the write below has no test. */
        if (vel != NULL) {
            *(Vec3 *)effect->velocity = *(Vec3 *)vel;
            effect->unk23E |= 4;
        }
    }
}

/* NOT USED BY FILE 2: its own is in game/effects/effect_random_yaw_and_spinner_f2.c. */
/* Runs one frame of a falling, spinning effect: it waits a random 0 to 4 frames, then turns by a fixed random step
   (up to 0x800 of 0x10000 a turn a frame) while it moves along its speed and gravity; when its sideways flight ends
   it gets a new random fall speed (1.6 to 3.7 game units a frame, downward) and pull (0 to 0.21 game units a frame,
   added to the fall speed each frame). It ends when its time runs out. No code calls it by name: the code that starts
   an effect stores it as that effect's every-frame update. Timers count in 60ths of a second, 2 a frame.
   Name: worked out from what it does.
   How the games differ: File 2 uses its own copy in effect_random_yaw_and_spinner_f2.c.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_UpdateFallingSpinner(Obj250L *p) {
    EffectSpinFx *fx = (EffectSpinFx *)p;
    EffectPartTable *table;
    void *part;
    s32 id;
    s32 i;
    u8 left;

    switch (p->act[0]) {
    case 0:
        p->act[0]++;
        p->act[1] = random_number(1) % 5;
        /* Its kind number becomes 18 (0x12) and switch 0x8000 of its switches is set; what the drawing code does with
           them is not known yet. */
        p->kind = 0x12;
        p->visible = 0; /* not drawn */
        p->flags |= 0x8000;
        p->unk1F8 = *(s32 *)((u8 *)p->unk1F4 + 0x18);
        p->pos.x = p->ofs[0];
        p->pos.y = p->ofs[1];
        p->pos.z = p->ofs[2];
        fx->unk94 = 0;
        fx->unk90 = 0;
        fx->unk92 = random_number(1);
        fx->spin = (random_number(1) & 0xFFF) - 0x800;
    case 1:
        if (p->act[1] != 0) {
            p->act[1]--;
            break;
        }
        p->act[0] = 2;
        p->visible = 1; /* drawn */
    case 2:
        if (p->timer1 < 0) {
            Effect_ReleaseParts(p);
            Effect_Free(p);
            break;
        }
        fx->unk92 += fx->spin;
        p->ofs[1] += fx->vel[1];
        fx->vel[1] += fx->acc[1];
        if (p->act[3] != 0) {
            p->ofs[0] += fx->vel[0];
            fx->vel[0] += fx->acc[0];
            p->ofs[2] += fx->vel[2];
            fx->vel[2] += fx->acc[2];
            left = p->act[3] - 1;
            p->act[3] = left;
            if (left == 0) {
                fx->vel[1] = ((random_number(1) & 0x3F) + 0x30) / -30.0f;
                fx->acc[1] = (random_number(1) & 0x3F) / -300.0f;
            }
        }
        table = (EffectPartTable *)p->partIds;
        for (i = 0; i < p->nparts; i++) {
            id = table->ids[i];
            part = table->parts[i];
            p->unkF4[i] = Eff_SampleChildTrack(p, part, id, 0xA);
        }
        p->timer1 -= 2;
        p->timer2 += 2;
        break;
    }
}

/* Runs one frame of the blood under an enemy that has gone down (the tentacle tip and enemy type 30): effect 0x74,
   which spawn_linked_effects_72_73_74 lays flat and red under the body. Its motion plays, it stays for 10 seconds (1
   second under a tentacle tip that lies in water), fades out over 100 frames and frees itself. Under type 30 it also
   sends up small dark red puffs (effect 0x73) around it, six to nine frames apart, for the first second or so.
   act[1] is what the puffs do: 0 wait for the first, 1 puff, 2 stop.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Effect_UpdateBloodPool(Obj250L *e) {
    Vec3 pos;
    s16 rnd;
    EffectPartTable *parts;
    s32 i;
    DrawObjFull *enemy = e->target;
    Obj250L *puff;

    if (enemy == NULL) {
        Effect_ReleaseParts(e);
        Effect_Free(e);
        return;
    }
    switch (e->act[0]) {
    case 0:
        e->act[0] = 1;
        e->act[1] = 0;
        e->visible = 1;
        e->timer0 = 56;     /* frames to the next puff */
        e->timer3 = 30;     /* how long it puffs */
        if (enemy->kind == ENEMY_TENTACLE_TIP) {
            e->unk5 = enemy->inWater;   /* not 0: the short stay */
        }
        /* fall through */
    case 1:
        /* Its motion plays. */
        if (e->timer1 > 0) {
            parts = (EffectPartTable *)e->partIds;
            for (i = 0; i < e->nparts; i++) {
                e->unkF4[i] = Effect_SamplePartPose(e, parts->parts[i], parts->ids[i]);
            }
            e->timer1 -= 2;
            e->timer2 += 2;
        } else {
            e->act[0] = 2;
            if (e->unk5 == 0) {
                e->timer1 = 300;
            } else {
                e->timer1 = 30;
            }
        }
        break;
    case 2:
        /* It stays. */
        if (--e->timer1 < 0) {
            e->act[0] = 3;
            e->unkF0 = -0.01f;
            e->timer1 = 100;
        }
        break;
    case 3:
        /* It fades (unkF0 is the change a frame). */
        if (--e->timer1 < 0) {
            Effect_ReleaseParts(e);
            Effect_Free(e);
        } else {
            Effect_AdjustPartFade(e, e->unkF0);
        }
        break;
    }
    if (e->active != 0 && enemy->kind == 30) {
        if (e->act[1] == 1 && --e->timer3 < 0) {
            e->act[1] = 2;
        }
        if (--e->timer0 < 0 && e->act[1] != 2) {
            e->act[1] = 1;
            rnd = random_number(1);
            e->timer0 = (rnd & 3) + 6;
            pos = *(Vec3 *)e->ofs;
            pos.x += (f32)(rnd & 0x1F) - 15.0f;
            pos.z += (f32)((rnd >> 8) & 0x1F) - 15.0f;
            puff = Effect_Spawn(NULL, &pos.x, 0, 0x73, 0, EFFECT_FLAGS_STANDARD, Effect_UpdateSimple);
            if (puff != NULL) {
                f32 size = 0.8f + (f32)(random_number(1) % 4) / 10.0f;

                puff->size.x = puff->size.y = puff->size.z = size;
                puff->placeFlags = EFFECT_PLACE_SCALED;
                puff->unk4 = 2;
                Effect_SetTint(puff, 0.2f, 0.0f, 0.0f);
            }
        }
    }
}

/* Runs one frame of a trail: while the effect it follows is alive and of kind 15 (0xF) it copies that effect's turn
   and place (its matrix, a grid of numbers that holds both) and adds effect number 16 (0x10) there each frame, so a
   line of copies is left behind it; then it ends. What the two effects look like is not known yet.
   Effect_NewFollowing1A starts it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Effect_UpdateTrailAfterParent(Obj250L *e) {
    Obj250L *parent;

    switch (e->act[0]) {
    case 0:
        e->act[0] = 1;
        e->visible = 1; /* drawn */
    case 1:
        parent = e->target;
        if (parent->active == 0 || parent->unk4 != 0xF) {
            e->act[0] = 2;
            e->visible = 0; /* not drawn */
            return;
        }
        e->mtxCopy = parent->mtxCopy;
        e->mtxCopy.m[3][0] = parent->pos.x;
        e->mtxCopy.m[3][1] = parent->pos.y;
        e->mtxCopy.m[3][2] = parent->pos.z;
        /* The new copy's settings: the first entry of a table in the game's data, and the switches 0x1A193 that
           standard effects are started with (what each switch does is not known yet). */
        Effect_SpawnStandard(0, &parent->pos.x, D_006DE490[0], 0x10,
                                                                              -1, 0x1A193);
        return;
    default:
    case 2:
        Effect_Free(e);
        return;
    }
}

/* NOT USED BY FILE 2: its own is in game/effects/effect_random_yaw_and_spinner_f2.c. */
/* Runs one frame of a simple effect: on its first frame it is placed at its offset (with a random heading when the
   effect's switch 0x80, "turn at random", is on); then its parts' poses are read each frame until its time runs out,
   and it is freed.
   Effect_WaitThenStart and the splash and burst starters use it.
   Timers count in 60ths of a second, 2 a frame.
   Name: worked out from what it does.
   How the games differ: File 2 uses its own copy in effect_random_yaw_and_spinner_f2.c.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_UpdateSimple(Obj250L *p) {
    EffectPartTable *table;
    void *part;
    s32 id;
    s32 i;

    if (p->act[0] == 0) {
        p->act[0]++;
        p->visible = 1; /* drawn */
        /* Keep where the effect's animation data starts, read from its definition. */
        p->unk1F8 = *(s32 *)((u8 *)p->unk1F4 + 0x18);
        p->pos.x = p->ofs[0];
        p->pos.y = p->ofs[1];
        p->pos.z = p->ofs[2];
        /* Switch 0x80: a random heading, and switch 2, which tells the part reader to use it. */
        if (p->unk23E & 0x80) {
            p->unk92 = random_number(1);
            p->unk23E |= 2;
        }
    }
    if (p->timer1 < 0) {
        Effect_ReleaseParts(p);
        Effect_Free(p);
        return;
    }
    table = (EffectPartTable *)p->partIds;
    for (i = 0; i < p->nparts; i++) {
        id = table->ids[i];
        part = table->parts[i];
        p->unkF4[i] = Eff_SampleChildTrack(p, part, id, p->unk23E);
    }
    p->timer1 -= 2;
    p->timer2 += 2;
}

/* Runs one frame of an effect that stays until a story flag is set. The game keeps the story's progress as banks of
   on/off flags (event flags); the effect waits for one flag of bank 6, whose number it keeps in its third timer.
   Which story event that is depends on the room that starts it. Then it plays sound 196 (0xC4) and fades out faster
   and faster over up to 30 frames (1 second), and is freed: its see-through level drops by a step that starts at
   1/60 and grows by 1/60 each frame (the word D_00239DB0 holds 1/60).
   spawn_fade_effect51 starts it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_UpdateThenFadeOnEventFlag(Obj250L *e) {
    Effect_UpdateStandard(e);
    if (e->act[3] == 0) {
        s16 id = e->timer3;
        u32 word = gWorldState.flagBanks[6][id >> 5];

        if (word & (1 << (id & 0x1F))) {
            e->act[3] = 1;
            e->timer3 = 0x1E;
            e->unkF0 = D_00239DB0;
            request_bank2_sound_remapped(NULL, 0xC4);
        }
    } else if (e->timer3-- != 0) {
        FIELD(e, f32, 0x214) -= e->unkF0;
        e->unkF0 += D_00239DB0;
        if (FIELD(e, f32, 0x214) < 0.0f) {
            Effect_ReleaseParts(e);
            Effect_Free(e);
        } else {
            Effect_AdjustPartFade(e, -e->unkF0);
        }
    }
}
