// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -g
/* FILE 1 ONLY | libraries > cri > not identified > func_0016BEC8_f1.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/middleware/cri/cri_cvfs/func_0016BEC8.c.
   The functions below compile to the same bytes as Outbreak's. The code uses Outbreak's names for them.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
#include "http/types_5.h"
typedef struct {
    u8 pad[0x60];
    s32 (*fn)(void *, s32, s32, s32);
} T;
void * func_001C48E8__as_memset(void *, s32, u32) __asm__("memset");
extern char D_0021DDC0[];
extern char D_0021DDE8[];
extern char D_0021DE18[];
extern s32 getDevice(s32);
extern void cvFsError(const char *);

/* Chooses which volume of a device is in use. (A device is a place files come from, such as the disc; a volume is a
   named file archive or disc image the device reads files from, and CRI's file layer can hold several.) It sends the
   device request 1 (CVFS_OPT_SET_CUR_VOLUME, "set the current volume") with the volume in the first of five values.
   Nothing in the game calls it. In: `devname`, the device's name; `volume`, the volume. Out: the device's answer; -1 on
   an error (reported on the debug console, a developer's screen) or when the device has no function for requests.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: PES6 src/middleware/cri/cri_cvfs/func_0016BEC8.c func_0016BEC8 (the same bytes as this function, under the donor's name)
s32 cvFsSetCurVolume(s32 devname, s32 volume) {
    s32 v[5];
    T *t;
    if (devname == 0) {
        cvFsError(D_0021DDC0 /* "cvFsSetCurVolume #1:illegal device name" */);
        return -1;
    }
    if (volume == 0) {
        cvFsError(D_0021DDE8 /* "cvFsSetCurVolume #2:illegal image handle" */);
        return -1;
    }
    t = (T *)getDevice(devname);
    if (t == 0) {
        cvFsError(D_0021DE18 /* "cvFsSetCurVolume #3:device not found" */);
        return -1;
    }
    /* Clear the five request values (20 bytes). func_001C48E8__as_memset is the C library's memset ("fill these bytes
       with one value"), named after Pro Evolution Soccer 6's address for it. */
    func_001C48E8__as_memset(v, 0, 0x14);
    v[0] = volume;
    if (t->fn != 0)
        return t->fn(v, 1, 0, 0);
    return -1;
}
