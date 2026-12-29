// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > effects > effect_followers_f2.c */
/* File 2's effects and shots that stay with a character: on the muzzle of its weapon, above it, or in the place of a
   shot of its own. */

#include "common.h"
#include "effect.h"
#include "options.h"
#include "vu0.h"
#include "effect_followers_f2.h"

/* How long a shot of kind 21 lasts, in frames. */
#define LINKED_SHOT_FRAMES 75

/* One frame of a shot of kind 21 (Shot_Update). Its first frame hides the shot and starts effect 0x8B in its place,
   turned the way its owner faces. When the shot is hit, or after 75 frames, it is taken out of hits and collision and
   freed.
   File 2 only. */
void Shot_LinkEffectUntilHit(ActorF2 *o) {
    void *owner = o->owner;
    u8 action = o->act[0];

    switch (action) {
    case 0: /* start */
        o->act[0] = action + 1;
        o->visible = 0;
        o->timer0 = LINKED_SHOT_FRAMES;
        Effect_LinkTurnedToActor(o, owner);
        /* fall through */
    case 1: /* wait */
        if ((u8)o->hitPending != 0 || --o->timer0 <= 0) {
            o->act[0]++;
            o->contactFlags |= 1; /* left out of hits and collision */
            Shot_HideAndFree(o);
        }
        break;
    }
}

#define QUARTER_TURN 1.5707964f    /* in radians */

/* Puts an effect on the muzzle of the weapon its target holds, turned to point along it. Returns the weapon's model,
   or NULL when the target holds nothing.
   File 2 only. */
void *Effect_PlaceAtHeldMuzzle(ActorF2 *o) {
    HeldThing *weapon = D_003967EC[((Character *)o->target)->handItem].model;

    if (weapon != NULL) {
        Vec3 pos;
        f32 m[16];

        flvecApplyMat33(&pos, gWeapons[(u16)((Character *)o->target)->weaponKind].muzzle, weapon->mtx);
        pos.x += weapon->pos[0];
        pos.y += weapon->pos[1];
        pos.z += weapon->pos[2];
        flmatInit(m);
        flmatRotY33(m, -QUARTER_TURN);
        flmatRotX33(m, QUARTER_TURN);
        flmatMul33_2(m, weapon->mtx);
        flmatCopy(o->mtx, m);
        *(Vec3 *)((Obj250L *)o)->ofs = pos; /* an effect with a matrix is drawn at ofs */
    }
    return weapon;
}

/* Starts effect 0x83 lying flat, 150 game units above an actor (up as the actor stands) and turned with it.
   File 2 only. */
void Effect_SpawnAboveActor(ActorF2 *o) {
    Vec3 above = {0};   /* first the zero offset the effect starts with, then 150 up.
                           match: with two vectors the function takes more of the stack. */
    Obj250L *e;

    e = Effect_Spawn(o->mtx, &above, 0, 0x83, 0, EFFECT_FLAGS_STANDARD, Effect_UpdateSimple);
    if (e != NULL) {
        flmatInit(&e->mtxCopy);
        Mtx_RotAngles(0xC000, 0, 0, (f32 *)&e->mtxCopy); /* three quarters of a turn: flat */
        flmatMul33_2(&e->mtxCopy, o->mtx);
        above.y = 150.0f;
        flvecApplyMat33_2(&above, o->mtx);
        e->mtxCopy.m[3][0] = o->mtx[12] + above.x;
        e->mtxCopy.m[3][1] = o->mtx[13] + above.y;
        e->mtxCopy.m[3][2] = o->mtx[14] + above.z;
    }
}
