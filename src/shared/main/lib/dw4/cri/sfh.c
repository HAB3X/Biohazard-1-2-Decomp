// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfh.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/sfh.h"
#include "dw4/string.h"

typedef struct SfhStr12 {
    char text[12];
} SfhStr12;

typedef struct SfhStr32 {
    char text[32];
} SfhStr32;

typedef struct SfhStr64 {
    char text[64];
} SfhStr64;

typedef struct SfhMagic {
    char text[24];
    unsigned char major;
    unsigned char minor;
} SfhMagic;

typedef struct SfhSysInf {
    int bitRate;
    unsigned char sysType;
    char pad5[3];
    short nStm;
    char pad10[2];
    int totalSize;
} SfhSysInf;

typedef struct SfhMuxInf {
    unsigned char kind[4];
    int muxRate;      /* bytes per second; from header version 1.10 */
    int nFrm;
    int totalTime;
    int timeUnit;
    int extFirst;     /* from header version 2.25 */
    int extSecond;
} SfhMuxInf;

typedef struct SfhStm {
    SfhStr12 name;
    SfhStr12 codecName;
    unsigned char id;
    char pad25[64 - 25];
} SfhStm;

typedef struct SfhAudioStm {
    SfhStr12 name;
    SfhStr12 codecName;
    unsigned char id;
    unsigned char codec;
    unsigned char layer;     /* MPEG audio layer; valid when codec is 1 */
    unsigned char chNum;     /* channel count */
    int smpHz;
    unsigned char avail;
} SfhAudioStm;

typedef struct SfhVideoStm {
    SfhStr12 name;
    SfhStr12 codecName;
    unsigned char id;
    unsigned char codec;
    unsigned short bitRate;  /* 0xFFFF: unknown */
    unsigned char size[3];   /* 12-bit width, 12-bit height */
    unsigned char frmRateCode;
    unsigned char avail;
    unsigned char picType;
    unsigned char profile;
    unsigned char flags;     /* bit 0, bit 4 */
    unsigned char chroma;
    unsigned char zFirst;    /* 64 and up: none */
    unsigned char zSecond;   /* 64 and up: none */
    unsigned char alpha;     /* from header version 2.10 */
} SfhVideoStm;

typedef struct SfhHdr {
    char pad0[32];
    SfhMagic magic;
    char pad58[6];
    SfhStr12 date;
    SfhStr12 time;
    char pad88[8];
    SfhStr32 creator;     /* "<tool> Ver.<major>.<minor>" */
    SfhSysInf sys;
    char pad144[32];
    SfhMuxInf mux;
    char pad204[20];
    SfhStr64 comment;
    char pad288[96];
    SfhStm stm[26];
} SfhHdr;

extern enum {
    SFH_STAT_FREE = 0,
    SFH_STAT_INVALID = -1,
    SFH_STAT_ANALYSED = 2
};

typedef struct SfhPool {
    int maxHn;
    int nHn;
    SfhHn *hns;
} SfhPool;

extern enum {
    SFH_STM_AUDIO = 0xC0,
    SFH_STM_VIDEO = 0xE0,
    SFH_STM_PRIVATE = 0xBD
};

extern char *sfh_verstr_ptr;
extern SfhPool sfh_pool;
extern int sfh_init_cnt;

void clearObjInf(SfhPool *pool);
void initObjInf(SfhPool *pool, int maxHn, SfhHn *hns);
void initSfhObj(SfhHn *hn);
void setHnCreate(SfhHn *hn, SfhHdr *hdr, unsigned int size);
void initLibWork(int count, SfhHn *hns);
int isFreeObj(SfhHn *hn);
int isEffectiveVer(SfhHn *hn);
int isEffectiveObj(SfhHn *hn);
SfhStm *searchStmId(SfhHdr *hdr, int id);
int SFH_AnlyHdrToolInf(SfhHn *hn, char *out);
int SFH_AnlyHdrToolVer(SfhHn *hn, int *major, int *minor);
int getToolVer(char *text, int *major, int *minor);
char *convAsciiToDigit(char *text, int *value);
void *getElemInfPtr(SfhHn *hn, int id);
int getPicRate(int code);
int isEnableAudFtr(int id, SfhAudioStm *stm);
int isEnableVidFtr(int id, SfhVideoStm *stm);
int chkStmId(int id);


extern char SFH_sbver_str[];
// src: DW4 src/cri/sfh.c SFH_GetSbverStr
char *SFH_GetSbverStr(void) {
    return SFH_sbver_str /* "\nCRI SFH/PS2EE Ver.1.19 Build:Oct  6 2004 11:36:25\n" */;
}


// src: DW4 src/cri/sfh.c SFH_CheckStructSiz
int SFH_CheckStructSiz(int stat) {
    return stat == SFH_STAT_ANALYSED;
}


// src: DW4 src/cri/sfh.c SFH_Init
void SFH_Init(int maxHn, SfhHn *hns) {
    char **verstr;

    if (sfh_init_cnt > 0) {
        return;
    }
    sfh_init_cnt++;
    /* matching construct: the result address is taken into a local before the call */
    verstr = &sfh_verstr_ptr;
    *verstr = SFH_GetSbverStr();
    initLibWork(maxHn, hns);
    initObjInf(&sfh_pool, maxHn, hns);
}


// src: DW4 src/cri/sfh.c SFH_Finish
void SFH_Finish(void) {
    if (--sfh_init_cnt <= 0) {
        clearObjInf(&sfh_pool);
    }
}


// src: DW4 src/cri/sfh.c SFH_Create
SfhHn *SFH_Create(void *hdr, unsigned int size) {
    SfhHn *hn = 0;
    int maxHn = sfh_pool.maxHn;
    int nHn = sfh_pool.nHn;
    SfhHn *hns = sfh_pool.hns;
    int i;

    if (nHn >= maxHn) {
        return 0;
    }
    for (i = 0; i < maxHn; i++) {
        hn = &hns[i];
        if (isFreeObj(hn)) {
            break;
        }
    }
    setHnCreate(hn, hdr, size);
    sfh_pool.nHn++;
    return hn;
}


// src: DW4 src/cri/sfh.c SFH_Destroy
void SFH_Destroy(SfhHn *hn) {
    initSfhObj(hn);
    sfh_pool.nHn--;
}


// src: DW4 src/cri/sfh.c clearObjInf
void clearObjInf(SfhPool *pool) {
    pool->maxHn = 0;
    pool->nHn = 0;
    pool->hns = 0;
}


// src: DW4 src/cri/sfh.c initObjInf
void initObjInf(SfhPool *pool, int maxHn, SfhHn *hns) {
    pool->hns = hns;
    pool->maxHn = maxHn;
    pool->nHn = 0;
}


// src: DW4 src/cri/sfh.c initSfhObj
void initSfhObj(SfhHn *hn) {
    hn->stat = SFH_STAT_FREE;
    hn->hdr = 0;
    hn->size = 0;
    hn->version = 0;
}


// src: DW4 src/cri/sfh.c setHnCreate
void setHnCreate(SfhHn *hn, SfhHdr *hdr, unsigned int size) {
    hn->stat = 1;
    hn->hdr = hdr;
    hn->size = size;
}


// src: DW4 src/cri/sfh.c initLibWork
void initLibWork(int count, SfhHn *hns) {
    int i;

    for (i = 0; i < count; i++) {
        initSfhObj(&hns[i]);
    }
}


// src: DW4 src/cri/sfh.c isFreeObj
int isFreeObj(SfhHn *hn) {
    return hn->stat == SFH_STAT_FREE;
}


/* Analysed, and a header version this library reads (1.07, or 1.10 and later). */
// src: DW4 src/cri/sfh.c isEffectiveVer
int isEffectiveVer(SfhHn *hn) {
    int ok = isEffectiveObj(hn);

    if (ok != 0) {
        if (hn->version == 107 || hn->version >= 110) {
            ok = 1;
        } else {
            ok = 0;
        }
    }
    return ok;
}


// src: DW4 src/cri/sfh.c isEffectiveObj
int isEffectiveObj(SfhHn *hn) {
    switch (hn->stat) {
    case SFH_STAT_INVALID:
    case SFH_STAT_FREE:
    case 1:
        return 0;
    }
    return 1;
}


extern char D_00222A68[];
// src: DW4 src/cri/sfh.c SFH_IsSfdHeader
int SFH_IsSfdHeader(SfhHn *hn, int *ok) {
    char *magic;
    int version[2];

    *ok = 0;
    magic = hn->hdr->magic.text;
    if (isFreeObj(hn) == 1) {
        return 0;
    }
    if (hn->size < 2048) {
        hn->stat = SFH_STAT_INVALID;
        return 0;
    }
    if (memcmp(magic, D_00222A68 /* "SofdecStream            " */, 24) != 0) {
        hn->stat = SFH_STAT_INVALID;
        return 0;
    }
    hn->stat = SFH_STAT_ANALYSED;
    if (SFH_AnlyHdrToolVer(hn, &version[0], &version[1]) == 0) {
        return 0;
    }
    hn->version = version[0] * 100 + version[1];
    *ok = 1;
    return 1;
}


// src: DW4 src/cri/sfh.c SFH_IsExistStmId
int SFH_IsExistStmId(SfhHn *hn, unsigned char id, int *exist) {
    SfhHdr *hdr;

    *exist = 0;
    hdr = hn->hdr;
    if (isEffectiveVer(hn) == 0) {
        return 0;
    }
    if (searchStmId(hdr, id) != 0) {
        *exist = 1;
    } else {
        *exist = 0;
    }
    return 1;
}


// src: DW4 src/cri/sfh.c SFH_IsEffFtrInf
int SFH_IsEffFtrInf(SfhHn *hn, unsigned char id, int *avail) {
    void *stm;

    if (hn->version < 110) {
        return 0;
    }
    switch (chkStmId(id)) {
    case SFH_STM_AUDIO:
        stm = getElemInfPtr(hn, id);
        if (stm == 0) {
            return 0;
        }
        *avail = isEnableAudFtr(id, stm);
        return 1;
    case SFH_STM_VIDEO:
        stm = getElemInfPtr(hn, id);
        if (stm == 0) {
            return 0;
        }
        *avail = isEnableVidFtr(id, stm);
        return 1;
    }
    return 0;
}


// src: DW4 src/cri/sfh.c searchStmId
SfhStm *searchStmId(SfhHdr *hdr, int id) {
    /* match: goto-shaped loop, kept as matched; no natural loop form has been shown to match. */
    SfhStm *stm = &hdr->stm[0];
    SfhStm *found = 0;
    int stmId = stm->id;
    int i = 0;

    /* matching construct: manual — a goto loop: retail recomputes &stm[i] each pass (no
     * loop strength reduction) and loads the id at the end of the body, which a for/while loop does not give */
    goto test;
next:
    i++;
    if (i >= 26) {
        goto done;
    }
    stm = &hdr->stm[i];
    stmId = stm->id;
test:
    if (stmId != id) {
        goto next;
    }
    found = stm;
done:
    return found;
}


// src: DW4 src/cri/sfh.c SFH_AnlySfdFname
int SFH_AnlySfdFname(SfhHn *hn, char *out) {
    SfhStr12 *date = &hn->hdr->date;

    if (isEffectiveVer(hn) == 0) {
        return 0;
    }
    memset(out, 0, sizeof(SfhStr12) + 1);
    *(SfhStr12 *)out = *date;
    return 1;
}

int SFH_AnlySfdTimStmp(SfhHn *hn, char *out);

int SFH_AnlyHdrToolInf(SfhHn *hn, char *out);

int SFH_AnlyHdrToolVer(SfhHn *hn, int *major, int *minor);

int SFH_AnalyHdrComment(SfhHn *hn, char *out);

int SFH_AnlyHdrSiz(SfhHn *hn, int *value);

int SFH_AnlyPackType(SfhHn *hn, int *value);

int SFH_AnlyPketSizLen(SfhHn *hn, int *value);

int SFH_AnlyPackSiz(SfhHn *hn, int *value);


/* Finds the "Ver." marker in `text` and reads the "major.minor" after it. */
extern char D_00222A88[];
// src: DW4 src/cri/sfh.c getToolVer
int getToolVer(char *text, int *major, int *minor) {
    char *found = strstr(text, D_00222A88 /* "Ver." */);

    if (found == 0) {
        return 0;
    }
    convAsciiToDigit(convAsciiToDigit(found + 4, major) + 1, minor);
    return 1;
}


/* Reads a run of decimal digits and returns the position after them. */
// src: DW4 src/cri/sfh.c convAsciiToDigit
char *convAsciiToDigit(char *text, int *value) {
    char c = *text;
    int number = 0;

    while (c != '.' && c != ' ' && c != '\0' && (unsigned int)(c - '0') < 10) {
        text++;
        number = number * 10 + c - '0';
        c = *text;
    }
    *value = number;
    return text;
}

int SFH_AnlyNumElemTot(SfhHn *hn, int *value);

int SFH_AnlyNumElemAud(SfhHn *hn, int *value);

int SFH_AnlyNumElemVid(SfhHn *hn, int *value);

int SFH_AnlyNumElemPrv(SfhHn *hn, int *value);

int SFH_AnlyByteRate(SfhHn *hn, int *value);

int SFH_AnlyMaxPlyLenAud(SfhHn *hn, int *value);

int SFH_AnlyMaxPlyLenVid(SfhHn *hn, int *value);

int SFH_AnlyMaxFrmNum(SfhHn *hn, int *value);

int SFH_AnlyExtFirst(SfhHn *hn, int *value);

int SFH_AnlyExtSecond(SfhHn *hn, int *value);

int SFH_AnlyElemFname(SfhHn *hn, unsigned char id, char *out);

int SFH_AnlyElemTimStmp(SfhHn *hn, unsigned char id, char *out);


// src: DW4 src/cri/sfh.c getElemInfPtr
void *getElemInfPtr(SfhHn *hn, int id) {
    SfhHdr *hdr = hn->hdr;

    if (isEffectiveVer(hn) == 0) {
        return 0;
    }
    return searchStmId(hdr, id);
}

int SFH_AnlyElemCodecAud(SfhHn *hn, unsigned char id, int *value);

int SFH_AnlyElemLayer(SfhHn *hn, unsigned char id, int *value);

int SFH_AnlyElemChNum(SfhHn *hn, unsigned char id, int *value);

int SFH_AnlyElemSmpHz(SfhHn *hn, unsigned char id, int *value);

int SFH_AnlyElemCodecVid(SfhHn *hn, unsigned char id, int *value);

int SFH_AnlyElemBitRate(SfhHn *hn, unsigned char id, int *value);

int SFH_AnlyElemPicSz(SfhHn *hn, unsigned char id, int *width, int *height);

int SFH_AnlyElemPicRate(SfhHn *hn, unsigned char id, int *value);

int SFH_AnlyFtrColType(SfhHn *hn, unsigned char id, int *value);

int SFH_AnlyFtrPicType(SfhHn *hn, unsigned char id, int *value);

int SFH_AnlyFtrFixFlg(SfhHn *hn, unsigned char id, int *value);

int SFH_AnlyFtrShcFixFlg(SfhHn *hn, unsigned char id, int *value);

int SFH_AnlyFtrExpand(SfhHn *hn, unsigned char id, int *value);

int SFH_AnlyFtrGopN(SfhHn *hn, unsigned char id, int *value);

int SFH_AnlyFtrGopM(SfhHn *hn, unsigned char id, int *value);

int SFH_AnlyFtrFxType(SfhHn *hn, unsigned char id, int *value);

int getPicRate(int code);


// src: DW4 src/cri/sfh.c isEnableAudFtr
int isEnableAudFtr(int id, SfhAudioStm *stm) {
    unsigned char avail;

    if (chkStmId(id) != SFH_STM_AUDIO) {
        return 0;
    }
    avail = stm->avail;
    /* matching construct: manual — the range-then-nonzero ternary (avail == 1) is the shape that gives retail's sltu/sltiu/movz */
    return (avail < 2) ? (avail != 0) : 0;
}


// src: DW4 src/cri/sfh.c isEnableVidFtr
int isEnableVidFtr(int id, SfhVideoStm *stm) {
    unsigned char avail;

    if (chkStmId(id) != SFH_STM_VIDEO) {
        return 0;
    }
    avail = stm->avail;
    /* matching construct: manual — the range-then-nonzero ternary (avail == 1) is the shape that gives retail's sltu/sltiu/movz */
    return (avail < 2) ? (avail != 0) : 0;
}


/* Audio streams 0xC0-0xDF, video streams 0xE0-0xEF, private streams 0xBD and 0xBF. */
// src: DW4 src/cri/sfh.c chkStmId
int chkStmId(int id) {
    if ((unsigned int)(id - 0xC0) < 32) {
        return SFH_STM_AUDIO;
    }
    if ((unsigned int)(id - 0xE0) < 16) {
        return SFH_STM_VIDEO;
    }
    if (id == 0xBD || id == 0xBF) {
        return SFH_STM_PRIVATE;
    }
    return 0;
}
