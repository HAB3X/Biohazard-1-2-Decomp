#include "common.h"

/* Disc file helpers: build "cdrom0:\NAME;1" paths and query file sizes.
   On the PC port these paths go through pc/src/sce_io.c, which reads the user's disc image. */

extern char D_00224268[];   /* "cdrom0:" */
extern char D_00224270[];   /* ";1" */
extern char D_00232210[];   /* "cdrom0:\\%s;1" */
extern char D_00232220[];   /* "pfs0:%s" */
extern s32 D_0023BAF4;      /* non-zero: hold the disc lock around file access */

#include "sce.h"
void ADXM_Lock(void);                              /* disc lock */
void ADXM_Unlock(void);                              /* disc unlock */

/* Size in bytes of a file on the disc, 0 if it doesn't exist. */
s32 func_001A8300(const char *name) {
    char path[0x800];
    char *p;
    s32 fd, size;

    strcpy(path, D_00224268);
    p = path + strlen(path);
    strcat(path, name);
    strupr(p);
    strcat(path, D_00224270);
    if (D_0023BAF4 != 0) ADXM_Lock();
    if ((fd = sceOpen(path, 1)) < 0) {
        if (D_0023BAF4 != 0) ADXM_Unlock();
        return 0;
    }
    size = sceLseek(fd, 0, 2);
    sceClose(fd);
    if (D_0023BAF4 != 0) ADXM_Unlock();
    return size;
}

/* "cdrom0:\NAME;1", with NAME upper-cased */
void func_001BC780(char *dst, const char *name) {
    sprintf(dst, D_00232210, name);
    strupr(dst + 8);
}

/* "pfs0:NAME" (HDD install) */
void func_001BC7C0(char *dst, const char *name) {
    sprintf(dst, D_00232220, name);
}

extern char D_002321B0[];   /* "PP.SLPM-65428..NETBIO" (the HDD partition) */
extern char D_00232208[];   /* "pfs0:" */
s32 sceMount(const char *dev, const char *blockdev, s32 flag, void *arg, s32 len);

extern char D_00232228[];   /* "hdd0:%s," */

/* "hdd0:<name>," and an 8-character password made from key (digits and letters). */
void func_001BC7D0(char *dst, const char *name, s32 key) {
    s32 n;
    char *p;
    u16 k;
    u16 c;

    sprintf(dst, D_00232228, name);
    p = dst + strlen(dst);
    k = key;
    for (n = 0; n < 8;) {
        if (k == 0) {
            k = 1;
        }
        k = k * 0xB0 % 0xFF53;
        c = k & 0x7F;
        if ((c >= 0x30 && c <= 0x39) || (c >= 0x41 && c <= 0x5A) || (c >= 0x61 && c <= 0x7A)) {
            *p++ = c;
            n++;
        }
    }
    *p = 0;
}

/* Mounts the game's HDD partition as pfs0: (flag 4 added to mode). */
s32 func_001BC720(s32 mode) {
    char path[0x100];

    func_001BC7D0(path, D_002321B0, 0x1234);
    return sceMount(D_00232208, path, mode | 4, NULL, 0);
}
