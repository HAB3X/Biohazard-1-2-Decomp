// cc: mwcps2-3.0.3-020716 -O3 -str readonly
/* FILE 1 ONLY | game > game flow > messages > message_attach_f1.c */
/* Fixing a message's thing (a prop in a cutscene) to a bone of a set's or another thing's model: the step
   Msg_RunActorMoves (message_frame.c) takes for a thing move of kind 3. It sits among the player code at 0x005417C0,
   away from the other message functions.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "message.h"
#include "vu0.h"
#include "alpha_hunter_actions.h"


#ifdef NON_MATCHING /* right length, 10 of 129 words differ: the three angle conversions use f2 and f3 the
                       other way round (the game keeps 65536 in f2 and kTwoPi in f3) and multiply in the
                       other order. Only MW 3.0.3 gives the game's length and hazard nops; 3.0b38 and b52
                       come out 2 words short */
/* Turns an angle counted with 65536 to a full turn (the game's own angle unit) into radians, the unit the maths
   functions take (two pi, about 6.28, to a full turn), for Msg_AttachActor.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static inline f32 Msg_AngleToRadians(f32 a) {
    return a * kTwoPi / 65536.0f;
}

/* Fixes a message's thing (a prop in a cutscene) to bone n of what it attaches to, a set's or another thing's model,
   so the prop moves with it. The thing takes the bone's matrix (a grid of numbers that holds its turn and place), is
   moved by the move's offset (scaled by the target's size) and turned by the move's angles (0x10000 a full turn).
   Models of category 10 (a kind of model, not named yet) keep their bone matrices in another list. Msg_RunActorMoves
   calls it for a thing move of kind 3 (attach); you see a prop held in a character's hand in a cutscene.
   Code note: an unfinished draft that does not yet rebuild the original exactly, so the game uses the original's
   code.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Msg_AttachActor(MsgThing *t, s32 to, MsgThingMove *m, s32 n) {
    f32 rx, ry, rz;
    u16 *ang;
    u8 *mm;
    u8 *o;
    u8 *p;
    f32 rot[16];
    Vec3 v;
    Vec3 w;

    p = (u8 *)t;
    o = (u8 *)to;
    mm = (u8 *)m;
    if (o[2] != 10) {
        Mat44 **q = (Mat44 **)(*(u8 **)(o + 0x34) + 0x820) + n;
        *(Mat44 *)(p + 0x30) = **q;
        flmatGetTrans(p + 0x20, *q);
    } else {
        Mat44 *src = (*(Mat44 ***)(o + 0x70))[n];
        *(Mat44 *)(p + 0x30) = *src;
        flmatGetTrans(p + 0x20, src);
    }
    flvecNormalize(p + 0x30);
    flvecNormalize(p + 0x40);
    flvecNormalize(p + 0x50);
    v = *(Vec3 *)(mm + 0xC);
    ang = (u16 *)(mm + 0x18);
    v.x *= ((f32 *)(o + 0xB4))[0];
    v.y *= ((f32 *)(o + 0xB4))[1];
    v.z *= ((f32 *)(o + 0xB4))[2];
    flvecApplyMat33(&w, &v, p + 0x30);
    ((f32 *)(p + 0x20))[0] = ((f32 *)(p + 0x20))[0] + w.x;
    ((f32 *)(p + 0x20))[1] = w.y + ((f32 *)(p + 0x20))[1];
    ((f32 *)(p + 0x20))[2] = w.z + ((f32 *)(p + 0x20))[2];
    flmatInit(rot);
    rx = Msg_AngleToRadians((s32)ang[0]);
    ry = Msg_AngleToRadians((s32)ang[1]);
    rz = Msg_AngleToRadians((s32)ang[2]);
    flmatRotXYZ33(rot, rx, ry, rz);
    flmatMul33(p + 0x30, rot, p + 0x30);
}
#endif
