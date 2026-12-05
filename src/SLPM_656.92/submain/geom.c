/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/shared/submain/geom.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
#include "common.h"
#include "model.h"
#include "object.h"
void clr_eft_work(void);
void func_001AEC40(void (*fn)(void));
void func_001AEC40(void (*fn)(void));
void func_001B3920(void);
void func_001B3920(void);
void func_00341AF0(void);

void func_00344C80(void);

void func_00344C80(void) {
    clr_eft_work();
    func_001AEC40(func_00341AF0);
    func_001B3920();
}

/* File 2's room object model, as far as this reads it: its object ids sit in 4-byte entries. */
typedef struct {
    u8 unk0[0x12820];
    s16 nroots;             /* 0x12820 */
    u8 unk12822[0x128E4 - 0x12822];
    struct {
        s16 id;
        u8 unk2[2];
    } root[0x60];           /* 0x128E4 */
} RoomObjModel2;

extern RoomObjModel2 D_0039B740;

/* As SUBMAIN's func_00342450: which of the room's object models is id (-1: none). */
s16 func_00345710(s16 id) {
    s32 i;

    for (i = 0; i < D_0039B740.nroots; i++) {
        if (id == D_0039B740.root[i].id) {
            return i;
        }
    }
    return -1;
}

typedef struct {
    s16 a, b, c, d;
} Angles4;

void func_00346CD0(s16 *ang, const f32 *from, const f32 *to);

static inline s32 HasBones(DrawObjFull *o) {
    s32 has = 0;

    if (o->model != NULL && *(FlBone **)&o->model->unk0[0x820] != NULL) {
        has = 1;
    }
    return has;
}

/* As SUBMAIN's func_00346E40 (the angles from one character's bone to another's, their positions
   while they have no bones), for two active characters only. */
void func_0034A0E0(DrawObjFull *o, u16 bone, DrawObjFull *p, u16 pbone, s16 *ang) {
    Angles4 out;
    const f32 *from;
    const f32 *to;

    if (ang != NULL && o != NULL && p != NULL && o->active != 0 && p->active != 0) {
        if (HasBones(o)) {
            from = ((FlBone **)&o->model->unk0[0x820])[bone]->world[3];
        } else {
            from = o->unk38;
        }
        if (HasBones(p)) {
            to = ((FlBone **)&p->model->unk0[0x820])[pbone]->world[3];
        } else {
            to = p->unk38;
        }
        func_00346CD0((s16 *)&out, from, to);
        *(Angles4 *)ang = out;
    }
}
