/* GAME.BIN (File 2): makes a thing for an item id in the room. */

#include "common.h"
#include "item.h"

ItemObj *ItemObj_Alloc(s32 n);
s16 func_00345610(ItemObj *o, s16 id);
void func_00341EB0(void *o);
void func_005677F0(ItemObj *o);
void func_005B1910(ItemObj *o, void *x);
void flmatInit(f32 *m);

/* Starts an item thing for model id with the update func_005677F0, its animation frame halved at the game's slow speed,
   and hands x to func_005B1910; NULL when the pool is full. */
ItemObj *func_00565220(s32 id, s32 frame, void *x) {
    ItemObj *o;

    if ((o = ItemObj_Alloc(1)) == NULL) {
        return NULL;
    }
    o->active = 1;
    o->unk2 = 8;
    o->id = id;
    o->unk4 = 0;
    o->draw = func_00341EB0;
    o->unk238 = 0xFF;
    o->update = func_005677F0;
    o->unk218 = 0.0f;
    func_00345610(o, id);
    o->unk1 = 0;
    o->frame = *(u8 *)0x3137AC != 0 ? (s16)frame / 2 : (s16)frame;
    o->pos[2] = 0.0f;
    o->pos[1] = 0.0f;
    o->pos[0] = 0.0f;
    o->rot[2] = 0;
    o->rot[1] = 0;
    o->rot[0] = 0;
    o->scale[2] = 1.0f;
    o->scale[1] = 1.0f;
    o->scale[0] = 1.0f;
    flmatInit(o->mat);
    func_005B1910(o, x);
    return o;
}
