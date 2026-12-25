// cc: ee-gcc2.96 -O2 -G0 -g2
/* FILE 2 ONLY | libraries > cri > not identified > get_fp_from_fname_f2.c */
/* CRI DVCI disc files: finding a file in a directory's list.
   From a matched decomp.me scratch (decomp.me/scratch/zq8nD).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
typedef unsigned char u_char;
typedef unsigned int u_int;
typedef unsigned int Uint32;
typedef signed int Sint32;
typedef char Char8;

typedef struct {
    u_int lsn;
    u_int size;
    char name[16];
    u_char date[8];
    u_int flag;
} sceCdlFILE;

typedef struct {
    Sint32 unk0;
    Sint32 unk4;
    Sint32 unk8;
    Sint32 unkC;
} DVG_FLIST_TBL;

typedef struct {
    Uint32 lsn;
    Uint32 size;
} DVG_FLIST_SUB;

extern DVG_FLIST_TBL dvg_flist_tbl;

Sint32 dvci_stricmp(const Char8 *a, const Char8 *b);

/* Finds a file by name in the table of disc files the game disc device keeps. Runs when the disc device is asked about
   a file (dvci_get_fstate), for example when a movie or sound file is opened. In: `fp`, where to put its position on
   the disc (its first sector, the disc's 2,048-byte unit) and its size in bytes, both 0 when it is not there; `fname`;
   `flist`, `nfile`, the table.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME zq8nD.c get_fp_from_fname
void get_fp_from_fname(sceCdlFILE* fp, const Char8* fname, DVG_FLIST_SUB* flist, Sint32 nfile) {
    Sint32 i;

    for (i = 0; i < nfile; i++) {
        if (dvci_stricmp(fname, (Char8*)flist + ((dvg_flist_tbl.unk8 * 8) + ((dvg_flist_tbl.unkC + 1) * i))) == 0) {
            fp->lsn = flist[i].lsn;
            fp->size = flist[i].size;
            return;
        }
    }

    fp->lsn = 0;
    fp->size = 0;
}
