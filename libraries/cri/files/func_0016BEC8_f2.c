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

/* Chooses which volume of a device is in use, for devices that hold several (such as an archive file opened as a
   device). In: `devname`, the device; `image`, the volume. Out: the device's result, or -1 on an error (reported) or
   when the device has no such function.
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
    memset(arg, 0, sizeof(arg));
    arg[0] = (s32)image;
    if (dev->optFn != 0) {
        return dev->optFn(arg, 1, 0, 0);
    }
    return -1;
}
