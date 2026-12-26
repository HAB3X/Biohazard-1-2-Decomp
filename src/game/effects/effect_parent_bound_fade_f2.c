// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > effects > effect_parent_bound_fade_f2.c */
/* An effect of File 2 that stays with its owner, fades and gives off smaller ones. */

#include "common.h"
#include "effect_parent_bound_fade_f2.h"

/* Comes in by its keys, stays for a while, fades out and frees itself, or at once when its owner is gone. On an owner
   of kind 0x1E it lets small tinted ones go now and then.
   File 2 only. */
void Effect_UpdateParentBoundFadeAndEmit(Obj250L *e) {
    Obj250L *n;
    Vec3 at;
    s16 r;
    EffectPartSlots *l;
    s32 i;
    DrawObjFull *who = e->target;

    if (who == NULL) {
        Effect_ReleaseParts(e);
        Effect_Free(e);
        return;
    }
    switch (e->act[0]) {
    case 0:
        e->act[0] = 1;
        e->act[1] = 0;
        e->visible = 1;
        e->timer0 = 0x38;
        e->timer3 = 0x1E;
        if (who->kind == 0x37) {
            e->unk5 = *((u8 *)who + 0x188);
        }
    case 1:
        if (e->timer1 > 0) {
            l = (EffectPartSlots *)e->partIds;
            for (i = 0; i < e->nparts; i++) {
                e->unkF4[i] = Effect_SamplePartPose(e, l->parts[i], l->ids[i]);
            }
            e->timer1 -= 2;
            e->timer2 += 2;
        } else {
            e->act[0] = 2;
            if (e->unk5 == 0) {
                e->timer1 = 0x12C;
            } else {
                e->timer1 = 0x1E;
            }
        }
        break;
    case 2:
        if (--e->timer1 < 0) {
            e->act[0] = 3;
            e->unkF0 = D_00249290;
            e->timer1 = 0x64;
        }
        break;
    case 3:
        if (--e->timer1 < 0) {
            Effect_ReleaseParts(e);
            Effect_Free(e);
        } else {
            Effect_AdjustPartFade((RenderWork *)e, e->unkF0);
        }
        break;
    }
    if (e->active != 0 && who->kind == 0x1E) {
        if (e->act[1] == 1) {
            if (--e->timer3 < 0) {
                e->act[1] = 2;
            }
        }
        if (--e->timer0 < 0 && e->act[1] != 2) {
            e->act[1] = 1;
            r = random_number(1);
            e->timer0 = (r & 3) + 6;
            at = *(Vec3 *)e->ofs;
            at.x += (f32)(r & 0x1F) - 15.0f;
            at.z += (f32)((r >> 8) & 0x1F) - 15.0f;
            n = Effect_Spawn(NULL, &at, 0, 0x73, 0, 0x1A193, Effect_UpdateSimple);
            if (n != NULL) {
                n->velocity[0] = n->velocity[1] = n->velocity[2] =
                    D_00249198 + (f32)((u16)random_number(1) % 4) / 10.0f;
                n->unk23E = 4;
                n->unk4 = 2;
                Effect_SetTint(n, D_002491B0, 0.0f, 0.0f);
            }
        }
    }
}
