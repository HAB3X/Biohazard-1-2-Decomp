// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > effects > effect_update_thrown_casing_f2.c */
/* A casing that File 2 lets fly out of a weapon. */

#include "common.h"
#include "effect_update_thrown_casing_f2.h"
#include "enums/actor_type.h"
#include "enums/floor_kind.h"

/* Lets a casing fly out of a weapon and turn for 45 frames. It bounces off walls and the floor, each time with a sound
   unless one was made in the last 4 frames. It does not bounce off water, and once it has met water it makes no more
   sounds. Its place is measured from the weapon's when it was fired (mtxCopy). boneOfs is how far it has flown along
   the weapon's own directions, and unk206 keeps a random number.
   File 2 only. */
void Effect_UpdateThrownCasing(Obj250L *e) {
    u8 floorKind;
    s32 wallKind;
    Vec3 at;
    Vec3 normal;
    Vec3 to;
    Vec3 from;
    Vec3 normal2;
    Vec3 to2;
    Vec3 from2;
    s32 hit;
    DrawObjFull *who;

    switch (e->act[0]) {
    case 0:
        e->act[0]++;
        e->visible = 1;
        e->unk1F8 = (s32)((EffectBank *)e->unk1F4)->models;
        e->timer0 = 45;
        e->timer1 = 0;
        e->unk32[1] = 0; /* whether it has met water */
        e->pos = gCasingOffset[e->unk4];
        e->speed.x = 2.0f;
        e->speed.y = 3.0f;
        e->gain.y = -0.5f;
        e->spin[0] = 0x2000;
        /* Three of the casings fly faster than the others. */
        if ((u16)e->id == 0x14) {
            e->speed.x *= 3.0f;
        } else if ((u16)e->id == 0x16) {
            e->speed.x *= 2.0f;
        } else if ((u16)e->id == 0x1B) {
            e->speed.x *= 2.0f;
            e->spin[0] = 0xC00;
        }
        e->unk206 = random_number(1);
        e->speed.x += gCasingSpeedChanges[(u16)e->unk206 & 7];
        e->speed.y += gCasingSpeedChanges[((u16)e->unk206 & 0x70) >> 4];
        /* no break: it flies from this frame on */
    case 1:
        if (--e->timer0 < 0) {
            e->act[0]++;
            break;
        }
        if (e->timer1 != 0) {
            e->timer1--;
            if (e->timer1 < 0) {
                e->timer1 = 0;
            }
        }
        /* match: without the casts here the two loads and the sum swap (6 instructions differ). */
        e->boneOfs[0] = (f32)e->boneOfs[0] + e->speed.x;
        e->speed.x += e->gain.x;
        e->boneOfs[1] = (f32)e->boneOfs[1] + e->speed.y;
        e->speed.y += e->gain.y;
        *(Vec3 *)e->ofs = e->pos; /* where it was one frame ago */
        flvecApplyMat33(&e->pos, e->boneOfs, &e->mtxCopy);
        e->rot[0] += e->spin[0];
        hit = 0;
        flmatGetTrans(&at, &e->mtxCopy);
        to.x = e->pos.x + at.x;
        to.y = e->pos.y + at.y;
        to.z = e->pos.z + at.z;
        from.x = e->ofs[0] + at.x;
        from.y = e->ofs[1] + at.y;
        from.z = e->ofs[2] + at.z;
        /* From here `at` is the point where it meets the wall. */
        if (Grid_ShortenSegment(&from, &to, &at, &normal, 0x2FFFF, 0, &wallKind)) {
            hit = 1;
            e->pos.x = at.x - e->pos.x;
            e->pos.y = at.y - e->pos.y;
            e->pos.z = at.z - e->pos.z;
            e->speed.x = -e->speed.x;
        }
        flmatGetTrans(&at, &e->mtxCopy);
        to2.x = e->pos.x + at.x;
        to2.y = e->pos.y + at.y;
        to2.z = e->pos.z + at.z;
        from2.x = e->ofs[0] + at.x;
        from2.y = e->ofs[1] + at.y;
        from2.z = e->ofs[2] + at.z;
        /* The same for the floor. */
        if (Grid_FirstTriangleHit(&from2, &to2, &at, &normal2, 0, 0, &floorKind)) {
            if (floorKind != FLOOR_KIND_WATER) {
                e->pos.x += to2.x - at.x;
                e->pos.y += to2.y - at.y;
                e->pos.z += to2.z - at.z;
                e->speed.x = Angle_Sin16(e->unk206);
                e->gain.x = 0.0f;
                e->speed.y = 3.0f;
                e->gain.y = -0.5f;
                hit = 1;
            } else {
                e->unk32[1] = 1;
            }
        }
        if (hit && e->timer1 == 0) {
            e->timer1 = 4;
            who = e->target;
            if (e->unk32[1] == 0) {
                if (who->type == ACTOR_TYPE_PLAYER) {
                    attenuate_spatial_sound_and_request(who->kind + 8, 4, who->kind, &at, 1, 0, 0);
                } else {
                    request_class1_actor_sound_bank13(who, 7);
                }
            }
        }
        break;
    default:
        Effect_Free(e);
        break;
    }
}
