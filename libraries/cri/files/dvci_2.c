// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2
/* BOTH GAMES | libraries > cri > files > dvci_2.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/dvci.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "cri/common_11.h"
#include "cri/cri_srd_2.h"
#include "cri/dvci_sub.h"
#include "cri/structs_2.h"
#include "cri/svm_2.h"
#include "cri/cri_xpt_2.h"
#include "cri/eekernel_7.h"
#include "cri/libcdvd_2.h"
#include "cri/string_5.h"
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) < (b) ? (b) : (a))
#define CLAMP(val, min, max) (MAX(MIN((val), (max)), (min)))

void dvCiExecServer();

Sint32 dvCiGetFileSize(const Char8* fname);

void dvCiClose(DVG_CI handl);

Sint32 dvCiSeek(DVG_CI handl, Sint32 offset, Sint32 whence);

Sint32 dvCiTell(DVG_CI handl);

Sint32 dvCiReqRd(DVG_CI handl, Sint32 nsct, void* buf);

void dvCiStopTr(DVG_CI handl);

Sint32 dvCiGetStat(DVG_CI handl);

Sint32 dvCiIsExistFile(const Char8* fname);

DVG_CI_OBJ dvg_ci_obj[DVG_CI_MAX_OBJ] = {0};

Char8 dvg_ci_fname[297] = {0};

void dvci_call_errfn(void* obj, const Char8* msg);

Sint32 dvCiCdSearchFile(sceCdlFILE* fp, const Char8* fname);

void dvCiExecServer();

/* Says whether a file is on the game disc. The table of disc files is asked first; if it does not know, the disc itself
   is searched. In: `fname`. Out: 1 when the file exists, 0 when not or no name is given. The file layer reaches it
   through the disc device's table of functions.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/dvci.c dvCiIsExistFile
Sint32 dvCiIsExistFile(const Char8* fname)  {
    sceCdlFILE fp;
    Sint32 err;

    if (fname == NULL) {
        return 0;
    }

    dvci_get_fstate(fname, &fp);

    if (fp.size == 0) {
        dvci_conv_fname(fname, dvg_ci_fname);

        /* Marks 0x8100 and 0x8101 in the disc reader's history (a list of recent steps kept for developers) go
           before and after the wait for the drive. */
        SRD_SetHistory(0x8100);
        sceCdSync(0);
        SRD_SetHistory(0x8101);

        err = dvCiCdSearchFile(&fp, dvg_ci_fname);

        if (err == 0) {
            return 0;
        }
    }

    return 1;
}

extern char D_0021E708[];

extern char D_0021E738[];

extern char D_0021E760[];

/* Gives the size of a file on the game disc, from the table of disc files or, failing that, from a search of the disc.
   In: `fname`. Out: the size in bytes; 0 when the file is not found (reported as an error). The file layer reaches it
   through the disc device's table of functions.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/dvci.c dvCiGetFileSize
Sint32 dvCiGetFileSize(const Char8* fname)  {
    sceCdlFILE fp;

    if (fname == NULL) {
        dvci_call_errfn(NULL, D_0021E708 /* "E0092901:fname is null.(dvCiGetFileSize)" */);
        return 0;
    }

    dvci_get_fstate(fname, &fp);

    if (fp.size == 0) {
        dvci_conv_fname(fname, dvg_ci_fname);

        SRD_SetHistory(0x8200);
        sceCdSync(0);
        SRD_SetHistory(0x8201);

        if (dvCiCdSearchFile(&fp, dvg_ci_fname) == 0) {
            if (dvg_ci_dbg_out_lv != 2) {
                scePrintf(D_0021E738 /* "DVCI: sceCdSearchFile failed. \"%s\"\n" */, dvg_ci_fname);
            }

            dvci_call_errfn(NULL, D_0021E760 /* "E0092902:can't find file.(dvCiGetFileSize)" */);
            return 0;
        }
    }

    return fp.size;
}

/* Finds a free record for an open disc file. Out: the record, or 0 when all are in use.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/dvci.c dvci_alloc
DVG_CI dvci_alloc()  {
    DVG_CI dvg_ci = NULL;
    Sint32 i;

    for (i = 0; i < DVG_CI_MAX_OBJ; i++) {
        if (dvg_ci_obj[i].used == 0) {
            dvg_ci = &dvg_ci_obj[i];
        }
    }

    return dvg_ci;
}

/* Clears an open disc file's record, which frees it.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/dvci.c dvci_free
void dvci_free(DVG_CI dvg_ci)  {
    memset(dvg_ci, 0, sizeof(DVG_CI_OBJ));
}

/* Closes a file on the game disc: stops a read still going on (a state of 2 or more is "being read" or "read failed"),
   and frees the record. The file layer reaches it through the disc device's table of functions when the game closes a
   disc file.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/dvci.c dvCiClose
void dvCiClose(DVG_CI handl)  {
    if (handl != NULL) {
        if ((Uint8)handl->stat >= 2) {
            dvCiStopTr(handl);
        }

        handl->used = 0;
        dvci_free(handl);
    }
}

extern char D_0021E868[];

/* Moves a disc file's read position, counted in 2,048-byte blocks. In: `handl`, the file; `offset`; `whence`, what the
   offset counts from: 0 the start, 1 the present position, 2 the end. Out: the new position, kept within the file; 0
   without a record (reported). The file layer reaches it through the disc device's table of functions.
   Name: from a Capcom game's symbol table (CRI's own name).
   Games: Both games; File 2 also has its own copy in func_001398F0_f2.c.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/dvci.c dvCiSeek
Sint32 dvCiSeek(DVG_CI handl, Sint32 offset, Sint32 whence)  {
    if (handl == NULL) {
        dvci_call_errfn(handl, D_0021E868 /* "E0092912:handl is null." */);
        return 0;
    }

    if (whence == 0) {
        handl->pos = offset;
    } else if (whence == 2) {
        handl->pos = handl->nsct + offset;
    } else if (whence == 1) {
        handl->pos += offset;
    }

    handl->rdsct = 0;
    handl->pos = CLAMP(handl->pos, 0, handl->nsct);
    return handl->pos;
}

extern char D_0021E868[];

/* Gives a disc file's read position, counted in 2,048-byte blocks from the file's start; 0 without a record (reported).
   The file layer reaches it through the disc device's table of functions.
   Name: from a Capcom game's symbol table (CRI's own name).
   Games: Both games; File 2 also has its own copy in func_00139988_f2.c.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/dvci.c dvCiTell
Sint32 dvCiTell(DVG_CI handl)  {
    if (handl == NULL) {
        dvci_call_errfn(handl, D_0021E868 /* "E0092912:handl is null." */);
        return 0;
    }

    return handl->pos;
}

extern char D_0021E868[];

extern char D_0021E880[];

extern char D_0021E8A0[];

/* Starts reading blocks from a file on the game disc. This is where CRI's sound and movie data actually leaves the
   disc. In: `handl`, the file; `nsct`, how many blocks; `buf`, where to put them. Out: how many blocks will be read
   (fewer at the end of the file); 0 when nothing was started. The file layer reaches it through the disc device's table
   of functions each time the sound or movie player's file reader asks for more data.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/dvci.c dvCiReqRd
Sint32 dvCiReqRd(DVG_CI handl, Sint32 nsct, void* buf)  {
    /* Step 1. Check the record, the count and the memory. A read already going on refuses a new one. */
    if (handl == NULL) {
        dvci_call_errfn(handl, D_0021E868 /* "E0092912:handl is null." */);
        return NULL;
    }

    if (nsct < 0) {
        dvci_call_errfn(handl, D_0021E880 /* "E0092913:nsct < 0.(dvCiReqRd)" */);
        return NULL;
    }

    if (buf == NULL) {
        dvci_call_errfn(handl, D_0021E8A0 /* "E0092914:buf is null.(dvCiReqRd)" */);
        return NULL;
    }

    if (handl->stat == 2) {   /* 2: reading */
        return NULL;
    }

    /* Asking for no blocks counts as finished at once. */
    if (nsct == 0) {
        handl->stat = 1;   /* 1: read done */
        return NULL;
    }

    /* Step 2. Take the disc reader's request record. If it is taken, try again later. */
    handl->srd = SRD_Create();

    if (handl->srd == NULL) {
        return NULL;
    }

    /* Step 3. Fill in the read: the drive settings, the memory, and the count cut down to what is left of the file. */
    handl->cdrmode.trycount = dvg_ci_cdrmode.trycount;
    handl->cdrmode.spindlctrl = dvg_ci_cdrmode.spindlctrl;
    handl->cdrmode.datapattern = dvg_ci_cdrmode.datapattern;
    handl->buf = buf;
    handl->reqsct = MIN(nsct, handl->nsct - handl->pos);

    /* Step 4. The main processor keeps a quick copy of recently used memory (its cache). The disc writes straight
       into memory, so the old copy of the place it writes to is thrown away first: `reqsct` blocks of 2,048 bytes
       (<< 11 is times 2,048). Then hand the request to the disc reader. */
    InvalidDCache(buf, buf + (handl->reqsct << 11) - 1);

    if (SRD_ReqRdDvd(handl->srd, handl->file.lsn + handl->pos, handl->reqsct, handl->buf, &handl->cdrmode) == 0) {
        SRD_Destroy(handl->srd);
        return NULL;
    }

    /* Step 5. In "wait" mode (dvg_ci_rdmode 1), run the read to its end here and move the position on; the count of
       blocks read is set to the blocks asked for (nsct), not to those this read brought in (reqsct). Otherwise mark
       the file as reading (stat 2) and return. */
    if (dvg_ci_rdmode == 1) {
        sceCdSync(0);
        SRD_WaitForExecServer();
        SRD_ExecServer();
        SRD_WaitComplete(handl->srd);
        SRD_Destroy(handl->srd);
        handl->srd = NULL;
        handl->rdsct = nsct;
        handl->stat = 1;
        handl->pos += handl->reqsct;
    } else {
        handl->stat = 2;
    }

    return handl->reqsct;
}

extern char D_0021E868[];

extern char D_0021E8C8[];

/* Stops the read in progress on a disc file and waits until it has really stopped. In: `handl`, the file. It gives up
   waiting with a message after a count the library takes to be ten seconds. The file is idle afterwards. dvCiClose
   calls it when a file is closed in the middle of a read.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/dvci.c dvCiStopTr
void dvCiStopTr(DVG_CI handl)  {
    Sint32 tries = 0;

    if (handl == NULL) {
        dvci_call_errfn(handl, D_0021E868 /* "E0092912:handl is null." */);
        return;
    }

    if (handl->stat < 2U) {
        return;
    }

    if (handl->srd != NULL) {
        SRD_Break(handl->srd);
    }

    while (1) {
        SRD_ExecServer();
        dvCiExecServer();
        dvCiGetStat(handl);

        if (handl->stat != 2) {
            break;
        }

        /* Give up after 655,360 tries (0x9FFFF), which the message calls 10 seconds. */
        tries += 1;

        if (tries > 0x9FFFF) {
            if (dvg_ci_dbg_out_lv != 2) {
                scePrintf(D_0021E8C8 /* "DVCI: dvCiStopTr timeout. (10sec)\r\n" */);
            }

            break;
        }
    }

    handl->stat = 0;
    handl->rdsct = 0;
}

Sint32 dvCiGetStat(DVG_CI handl);

extern char D_0021E738[];

/* Gives the size in bytes of a file on the game disc, from the table of disc files or a search of the disc. Out: the
   size, 0 when not found. The disc device's size questions (dvCiGetDvdLayer, dvci_filesize_lower) call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/dvci.c dvci_getfilesize32
Sint32 dvci_getfilesize32(const Char8* fname)  {
    sceCdlFILE fp;

    dvci_get_fstate(fname, &fp);

    if (fp.size == 0) {
        dvci_conv_fname(fname, dvg_ci_fname);

        SRD_SetHistory(0x8400);
        sceCdSync(0);
        SRD_SetHistory(0x8401);

        if (dvCiCdSearchFile(&fp, dvg_ci_fname) == 0) {
            if (dvg_ci_dbg_out_lv != 2) {
                scePrintf(D_0021E738 /* "DVCI: sceCdSearchFile failed. \"%s\"\n" */, dvg_ci_fname);
            }

            return 0;
        }
    }

    return fp.size;
}
