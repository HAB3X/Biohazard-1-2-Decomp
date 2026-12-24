// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfxz_scan3.c */
/* CRI SFX, depth part (SFXZ): converting a frame's depth picture.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfxz.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfx_ob.h" /* Outbreak's layout */

void sfxcnv_CnvFrmZcmn(SfxHn *hn, SfxFrame *frm, int zbit, int arg);

/* Converts a depth-movie picture into 16-bit depth values.
   Games: Both games; File 2 also has its own copy in sfx_cnv_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/sfxz.c SFX_CnvFrmZ16
void SFX_CnvFrmZ16(SfxHn *hn, SfxFrame *frm, int arg) {
    sfxcnv_CnvFrmZcmn(hn, frm, 16, arg);
}

/* Asks for 24-bit depth values, for which no layout has a conversion.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfxz.c SFX_CnvFrmZ24
void SFX_CnvFrmZ24(SfxHn *hn, SfxFrame *frm, int arg) {
    sfxcnv_CnvFrmZcmn(hn, frm, 24, arg);
}

/* Converts a depth-movie picture into 32-bit depth values.
   Games: Both games; File 2 also has its own copy in sfx_cnv_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/sfxz.c SFX_CnvFrmZ32
void SFX_CnvFrmZ32(SfxHn *hn, SfxFrame *frm, int arg) {
    sfxcnv_CnvFrmZcmn(hn, frm, 32, arg);
}
