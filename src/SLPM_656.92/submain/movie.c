/* SUBMAIN.BIN, File 2: its own movie starts, as File 1's func_0034A600 (src/shared/submain/movie.c). */
#include "common.h"
#include "cri.h"

/* The player (movie.c's Movie), as far as these use it. */
typedef struct {
    MwPly *ply;
    u8 unk4[0x98 - 4];
} Movie;

extern Movie D_003209B0;
extern Movie *D_0024AEB0;       /* the player in use */
extern u8 D_003137DC[];         /* movie kind (File 1's D_003065CC) */
extern char D_0035F720[], D_0035F890[], D_0035F8A0[], D_0035F8B0[], D_0035F8C8[], D_0035F8E0[], D_0035F938[];

s32 func_001AA5C0(const char *name);
s32 func_001B6980(s32 slot);
void func_001ACDD0(s32 a, const char *name);
void func_001AD190(s32 n);
void func_001AE8E0(s32 a);
void func_003498B0(s32 w, s32 h);
void func_00349E20(void);

/* Plays D_0035F890 once, full screen. */
void func_0034DDF0(void) {
    s32 fid;

    if (func_001B6980(0xE) == 0) {
        D_003137DC[0] = 0;
        D_0024AEB0 = &D_003209B0;
        if (D_0024AEB0->ply == NULL) {
            func_003498B0(0x200, 0x140);
            if (D_0024AEB0->ply == NULL) {
                return;
            }
        }
        fid = func_001AA5C0(D_0035F890);
        if (fid == -1) {
            func_00349E20();
        } else {
            mwPlyEntryAfs(D_0024AEB0->ply, 3, fid);
            mwPlySetLpFlg(D_0024AEB0->ply, 0);
            mwPlyStartSeamless(D_0024AEB0->ply);
            mwPlyReleaseSeamless(D_0024AEB0->ply);
        }
        func_001ACDD0(0, D_0035F8A0);
        func_001AD190(0);
        func_001AE8E0(0);
    }
}

/* Plays D_0035F720 once. */
void func_0034DEE0(void) {
    s32 fid;

    if (func_001B6980(0xE) == 0) {
        D_003137DC[0] = 0;
        D_0024AEB0 = &D_003209B0;
        if (D_0024AEB0->ply == NULL) {
            func_003498B0(0x200, 0x140);
            if (D_0024AEB0->ply == NULL) {
                return;
            }
        }
        fid = func_001AA5C0(D_0035F720);
        if (fid == -1) {
            func_00349E20();
        } else {
            mwPlyEntryAfs(D_0024AEB0->ply, 3, fid);
            mwPlySetLpFlg(D_0024AEB0->ply, 0);
            mwPlyStartSeamless(D_0024AEB0->ply);
            mwPlyReleaseSeamless(D_0024AEB0->ply);
        }
        func_001ACDD0(0, D_0035F8B0);
        func_001AD190(0);
        func_001AE8E0(0);
    }
}

/* Plays D_0035F8C8 once, full size. */
void f2_func_0034DFD0(void) {
    s32 fid;

    if (func_001B6980(0xE) == 0) {
        D_003137DC[0] = 2;
        D_0024AEB0 = &D_003209B0;
        if (D_0024AEB0->ply == NULL) {
            func_003498B0(0x200, 0x1C0);
            if (D_0024AEB0->ply == NULL) {
                return;
            }
        }
        fid = func_001AA5C0(D_0035F8C8);
        if (fid == -1) {
            func_00349E20();
        } else {
            mwPlyEntryAfs(D_0024AEB0->ply, 3, fid);
            mwPlySetLpFlg(D_0024AEB0->ply, 0);
            mwPlyStartSeamless(D_0024AEB0->ply);
            mwPlyReleaseSeamless(D_0024AEB0->ply);
        }
        func_001ACDD0(0, D_0035F8E0);
        func_001AD190(0);
        func_001AE8E0(0);
    }
}

/* As File 1's func_0034AB10, without looping. */
void func_0034E310(void) {
    s32 fid;

    if (func_001B6980(0xE) == 0) {
        D_003137DC[0] = 2;
        D_0024AEB0 = &D_003209B0;
        if (D_0024AEB0->ply == NULL) {
            func_003498B0(0x200, 0x170);
            if (D_0024AEB0->ply == NULL) {
                D_003137DC[0] = 0;
                return;
            }
        }
        if ((fid = func_001AA5C0(D_0035F938)) == -1) {
            func_00349E20();
            return;
        }
        mwPlyEntryAfs(D_0024AEB0->ply, 3, fid);
        mwPlySetLpFlg(D_0024AEB0->ply, 0);
        mwPlyStartSeamless(D_0024AEB0->ply);
    }
}
