// cc: ee-gcc2.96 -O2 -G0 -g2
/* FILE 2 ONLY | libraries > cri > files > dvCiLoadFcache_f2.c */
/* CRI DVCI disc files: the cache of file positions.
   From a matched decomp.me scratch (decomp.me/scratch/OapUZ).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define analysis_flist_003DC6A0 dvci_analysis_flist
#define NULL 0

typedef char s8;
typedef char Sint8;
typedef unsigned int Uint32;
typedef signed int Sint32;
typedef char Char8;

typedef struct {
    Sint32 unk0;
    Sint32 unk4;
    Sint32 unk8;
    Sint32 unkC;
} DVG_FLIST_TBL;

extern s8 dvg_rbuf[0x1000];
extern Sint32 dvg_ci_dbg_out_lv;
extern DVG_FLIST_TBL dvg_flist_tbl;
const char D_0021E9B0[] = "DVCI: Invalidate filelist buffer pointer.\r\n";
const char D_0021E9E0[] = "DVCI: Invalidate filelist buffer size.\r\n";
const char D_0021EA10[] = "DVCI: Can't read filelist file.(%s)\n";
const char D_0021EA38[] = "E0111501:can't read filelist.(dvCiLoadDirInfo)";

void dvci_call_errfn(void* arg0, Char8* arg1);
void scePrintf(const char *fmt, ...);
void dvci_init_flist();
Sint32 analysis_flist_003DC6A0(Sint8*, Sint8*, Sint32, Sint32, Sint32);
Sint32 load_flist(s8*, s8*);
Sint32 search_fstate(Sint8*, Sint32);

/* Loads a list of the disc's files ahead of time, so that opening a file later does not need a slow search of the disc.
   In: `flist`, the name of the list file; `fcbuf`, `fcsize`, memory for the table of names, positions and sizes;
   `maxflen`, the longest name. Out: the bytes of the table used; 0 when anything is missing or the list cannot be read.
   The sound library calls it when the game sets up its list of disc files (ADXPS2_LoadFcacheDvd, ADXPS2_SetFcacheDvd).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME OapUZ.c dvCiLoadFcache
Sint32 dvCiLoadFcache(Char8* flist, Sint8* fcbuf, Sint32 fcsize, Sint32 maxflen) {
    Sint32 maxFiles;
    Sint32 nfiles;

    /* Step 1. Clear the work area and forget any earlier table. */
    memset(dvg_rbuf, 0, sizeof(dvg_rbuf));

    /* `dvg_flist_tbl.unk0` is where the table starts; 0 when there is none. */
    if (dvg_flist_tbl.unk0 != 0) {
        dvci_init_flist();
    }

    if ((flist == NULL) || (fcbuf == NULL) || (fcsize == 0)) {
        dvci_init_flist();
    }

    /* Step 2. Check the three things needed are there. */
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

    /* Step 3. Read the list file from the disc. */
    memset(fcbuf, 0, fcsize);

    if (load_flist(flist, dvg_rbuf) == 0) {
        if (dvg_ci_dbg_out_lv == 0) {
            scePrintf(D_0021EA10 /* "DVCI: Can't read filelist file.(%s)\n" */, flist);
        }

        dvci_call_errfn(NULL, D_0021EA38 /* "E0111501:can't read filelist.(dvCiLoadDirInfo)" */);
        return 0;
    }

    /* Step 4. Turn its text into table entries (dvci_analysis_flist, named here by its address), and work out the
       table's size. Each file needs 8 bytes for its place and size and `maxflen` + 1 bytes for its name, so
       `maxflen` + 9 bytes in all; 0x1000 is the size of the list file's text area, 4,096 bytes. */
    maxFiles = (Uint32) fcsize / (maxflen + 9);
    nfiles = analysis_flist_003DC6A0(fcbuf, dvg_rbuf, 0x1000, maxFiles, maxflen);
    return (((Uint32) fcsize / (maxflen + 9)) * 8) + search_fstate(fcbuf, nfiles) * (maxflen + 1);
}
