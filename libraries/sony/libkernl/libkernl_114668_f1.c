// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libkernl > libkernl_114668_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libkernl/libkernl_114668.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */


extern int _bind;

extern char cd[];

extern int rdata[];

extern int sdata[];

extern int sceSifCallRpc(void *cd, int fno, int mode, void *send, int ssize, void *recv, int rsize, void *endf, void *endp);

/* Asks how big the block of the second processor's memory at a given address is. In: `addr`. Out: the size in bytes; 0
   when not connected; the largest number (0xFFFFFFFF), as an error, when the request could not be sent.
   No code in File 1 calls it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/libkernl/libkernl_114668.c sceSifQueryBlockSize
unsigned int sceSifQueryBlockSize(int a0)  {
    if (_bind < 0) return 0;
    sdata[0] = a0;
    if (sceSifCallRpc(cd, 9, 0, sdata, 4, rdata, 4, 0, 0) < 0) return 0xFFFFFFFF;
    return rdata[0];
}
