// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > items > shot_update_thrown_item_f1.c */
/* A thrown item on its way through the air (File 1). */

#include "common.h"
#include "enums/item_id.h"
#include "shot_update_thrown_item_f1_decls.h"

/* Moves a thrown item each frame for up to 60 counts: it falls, turns, bounces off what it meets and slows. A firebomb
   breaks into fire on the floor; the bottles make the sound of what they hit and stop. At the
   end the item is marked as settled. Shot_Update calls it while the item flies.
   Name: worked out from what it does.
   match: the table of sounds is volatile (in the header), so its number is read again after the mark is cleared.
   Games: File 1 only.
   Versions: Japanese. */
void Shot_UpdateThrownItem(Shot *shot) {
    ThrownHeldWork *w = (ThrownHeldWork *)shot;
    u8 kind;
    u8 hit;
    Vec3 floorPos;
    Vec3 refl;
    s32 i;
    HeldItemObj *it = D_003967EC[w->slot].obj;
    u8 *hi;

    if (it == NULL || (it->flags & 0x20000)) {
        w->state = 0xFF;
    }
    hi = w->hitInfo;
    switch (w->state) {
    case 0:
        w->state++;
        w->visible = 0;
        w->timer = 60;
        w->vel = it->initVel;
        w->rotVel = it->rotVel;
        it->rot[1] += w->heading;
        /* fallthrough */
    case 1:
        w->timer -= (s16)(1 << gOptions.halfRate);
        if (w->timer < 0) {
            w->state++;
        } else if ((hit = w->hitInfo[2]) != 0) {
            switch (it->itemId) {
            case ITEM_FIREBOMB:
                floorPos = w->pos;
                floorPos.y = 3.0f + Coll_GetFloorHeight(&floorPos.x, &kind, 0xFF);
                if (kind != 0xFF) {
                    create_shot((DrawObjFull *)w->owner, 0, 0x14, 0x6A, NULL, &floorPos.x, 2);
                    construct_actor_surface_tagged_orange((Thing *)w->owner, &floorPos.x);
                }
                /* fallthrough */
            case ITEM_BOTTLE_RED:
            case ITEM_BOTTLE_GREY:
            case ITEM_UNPLACED_BLUE:
            case ITEM_BOTTLE_YELLOW:
            case ITEM_EMPTY_BOTTLE:
                for (i = 0; i < 6; i++) {
                    if (it->itemId == D_006D55F0[i][0]) {
                        if (hi[3] == 0xFF && hi[4] == 0xFF && hi[5] == 0xFF && hi[6] == 0xFF &&
                            (hi[2] == 1 || hi[2] == 2)) {
                            route_packed_sound_byte((DrawObjFull *)w, D_006D55F0[i][2]);
                        }
                        if (D_006D55F0[i][1] != 0) {
                            w->hitInfo[1] &= 0xFE;
                            Sound_StartFromBank(w, D_006D55F0[i][1], 0);
                        }
                        break;
                    }
                }
                w->state++;
                break;
            default:
                if (w->hitInfo[3] == 0xFF && w->hitInfo[4] == 0xFF && w->hitInfo[5] == 0xFF && w->hitInfo[6] == 0xFF) {
                    if (hit == 1) {
                        flvecOuterProduct(&refl, &w->normal, &w->vel);
                        Vec3_Scale(&refl.x, &refl.x, 2.0f);
                        flvecOuterProduct(&refl, &refl, &w->normal);
                        Vec3_Sub(&refl.x, &refl.x, &w->vel.x);
                        w->vel.x = D_00239CF0 * refl.x;
                        w->vel.z = D_00239CF0 * refl.z;
                    } else {
                        w->state++;
                    }
                } else {
                    w->vel.x *= D_00239D54;
                    w->vel.z *= D_00239D54;
                }
                break;
            }
            w->hitInfo[2] = 0;
        }
        w->vel.y -= (gOptions.halfRate != 0) ? 2.0f : 1.0f;
        Vec3_Add(&w->pos.x, &w->pos.x, &w->vel.x);
        it->pos = w->pos;
        it->rot[0] += w->rotVel.x;
        it->rot[1] += w->rotVel.y;
        it->rot[2] += w->rotVel.z;
        break;
    case 2:
        if (it != NULL) {
            it->flags |= 0x40000000;
        }
        /* fallthrough */
    default:
        w->hitInfo[1] |= 1;
        w->done = 1;
        break;
    }
}
