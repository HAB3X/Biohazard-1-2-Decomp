// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > func_00130A88_f2.c */
/* CRI ADXSTM streams: the read position.
   From a matched decomp.me scratch (decomp.me/scratch/BdjpC).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

typedef signed int Sint32;
typedef void *ADXSTM;

Sint32 ADXSTM_Tell(ADXSTM stm);

/* Gives a file reader's position in its file, in 2,048-byte blocks. Out: 1. No code in File 2 calls it.
   Name: from Digimon World 4's decomp.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c ADXSTM_GetCurSct
Sint32 ADXSTM_GetCurSct(ADXSTM stm, Sint32 *nsct) {
    *nsct = ADXSTM_Tell(stm);

    return 1;
}
