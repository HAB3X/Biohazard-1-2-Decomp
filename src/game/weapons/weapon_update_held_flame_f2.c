// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > weapons > weapon_update_held_flame_f2.c */
/* The flame of a weapon that File 2's characters hold. */

#include "common.h"
#include "weapon_update_held_flame_f2.h"

/* Keeps the flame on the weapon in the hand: at its tip, larger when it is used, and out when the weapon is put away.
   File 2 only. */
void Weapon_UpdateHeldFlame(Obj250L *e) {
    HeldFlame *w = e->target;
    FlameHolder *who = NULL;
    u16 id = *(u16 *)&e->unk234;
    FlamePartSlots *l;
    s32 i;
    s32 n;

    n = D_003967F8[w->slot].v;
    if (n > 0 && n < 5) {
        who = &gPlayers[n - 1];
    }
    switch (e->act[0]) {
    case 0:
        e->pos = *(Vec3 *)e->ofs;
        e->unk5 = w->slot;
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
        if ((e->unk23C & 4) || (u16)e->id == 0x27) {
            e->owner = (DrawObjFull *)who;
        }
    case 1:
        if (w->active != 0 && w->id == id && e->unk5 == w->slot) {
            e->visible = w->visible;
            *(Vec3 *)e->velocity = w->scale;
            if (e->unk23C & 4) {
                if (who == NULL) {
                    e->act[0] = 2;
                    break;
                }
                if ((e->unk23C & 0x10) && who->act[0] == 2 && who->act[1] == 0xB) {
                    e->visible = 0;
                    e->act[0] = 4;
                    break;
                }
                if ((e->unk23C & 8) && !(who->act[0] == 2 && (who->act[1] == 0xB || who->act[1] == 0x12))) {
                    e->timer1 = 0;
                    e->timer3 = 1;
                }
            }
            if (e->act[2] == 0) {
                if (!(e->unk23C & 0x100)) {
                    flmatInit(&e->mtxCopy);
                }
                if (!(e->unk23C & 1)) {
                    flmatCopy33(&e->mtxCopy, &w->mtx);
                }
                flvecApplyMat33(e->ofs, &e->pos, &w->mtx);
                Vec3_Add(e->ofs, e->ofs, (f32 *)&w->at);
                if (e->unk23C & 2) {
                    e->act[2] = 1;
                }
            }
            if ((e->unk23C & 0x44) == 0x44 && e->act[3] == 0) {
                e->act[3] = 1;
                if (id == 0x1E) {
                    Light_SpawnActionFlash(who, e->ofs);
                } else {
                    create_orange_light_task(who, e->ofs);
                }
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
                case 7:
                    if (who->act[0] == 2 && who->act[1] == 0x12) {
                        e->unk_94 = random_number(1);
                        if (who->room == D_3137BC[0]) {
                            request_actor_sound_or_class1_remap(who, ((u16)random_number(1) & 1) ? 0x14 : 0x15);
                        }
                        break;
                    }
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
                    e->timer0 = (u16)random_number(1) & 0x3F;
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
            if (w->flags & 0x2000) {
                e->unk23E |= 0x100;
                e->scale = (f32)w->fade / 255.0f;
            } else {
                e->unk23E &= ~0x100;
            }
            l = (FlamePartSlots *)e->partIds;
            for (i = 0; i < e->nparts; i++) {
                e->unkF4[i] = Eff_SampleChildTrack(e, l->parts[i], l->ids[i], e->unk23E);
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
        if (who == NULL) {
            e->act[0] = 2;
            break;
        }
        if (who->act[0] == 2 && (who->act[1] == 0xB || who->act[1] == 0x12)) {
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
            if (who != NULL && (id == 0x75 || id == 0x1E) && who->room == D_3137BC[0]) {
                request_actor_sound_or_class1_remap(who, ((u16)random_number(1) & 1) ? 0x14 : 0x15);
            }
        }
        break;
    case 6:
        if (e->act[1] == 0) {
            if (w->active == 0 || w->id != id || e->unk5 != w->slot || e->visible == 0) {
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
