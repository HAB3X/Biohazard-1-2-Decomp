// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* FILE 2 ONLY | game > effects > pool > pool_create_child_f2.c */
/* The effect pool (File 2): making a new effect, and placing its parts each frame from their animation tracks.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "options.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "vu0.h"
#include "effect_pool.h"
#include "game_effects_pool_decls.h"
#include "game_types.h"
#include "game_effects_shared_types.h"
#include "effect_parts.h"
#include "effect_child_pose.h"
#include "engine_maths_decls.h"

       /* 0x8 */

Obj250L *Effect_AllocForId(s16 id);
void Effect_FindDefinition(s32 unused, void **out, s32 n);
void Effect_InitParts(Obj250L *p, EffectDef *def, EffectPartDef *parts, s32 mask);
extern u8 Effect_DrawQueuedPart[];

/* Makes a new effect: takes a slot for effect id from the pool, picks its variant, finds its definition, and sets
   its update, its draw, its offset ofs, its flags (plus 0x2000 and 0x8000) and, when m is given, a copy of the
   matrix it follows; then sets up its parts (mask picks which). Returns the effect, or NULL when no slot is free or
   the variant has no definition (0xFF or more). Most effect starters call it (Effect_SpawnSurfaceEffect and others).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
Obj250L *Effect_Spawn(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update) {
    void *def[2];
    Obj250L *p;

    if ((p = Effect_AllocForId(id)) != NULL) {
        Effect_SelectVariant(p, id, variant);
        if ((u16)p->unk206 < 0xFF) {
            Effect_FindDefinition((s32)p, def, (u16)p->unk206);
            p->update = update;
            p->unk4 = 0;
            p->draw = Effect_DrawQueuedPart;
            *(Vec3 *)p->ofs = *(Vec3 *)ofs;
            p->mtx = NULL;
            if (m != NULL) {
                flmatCopy(&p->mtxCopy, m);
                p->mtx = &p->mtxCopy;
            }
            p->flags = flags | 0xA000;
            Effect_InitParts(p, def[0], def[1], mask);
            return p;
        }
        Effect_Free(p);
        p = NULL;
    }
    return p;
}

/* Places one part of an effect for this frame: reads the part's size, angles and position from track id of the
   effect's animation, fades its channels, turns the position by the matrix the effect follows (and by the camera's
   for a part with flag 0x80000), and adds the effect's offset. Returns 1 when it placed the part, 0 when there is no
   part or id is 0. The effect updates call it each frame for every part.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Effect_SamplePartPose(Obj250L *e, void *part, s32 id) {
    ChildXform *p = part;
    SampledXform x;
    f32 inv[16];

    if (id != 0) {
        if (p != 0) {
            x.trans.x = x.trans.y = x.trans.z = 0.0f;
            x.scale.x = x.scale.y = x.scale.z = 1.0f;
            x.rot.x = x.rot.y = x.rot.z = 0;
            Effect_SampleTrackPose(e, &x, e->unk206, id - 1);
            Eff_SamplePieceChannels(e, (PieceScalePart *)p);
            if (e->mtx != 0) {
                flvecApplyMat33_2((f32 *)&x.trans, (f32 *)e->mtx);
            }
            if (p->flags & 0x80000) {
                flmatInvert(inv, &gViewMatrix);
                flvecApplyMat33_2((f32 *)&x.trans, inv);
            }
            p->pos[0] = e->ofs[0] + x.trans.x;
            p->pos[1] = e->ofs[1] + x.trans.y;
            p->pos[2] = e->ofs[2] + x.trans.z;
            p->rot = x.rot;
            p->scale = x.scale;
            p->origin[0] = ((ChildOriginView *)e)->origin[0];
            p->origin[1] = ((ChildOriginView *)e)->origin[1];
            p->origin[2] = ((ChildOriginView *)e)->origin[2];
            p->unk20 = 0;
            p->unk1C = 0;
            return 1;
        }
    }
    return 0;
}


/* Places one part of an effect for this frame, like Effect_SamplePartPose, with the effect's flags deciding the
   extras: 8 full colour, 0x100 channel 11's fade, else the normal fade; 1 adds a second offset; 4 scales position
   and size by the effect's size words; 2 adds the effect's own angles; 0x20 moves the part toward the camera.
   Returns 1 when it placed the part, 0 when there is no part or id is 0. The falling and simple effect updates call
   it each frame for every part.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Eff_SampleChildTrack(Obj250L *e, ChildTrackPart *p, s32 id, s32 flags) {
    SampledXform x;
    PieceTrackSetA *a;
    s32 off;
    u32 i;

    if (id != 0) {
        if (p != NULL) {
            x.trans.x = x.trans.y = x.trans.z = 0.0f;
            x.scale.x = x.scale.y = x.scale.z = 1.0f;
            x.rot.x = x.rot.y = x.rot.z = 0;
            Effect_SampleTrackPose(e, &x, e->unk206, id - 1);
            if (flags & 8) {
                a = ((PieceTrackSets *)e->unk1F4)->a;
                off = a->table[p->block][p->row] * 0x98;
                for (i = 0; i < ((PieceChanList *)(off + (s32)a->lists))->count; i++) {
                    p->chan[i] = 1.0f;
                }
            } else if (flags & 0x100) {
                Effect_SamplePartChannel11(
                    (PieceOwner *)e, (PieceState *)p, e->scale);
            } else {
                Eff_SamplePieceChannels(e, (PieceScalePart *)p);
            }
            if (flags & 1) {
                x.trans.x += *(f32 *)&e->unkC0[0x18];
                x.trans.y += *(f32 *)&e->unkC0[0x1C];
                x.trans.z += *(f32 *)&e->unkC0[0x20];
            }
            if (flags & 4) {
                x.trans.x *= e->velocity[0];
                x.trans.y *= e->velocity[1];
                x.trans.z *= e->velocity[2];
                x.scale.x *= e->velocity[0];
                x.scale.y *= e->velocity[1];
                x.scale.z *= e->velocity[2];
            }
            p->scale = x.scale;
            if (e->mtx != NULL) {
                flvecApplyMat33_2((f32 *)&x.trans, (f32 *)e->mtx);
            }
            p->pos[0] = e->ofs[0] + x.trans.x;
            p->pos[1] = e->ofs[1] + x.trans.y;
            p->pos[2] = e->ofs[2] + x.trans.z;
            if (flags & 2) {
                x.rot.x += *(s16 *)&e->unk90[0];
                x.rot.y += e->unk92;
                x.rot.z += *(s16 *)&e->unk94[0];
            }
            p->rot = x.rot;
            if (!(p->flags & 0x40)) {
                p->origin[0] = p->origin[1] = p->origin[2] = 1.0f;
            }
            p->clearB = 0;
            p->clearA = 0;
            if (flags & 0x20) {
                Effect_PushPartTowardCamera(e, (EffectPart *)p, e->unkEC);
            }
            return 1;
        }
    }
    return 0;
}
