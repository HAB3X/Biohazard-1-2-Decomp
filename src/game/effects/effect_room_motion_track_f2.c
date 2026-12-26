// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > effects > effect_room_motion_track_f2.c */
/* An effect of File 2 that falls to the floor. */

#include "common.h"
#include "effect_room_motion_track_f2.h"

/* Turns a part with its effect.
   File 2 only. */
static inline void turn_part(Obj250L *e, FallingTrack *f, ChildTrackPart *part) {
    u32 i;
    PieceTrackSetA *a = ((PieceTrackSets *)e->unk1F4)->a;
    s32 off = a->table[part->block][part->row] * 0x98;

    for (i = 0; i < ((PieceChanList *)(off + (s32)a->lists))->count; i++) {
        {
            s32 each = f->turnEach;

            part->rot.z += each;
        }
    }
}

/* Runs an effect that falls: it moves on, makes its splash or sound when it meets the floor, and until then its parts
   follow their motions.
   File 2 only. */
void Effect_UpdateRoomMotionTrack(Obj250L *e) {
    FallingTrack *f = (FallingTrack *)e;
    void *owner = *(void **)e->unk28;
    TrackOwner *who = e->target;
    Mat44 m;
    Vec3 v;
    u8 floor;
    f32 high;
    TimedPartSlots *l;
    ChildTrackPart *part;
    s32 i;

    flmatInit(&m);
    if (who->type != 0x12) {
        Mtx_SetAngles(f->rot[0], f->rot[1], f->rot[2], &m);
    }
    flvecApplyMat33(&v, &f->speed, &m);
    ((f32 *)&f->pos)[0] += ((f32 *)&v)[0];
    ((f32 *)&f->pos)[1] += ((f32 *)&v)[1];
    ((f32 *)&f->pos)[2] += ((f32 *)&v)[2];
    f->speed.y += f->gain.y;
    f->speed.z += f->gain.z;
    f->before = f->pos;
    high = Coll_GetFloorHeight(&f->pos, &floor, 0xFF);
    if (f->what == 0x13) {
        if (f->act[1] == 0) {
            if (who->act[0] == 3) {
                f->act[1] = 1;
                f->act[2] = who->act[3];
                f->kept = who->pos;
            }
        } else {
            high = f->kept.y;
        }
    }
    if (f->pos.y <= high) {
        f->act[0] = 3;
        f->pos.y = high;
        e->visible = 0;
        switch (f->what) {
        case 0x13:
            if (f->act[2] != 1) {
                play_bank_12_sound_when_tagged(owner, 0xE, &f->pos);
            }
            break;
        case 7:
        case 0xA:
            if (e->unk5 == 0) {
                Obj250L *n = Effect_Spawn(NULL, &f->pos, 0, 0x87, 0, 0x1A193, Effect_UpdateSimple);

                if (n != NULL) {
                    if (f->what == 7) {
                        Effect_SetTint((Obj250L *)n, 0.6f, 0.6f, 0.45f);
                        e->scale = 0.8f;
                    } else {
                        Effect_SetTint((Obj250L *)n, 0.95f, 1.0f, 0.7f);
                        e->scale = 1.0f;
                    }
                    *(Vec3 *)n->velocity = f->size;
                    e->unk23E = 0x104;
                }
            }
            break;
        case 0x1D:
            if (e->unk5 == 0) {
                Effect_SpawnStandard(NULL, &f->pos, 0, 0x7C, 1, 0x1A193);
                Eff_SpawnJitterBurst7B(owner, &f->pos, 0, 0);
            }
            break;
        }
    } else if (e->timer1 >= 0) {
        l = (TimedPartSlots *)e->partIds;
        for (i = 0; i < e->nparts; i++) {
            part = l->parts[i];
            e->unkF4[i] = Eff_SampleChildTrack(e, part, l->ids[i], e->unk23E);
            turn_part(e, f, part);
        }
        e->timer1 -= 2;
        e->timer2 += 2;
    }
}
