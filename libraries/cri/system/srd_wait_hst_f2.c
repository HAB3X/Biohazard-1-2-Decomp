// cc: ee-gcc2.96 -O2 -G0 -g2
/* FILE 2 ONLY | libraries > cri > system > srd_wait_hst_f2.c */
/* CRI SRD sector reads: waiting for a read from the host PC.
   From a matched decomp.me scratch (decomp.me/scratch/Dz8UX).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

typedef char Sint8;
typedef signed int Sint32;

typedef struct {
    Sint8 used;
    Sint8 devtype;
    Sint8 stat;
    char pad3[0x2D];
    Sint32 fd;
    Sint32 error;
} SRD_OBJ;

typedef SRD_OBJ* SRD;

extern char D_0021E148[];

void scePrintf(const char *fmt, ...);
Sint32 SRD_SceIoctl(Sint32 fd, Sint32 req, void *arg2);
void SRD_SetHistory(Sint32 arg0);
void srd_wait();

/* Waits until a read from a file on the developer's computer has ended. (Development consoles could read files from a
   connected computer in place of the disc.) In: `srd`, the reader. It asks the file system again and again; an error
   is stored in the reader, and after 36,864 rounds it gives up with a message.
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME Dz8UX.c srd_wait_hst
void srd_wait_hst(SRD srd) {
    Sint32 stat;
    Sint32 i;
    Sint32 executing = 1;
    i = 0;

    while (1) {
        if (executing != 1) {
            return;
        }

        SRD_SetHistory(0x1100);
        stat = SRD_SceIoctl(srd->fd, 1, &executing);
        SRD_SetHistory(0x1101);

        if (stat < 0) {
            srd->stat = 9;
            srd->error = stat;
            return;
        }

        srd_wait();
        i++;
        if (i > 0x9000) {
            scePrintf(D_0021E148 /* "SRD: srd_wait_hst timeout.\r\n" */);
            break;
        }
    }
}
