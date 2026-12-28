// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > effects > effect_spawns_by_kind_f2.c */
/* File 2's casings that fly out of a weapon, the glint at a point of interest that comes in turns, and the light that
   pulses on a player. */

#include "common.h"
#include "effect_spawns_by_kind_f2.h"
#include "enums/weapon_kind.h"

enum {
    CASING_NONE = 0xFF,
    EFFECT_ID_FIRST_GLINT = 0x24    /* three glints in a row */
};

/* Starts the casing that a fired weapon throws out, at its place on the weapon. `weapon` is the weapon's kind less
   one; the table says which casing it throws, if any. In an online game whose rules leave ammunition uncounted
   (gRuleBits bit 0x1), the submachine gun and the assault rifle throw none.
   Runs when MotEvent_Effect and Char_FireHeldWeapon call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Effect_SpawnAtBoneByKind(void *owner, Mat44 *m, s32 weapon) {
    Obj250L *e;
    s32 kind;
    u8 *id;
    s32 casing;
    Vec3 at;
    Vec3 ofs;

    if ((weapon == WEAPON_KIND_SUBMACHINE_GUN - 1 || weapon == WEAPON_KIND_ASSAULT_RIFLE - 1) && (gRuleBits[0] & 1) &&
        get_session_mode_byte() == 1) {
        return;
    }
    kind = D_00717B70[weapon];
    if (kind == CASING_NONE) {
        return;
    }
    casing = (u8)kind;
    id = &D_00717AB8[casing];
    if ((e = Effect_AllocForId(*id)) != NULL) {
        e->active = 1;
        e->unk2 = 6;
        e->id = *id;
        e->unk1F4 = D_00363950;
        e->kind = 7;
        e->update = Effect_UpdateThrownCasing;
        e->unk4 = kind;
        e->draw = Actor_DrawByKind;
        e->target = owner;
        flmatInit(&e->mtxCopy);
        flmatGetTrans(&at, m);
        flvecApplyMat33(&ofs, &D_00717AD0[casing], m);
        Vec3_Add(&at, &at, &ofs);
        Mtx_RotAngles(0, 0x10000 - Mat_GetHeading(m), 0, &e->mtxCopy);
        flmatSetTrans(&e->mtxCopy, at.x, at.y, at.z);
        e->mtx = &e->mtxCopy;
        e->flags = 0x8193;
    }
}

/* Starts one of three glints, picked by chance, at a place, tinted, and says how long to wait for the next one. The
   waits take turns: none, two seconds and three seconds after the glint has gone, less 4 frames that the caller waits
   anyway. *turn holds the turn (0 to 2) in its top four bits and the wait in frames in the rest.
   Runs when Zone_RunPeriodicEffect calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Effect_SpawnTintedGlintInTurn(Vec3 *at, s16 *turn, GlintTint *c) {
    Obj250L *e = Effect_Spawn(0, at, 0, (s16)(random_number(1) % 3 + EFFECT_ID_FIRST_GLINT), 0, 0x1A193,
                              Effect_UpdateDelayed);
    s16 n;
    s16 wait;

    if (e == NULL) {
        return;
    }
    Effect_SetTint(e, c->v[0], c->v[1], c->v[2]);
    e->pos = *at;
    e->timer0 = 0;
    e->unkF0 = 30.0f; /* drawn this far toward the camera (Effect_UpdateDelayed) */
    n = *turn >> 12;
    n = n == 2 ? 0 : n + 1;
    *turn = n << 12;
    /* timer1 is the glint's life in sixtieths of a second; half of it is frames. */
    if (n == 0) {
        wait = e->timer1 / 2 + n * 30 - 4; /* match: n is 0 here; without the term the function is 4 short */
    } else {
        wait = e->timer1 / 2 + (n + 1) * 30 - 4;
    }
    if (wait < 0) {
        wait = 0;
    }
    *turn |= wait;
}

/* Lights a player brighter and then darker again over 14 frames, after they use a healing item or take a hit: the
   room's light with the colour of the pulse added. Nothing happens while the room camera has a special view.
   Runs when Actor_DrawByKindF2 calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Char_SetPulseLight(ActorF2 *o) {
    Light light;
    f32 frame;
    f32 k;
    f32 r;
    f32 g;
    f32 b;
    s8 colour;
    s32 left;

    if (D_4912C8[0] == 0 && o != NULL && o->hp > 0) {
        /* match: an if in place of this switch makes the function 5 instructions shorter. */
        switch (D_3B31F5[0]) {
        case 0:
            break;
        default:
            return;
        }
        left = D_3134E4[o->kind];
        if (left >= 0 && left <= 14) {
            colour = D_3134E8[o->kind];
            frame = left;
            memcpy(&light, &gSceneLights.b[0], sizeof(light));
            if (frame <= 7.0f) {
                k = frame / 7.0f;
            } else {
                k = (14.0f - frame) / 7.0f;
            }
            /* A light has two colours: at w[1] to w[3] and at w[9] to w[11] (RoomLight_SetCurrent). */
            r = k * D_0072DB00[colour].x;
            light.w[1] += r;
            g = k * D_0072DB00[colour].y;
            light.w[2] += g;
            b = k * D_0072DB00[colour].z;
            light.w[3] += b;
            light.w[9] += r;
            light.w[10] += g;
            light.w[11] += b;
            flSetRenderState(0x5A, &light);
        }
    }
}
