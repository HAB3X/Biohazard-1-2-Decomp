// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libkernl > libkernl_10DA58_f2.c */
/* main: Sony and C runtime library code (libkernl).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

extern void _sceSDC(int, int);

/* Writes a stretch of the processor's fast copy of memory (its cache) out to real memory, so that hardware reading
   that memory directly sees the latest values. The form for use inside an interruption handler (code the processor
   runs the moment hardware breaks in on it).
   In: `start`, `end`, the stretch.
   No code in File 2 calls it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/libkernl/libkernl_10DA58.c iSyncDCache
void iSyncDCache(int a0, int a1) {
    /* Round both ends to the cache's 64-byte lines and let _sceSDC do the work. */
    _sceSDC(a0 & 0xFFFFFFC0, a1 & 0xFFFFFFC0);
}
