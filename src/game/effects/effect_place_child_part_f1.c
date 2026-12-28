/* FILE 1 ONLY | game > effects > effect_place_child_part_f1.c */
/* How a child part of an effect follows the effect's track (File 1). */

#include "common.h"
#include "effect_place_child_part_f1_decls.h"

/* Places one child part of an effect from the effect's track number `id` (counted from 1): where it is (turned with
   what the effect rides on), its angles and size, the fade of each of its channels of type 11 and, with mark 0x200,
   its texture offsets. With mark 0x400 it is pulled toward the camera. Returns 1, or 0 when there is no part or no
   track. `arg` is not used. The effect updates in player_f1.c call it each frame for each part.
   Name: worked out from what it does.
   match: a switch with one case for the channel's type, so the other types jump back to the loop's test.
   Games: File 1 only.
   Versions: Japanese. */
s8 Effect_PlaceChildPartFromTrack(Obj250L *e, PlacedPart *p, s32 id, s32 arg) {
    SampledXform x;
    Vec3 out;
    PieceTrackSets *sets;
    u32 i;
    PieceTrackSetA *a;
    PieceTrackSetB *b;
    s32 off;

    if (id != 0 && p != NULL) {
        x.trans.x = x.trans.y = x.trans.z = 0.0f;
        x.scale.x = x.scale.y = x.scale.z = 1.0f;
        x.rot.x = x.rot.y = x.rot.z = 0;
        Effect_SampleTrackPose(e, &x, e->unk206, id - 1);
        sets = e->unk1F4;
        i = 0;
        a = sets->a;
        b = sets->b;
        off = a->table[p->block][p->row] * 0x98;
        for (; i < ((PieceChanList *)(off + (s32)a->lists))->count; i++) {
            PieceChanList *l = (PieceChanList *)(off + (s32)a->lists);
            PieceTrackChan *c;
            void *keys;

            c = (PieceTrackChan *)((u8 *)b + b->channelBase);
            c += l->channel[i];
            keys = (u8 *)b + c->keys;
            switch (c->type) { /* match: a switch, so the other types branch back to the loop's test */
            case 11:
                p->fade[i] = 1.0f - Key_Interpolate((LightKey *)keys, e->timer2, c->count) / 16.0f;
                break;
            }
        }
        if (e->unk23C & 0x200) {
            Effect_SampleTextureOffsets(e, (TextureOffsets *)p, e->unk206, id - 1);
        } else {
            p->unk20 = 0;
            p->unk1C = 0;
        }
        if (e->mtx != NULL) {
            flvecApplyMat33((f32 *)&out, (f32 *)&x.trans, (f32 *)e->mtx);
        } else {
            out = x.trans;
        }
        p->pos[0] = e->ofs[0] + out.x;
        p->pos[1] = e->ofs[1] + out.y;
        p->pos[2] = e->ofs[2] + out.z;
        p->rot = x.rot;
        p->scale = x.scale;
        p->color[0] = p->color[1] = p->color[2] = 1.0f;
        if (e->unk23C & 0x400) {
            p->pos[0] += e->mtxCopy.m[3][0];
            p->pos[1] += e->mtxCopy.m[3][1];
            p->pos[2] += e->mtxCopy.m[3][2];
            Effect_PushPartTowardCamera(e, (EffectPart *)p, e->timer3);
            p->pos[0] -= e->mtxCopy.m[3][0];
            p->pos[1] -= e->mtxCopy.m[3][1];
            p->pos[2] -= e->mtxCopy.m[3][2];
        }
        return 1;
    }
    return 0;
}
