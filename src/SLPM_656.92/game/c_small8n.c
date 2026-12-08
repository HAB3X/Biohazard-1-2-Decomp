/* GAME.BIN (File 2): moves a thing by its velocity, turned to its heading. */

#include "common.h"
#include "thing.h"

void flmatInit(f32 *m);
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void flmatMakeScale(f32 *m, f32 x, f32 y, f32 z);
void flmatMul2(f32 *m, const f32 *n);
void flvecApplyMat33(f32 *out, const f32 *v, const f32 *m);

/* Moves a thing by its velocity (0x4E4) turned to its heading and scaled by the factor at 0xF0, first widening the
   turn by its scale unless bit 3 of its flags is set (which is cleared here). */
void func_005BA1B0(Thing *t) {
    Mat44 turn;
    Mat44 scale;
    f32 move[3];

    flmatInit((f32 *)&turn);
    func_00340310(0, t->rot[1], 0, &turn);
    if (!(t->unk54A & 8)) {
        flmatMakeScale((f32 *)&scale, t->scale[0], 1.0f, t->scale[2]);
        flmatMul2((f32 *)&turn, (f32 *)&scale);
    }
    t->unk54A &= ~8;
    flvecApplyMat33(move, t->unk4E4, (f32 *)&turn);
    move[0] *= FIELD(t, f32, 0xF0);
    move[1] *= FIELD(t, f32, 0xF0);
    move[2] *= FIELD(t, f32, 0xF0);
    t->pos[0] += move[0];
    t->pos[1] += move[1];
    t->pos[2] += move[2];
}
