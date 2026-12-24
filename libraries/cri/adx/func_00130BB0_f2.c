// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > func_00130BB0_f2.c */
/* CRI ADXSTM streams: the size of a file.
   From a matched decomp.me scratch (decomp.me/scratch/BdjpC).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

typedef signed char Sint8;
typedef signed int Sint32;

Sint32 cvFsGetFileSize(const Sint8 *fname);

/* Gives a file's size in bytes, asked by name. Out: 1.
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME BdjpC.c ADXSTM_GetFsizeByte
Sint32 ADXSTM_GetFsizeByte(const Sint8 *fname, Sint32 *fsize) {
    *fsize = cvFsGetFileSize(fname);

    return 1;
}
