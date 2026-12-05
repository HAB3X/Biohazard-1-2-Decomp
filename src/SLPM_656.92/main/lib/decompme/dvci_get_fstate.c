// cc: ee-gcc2.96 -O2 -G0 -g2
/* From a matched decomp.me scratch (decomp.me/scratch/Z4ZvM): Z4ZvM.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define NULL 0

typedef unsigned char u_char;

typedef unsigned int u_int;

typedef char s8;

typedef signed int Sint32;

typedef char Char8;

typedef struct {
    u_int lsn;
    u_int size;
    char name[16];
    u_char date[8];
    u_int flag;
} sceCdlFILE;

extern ;

Sint32 dvci_get_fstate(s8* fname, sceCdlFILE* fp);

void scePrintf(Char8*, ...);

typedef struct {
    Sint32 unk0;
    Sint32 unk4;
    Sint32 unk8;
    Sint32 unkC;
} DVG_FLIST_TBL;

extern DVG_FLIST_TBL dvg_flist_tbl;

void get_fp_from_fname(sceCdlFILE*, s8*, Sint32, Sint32);

extern Sint32 dvg_ci_dbg_out_lv;

extern char D_0021E980[];

extern char D_0021E988[];

// src: DECOMPME Z4ZvM.c dvci_get_fstate
Sint32 dvci_get_fstate(Char8* fname, sceCdlFILE* fp)  {
    if (strcmp(D_0021E980 /* "DVD-ROM" */, fname) == 0) {
        fp->lsn = 0;
        fp->size = -1;

        if (dvg_ci_dbg_out_lv != 2) {
            scePrintf(D_0021E988 /* "DVCI: CD/DVD-ROM Image opened%c\n" */, '.');
        }

        return 1;
    }

    fp->lsn = 0;
    fp->size = 0;

    if (dvg_flist_tbl.unk0 != NULL) {
        get_fp_from_fname(fp, fname, dvg_flist_tbl.unk0, dvg_flist_tbl.unk4);
    }

    return 0;
}
