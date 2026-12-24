// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxf_0_ADXF_CALC_BYTE2SCT.c */
/* CRI ADXF: bytes to sectors.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

/* Works out how many 2,048-byte disc blocks a number of bytes takes, rounding up.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c ADXF_CALC_BYTE2SCT
int ADXF_CALC_BYTE2SCT(int bytes) {
    return bytes / 2048 + (bytes % 2048 > 0);
}
