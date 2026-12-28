// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > effects > effect_parts_and_fragments_f2.c */
/* File 2's effects made of parts that follow a matrix, a shower of fragments, falling flares, and the sound of a
   thing that swings. */

#include "common.h"
#include "effect_parts_and_fragments_f2.h"
#include "effect_switches.h"

enum {
    EFFECT_ID_FRAGMENT = 0x75,
    EFFECT_KIND_FRAGMENT = 0x24
};

/* Updates an effect of parts that can follow its target, two sixtieths of a second a frame. At the end of its life it
   starts again (EFFECT_TABLE_LOOP), stays as it is (EFFECT_TABLE_STAY) or is freed.
   Effect_StartFromTable hands it on to be run. File 1's own is tick_follow_effect.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Effect_UpdateTimedParts(Obj250L *e) {
    Mat44 turn;
    EffectPartSlots *slots;
    s32 i;

    if (e->act[0] == 0) {
        e->act[0] = 1;
        e->visible = 1;
    }
    if (e->tableFlags & EFFECT_TABLE_FOLLOW) {
        e->mtxCopy = *(Mat44 *)e->target;
        if (e->tableFlags & EFFECT_TABLE_TURNED) {
            flmatInit(&turn);
            Mtx_SetAngles(e->rot[0], e->rot[1], e->rot[2], &turn);
            flmatMul33_2(&e->mtxCopy, &turn);
        }
        flvecApplyMat33(e->ofs, e->boneOfs, &e->mtxCopy);
    }
    if (e->tableFlags & EFFECT_TABLE_FOLLOW_OFFSET) {
        e->mtxCopy = *(Mat44 *)e->target;
        flvecApplyMat33(e->ofs, e->boneOfs, &e->mtxCopy);
        Vec3_Add(e->ofs, e->mtxCopy.m[3], e->ofs);
        flmatInit(&e->mtxCopy);
    }
    if (e->timer1 < 0 && (e->tableFlags & EFFECT_TABLE_LOOP)) {
        e->timer1 = e->duration;
        e->timer2 = 0;
    }
    slots = (EffectPartSlots *)e->partIds;
    if (e->timer1 < 0) {
        if (!(e->tableFlags & EFFECT_TABLE_STAY)) {
            Effect_ReleaseParts(e);
            Effect_Free(e);
        }
    } else {
        for (i = 0; i < e->nparts; i++) {
            e->partPlaced[i] = Effect_PlacePartByTrack(e, slots->parts[i], slots->tracks[i], e->placeFlags);
        }
        e->timer1 -= 2;
        e->timer2 += 2;
    }
}

/* Throws fragments about its place, one at a time with 2 to 11 frames between them, until the waits it has picked add
   up to 80. After 3 frames in the air a fragment starts to fade, a twentieth a frame (Effect_UpdateTumblingFragment).
   Effect_StartPairAtPoint hands it on to be run.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Effect_UpdateFragmentShower(Obj250L *e) {
    Obj250L *p;

    if (--e->timer0 < 0) {
        if ((p = Effect_AllocForId(EFFECT_ID_FRAGMENT)) != NULL) {
            Effect_SelectVariant(p, EFFECT_ID_FRAGMENT, 0);
            p->active = 1;
            p->visible = 0;
            p->update = Effect_UpdateTumblingFragment;
            p->draw = Actor_DrawByKind;
            p->kind = EFFECT_KIND_FRAGMENT;
            p->mtx = NULL;
            p->flags = 0x8193;
            p->unk1F4 = D_00363950;
            p->unk30 = random_number(1) & 3;
            p->pos.x = e->pos.x + (random_number(1) & 0x1F) - 16.0f;
            p->pos.y = e->pos.y;
            p->pos.z = e->pos.z + (random_number(1) & 0x1F) - 16.0f;
            p->speed.y = 5.0f + (random_number(1) & 3);
            p->speed.z = (random_number(1) & 0x7F) / 10.0f;
            p->gain.y = -0.98f;
            p->timer0 = 0;
            p->timer3 = 3;
            p->unkF0 = 0.05f;
        }
        e->timer0 = random_number(1) % 10 + 1;
        e->timer1 += e->timer0;
        if (e->timer1 >= 80) {
            Effect_Free(e);
        }
    }
}

/* Lets a flare fall, turning, from one of five points of its source. When its first time is up it fades out over 4
   frames, and it ends when it has faded or its second time is up.
   Effect_StartFiveFlares hands it on to be run.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Effect_UpdateFallingFlare(Obj250L *e) {
    FivePoints start = D_00717BE0;
    FlareSource *from;

    if (e->act[0] == 0) {
        e->act[0] = 1;
        e->visible = 1;
        from = e->target;
        e->pos.x = from->at.x + start.v[e->unk4].x;
        e->pos.y = from->at.y + start.v[e->unk4].y;
        e->pos.z = from->at.z + start.v[e->unk4].z;
        e->speed.y = 0.0f;
        e->gain.y = -0.45f - (random_number(1) % 11) / 10.0f;
        e->rot[0] = 0x4000;
        e->spin[0] = (random_number(1) & 0x1FFF) - 0x1000;
    } else {
        e->pos.y += e->speed.y;
        e->speed.y += e->gain.y;
        e->rot[0] += e->spin[0];
        if (--e->timer1 < 0) {
            e->tint[3] -= 0.25f;
            if (e->tint[3] < 0.0f) {
                e->tint[3] = 0.0f;
            }
        }
    }
    if (e->tint[3] == 0.0f || --e->timer2 < 0) {
        Effect_Free(e);
    }
}

/* Makes one of two sounds, by chance, each time a swinging effect passes a point. act[3] says which of the effect's
   two swings to watch and whether it must be going up or down.
   Sound_StartEffectTasks hands it on to be run.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Task_SoundWhenSwingPasses(SoundTask *t) {
    Obj250L *e;
    Vec3 at;

    switch (t->act[0]) {
    case 0:
        e = Effect_FindByKind(t->effectKind);
        t->effect = e;
        t->lastSwingA = e->swingA;
        t->lastSwingB = e->swingB;
        t->act[0]++;
        /* no break: it watches from this frame on */
    case 1:
        e = t->effect;
        flmatGetTrans(&at, e->mtx);
        switch (t->act[3]) {
        case SWING_PASS_A_DOWN:
            if (e->swingA <= t->at && t->lastSwingA > t->at) {
                request_bank2_sound_remapped(&at, t->sound + (random_number(1) & 1));
            }
            break;
        case SWING_PASS_A_UP:
            if (e->swingA >= t->at && t->lastSwingA < t->at) {
                request_bank2_sound_remapped(&at, t->sound + (random_number(1) & 1));
            }
            break;
        case SWING_PASS_B_DOWN:
            if (e->swingB <= t->at && t->lastSwingB > t->at) {
                request_bank2_sound_remapped(&at, t->sound + (random_number(1) & 1));
            }
            break;
        case SWING_PASS_B_UP:
            if (e->swingB >= t->at && t->lastSwingB < t->at) {
                request_bank2_sound_remapped(&at, t->sound + (random_number(1) & 1));
            }
            break;
        }
        t->lastSwingA = e->swingA;
        t->lastSwingB = e->swingB;
        break;
    default:
        Task_Free(t);
        break;
    }
}
