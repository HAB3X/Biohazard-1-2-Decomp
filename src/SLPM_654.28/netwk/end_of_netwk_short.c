/* NETWK.BIN: short functions at the end of the overlay (File 1 only). */
#include "common.h"
#include "mh1/types.h"

extern s8 D_0062E230[];
extern s8 D_0062E240[];
extern u8 D_0062E65B[];
int func_001AD470();
int func_001B39B0();
int free_channel_slots_4200_and_flush();

void func_005D3170(void) {
    if ((D_0062E230[0] != 6) && (D_0062E65B[0] == 0xB)) {
        D_0062E65B[0] = 0;
        D_0062E240[0] += 1;
    }
}

void func_005D31C0(void) {
    if ((D_0062E230[0] != 6) && (D_0062E65B[0] == 0xD)) {
        D_0062E65B[0] = 0;
        D_0062E240[0] += 1;
    }
}

void func_005D3700(void) {
    func_001AD470();
    free_channel_slots_4200_and_flush(0x1B);
    func_001B39B0(7);
}

void func_001AE430(s32 a, s32 b);
void func_001AE290(void);
void func_0019CD60(s32 n, s32 *handles);
typedef struct {
    s16 x, y, w, h;
    u32 color;
    s16 u0, v0, u1, v1;
} Sprite2D;
s32 func_001AAB10(Sprite2D *s);
void flSetRenderState(s32 cmd, u32 arg);

/* The same code as func_005415E0, other symbols. */
void func_005D4BD0(s32 tex, Sprite2D *s) {
    if (tex != 0) {
        func_001AE290();
        flSetRenderState(0xD, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x63, 0);
        flSetRenderState(0x6C, 0);
        func_0019CD60(1, &tex);
        flSetRenderState(4, tex);
        func_001AE430(4, 5);
        func_001AAB10(s);
    }
}
