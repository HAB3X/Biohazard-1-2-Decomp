// cc: ee-gcc2.96 -O2 -G0 -g2
/* From a matched decomp.me scratch (decomp.me/scratch/Dz8UX): Dz8UX.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

typedef char Sint8;

typedef signed int Sint32;

void scePrintf(const char *fmt, ...);

extern ;

extern ;

extern ;

extern ;

Sint32 SRD_SceIoctl(Sint32 arg0, Sint32 arg1, void *arg2);

void SRD_SetHistory(Sint32 arg0);

void srd_wait();

typedef struct {
    Sint8 unk0;
    Sint8 unk1;
    Sint8 unk2;
    char pad3[0x2D];
    Sint32 fd;
    Sint32 unk34;
} SRD_OBJ;

typedef SRD_OBJ* SRD;

extern char D_0021E148[];

// src: DECOMPME Dz8UX.c srd_wait_hst
void srd_wait_hst(SRD srd)  {
    Sint32 stat;
    Sint32 i;
    Sint32 sp = 1;
    i = 0;

    while (1) {
        if (sp != 1) {
            return;
        }

        SRD_SetHistory(0x1100);
        stat = SRD_SceIoctl(srd->fd, 1, &sp);
        SRD_SetHistory(0x1101);

        if (stat < 0) {
            srd->unk2 = 9;
            srd->unk34 = stat;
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
