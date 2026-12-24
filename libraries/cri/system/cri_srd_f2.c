// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2
/* FILE 2 ONLY | libraries > cri > system > cri_srd_f2.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/cri_srd.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#include "cri/common_11.h"
#include "cri/svm_2.h"
#include "cri/eekernel_7.h"
#include "cri/libcdvd_2.h"

typedef struct {
    /* 0x00 */ Sint8 used;
    /* 0x01 */ Sint8 devtype;
    /* 0x02 */ Sint8 stat;
    /* 0x03 */ Sint8 mode;
    /* 0x04 */ Sint32 abort_request;
    /* 0x08 */ Sint32 lsn;
    /* 0x0C */ Sint32 sectors;
    /* 0x10 */ void* buf;
    /* 0x14 */ sceCdRMode rmode;
    /* 0x18 */ void* host_buf;
    /* 0x1C */ Sint32 pad1c;
    /* 0x20 */ Sint32 host_size_low;
    /* 0x24 */ Sint32 host_size_high;
    /* 0x28 */ Sint64 host_sector;
    /* 0x30 */ Sint32 fd;
    /* 0x34 */ Sint32 error;
} SRD_OBJ;

typedef SRD_OBJ* SRD;

void SRD_SetHistory(Sint32 arg0);

Sint32 SRD_SceIoctl(Sint32 fd, Sint32 req, void* arg2);

void srd_wait();

extern char D_00224D48[];

/* Waits until a read from a file on the developer's computer has ended. (Development consoles could read files from a
   connected computer in place of the disc.) In: `srd`, the reader. It asks the file system again and again; an error
   is stored in the reader, and after 36,865 rounds it gives up with a message. The record's members are named as in
   File 1's srd.c (SrdObj).
   Games: File 2 only.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/cri_srd.c srd_wait_hst
void srd_wait_hst(SRD srd)  {
    Sint32 sp = 1;
    Sint32 stat;
    Sint32 i;

    i = 0;

    while (1) {
        if (sp != 1) {
            break;
        }

        /* Ask whether the read is still going (sp stays 1 while it is). The two SRD_SetHistory marks (0x1100 before,
           0x1101 after) let developers see where the console was if it hangs in this call. */
        SRD_SetHistory(0x1100);
        stat = SRD_SceIoctl(srd->fd, 1, &sp);
        SRD_SetHistory(0x1101);

        if (stat < 0) {
            srd->stat = 9;          /* 9: the read failed (SRD_GetStat) */
            srd->error = stat;
            return;
        }

        srd_wait();
        i++;

        if (i > 0x9000) {
            scePrintf(D_00224D48 /* "SRD: srd_wait_hst timeout.\r\n" */);
            break;
        }
    }
}
