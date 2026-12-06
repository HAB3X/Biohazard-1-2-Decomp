// cc: mwcps2-3.0.3-020716 -O3 -sdatathreshold 0
/* From Marvel vs. Capcom 2's decomp (g-guthrie/mvc2-ps2-decomp, used with the author's permission): src/w1910_d.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_004BACB0 D_00223AF0
#define D_004BACF0 D_00223B30
#define func_003F5540 plReport
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
void func_003ED000(void);

void func_0019EC90(u8 *p);


// src: MVC2 src/w1910_d.c func_003F3770
s32 decode_bm_magic_24bit_image_descriptor_candidate(s32 *d, u16 *s) {
    extern int func_003F5540(const char *, ...);
    extern u8 D_004BACB0[];
    extern u8 D_004BACF0[];
    s32 w;
    if (s[0] != 0x4D42) {
        func_003F5540((const char *)D_004BACB0);
        return 0;
    }
    d[1] = s[9] | (s[10] << 16);
    d[2] = s[11] | (s[12] << 16);
    if (s[14] != 0x18) {
        func_003F5540((const char *)D_004BACF0);
        return 0;
    }
    d[5] = 3;
    w = d[1];
    d[3] = w * 3;
    d[6] = 8;
    d[7] = 0x10;
    d[8] = 0xFF;
    d[9] = 8;
    d[10] = 8;
    d[11] = 0xFF;
    d[12] = 8;
    d[13] = 0;
    d[14] = 0xFF;
    d[15] = 0;
    d[16] = 0;
    d[17] = 0;
    d[0] = 0;
    return 1;
}
