// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_ADXSJE_GetVerStr.c */
/* CRI ADX encoder (ADXSJE): its version text.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   The words these comments use are explained in libraries/README.md. */
/* "ADXENC.DLL Ver.1.08 Jul 28 2003" */
extern const char adxsje_ver_str[];

/* Gives the packer's version text. */
// src: DW4 src/cri/adxenc.c ADXSJE_GetVerStr
const char *ADXSJE_GetVerStr(void) {
    return adxsje_ver_str;
}
