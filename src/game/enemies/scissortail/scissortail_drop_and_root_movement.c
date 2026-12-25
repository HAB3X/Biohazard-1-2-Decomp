/* BOTH GAMES | game > enemies > scissortail > scissortail_drop_and_root_movement.c */
/* GAME.BIN: the drop and the root movement of an enemy that clings to surfaces.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "vu0.h"
#include "giant_moth.h"

#ifdef VERSION_F2
#define Licker_SetMotion \
    Licker_SetMotionF2
#define Mtx_SetAngles Mtx_SetAngles
#endif

/* The members of an aligned actor that object.h does not name yet. */
typedef struct {
    u8 pad0[VER(0xBA3, 0xBBB)];
    u8 alignMode;
    u8 padBA4[VER(0xC40, 0xC5C) - VER(0xBA4, 0xBBC)];
    f32 scale;
    u8 padC44[VER(0xD18, 0xD30) - VER(0xC44, 0xC60)];
    f32 alignQuat[4];
} DropRootView;

/* Returns v unchanged. accumulate_aligned_root_translation passes two sums through it.
   Code note: passing them through it makes the compiler add them in the original's order, so the rebuilt code is the
   same (match: keeps the operand order of the last two position adds).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline f32 Identity_F32(f32 v) {
    return v;
}
void Licker_SetMotion(Thing *t, s32 motion, f32 start);

/* Moves the scissortail by the distance its animation moves it this frame (its root movement, unk4E4: each motion
   carries its own movement, as a crawl carries the body forward), so you see it travel as its legs move.
   Scissortail_Update runs it every frame its animation may move it. That distance is in the scissortail's own
   directions, so the game turns it the way it faces, and on a wall (alignMode, its posture, 1 or 2) tilts it with the
   wall too; then scales it to its size and by moveScale (how much of the animation's movement it takes).
   - While changing surface (action 1, step 15; File 2 step 11) it uses the turn it is drawn with (unk50) as it is.
   - In attack steps 1 and 2 (the lunge and the leap) only the up-and-down part is kept, scaled by its own number
     (scale); the rest is left out.
   - Else, unless this frame's moveFlags mark 8 says "unscaled", it is scaled to its width, height and length.
   Name: worked out from what it does (an early name, still in lower case).
   Games: Both games.
   Versions: Japanese. */
void accumulate_aligned_root_translation(DrawObjFull *o) {
    DropRootView *v = (DropRootView *)o;
    f32 rot[16];
    f32 quat[16];
    f32 scale[16];

    if (v->alignMode == 0) {
        flmatInit(rot);
        Mtx_SetAngles(o->unk90, o->rot[1], o->unk94, (Mat44 *)rot);
    } else if (o->act[0] == 1 && o->act[1] == VER(0xF, 0xB)) {
        flmatCopy((Mat44 *)rot, (Mat44 *)o->unk50);
    } else if (v->alignMode == 1) {
        flmatInit(rot);
        Mtx_SetAngles(o->unk90, o->rot[1], o->unk94, (Mat44 *)rot);
        flQuatCnv(v->alignQuat, quat);
        flmatMul33_2(rot, quat);
    } else if (v->alignMode == 2) {
        flmatInit(rot);
        Mtx_SetAngles(o->unk90, o->rot[1], o->unk94, (Mat44 *)rot);
        flQuatCnv(v->alignQuat, quat);
        flmatMul33_2(rot, quat);
    }
    if (o->act[0] == 2 && (o->act[1] == 1 || o->act[1] == 2)) {
        flmatMakeScale(scale, 0.0f, v->scale, 0.0f);
        flmatMul33_2(rot, scale);
    } else {
        if (!(o->moveFlags & 8)) {
            flmatMakeScale(scale, o->scale[0], o->scale[1], o->scale[2]);
            flmatMul33_2(rot, scale);
        }
        o->moveFlags &= ~8;
    }
    flvecApplyMat33(o->vel, (f32 *)o->unk4E4, rot);
    o->vel[0] *= o->moveScale;
    o->vel[1] *= o->moveScale;
    o->vel[2] *= o->moveScale;
    o->pos[0] += o->vel[0];
    o->pos[1] = Identity_F32(o->pos[1] + o->vel[1]);
    o->pos[2] = Identity_F32(o->pos[2] + o->vel[2]);
}
