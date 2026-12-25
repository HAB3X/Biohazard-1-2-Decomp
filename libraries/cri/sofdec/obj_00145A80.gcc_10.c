// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > obj_00145A80.gcc_10.c */
/* CRI Sofdec player (MWSFD): the colour conversion switch, and converting half a frame.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_00145A80.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/mwply_ob.h" /* Outbreak's layout */
#include "cri/sfx_ob.h" /* Outbreak's layout */

void MWSFD_CnvFrmClipARGB8888(MwsfdPly *ply, MwsfdFrm *frm, void *out, int x, int y, int w, int h);
void MWSFD_CnvFrmClipYUV422(MwsfdPly *ply, MwsfdFrm *frm, void *out, int x, int y, int w, int h);

/* Gives the picture converter's setting for the TV colour range (CCIR 601, the TV standard: brightness runs 16 to 235
   rather than 0 to 255). No code in either game calls it.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_00145A80.gcc.c func_00145E38 (the same bytes as this function, under the donor's name)
int MWSFD_GetCcirFx(void) {
    return SFX_GetCcirFx();
}

/* Turns the top half of a decoded movie picture (one the decoder has unpacked from the movie file) into ARGB8888: 4
   bytes a pixel, one each for see-through, red, green and blue. It hands the top half's rows to
   MWSFD_CnvFrmClipARGB8888. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_00145A80.gcc.c MWSFD_CnvFrmUpHalfARGB8888
void MWSFD_CnvFrmUpHalfARGB8888(MwsfdPly *ply, MwsfdFrm *frm, void *out) {
    MWSFD_CnvFrmClipARGB8888(ply, frm, out, 0, 0, frm->width, frm->height / 2);
}

/* Turns the bottom half of a decoded movie picture into ARGB8888 (4 bytes a pixel: see-through, red, green, blue),
   through MWSFD_CnvFrmClipARGB8888. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
void MWSFD_CnvFrmLowHalfARGB8888(MwsfdPly *ply, MwsfdFrm *frm, void *out) {
    MWSFD_CnvFrmClipARGB8888(ply, frm, out, 0, frm->height / 2, frm->width, frm->height / 2);
}

/* Turns the top half of a decoded movie picture into YUV422, the TV's own way of storing colour: each pixel keeps its
   brightness, but each pair of pixels side by side shares one colour value, so a picture takes 2 bytes a pixel. It
   hands the top half's rows to MWSFD_CnvFrmClipYUV422. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
void MWSFD_CnvFrmUpHalfYUV422(MwsfdPly *ply, MwsfdFrm *frm, void *out) {
    MWSFD_CnvFrmClipYUV422(ply, frm, out, 0, 0, frm->width, frm->height / 2);
}

/* Turns the bottom half of a decoded movie picture into YUV422 (each pixel keeps its brightness, each pair side by side
   shares one colour value: 2 bytes a pixel), through MWSFD_CnvFrmClipYUV422. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
void MWSFD_CnvFrmLowHalfYUV422(MwsfdPly *ply, MwsfdFrm *frm, void *out) {
    MWSFD_CnvFrmClipYUV422(ply, frm, out, 0, frm->height / 2, frm->width, frm->height / 2);
}
