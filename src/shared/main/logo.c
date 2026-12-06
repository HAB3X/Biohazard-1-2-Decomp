/* The boot logos: full-screen pictures from demo_com.tex (texture ids 1-3). */
#include "common.h"
#include "sprite2d.h"

s32 rescache_lookup_current(s32 n);
void func_001AE430(s32 a, s32 b);
extern u8 D_002168A0[];

extern Sprite2D D_00217340[2];  /* 512 wide (logo 1) and 640 wide (logos 2, 3) */

s32 rescache_lookup_current(s32 id);
void func_001AE290(void);
void flSetRenderState(s32 cmd, u32 arg);
void func_001AE430(s32 a, s32 b);
s32 func_0019CD60(s32 n, s32 *handles);
s32 func_001AAB10(Sprite2D *s);

#ifdef VERSION_F2
#define D_00216880 f2_D_0021BFA0
s32 flPS2DmaWait(void);
#endif
extern Sprite2D D_00216880;
void func_001B9140(s32 a);

void func_001BAD50(s32 logo) {
    s32 tex;
    s32 wide = logo >= 2;

    tex = rescache_lookup_current(logo);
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
        func_001AAB10(&D_00217340[wide]);
    }
}

/* The "now loading" picture (texture 0, a 256x128 sprite at 368,320) drawn for 3 frames. */
void func_001AF710(void) {
    s32 tex;
    s32 i;

    tex = rescache_lookup_current(0);
    if (tex != 0) {
#ifdef VERSION_F2
        flPS2DmaWait();
#endif
        for (i = 0; i < 3; i++) {
            func_001B9140(1);
            func_001AE430(4, 5);
            flSetRenderState(0x63, 0x10000);
            flSetRenderState(0x6C, 0);
            func_0019CD60(1, &tex);
            flSetRenderState(4, tex);
            func_001AAB10(&D_00216880);
        }
    }
}

/* Draws the picture of D_002168A0 with the texture loaded for the current slot. */
void func_001AF7B0(void) {
    s32 tex = rescache_lookup_current(0);

    if (tex != 0) {
        func_001AE430(4, 5);
        flSetRenderState(0x63, 0x10000);
        flSetRenderState(0x6C, 0);
        func_0019CD60(1, &tex);
        flSetRenderState(4, tex);
        func_001AAB10((Sprite2D *)D_002168A0);
    }
}
