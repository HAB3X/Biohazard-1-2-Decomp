// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libkernl > libkernl_10DA58_f2.c */
/* main: Sony and C runtime library code (libkernl).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define iSyncDCache func_00114C58

extern void _sceSDC(int, int);

/* Writes a stretch of the processor's fast copy of memory (its cache) out to real memory, so that hardware reading
   that memory directly sees the latest values. Form for signal handlers.
   In: `start`, `end`, the stretch.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/libkernl/libkernl_10DA58.c iSyncDCache
void iSyncDCache(int a0, int a1) {
    /* Round both ends to the cache's 64-byte lines and let _sceSDC do the work. */
    _sceSDC(a0 & 0xFFFFFFC0, a1 & 0xFFFFFFC0);
}
