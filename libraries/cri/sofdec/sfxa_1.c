// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfxa_1.c */
/* CRI SFX: converting a frame, or a part of one, to ARGB8888 or YUV422. DW4's SFXA_Init and SFXA_Finish have the
   shape of two of these functions.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfxa.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfx_ob.h" /* Outbreak's layout */

void sfxcnv_CnvFrmARGB8888(SfxHn *hn, SfxFrame *frm, void *out);
void sfxcnv_CnvFrmYUV422(SfxHn *hn, SfxFrame *frm, void *out);
void CFT_Ycc420plnToYcc422pix2UserTable(void *src, void *dst, void *tbl);
void empty_original_three_plane_auxiliary_output_hook_candidate(void *src, void *dst);
void CFT_Ycc420plnToY84C44(void *src, void *dst, void *tbl);
void CFT_Ycc420plnToYcc422pix2(void *src, void *dst);

/* Converts a decoded picture into 32-bit colour.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfxa.c SFXA_Init (the same bytes as this function, under the donor's name)
void SFX_CnvFrmARGB8888(SfxHn *hn, SfxFrame *frm, void *out) {
    sfxcnv_CnvFrmARGB8888(hn, frm, out);
}

/* Would shut the depth part of the converter library down; nothing to do.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfxa.c SFXA_Finish (the same bytes as this function, under the donor's name)
void SFXZ_Finish(void) {
}

/* Converts a decoded picture into the brightness-and-colour layout with colour at half width.
   Games: Both games.
   Versions: Japanese. */
void SFX_CnvFrmYUV422(SfxHn *hn, SfxFrame *frm, void *out) {
    sfxcnv_CnvFrmYUV422(hn, frm, out);
}

/* Calls the conversion from separate brightness and colour parts to the half-width-colour layout, with the game's
   table if there is one. In this build both conversions it can call are empty.
   Games: Both games.
   Versions: Japanese. */
void sfxcnv_CallYcc420plnToYuv422(SfxHn *hn, SfxFrame *frm, void *src, void *dst, void *tbl) {
    if (frm->fmt.chromaPosH == 1) {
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

/* Calls the conversion from separate brightness and colour parts to 32-bit colour, with the game's table if there is
   one. In this build both conversions it can call are empty.
   Games: Both games.
   Versions: Japanese. */
void sfxcnv_CallYcc420plnToArgb8888(SfxHn *hn, SfxFrame *frm, void *src, void *dst, void *tbl) {
    if (frm->fmt.chromaPosH == 1) {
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

/* Converts a rectangle cut out of a picture into 32-bit colour, with the combining mode set to "plain" for the
   duration.
   Games: Both games.
   Versions: Japanese. */
void SFX_CnvFrmClipARGB8888(SfxHn *hn, SfxFrame *frm, void *out, int x, int y, int w, int h) {
    int mode;

    frm->width = w;
    frm->height = h;
    SFX_ShiftYccPtrByPix(frm, x, y);
    mode = SFX_GetCompoMode(hn);
    SFX_SetCompoMode(hn, 0x11);
    sfxcnv_CnvFrmARGB8888(hn, frm, out);
    SFX_SetCompoMode(hn, mode);
}

/* Converts a rectangle cut out of a picture into the half-width-colour layout, with the combining mode set to
   "plain" for the duration.
   Games: Both games.
   Versions: Japanese. */
void SFX_CnvFrmClipYUV422(SfxHn *hn, SfxFrame *frm, void *out, int x, int y, int w, int h) {
    int mode;

    frm->width = w;
    frm->height = h;
    SFX_ShiftYccPtrByPix(frm, x, y);
    mode = SFX_GetCompoMode(hn);
    SFX_SetCompoMode(hn, 0x11);
    sfxcnv_CnvFrmYUV422(hn, frm, out);
    SFX_SetCompoMode(hn, mode);
}
