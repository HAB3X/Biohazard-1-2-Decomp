// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -g
/* FILE 2 ONLY | libraries > cri > files > func_0016BEC8_f2.c */
/* CRI CVFS file system: choosing a device's volume.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "http/types_5.h"

typedef struct {
    u8 pad[0x60];
    s32 (*optFn)(void *arg, s32 command, s32 a2, s32 a3);    /* 0x60 */
} CvFsDev;

extern char f2_D_002249C0[];
extern char D_002249E8[];
extern char D_00224A18[];

void cvFsError(const char *msg);
CvFsDev *getDevice(const char *devname);
void *memset(void *dst, s32 value, u32 size);

/* Chooses which volume of a file device is in use. A device is one place files come from (the disc, a developer's
   computer); a volume is one set of files on it, for a device that holds several, such as a big archive file the game
   opens as if it were a disc. In: `devname`, the device's name; `image`, the volume (its record in memory). Out: the
   device's answer, or -1 on an error (reported to the game's error function) or when the device cannot do it. No code
   in the game calls it directly. No code in File 2 calls it.
   Name: from a Capcom game's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/middleware/cri/cri_cvfs/func_0016BEC8.c func_0016BEC8 (the same bytes as this function, under the donor's name)
s32 cvFsSetCurVolume(const char *devname, void *image) {
    s32 arg[5];
    CvFsDev *dev;

    if (devname == 0) {
        cvFsError(f2_D_002249C0 /* "cvFsSetCurVolume #1:illegal device name" */);
        return -1;
    }
    if (image == 0) {
        cvFsError(D_002249E8 /* "cvFsSetCurVolume #2:illegal image handle" */);
        return -1;
    }
    dev = getDevice(devname);
    if (dev == 0) {
        cvFsError(D_00224A18 /* "cvFsSetCurVolume #3:device not found" */);
        return -1;
    }
    /* Pass the request to the device's question function: request 1, "set the volume in use"
       (CVFS_OPT_SET_CUR_VOLUME), with the volume in the first of five value slots. */
    memset(arg, 0, sizeof(arg));
    arg[0] = (s32)image;
    if (dev->optFn != 0) {
        return dev->optFn(arg, 1, 0, 0);
    }
    return -1;
}
