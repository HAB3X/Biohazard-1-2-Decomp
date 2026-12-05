// cc: ee-gcc2.96 -O2 -G0 -g2
/* From a matched decomp.me scratch (decomp.me/scratch/zq8nD): zq8nD.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define dvci_stricmp func_0013BCC8
#define dvg_flist_tbl htci_dir_table
#define get_fp_from_fname get_fstate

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

extern ;

Sint32 dvci_stricmp(const Char8 *a, const Char8 *b);

typedef struct {
    Sint32 unk0;
    Sint32 unk4;
    Sint32 unk8;
    Sint32 unkC;
} DVG_FLIST_TBL;

extern DVG_FLIST_TBL dvg_flist_tbl;

typedef struct {
    Uint32 lsn;
    Uint32 size;
} DVG_FLIST_SUB;

// src: DECOMPME zq8nD.c get_fp_from_fname
void get_fp_from_fname(sceCdlFILE* fp, const Char8* fname, DVG_FLIST_SUB* arg2, Sint32 arg3)  {
    Sint32 i;

    for (i = 0; i < arg3; i++) {
        if (dvci_stricmp(fname, (Char8*)arg2 + ((dvg_flist_tbl.unk8 * 8) + ((dvg_flist_tbl.unkC + 1) * i))) == 0) {
            fp->lsn = arg2[i].lsn;
            fp->size = arg2[i].size;
            return;
        }
    }

    fp->lsn = 0;
    fp->size = 0;
}
