// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* GAME.BIN (File 2): the actions that run one of a table of states and then step a counter byte. */

#include "common.h"
#include "thing.h"

typedef struct {
    u8 pad0[0xBE4];
    f32 unkBE4;         /* 0xBE4 */
    f32 unkBE8;         /* 0xBE8 */
    u8 padBEC[0xCA8 - 0xBEC];
    s32 unkCA8;         /* 0xCA8 */
} MoveView;

typedef void (*StateFn)(Thing *t);
extern StateFn D_00249750;
extern StateFn D_00249758;
void func_00604750(Thing *t, f32 x, s32 a, s32 b, f32 y);
void func_0057A790(Thing *t, s32 a);

/* Moves the actor toward its goal (func_00604750), then on step 0 shows it and resets the four bytes at 0xCE4-0xCE7, runs the
   state the first table picks by act[1] and steps the counter byte at 0xC57 down. */
void func_00579820(Thing *t) {
    func_00604750(t, ((MoveView *)t)->unkBE4, ((MoveView *)t)->unkCA8, 8, ((MoveView *)t)->unkBE8);
    if (t->act[2] == 0) {
        t->visible = 1;
        FIELD(t, u8, 0xCE6) = 0xFF;
        FIELD(t, u8, 0xCE5) = 0xFF;
        FIELD(t, u8, 0xCE4) = 0xFF;
        FIELD(t, u8, 0xCE7) = 0xFF;
    }
    (&D_00249750)[t->act[1]](t);
    func_0057A790(t, 0);
}

/* The same without the move, for the second state table, stepping the counter byte up. */
void func_00579BE0(Thing *t) {
    if (t->act[2] == 0) {
        t->visible = 1;
        FIELD(t, u8, 0xCE6) = 0xFF;
        FIELD(t, u8, 0xCE5) = 0xFF;
        FIELD(t, u8, 0xCE4) = 0xFF;
        FIELD(t, u8, 0xCE7) = 0xFF;
    }
    (&D_00249758)[t->act[1]](t);
    func_0057A790(t, 1);
}
