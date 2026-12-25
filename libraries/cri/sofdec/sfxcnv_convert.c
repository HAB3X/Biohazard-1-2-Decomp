// cc: ee-gcc2.96 -O2 -G0 -fno-schedule-insns
/* BOTH GAMES | libraries > cri > sofdec > sfxcnv_convert.c */
/* The SFX converters that turn one decoded frame into pixels. Written from Outbreak's code, with the structure
   names of the Digimon World 4 SFX files. The converters that describe the source planes and the output picture on
   the stack and hand them to a CFT colour converter matched at sfxcnv_scan3.c's flags (-O2 -G0) and moved there.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "cri/sfx_ob.h" /* Outbreak's layout */

/* Converts the first half-image of a picture stored as two separate half-images, then moves the picture's start places
   (where each of its three parts begins in memory) on to the second, ready for the next call.
   Name: CRI's, from Monster Hunter's symbol list. Nothing in the game calls it.
   Games: Both games.
   Versions: Japanese. */
void SFX_CnvFrmYUV420FromDivField(SfxHn *hn, SfxFrame *frm, void *dst) {
    int width;
    int rows;
    int fieldRows;
    int height = frm->height;

    SFX_GetOutBufSize(hn, &width, &rows);
    fieldRows = height / 2;
    frm->height = frm->height / 2;
    SFX_SetMaxRowToYccPln(frm, fieldRows);
    sfxcnv_CnvFrmYUV422(hn, frm, dst);
    SFX_SetMaxRowToYccPln(frm, height);
    SFX_ShiftYccPtrByLine(frm, fieldRows);
}

