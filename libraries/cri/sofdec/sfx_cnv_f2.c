// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfx_cnv_f2.c */
/* CRI Sofdec effects: turning a movie frame into Z values.
   From fzero-gx-decomp (CC0): src/rel/movie_module/sfx_cnv.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

typedef struct SfxHn SfxHn;
typedef struct SfxFrame SfxFrame;

void sfxcnv_CnvFrmZcmn(SfxHn *sfx, SfxFrame *frame, int bits, void *out);

/* Converts one picture of a depth movie (a movie whose pictures hold how far away each dot is, used to hide parts of 3D
   objects behind the scenery) into depth values of 32 bits (4 bytes) each.
   Name: CRI's, from Capcom Fighting Evolution's symbol list. The movie player calls it through mwPlyFxCnvFrmZ32.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfx_cnv.c fn_12_D38 (the same bytes as this function, under the donor's name)
void SFX_CnvFrmZ32(SfxHn *sfx, SfxFrame *frame, void *out) {
    sfxcnv_CnvFrmZcmn(sfx, frame, 32, out);
}

/* Converts one picture of a depth movie (see SFX_CnvFrmZ32) into depth values of 16 bits (2 bytes) each.
   Name: CRI's, from Capcom Fighting Evolution's symbol list. The movie player calls it through mwPlyFxCnvFrmZ16.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfx_cnv.c fn_12_D60 (the same bytes as this function, under the donor's name)
void SFX_CnvFrmZ16(SfxHn *sfx, SfxFrame *frame, void *out) {
    sfxcnv_CnvFrmZcmn(sfx, frame, 16, out);
}
