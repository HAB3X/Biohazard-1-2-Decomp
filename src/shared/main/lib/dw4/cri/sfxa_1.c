// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfxa.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define sfxalp_InitLibWork sfxcnv_CnvFrmARGB8888
#ifdef VERSION_F2   /* File 2's names for these */
#define SFX_GetCompoMode func_0017CF10
#endif
#include "dw4/cri/sfx.h"
#include "dw4/string.h"

void sfxalp_InitLibWork();

// src: DW4 src/cri/sfxa.c SFXA_Init
void SFXA_Init(void) __asm__("SFX_CnvFrmARGB8888");

void SFXA_Init(void)  {
    sfxalp_InitLibWork();
}

void sfxalp_InitLibWork();

// src: DW4 src/cri/sfxa.c SFXA_Finish
void SFXA_Finish(void) __asm__("SFXZ_Finish");

void SFXA_Finish(void)  {
}

void sfxcnv_CnvFrmYUV422();

void SFX_CnvFrmYUV422(void) {
    sfxcnv_CnvFrmYUV422();
}

void CFT_Ycc420plnToYcc422pix2UserTable(void *src, void *dst, void *tbl);
void empty_original_three_plane_auxiliary_output_hook_candidate(void *src, void *dst);
void CFT_Ycc420plnToY84C44(void *src, void *dst, void *tbl);
void CFT_Ycc420plnToYcc422pix2(void *src, void *dst);

/* Both modes pick the converter the same way (the original repeats the choice). */
void sfxcnv_CallYcc420plnToYuv422(void *hn, int *para, void *src, void *dst, void *tbl) {
    if (para[0x74 / 4] == 1) {
        if (tbl != 0) {
            CFT_Ycc420plnToYcc422pix2UserTable(src, dst, tbl);
        } else {
            empty_original_three_plane_auxiliary_output_hook_candidate(src, dst);
        }
    } else {
        if (tbl != 0) {
            CFT_Ycc420plnToYcc422pix2UserTable(src, dst, tbl);
        } else {
            empty_original_three_plane_auxiliary_output_hook_candidate(src, dst);
        }
    }
}

void sfxcnv_CallYcc420plnToArgb8888(void *hn, int *para, void *src, void *dst, void *tbl) {
    if (para[0x74 / 4] == 1) {
        if (tbl != 0) {
            CFT_Ycc420plnToY84C44(src, dst, tbl);
        } else {
            CFT_Ycc420plnToYcc422pix2(src, dst);
        }
    } else {
        if (tbl != 0) {
            CFT_Ycc420plnToY84C44(src, dst, tbl);
        } else {
            CFT_Ycc420plnToYcc422pix2(src, dst);
        }
    }
}


/* Converts the part of a frame (left x, top y, w by h) to ARGB8888, with composition mode 0x11 for the time. */
void SFX_CnvFrmClipARGB8888(SfxHn *sfx, SfxFrame *prm, void *out, int x, int y, int w, int h)  {
    int mode;

    prm->width = w;
    prm->height = h;
    sfx_ClipFrame(prm, x, y);
    mode = SFX_GetCompoMode(sfx);
    SFX_SetCompoMode(sfx, 0x11);
    sfxalp_InitLibWork(sfx, prm, out);
    SFX_SetCompoMode(sfx, mode);
}

/* The same to YUV422. */
void SFX_CnvFrmClipYUV422(SfxHn *sfx, SfxFrame *prm, void *out, int x, int y, int w, int h)  {
    int mode;

    prm->width = w;
    prm->height = h;
    sfx_ClipFrame(prm, x, y);
    mode = SFX_GetCompoMode(sfx);
    SFX_SetCompoMode(sfx, 0x11);
    sfxcnv_CnvFrmYUV422(sfx, prm, out);
    SFX_SetCompoMode(sfx, mode);
}
