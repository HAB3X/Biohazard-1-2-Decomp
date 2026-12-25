// cc: ee-gcc2.96 -O2 -G0 -g2
/* FILE 1 ONLY | libraries > cri > files > dvCiOpen_f1.c */
/* CRI DVCI disc files: opening a file.
   From a matched decomp.me scratch (decomp.me/scratch/5kHhM).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
#define NULL 0

typedef unsigned char u_char;
typedef unsigned int u_int;
typedef char s8;
typedef int s32;
typedef signed int Sint32;
typedef char Char8;
typedef void *SRD;

typedef struct {
    u_int lsn;
    u_int size;
    char name[16];
    u_char date[8];
    u_int flag;
} sceCdlFILE;

typedef struct {
    /* 0x00 */ s8 used;
    /* 0x01 */ s8 unk1;
    /* 0x02 */ s8 stat;
    /* 0x03 */ s8 unk3;
    /* 0x04 */ s32 fsize;
    /* 0x08 */ s32 nsct;
    /* 0x0C */ s32 pos;
    /* 0x10 */ s32 reqsct;
    /* 0x14 */ s32 rdsct;
    /* 0x18 */ s32 buf;
    /* 0x1C */ SRD srd;
    /* 0x20 */ sceCdlFILE file;
    /* 0x44 */ char pad44[4];
} DVG_CI_OBJ;

typedef DVG_CI_OBJ *DVG_CI;

extern Sint32 dvg_ci_dbg_out_lv;
extern s8 dvg_ci_fname[297];
const char D_0021E790[] = "E0092908:fname is null.(dvCiOpen)";
const char D_0021E7B8[] = "E0092909:rw is illigal.(dvCiOpen)";
const char D_0021E7E0[] = "E0092910:not enough handle resource.(dvCiOpen)";
const char D_0021E810[] = "DVCI: File cache was not hit. \"%s\"\n";
const char D_0021E838[] = "E0092911:sceCdSearchFile fail.(dvCiOpen)";

void SRD_SetHistory(Sint32 arg0);
int sceCdSync(int mode);
void scePrintf(const char *fmt, ...);
void dvci_call_errfn(void* arg0, Char8* arg1);
Sint32 dvCiCdSearchFile(sceCdlFILE *fp, const Char8 *fname);
DVG_CI dvci_alloc();
void dvci_free(DVG_CI dvg_ci);
void dvci_conv_fname(const Char8* fname, Char8* path);
Sint32 dvci_get_fstate(s8*, sceCdlFILE*);

/* Opens a file on the game disc for reading. Where the file is on the disc comes from the table loaded ahead of time,
   or from a search of the disc when the table does not have it. The special name "DVD-ROM" opens the whole disc as one
   file. In: `fname`, the name; `arg1`, not used; `rw`, must be 0 (read). Out: the open-file record, or 0 on an error
   (reported). The file layer (cvFs) reaches it through the disc device's table of functions whenever the game opens a
   file on the disc.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: DECOMPME 5kHhM.c dvCiOpen
DVG_CI dvCiOpen(Char8* fname, void* arg1, Sint32 rw) {
    DVG_CI dvg_ci;
    Sint32 fstate;

    /* Step 1. Check the name and that reading is asked for, and take a free record. */
    if (fname == NULL) {
        dvci_call_errfn(fname, D_0021E790 /* "E0092908:fname is null.(dvCiOpen)" */);
        return NULL;
    }

    if (rw != 0) {
        dvci_call_errfn(NULL, D_0021E7B8 /* "E0092909:rw is illigal.(dvCiOpen)" */);
        return NULL;
    }

    dvg_ci = dvci_alloc();

    if (dvg_ci == NULL) {
        dvci_call_errfn(NULL, D_0021E7E0 /* "E0092910:not enough handle resource.(dvCiOpen)" */);
        return NULL;
    }

    /* Step 2. Look the file up in the table. */
    fstate = dvci_get_fstate(fname, &dvg_ci->file);

    /* Step 3. Not in the table: wait for the drive, then search the disc for the file. */
    if (dvg_ci->file.size == 0) {
        dvci_conv_fname(fname, dvg_ci_fname);

        if (dvg_ci_dbg_out_lv != 2) {
            scePrintf(D_0021E810 /* "DVCI: File cache was not hit. \"%s\"\n" */, dvg_ci_fname);
        }

        /* Note marks 0x8300 and 0x8301 in the disc reader's history (a list of recent steps kept for developers)
           before and after the wait for the drive. */
        SRD_SetHistory(0x8300);
        sceCdSync(0);
        SRD_SetHistory(0x8301);

        if (dvCiCdSearchFile(&dvg_ci->file, dvg_ci_fname) == 0) {
            dvci_call_errfn(NULL, D_0021E838 /* "E0092911:sceCdSearchFile fail.(dvCiOpen)" */);
            dvci_free(dvg_ci);
            return NULL;
        }

        /* `unk1`: 0 when the file was found by a search of the disc, 1 when the table had it. */
        dvg_ci->unk1 = 0;
    } else {
        dvg_ci->unk1 = 1;
    }

    /* Step 4. Fill in the record: the size in bytes and in 2,048-byte blocks, position at the start, nothing being
       read. */
    dvg_ci->nsct = (dvg_ci->file.size + 2048 - 1) / 2048;
    dvg_ci->used = 1;
    dvg_ci->fsize = dvg_ci->file.size;
    dvg_ci->pos = 0;
    dvg_ci->buf = 0;
    dvg_ci->reqsct = 0;
    dvg_ci->rdsct = 0;
    dvg_ci->stat = 0;
    dvg_ci->srd = NULL;

    /* The special name "DVD-ROM" (fstate 1) opens the whole disc as one file: its length in blocks is set to the
       largest number, so a read never stops at an end. */
    if (fstate == 1) {
        dvg_ci->nsct = 0x7FFFFFFF;
    }

    return dvg_ci;
}
