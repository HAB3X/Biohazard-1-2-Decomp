// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* From Marvel vs. Capcom 2's decomp (g-guthrie/mvc2-ps2-decomp, used with the author's permission): src/nh9_a.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#define D_004C253C D_00239F1C
#define D_00634030 D_002A1100
#define D_006340C0 D_00292FC0
#define func_00103E00 SignalSema
#define func_00103E20 WaitSema
#define func_00106E68 sceSifCallRpc
#define func_00423890 D_001A7960
typedef unsigned char u8;
typedef int s32;

extern s32 D_004C253C;
extern s32 D_006340C0[];
extern u8 D_00634030[];
extern void func_00423890(void);


// src: MVC2 src/nh9_a.c func_004238A0
s32 SdrGetStateSend(s32 a, s32 b) {
    extern void func_00103E20(s32);
    extern void func_00103E00(s32);
    extern s32 func_00106E68(u8 *, s32, s32, void *, s32, void *, s32, void *, s32);
    func_00103E20(D_004C253C);
    D_006340C0[0] = b;
    if (func_00106E68(D_00634030, a, 1, D_006340C0, 0x10, D_006340C0, 0x10, func_00423890, D_004C253C) < 0) {
        func_00103E00(D_004C253C);
        return -9;
    }
    return 0;
}
