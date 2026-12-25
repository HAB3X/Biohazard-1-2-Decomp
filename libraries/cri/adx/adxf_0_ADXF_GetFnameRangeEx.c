// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxf_0_ADXF_GetFnameRangeEx.c */
/* CRI ADXF: the place of a file in an archive, with the folder.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/string_2.h"
#include "cri/cri_adxf.h"

struct AdxfPtInfo {
    AdxfPtInfo *next;
    int size;
    int nfile;
    unsigned short nentry;
    signed char type;

    signed char rev;
    char fname[256];
    void *curdir;
    int base;
    unsigned int top;
};

extern AdxfPtInfo *adxf_ptinfo[256];

int adxf_ChkPrmGfr(unsigned int ptid, int flid);

/* Says where one file inside an AFS archive lies, and gives the archive's folder record too. The table of contents
   holds each file's length in blocks; a file's position is the archive's start plus the lengths of all the files
   before it. In: `ptid`, the archive; `flid`, the file's number. Out: 0, or a negative error for a bad number (the
   outputs are then set to "none").
   The sound player calls it to find each music or voice file it plays from an archive (ADXT_StartAfs, ADXT_EntryAfs);
   so do ADXF_OpenAfs and the movie player (MWSFPLY_ReqStartAfs).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c ADXF_GetFnameRangeEx
int ADXF_GetFnameRangeEx(int ptid, int flid, char *fname, void **dir, int *ofst, int *nsct) {
    AdxfPtInfo *ptinfo;
    int ret;
    int off;
    int i;

    ret = adxf_ChkPrmGfr(ptid, flid);
    if (ret < 0) {
        *dir = 0;
        *ofst = -1;
        *nsct = -1;
        return ret;
    }
    ptinfo = adxf_ptinfo[ptid];
    /* The table comes in two layouts: lengths of 32 bits, or of 16 bits. Add up the lengths before this file. */
    if (ptinfo->rev == 1) {
        unsigned int *tbl = &ptinfo->top;

        off = *tbl++;
        for (i = 0; i < flid; i++) {
            off += tbl[i];
        }
        *nsct = tbl[flid];
    } else {
        unsigned short *tbl = (unsigned short *)&ptinfo->top;

        off = *tbl++;
        for (i = 0; i < flid; i++) {
            off += tbl[i];
        }
        *nsct = tbl[flid];
    }
    strncpy(fname, ptinfo->fname, 256);
    *dir = ptinfo->curdir;
    *ofst = ptinfo->base + off;
    return ret;
}
