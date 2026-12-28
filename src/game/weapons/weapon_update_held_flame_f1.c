// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > weapons > weapon_update_held_flame_f1.c */
/* The effect that sits on a held item, such as the flame of a lighter or the flash of a gun (File 1). */

#include "common.h"
#include "weapon_update_held_flame_f1_decls.h"

/* Moves an effect that belongs to an item with that item, each frame: its place and turn from the item's matrix,
   whether it shows, its size and how see-through it is. It can wait until the player holding the item fires, start
   again when its time runs out, or fade away; it ends when the item is gone or has become another one.
   Pieces (act[0]): 0 starts; 1 follows the item; 2 ends; 3 stays as it is; 4 waits for the player's action 2, step 0xB;
   5 waits a while, then goes on; 6 fades out once the item is gone.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Weapon_UpdateHeldFlame(Obj250L *e) {
    BoundItemView *target = e->target;
    DrawObjFull *player = NULL;
    EffectPartTab *tab;
    u16 id = e->unk234;
    u8 item = target->item;
    s32 owner = D_003967F8[item].v;
    s32 i;

    if (owner > 0 && owner < 5) {
        player = &gPlayers[owner - 1];
    }

    switch (e->act[0]) {
    case 0:
        e->pos = *(Vec3 *)e->ofs;
        e->unk5 = target->item;
        e->act[1] = 0;
        e->act[2] = 0;
        e->act[3] = 0;
        if (e->unk23C & 8) {
            e->visible = 0;
            e->act[0] = 4;
            break;
        }
        e->act[0] = 1;
        e->unk23E = (e->unk23C & 0x20) | 6;
        if (e->unk23C & 4) {
            e->owner = player;
        }
    case 1:
        if (target->active != 0 && target->id == id && e->unk5 == target->item) {
            e->visible = target->visible;
            *(Vec3 *)e->velocity = target->scale;
            if (e->unk23C & 4) {
                if (player == NULL) {
                    e->act[0] = 2;
                    break;
                }
                if ((e->unk23C & 0x10) && player->act[0] == 2 && player->act[1] == 0xB) {
                    e->visible = 0;
                    e->act[0] = 4;
                    break;
                }
                if ((e->unk23C & 8) && (player->act[0] != 2 || player->act[1] != 0xB)) {
                    e->timer1 = 0;
                    e->timer3 = 1;
                }
            }
            if (e->act[2] == 0) {
                flmatInit(&e->mtxCopy);
                if (!(e->unk23C & 1)) {
                    flmatCopy33(&e->mtxCopy, &target->mat);
                }
                flvecApplyMat33(e->ofs, &e->pos.x, &target->mat);
                Vec3_Add(e->ofs, e->ofs, &target->muzzle.x);
                if (e->unk23C & 2) {
                    e->act[2] = 1;
                }
            }
            if ((e->unk23C & 0x44) == 0x44 && e->act[3] == 0) {
                e->act[3] = 1;
                create_orange_light_task((Thing *)player, (Vec3 *)e->ofs);
            }
            if ((e->timer1 -= 2) < 0) {
                e->timer1 = e->unk240;
                e->timer2 = 0;
                switch (e->unk1FF) {
                case 0:
                    break;
                case 1:
                default:
                    e->visible = 0;
                    e->act[0] = 2;
                    return;
                case 2:
                    e->act[0] = 3;
                    return;
                case 3:
                    e->visible = 0;
                    e->act[0] = 4;
                    e->act[1] = 1;
                    return;
                case 4:
                    e->act[1] = 1;
                    break;
                case 5:
                    e->visible = 0;
                    e->act[0] = 5;
                    e->timer0 = random_number(1) & 0x3F;
                    if (e->unk23C & 0x80) {
                        e->unk_94 = random_number(1);
                    }
                    return;
                case 6:
                    e->act[0] = 6;
                    e->act[1] = 0;
                    e->act[2] = 0;
                    return;
                }
            }
            if (target->flags & 0x100) {
                e->unk23E |= 0x100;
                e->scale = (f32)target->alpha / 255.0f;
            } else {
                e->unk23E &= ~0x100;
            }
            tab = (EffectPartTab *)e->partIds;
            for (i = 0; i < e->nparts; i++) {
                e->unkF4[i] = Eff_SampleChildTrack(e, tab->parts[i], tab->ids[i], e->unk23E);
            }
            e->timer2 += 2;
            break;
        }
    case 2:
        Effect_ReleaseParts(e);
        Effect_Free(e);
        break;
    case 3:
        break;
    case 4:
        if (player == NULL) {
            e->act[0] = 2;
            break;
        }
        if (player->act[0] == 2 && player->act[1] == 0xB) {
            if (e->act[1] == 0 && (e->unk23C & 8)) {
                e->act[0] = 5;
                e->timer0 = 8;
            }
        } else {
            e->act[1] = 0;
            if (e->unk23C & 0x10) {
                e->act[0] = 1;
            }
        }
        break;
    case 5:
        if (--e->timer0 < 0) {
            e->act[0] = 1;
            e->act[2] = 0;
            e->act[3] = 0;
            e->timer0 = 0;
            if (id == 0x75 && player != NULL) {
                request_actor_sound_or_class1_remap(player, (random_number(1) & 1) ? 0x14 : 0x15);
            }
        }
        break;
    case 6:
        if (e->act[1] == 0) {
            if (target->active == 0 || target->id != id || e->unk5 != item || e->visible == 0) {
                e->act[1] = 1;
                e->unkF0 = e->unk214 / 30.0f;
            }
        } else {
            e->unk214 -= e->unkF0;
            if (e->unk214 < 0.0f) {
                Effect_ReleaseParts(e);
                Effect_Free(e);
            } else {
                Effect_AdjustPartFade((RenderWork *)e, -e->unkF0);
            }
        }
        break;
    }
}
