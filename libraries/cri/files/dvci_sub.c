// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2
/* BOTH GAMES | libraries > cri > files > dvci_sub.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/dvci_sub.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "cri/common_11.h"
#include "cri/cri_srd_2.h"
#include "cri/dvci_2.h"
#include "cri/dvci_sub.h"
#include "cri/htci_sub.h"
#include "cri/structs_2.h"
#include "cri/eekernel_7.h"
#include "cri/libcdvd_2.h"
#include "cri/string_5.h"
#if !defined(TARGET_PS2)
#include <strings.h>
#endif

extern DVG_FLIST_TBL dvg_flist_tbl;

extern Sint32 dvg_ci_dbg_out_lv;

extern Char8 dvg_fpath[128];

#if defined(TARGET_PS2)
#endif

void dvci_conv_fname(const Char8* fname, Char8* path);

Sint32 dvci_stricmp(const Char8* a, const Char8* b);

#if defined(TARGET_PS2)
#else
#endif

const char D_0021E900[] = "HST:";

/* Reads the list-of-files text from the disc into memory, waiting until it is in. A name starting "HST:" is read from
   the developer's computer. In: `flist`, the list file's name; `buf`, where to put its first two blocks (4,096 bytes).
   Out: 1 when read, 0 when not found or the read failed. The numbers 0x9000 to 0x9301 it notes in the disc reader's
   history (SRD_SetHistory, a list of recent steps kept for developers) mark each step. dvCiLoadFcache calls it when the
   game loads its list of disc files.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/dvci_sub.c load_flist
Sint32 load_flist(Char8* flist, Sint8* buf)  {
    sceCdlFILE fp;
    sceCdRMode cd_rmode;
    Char8 flist_prefix[5];

    memcpy(flist_prefix, flist, 5);
    flist_prefix[4] = '\0';

    if (strcasecmp(&flist_prefix, D_0021E900 /* "HST:" */) == 0) {
        return htci_load_flist(flist + 4, buf);
    }

    /* Step 1. Make the file's disc path and wait for the drive to be free. */
    memset(dvg_fpath, 0, sizeof(dvg_fpath));
    dvci_conv_fname(flist, dvg_fpath);

    SRD_SetHistory(0x9000);

    while (sceCdSync(1) == 1) {
        // Do nothing
    }

    SRD_SetHistory(0x9001);

    SRD_SetHistory(0x9100);

    /* Step 2. Find the file on the disc. */
    if (dvCiCdSearchFile(&fp, &dvg_fpath) == 0) {
        SRD_SetHistory(0x9101);
        return 0;
    }

    SRD_SetHistory(0x9102);

    /* Step 3. Read its first two blocks and wait for the read to finish. */
    cd_rmode.spindlctrl = 1;
    cd_rmode.trycount = 0;
    cd_rmode.datapattern = 0;
    cd_rmode.pad = 0;

    SRD_SetHistory(0x9200);

    if (sceCdRead(fp.lsn, 2, buf, &cd_rmode) == 0) {
        SRD_SetHistory(0x9201);
        return 0;
    }

    SRD_SetHistory(0x9202);

    SRD_SetHistory(0x9300);

    while (sceCdSync(1) == 1) {
        // Do nothing
    }

    SRD_SetHistory(0x9301);

    return 1;
}

const char D_0021E908[] = "DVCI: \"%s\" found.\n";

const char D_0021E920[] = "DVCI: \"%s\" Not found.\n";

const char D_0021E938[] = "DVCI: Total %d files.\n";

const char D_0021E950[] = "DVCI: Warning, Can't load all cache file.%c";

/* Looks every file named in the table of disc files up on the disc, once, and stores where each is and how big. In:
   `arg0`, the table; `arg1`, how many names. The table holds first a place and size (8 bytes) for each of
   `dvg_flist_tbl.unk8` files, then the names, each `dvg_flist_tbl.unkC` + 1 bytes long (the longest name and its end
   mark); so name number i starts at unk8 * 8 + (unkC + 1) * i. Out: how many files were found. Files not found are
   printed for developers. dvCiLoadFcache calls it when the game loads its list of disc files.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/dvci_sub.c search_fstate
Sint32 search_fstate(Sint8* arg0, Sint32 arg1)  {
    sceCdlFILE fp;
    Sint32 numf = 0;
    Sint32 numf_not_found = 0;
    Sint32 i;
    Char8* fname;
    DVG_FLIST_SUB* flist_sub = arg0;

    /* For each name: make its disc path, wait for the drive to be free, and search the disc. */
    for (i = 0; i < arg1; i++) {
        fname = arg0 + ((dvg_flist_tbl.unk8 * 8) + ((dvg_flist_tbl.unkC + 1) * i));

        if (fname[0] == '\0') {
            continue;
        }

        dvci_conv_fname(fname, dvg_fpath);

        SRD_SetHistory(0x9400);

        while (sceCdSync(1) == 1) {
            // Do nothing
        }

        SRD_SetHistory(0x9401);

        SRD_SetHistory(0x9500);

        /* Found: store the position and size in the table's entry. */
        if (dvCiCdSearchFile(&fp, dvg_fpath) == 1) {
            numf += 1;
            SRD_SetHistory(0x9501);
            flist_sub[i].lsn = fp.lsn;
            flist_sub[i].size = fp.size;

            if (dvg_ci_dbg_out_lv == 0) {
                scePrintf(D_0021E908 /* "DVCI: \"%s\" found.\n" */, fname);
            }
        } else {
            SRD_SetHistory(0x9502);

            if (dvg_ci_dbg_out_lv == 0) {
                scePrintf(D_0021E920 /* "DVCI: \"%s\" Not found.\n" */, fname);
            }

            numf_not_found += 1;
        }
    }

    /* Print the totals for developers. */
    if (dvg_ci_dbg_out_lv == 0) {
        scePrintf(D_0021E938 /* "DVCI: Total %d files.\n" */, numf);
    }

    if (numf_not_found > 0 && dvg_ci_dbg_out_lv != 2) {
        scePrintf(D_0021E950 /* "DVCI: Warning, Can't load all cache file.%c" */, '\n');
    }

    return numf;
}

/* Finds a file by name in the table of disc files. In: `fp`, where to put its position and size (both 0 when it is not
   there); `fname`, the name; `arg2`, the table; `arg3`, how many entries. The table holds first a place and size (8
   bytes) for each of `dvg_flist_tbl.unk8` files, then the names, each `dvg_flist_tbl.unkC` + 1 bytes long; so name
   number i starts at unk8 * 8 + (unkC + 1) * i. dvci_get_fstate calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/dvci_sub.c get_fp_from_fname
void get_fp_from_fname(sceCdlFILE* fp, const Char8* fname, uintptr_t arg2, Sint32 arg3)  {
    DVG_FLIST_SUB* flist_sub = (DVG_FLIST_SUB*)arg2;
    Sint32 i;

    for (i = 0; i < arg3; i++) {
        if (dvci_stricmp(fname, (Char8*)arg2 + ((dvg_flist_tbl.unk8 * 8) + ((dvg_flist_tbl.unkC + 1) * i))) == 0) {
            fp->lsn = flist_sub[i].lsn;
            fp->size = flist_sub[i].size;
            return;
        }
    }

    fp->lsn = 0;
    fp->size = 0;
}

/* Forgets the table of disc files.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/dvci_sub.c dvci_init_flist
void dvci_init_flist()  {
    memset(&dvg_flist_tbl, 0, sizeof(DVG_FLIST_TBL));
}

#if defined(TARGET_PS2)
#endif
#if defined(TARGET_PS2)
#else
#endif
