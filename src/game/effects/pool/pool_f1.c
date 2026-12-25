// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > effects > pool > pool_f1.c */
/* The pool of effects (File 1): reading a part's pose from the effect's tracks, building the part's matrix and
   queueing the parts for drawing.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "effect_parts.h"
#include "effect_child_pose.h"
#include "item.h"
#include "options.h"
#include "vu0.h"
#include "engine_maths_decls.h"
s32 Effect_SamplePartPose(Obj250L *e, void *part, s32 id);

/* Reads one part's pose for this frame from its effect's track (track id - 1): size, place and angles, and the
   part's colour values from their channels. The place is turned the way the effect is turned (its matrix: a grid of
   numbers that holds a turn and a place); a part with its switch 0x80000 on is also turned with the camera, so its
   offset stays the same on screen. Then it is placed from the effect's offset. Returns 1, or 0 when there is no part
   or no track. The delayed-effect updates call it once a frame for each part.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Effect_SamplePartPose(Obj250L *e, void *part, s32 id) {
    ChildXform *p = part;
    SampledXform x;
    Vec3 out;
    f32 inv[16];

    if (id != 0) {
        if (p != 0) {
            x.trans.x = x.trans.y = x.trans.z = 0.0f;
            x.scale.x = x.scale.y = x.scale.z = 1.0f;
            x.rot.x = x.rot.y = x.rot.z = 0;
            Effect_SampleTrackPose(e, &x, e->unk206, id - 1);
            Eff_SamplePieceChannels(e, (PieceScalePart *)p);
            if (e->mtx != 0) {
                flvecApplyMat33((f32 *)&out, (f32 *)&x.trans, (f32 *)e->mtx);
            } else {
                out = x.trans;
            }
            if (p->flags & 0x80000) {
                flmatInvert(inv, &gViewMatrix);
                flvecApplyMat33_2((f32 *)&out, inv);
            }
            p->pos[0] = e->ofs[0] + out.x;
            p->pos[1] = e->ofs[1] + out.y;
            p->pos[2] = e->ofs[2] + out.z;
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

/* The members of an effect's child part used to place it: position at 0x24, angles at 0x30, scale at 0x38. */
typedef struct {
    u8 pad0[0x24];
    f32 pos[3];
    s16 rot[3];
    u8 pad36[0x38 - 0x36];
    f32 scale[3];
} ChildPlace;

void add_matrix_translation_xyz(f32 *m, f32 x, f32 y, f32 z);
void Mtx_RotAnglesZYX(s32 x, s32 y, s32 z, f32 *m);

/* Works out how a part of an effect is drawn this frame: its size, then its turn, then its place, all kept together
   in one matrix (a grid of numbers that holds a size, a turn and a place). The part is turned by its own three angles
   (an effect of kind 18, 0x12, applies them in the other order: around the depth axis first), then the way the effect
   is turned; with the switch 0x800 on it is instead turned to face the camera, so the player always sees it head-on.
   Then it is moved to its own place and the effect's. What the player sees: each part of an effect where it should be,
   at the right size and turn. The effect draw (Effect_DrawQueuedPart) calls it for each part, once a frame.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_BuildPartMatrix(Obj250L *e, ChildPlace *part, s32 flags, f32 *out) {
    f32 m[16];
    f32 t[3];

    t[2] = 0.0f;
    t[1] = 0.0f;
    t[0] = 0.0f;
    if (flags & 0x800) {
        flmatInvert(m, &gViewMatrix);
        if (e->mtx != NULL) {
            flmatGetTrans(t, (f32 *)e->mtx);
        }
    } else if (e->mtx == NULL) {
        flmatInit(m);
    } else {
        flmatCopy(m, (f32 *)e->mtx);
        flmatGetTrans(t, m);
    }
    flmatInit(out);
    flmatScaleVector33(out, part->scale);
    if (e->kind == 0x12) {
        Mtx_RotAnglesZYX(part->rot[0], part->rot[1], part->rot[2], out);
    } else {
        Mtx_RotAngles(part->rot[0], part->rot[1], part->rot[2], out);
    }
    flmatMul33_2(out, m);
    add_matrix_translation_xyz(out, part->pos[0], part->pos[1], part->pos[2]);
    add_matrix_translation_xyz(out, t[0], t[1], t[2]);
}

/* Queues for drawing (adds to the list the game draws later this frame) each part of effect o that its part reader
   placed this frame (the effect keeps a yes/no for each part), sorted by its distance from the camera, at its place
   (turned and moved with the effect when the effect has its own turn and place). Effect_QueueList0 calls it for an
   effect with both switches 0x8000 (drawn in the 3D world) and 0x2000 (drawn part by part).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Eff_QueueParts(Obj250L *o) {
    ChildPlace *part;
    s32 i;
    Vec3 pos;
    Mat44 m;
    f32 v[4];

    for (i = 0; i < o->nparts; i++) {
        if (o->unkF4[i] != 0) {
            s32 off = i * 4;

            part = ((Obj250L *)(off + (s32)o))->parts[0];
            pos = *(Vec3 *)part->pos;
            if (o->mtx != NULL) {
                flmatCopy(&m, o->mtx);
                add_matrix_translation_xyz((f32 *)&m, pos.x, pos.y, pos.z);
                v[0] = m.m[3][0];
                v[1] = m.m[3][1];
                v[2] = m.m[3][2];
            } else {
                v[0] = pos.x;
                v[1] = pos.y;
                v[2] = pos.z;
            }
            v[3] = 1.0f;
            DrawCb_AddByCameraDistance(o->draw, part, v);
        }
    }
}

/* Reads one part's pose for this frame from its effect's track. The caller's flags (usually the effect's own
   switches) ask for extras:
        8      the part's colour values all set to 1 (full)
        0x100  the colour values read from the fade channel (Effect_SamplePartChannel11), times the effect's level
               (else they are read from the part's normal colour channels)
        1      a second offset of the effect added to the place
        2      the effect's own angles added to the part's (a random heading, for example)
        4      the effect's three size numbers multiply the part's size
        0x20   the part moved toward the camera, so it shows in front of what it sits on
   Returns 1, or 0 when there is no part or no track. Most effect updates call it once a frame for each part, with
   their own switches.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Eff_SampleChildTrack(Obj250L *e, ChildTrackPart *p, s32 id, s32 flags) {
    SampledXform x;
    Vec3 out;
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
            /* The second offset: three numbers kept 0x18 bytes into the effect's speed block (0xD8 of its record). */
            if (flags & 1) {
                x.trans.x += *(f32 *)&e->unkC0[0x18];
                x.trans.y += *(f32 *)&e->unkC0[0x1C];
                x.trans.z += *(f32 *)&e->unkC0[0x20];
            }
            if (e->mtx != NULL) {
                flvecApplyMat33((f32 *)&out, (f32 *)&x.trans, (f32 *)e->mtx);
            } else {
                out = x.trans;
            }
            p->pos[0] = e->ofs[0] + out.x;
            p->pos[1] = e->ofs[1] + out.y;
            p->pos[2] = e->ofs[2] + out.z;
            if (flags & 2) {
                x.rot.x += *(s16 *)&e->unk90[0];
                x.rot.y += e->unk92;
                x.rot.z += *(s16 *)&e->unk94[0];
            }
            p->rot = x.rot;
            if (flags & 4) {
                x.scale.x *= e->velocity[0];
                x.scale.y *= e->velocity[1];
                x.scale.z *= e->velocity[2];
            }
            p->scale = x.scale;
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
