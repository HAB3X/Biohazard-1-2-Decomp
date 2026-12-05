// cc: ee-gcc2.96 -O2 -G0 -g2
/* From a matched decomp.me scratch (decomp.me/scratch/OapUZ): OapUZ.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define D_006BE100 dvg_rbuf
#define analysis_flist_003DC6A0 dvci_analysis_flist
#define NULL 0

typedef char s8;

typedef int s32;

typedef char Sint8;

typedef unsigned int Uint32;

typedef signed int Sint32;

typedef char Char8;

extern ;

s32 dvCiLoadFcache(Char8* flist, Sint8* fcbuf, Sint32 fcsize, Sint32 maxflen);

void dvci_call_errfn(void* arg0, Char8* arg1);

void scePrintf(const char *fmt, ...);

void dvci_init_flist();

typedef struct {
    Sint32 unk0;
    Sint32 unk4;
    Sint32 unk8;
    Sint32 unkC;
} DVG_FLIST_TBL;

Sint32 analysis_flist_003DC6A0(Sint8*, Sint8*, Sint32, Sint32, Sint32);

Sint32 load_flist(s8*, s8*);

Sint32 search_fstate(Sint8*, Sint32);

extern s8 D_006BE100[0x1000];

extern Sint32 dvg_ci_dbg_out_lv;

extern DVG_FLIST_TBL dvg_flist_tbl;

extern char D_0021E9E0[];

extern char D_0021EA38[];

extern char D_0021EA10[];

extern char D_0021E9B0[];

// src: DECOMPME OapUZ.c dvCiLoadFcache
Sint32 dvCiLoadFcache(Char8* flist, Sint8* fcbuf, Sint32 fcsize, Sint32 maxflen)  {
    Sint32 temp_lo;
    Sint32 temp;

    memset(D_006BE100, 0, sizeof(D_006BE100));
    
    if (dvg_flist_tbl.unk0 != 0) {
        dvci_init_flist();
    }
    
    if ((flist == NULL) || (fcbuf == NULL) || (fcsize == 0)) {
        dvci_init_flist();
    }

    if (flist == NULL) { 
        return 0;
    }
    
    if (fcbuf == NULL) {
        if (dvg_ci_dbg_out_lv == 0) {
            scePrintf(D_0021E9B0 /* "DVCI: Invalidate filelist buffer pointer.\r\n" */, fcbuf);
        }

        return 0;
    }

    if (fcsize == 0) {
        if (dvg_ci_dbg_out_lv == 0) {
            scePrintf(D_0021E9E0 /* "DVCI: Invalidate filelist buffer size.\r\n" */, fcsize);
        }

        return 0;
    }

    memset(fcbuf, 0, fcsize);

    if (load_flist(flist, D_006BE100) == 0) {
        if (dvg_ci_dbg_out_lv == 0) {
            scePrintf(D_0021EA10 /* "DVCI: Can't read filelist file.(%s)\n" */, flist);
        }

        dvci_call_errfn(NULL, D_0021EA38 /* "E0111501:can't read filelist.(dvCiLoadDirInfo)" */);
        return 0;
    }

    temp_lo = (Uint32) fcsize / (maxflen + 9);
    temp = analysis_flist_003DC6A0(fcbuf, D_006BE100, 0x1000, temp_lo, maxflen);
    return (((Uint32) fcsize / (maxflen + 9)) * 8) + search_fstate(fcbuf, temp) * (maxflen + 1);
}
