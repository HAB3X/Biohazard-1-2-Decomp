/* BOTH GAMES | game > not sorted yet > item_follow_bone_basis.c */
/* An item's model kept on one of a character's bones, and (File 1) an item moved along two key curves during a
   motion.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "item.h"
#include "effect.h"
#include "vu0.h"
#include "model.h"
#include "actor_step.h"
#include "item_follow_bone_basis_decls.h"


/* Keeps an item's model in a character's hand, every frame (Char_ShowHeldItem calls it). It takes the bone's place and
   turn (with the bone's size taken out, so the item keeps its own size), adds a fixed offset (D_006D7918) scaled by
   the character's size and turned with the bone, mirrored across for bone 0xF (by the mirror, the other hand's bone;
   which hand is not known yet), and turns the item half a turn when the effect asks (its byte 4 set).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Item_FollowBoneBasis(DrawObjFull *o, void *fx, s32 bone) {
    f32 world[3];
    Vec3 off = D_006D7918;
    Vec3 rot = {0};
    Mat44 m;
    ItemObj *obj;

    obj = (ItemObj *)((Obj250L *)fx)->owner;
    if (obj != NULL) {
        Mat44 **jp = &((Mat44 **)((Slot1468 *)o->model)->blockTable)[bone];
        *(Mat44 *)obj->mat = **jp;
        flmatGetTrans(obj->pos, *jp);
        flvecNormalize(&obj->mat[0]);
        flvecNormalize(&obj->mat[4]);
        flvecNormalize(&obj->mat[8]);
        off.x *= o->scale[0];
        off.y *= o->scale[1];
        off.z *= o->scale[2];
        if (bone == 0xF) {
            off.x *= -1.0f;
        }
        if (((Obj250L *)fx)->unk4 != 0) {
            rot.y = gSinCosPi; /* turned round */
        }
        flvecApplyMat33(world, &off.x, obj->mat);
        ((Vec3 *)obj->pos)->x += ((Vec3 *)world)->x;
        ((Vec3 *)obj->pos)->y += ((Vec3 *)world)->y;
        ((Vec3 *)obj->pos)->z += ((Vec3 *)world)->z;
        flmatInit((f32 *)&m);
        flmatRotXYZ33(&m, rot.x, rot.y, rot.z);
        flmatMul33(obj->mat, &m, obj->mat);
    }
}

#ifdef VERSION_F1
/* Jim's coin toss (character 2, Jim; item 0x193, his coin), File 1. A task that runs with Jim's animation 0x125 while
   he is in action 1, step 0xB6 or 0x40: it makes the coin's model at an offset turned to Jim's facing, hidden, then
   moves it each frame along two curves (lists of values at set frames, read between their points): one for how far
   the coin has turned end over end, one for its height. It shows the coin from frame 0x62 (98 sixtieths, about 1.6
   seconds in). It frees the coin and itself at the end of the curves or when the animation stops. The curve frames
   are in 60ths of a second, so it moves two of them each frame at 30 frames a second.
   create_class_two_actor_callback starts it; the player sees Jim flip his coin.
   Name: worked out from what it does.
   How the games differ: File 2 has its own copy, not yet written as C.
   Games: File 1 only.
   Versions: Japanese. */
void Task_MoveItemAlongKeyCurves(SwingItemTask *task) {
    DrawObjFull *owner;
    s32 n;
    ItemObj *item;
    s32 j;
    SwingKey *k;
    f32 v[2];
    Vec3 ofs;
    f32 *y;

    item = task->item;
    owner = task->owner;

    if (owner->act[0] != 1 || (owner->act[1] != 0xB6 && owner->act[1] != 0x40)
        || owner->motionTracks[1].motion != 0x125) {
        task->step = 0xFF;
    }
    switch (task->step) {
    case 0:
        task->step++;
        task->key = 0;
        task->frame = 0;
        task->item = (ItemObj *)ItemActor_New(0x193, 0);
        if (task->item == NULL) {
            task->step = 0xFF;
            return;
        }
        ofs = D_006D79B0;
        flvecRotY(&ofs, D_00239D30 * (f32)(s32)(u16)owner->rot[1] / 65536.0f);
        Vec3_Add(task->at, owner->pos, &ofs.x);
        item = task->item;
        item->flags |= 0x80000000; /* hidden for now */
        /* fall through */
    case 1:
        for (n = 0, y = &v[1]; n < gOptionsHalfRate[0] + 1; n++) {
            if (task->frame == 0x62) { /* show it from frame 0x62 */
                item->flags &= ~0x80000000;
            }
            for (j = 0; j < 2; j++) {
                k = &D_0023A910[j][task->key];
                v[j] = (k[1].value - k[0].value) * (f32)(task->frame - k[0].frame) / (f32)(k[1].frame - k[0].frame)
                    - -k[0].value;
            }
            task->frame++;
            if (k[1].frame <= task->frame) {
                k++;
                task->key++;
            }
            if (k[1].frame < 0) {
                task->step++;
            }
            flmatInit(item->mat);
            flmatRotX33(item->mat, v[0]);
            item->pos[0] = task->at[0];
            item->pos[1] = task->at[1] + *y;
            item->pos[2] = task->at[2];
        }
        break;
    default:
        if (task->item != NULL) {
            ItemActor_Free(task->item);
        }
        Task_Free(task);
        break;
    }
}
#endif
