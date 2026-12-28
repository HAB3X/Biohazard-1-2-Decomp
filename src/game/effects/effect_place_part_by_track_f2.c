// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > effects > effect_place_part_by_track_f2.c */
/* Where File 2 puts a part of an effect in a frame. */

#include "common.h"
#include "effect_place_part_by_track_f2.h"
#include "effect_switches.h"
#include "effect_table.h"

/* Reads how solid each material of a part is this frame, from its fade channels: one minus a sixteenth of the value.
   Eff_SamplePieceChannels is the same code as a function of its own.
   File 2 only. */
static inline void sample_part_fade(Obj250L *e, PieceScalePart *part) {
    PieceTrackSets *sets = e->unk1F4;
    PieceTrackSetA *a;
    u32 i;
    PieceTrackSetB *b;
    s32 list;

    a = sets->a;
    b = sets->b;
    list = a->table[part->block][part->row];
    for (i = 0; i < a->channelLists[list].count; i++) {
        PieceTrackChan *channel = (PieceTrackChan *)((u8 *)b + b->channelBase);
        LightKey *keys;

        channel += a->channelLists[list].channel[i];
        keys = (LightKey *)((u8 *)b + channel->keys);
        switch (channel->type) {
        case EFFECT_CHANNEL_FADE:
            part->fade[i] = 1.0f - Key_Interpolate(keys, e->timer2, channel->count) / 16.0f;
            break;
        }
    }
}

/* Places a part of an effect by its track for this frame: place, turn, size, fade and how far its picture has slid.
   placeFlags may ask for the effect's size to be applied. Returns whether there was a part.
   File 2 only. */
u8 Effect_PlacePartByTrack(Obj250L *e, ChildXform *part, s32 track, s32 placeFlags) {
    Vec3 at;
    SampledXform x;

    if (track != 0) {
        if (part != NULL) {
            x.trans.x = x.trans.y = x.trans.z = 0.0f;
            x.scale.x = x.scale.y = x.scale.z = 1.0f;
            x.rot.x = x.rot.y = x.rot.z = 0;
            Effect_SampleTrackPose(e, &x, e->unk206, track - 1);
            sample_part_fade(e, (PieceScalePart *)part);
            if (e->tableFlags & EFFECT_TABLE_SLIDE) {
                Effect_SampleTextureOffsets(e, (TextureOffsets *)part, (u16)e->unk206, track - 1);
            } else {
                part->slide[0] = part->slide[1] = 0;
            }
            if (placeFlags & EFFECT_PLACE_SCALED) {
                x.trans.x *= e->size.x;
                x.trans.y *= e->size.y;
                x.trans.z *= e->size.z;
                x.scale.x *= e->size.x;
                x.scale.y *= e->size.y;
                x.scale.z *= e->size.z;
            }
            if (e->mtx != NULL) {
                flvecApplyMat33(&at, &x.trans, e->mtx);
            } else {
                at = x.trans;
            }
            part->pos[0] = e->ofs[0] + at.x;
            part->pos[1] = e->ofs[1] + at.y;
            part->pos[2] = e->ofs[2] + at.z;
            part->rot = x.rot;
            part->scale = x.scale;
            part->colour[0] = part->colour[1] = part->colour[2] = 1.0f;
            if (e->tableFlags & EFFECT_TABLE_TO_CAMERA) {
                /* The push is worked out where the part really is, so the effect's place is added for it and taken off
                   again. timer3 holds how far to push. */
                part->pos[0] += e->mtxCopy.m[3][0];
                part->pos[1] += e->mtxCopy.m[3][1];
                part->pos[2] += e->mtxCopy.m[3][2];
                Effect_PushPartTowardCamera(e, (EffectPart *)part, (f32)e->timer3);
                part->pos[0] -= e->mtxCopy.m[3][0];
                part->pos[1] -= e->mtxCopy.m[3][1];
                part->pos[2] -= e->mtxCopy.m[3][2];
            }
            return 1;
        }
    }
    return 0;
}
