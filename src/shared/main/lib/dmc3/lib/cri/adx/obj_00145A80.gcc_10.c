// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_00145A80.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00145DA8 SFX_GetCcirFx
#define func_00145E38 get_global_movie_conversion_second_stage_mode_adapter_candidate
void func_00145DA8();


// src: DMC3 src/lib/cri/adx/obj_00145A80.gcc.c func_00145E38
void func_00145E38() {
    func_00145DA8();
}

/* Convert half of a frame (frm: width at +8, height at +0xC) through the clipping converters. */
void MWSFD_CnvFrmClipARGB8888(void *hn, void *frm, void *buf, int x, int y, int w, int h);
void MWSFD_CnvFrmClipYUV422(void *hn, void *frm, void *buf, int x, int y, int w, int h);

void func_00161ED8(void *hn, int *frm, void *buf) {
    MWSFD_CnvFrmClipARGB8888(hn, frm, buf, 0, 0, frm[2], frm[3] / 2);
}

void MWSFD_CnvFrmLowHalfARGB8888(void *hn, int *frm, void *buf) {
    MWSFD_CnvFrmClipARGB8888(hn, frm, buf, 0, frm[3] / 2, frm[2], frm[3] / 2);
}

void MWSFD_CnvFrmUpHalfYUV422(void *hn, int *frm, void *buf) {
    MWSFD_CnvFrmClipYUV422(hn, frm, buf, 0, 0, frm[2], frm[3] / 2);
}

void MWSFD_CnvFrmLowHalfYUV422(void *hn, int *frm, void *buf) {
    MWSFD_CnvFrmClipYUV422(hn, frm, buf, 0, frm[3] / 2, frm[2], frm[3] / 2);
}
