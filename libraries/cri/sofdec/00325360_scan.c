// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > 00325360_scan.c */
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/00325360.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "cri/MpvHandle.h"
#include "cri/eeKernel_3.h"

extern int isEffectiveVer();

extern void *getElemInfPtr(int a0, int a1);

extern int isEnableVidFtr(int a0, void *a1);

/* The record types below keep God Hand's decomp's names, made from the place in God Hand's program of the function
   that uses them: CGObj_t_... is the header reader's record (pVer points at the movie file's header) and
   CVerData_t_... a stretch of the header; their fieldN members are named by their place in bytes. */
typedef struct {
    int dummy;
    int *pVer;
} CGObj_t_0035DCB0;

typedef struct {
    int field0;
    int field4;
    short field8;
    short fieldA;
    int fieldC;
} CVerData_t_0035DCB0;

/* Reads how many bytes each packet of the movie file uses to state its own length, from the file's header (the movie
   decoder takes 2 when the header does not say). Runs as a movie starts, when the movie decoder reads the movie file's
   header (SFHDS_ProcessHdr). In: the header reader's record; where to put the answer. Out: 1 when read; 0 when the
   header is not a version this library reads.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games; File 1 also has its own copy in SFH_AnlyPketSizLen_f1.c.
   Versions: Japanese. */
// src: GODHAND src/cod/00325360.c SFH_AnlyPketSizLen
int SFH_AnlyPketSizLen(CGObj_t_0035DCB0 *a0, int *a1)  {
    CVerData_t_0035DCB0 *s0;
    int v0;

    /* The answer place is written only once the value is found; on a 0 answer it is left alone. */
    /* The values this reads start 128 bytes into the movie file's header (0x80); this value is 8 bytes further on. */
    s0 = (CVerData_t_0035DCB0 *)((char *)a0->pVer + 0x80);
    v0 = isEffectiveVer(a0);
    if (!v0) {
        return 0;
    }
    *a1 = s0->field8;
    return 1;
}

typedef struct {
    int dummy;
    int *pVer;
} CGObj_t_0035DD00;

typedef struct {
    int field0;
    int field4;
    int field8;
    int fieldC;
} CVerData_t_0035DD00;

/* Reads the size of one pack (the unit the movie file is cut into) from a movie file's header (most likely in bytes,
   not proven yet). Runs as a movie starts, when the movie decoder reads the movie file's header (SFHDS_ProcessHdr). In:
   the header reader's record; where to put the answer. Out: 1 when read; 0 when the header is not a version this
   library reads.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games; File 1 also has its own copy in SFH_AnlyPackSiz_f1.c.
   Versions: Japanese. */
// src: GODHAND src/cod/00325360.c SFH_AnlyPackSiz
int SFH_AnlyPackSiz(CGObj_t_0035DD00 *a0, int *a1)  {
    CVerData_t_0035DD00 *s0;
    int v0;

    /* The answer place is written only once the value is found; on a 0 answer it is left alone. */
    /* The values this reads start 128 bytes into the movie file's header (0x80); this value is 12 bytes further on. */
    s0 = (CVerData_t_0035DD00 *)((char *)a0->pVer + 0x80);
    v0 = isEffectiveVer(a0);
    if (!v0) {
        return 0;
    }
    *a1 = s0->fieldC;
    return 1;
}

typedef struct {
    int dummy;
    int *pVer;
} CGObj_t_0035E080;

typedef struct {
    unsigned char byte0;
    unsigned char byte1;
    unsigned char byte2;
    unsigned char byte3;
    int field4;
    int field8;
    int fieldC;
    int field10;
} CVerData_t_0035E080;

/* Reads the movie's picture count from a movie file's header (CRI's name for it: the largest picture number). Runs when
   the movie player works out a movie's total number of pictures, which it takes this to be (mwsffrm_AnalyTotalFrm). In:
   the header reader's record; where to put the answer. Out: 1 when read; 0 when the header is not a version this
   library reads.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games; File 1 also has its own copy in SFH_AnlyMaxFrmNum_f1.c.
   Versions: Japanese. */
// src: GODHAND src/cod/00325360.c SFH_AnlyMaxFrmNum
int SFH_AnlyMaxFrmNum(CGObj_t_0035E080 *a0, int *a1)  {
    CVerData_t_0035E080 *s0;
    int v0;

    /* The answer place is written only once the value is found; on a 0 answer it is left alone. */
    /* The values this reads start 176 bytes into the movie file's header (0xB0); this value is 16 bytes further on. */
    s0 = (CVerData_t_0035E080 *)((char *)a0->pVer + 0xB0);
    v0 = isEffectiveVer(a0);
    if (!v0) {
        return 0;
    }
    *a1 = s0->field10;
    return 1;
}

/* Reads the movie's data rate, in bytes a second, from a movie file's header. Runs as a movie starts, when the movie
   decoder reads the movie file's header (sfhds_DoProcessHdr). In: the header reader's record; where to put the answer.
   Out: 1 when read; 0 when the header is not a version this library reads, or the file was made by a tool older than
   version 1.10 (stored as 110).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games; File 2 also has its own copy in SFH_AnlyByteRate_f2.c.
   Versions: Japanese. */
// src: GODHAND src/cod/00325360.c SFH_AnlyByteRate
int SFH_AnlyByteRate(void *a0, int *a1)  {
    char *s0 = (char *)a0;
    int *s2 = a1;
    char *s1;
    int v0;
    int v1;
    /* The answer place is written only once the value is found; on a 0 answer it is left alone. */
    /* The header reader's record holds, 4 bytes in, where the movie file's header is; its count values start 176
       bytes (0xB0) into the header, and the data rate is the value 4 bytes on from there. */
    s1 = *(char **)(s0 + 4) + 0xB0;
    v0 = isEffectiveVer();
    if (v0 == 0) return v0;
    v0 = *(int *)(s0 + 0xC); /* the version of the tool that made the file */
    /* 0x6E is 110: files made by tools older than version 1.10 do not hold this value. */
    v1 = v0 < 0x6E;
    if (v1) return 0;
    *s2 = *(int *)(s1 + 4);
    return 1;
}

/* Reads the "stretch the picture" setting of one picture track from a movie file's header (what each value does is not
   known yet). Runs as a movie starts, when the movie decoder reads the movie file's header (SFHDS_ProcessHdr). In: the
   header reader's record; the track's number; where to put the answer. Out: 1 when read; 0 when the header has no such
   track or the track carries no such details.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games; File 1 also has its own copy in SFH_AnlyFtrExpand_f1.c.
   Versions: Japanese. */
// src: GODHAND src/cod/00325360.c SFH_AnlyFtrExpand
int SFH_AnlyFtrExpand(int a0, int a1, int *a2)  {
    void *s1;
    int s0;
    s0 = a1 & 0xFF;
    /* The answer place is written only once the value is found; on a 0 answer it is left alone. */
    s1 = getElemInfPtr(a0, s0);
    if (s1 == 0) {
        return 0;
    }
    if (isEnableVidFtr(s0, s1) == 0) {
        return 0;
    }
    *a2 = *(unsigned char *)((char *)s1 + 0x24); /* byte 36 of the track's entry in the header */
    return 1;
}

/* Reads the colour type of one picture track from a movie file's header: a number for how the movie's colours are
   stored (what each number stands for is not known yet). Runs when the movie player checks whether a movie's colours
   need adjusting (mwsffrm_SfhColAdj). In: the header reader's record; the track's number; where to put the answer. Out:
   1 when read; 0 when the header has no such track or the track carries no such details.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games; File 2 also has its own copy in SFH_AnlyFtrColType_f2.c.
   Versions: Japanese. */
// src: GODHAND src/cod/00325360.c SFH_AnlyFtrColType
int SFH_AnlyFtrColType(int a0, int a1, int *a2)  {
    int s0;
    int s1;

    /* The answer place is written only once the value is found; on a 0 answer it is left alone. */
    s0 = a1 & 0xFF;
    s1 = getElemInfPtr(a0, s0);
    if (s1 == 0) {
        return 0;
    }
    if (isEnableVidFtr(s0, s1) == 0) {
        return 0;
    }
    *a2 = *(unsigned char *)((char *)s1 + 0x21); /* byte 33 of the track's entry in the header */
    return 1;
}

/* Reads the picture type of one picture track from a movie file's header: a number (what each number stands for is not
   known yet). Runs as a movie starts, when the movie decoder reads the movie file's header (SFHDS_ProcessHdr). In: the
   header reader's record; the track's number; where to put the answer. Out: 1 when read; 0 when the header has no such
   track or the track carries no such details.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games; File 1 also has its own copy in SFH_AnlyFtrPicType_f1.c.
   Versions: Japanese. */
// src: GODHAND src/cod/00325360.c SFH_AnlyFtrPicType
int SFH_AnlyFtrPicType(int a0, int a1, int *a2)  {
    int s0;
    int s1;

    /* The answer place is written only once the value is found; on a 0 answer it is left alone. */
    s0 = a1 & 0xFF;
    s1 = getElemInfPtr(a0, s0);
    if (s1 == 0) {
        return 0;
    }
    if (isEnableVidFtr(s0, s1) == 0) {
        return 0;
    }
    *a2 = *(unsigned char *)((char *)s1 + 0x22); /* byte 34 of the track's entry in the header */
    return 1;
}

/* Reads the "fixed" mark of one picture track from a movie file's header: the lowest of the yes-or-no marks packed into
   one byte of the track's details (what it marks as fixed is not known yet). Runs as a movie starts, when the movie
   decoder reads the movie file's header (SFHDS_ProcessHdr). In: the header reader's record; the track's number; where
   to put the answer. Out: 1 when read; 0 when the header has no such track or the track carries no such details.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games; File 1 also has its own copy in SFH_AnlyFtrFixFlg_f1.c.
   Versions: Japanese. */
// src: GODHAND src/cod/00325360.c SFH_AnlyFtrFixFlg
int SFH_AnlyFtrFixFlg(int a0, int a1, int *a2)  {
    int s0;
    int s1;

    /* The answer place is written only once the value is found; on a 0 answer it is left alone. */
    s0 = a1 & 0xFF;
    s1 = getElemInfPtr(a0, s0);
    if (s1 == 0) {
        return 0;
    }
    if (isEnableVidFtr(s0, s1) == 0) {
        return 0;
    }
    *a2 = *(unsigned char *)((char *)s1 + 0x23) & 1; /* byte 35 of the track's entry: its lowest mark */
    return 1;
}
