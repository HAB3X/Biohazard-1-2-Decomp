// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfh.c */
/* CRI Sofdec header (SFH): finds the header at the start of a movie and reads its version and streams.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfh.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfh.h"
#include "cri/string_2.h"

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

enum {
    SFH_STAT_FREE = 0,
    SFH_STAT_INVALID = -1,
    SFH_STAT_ANALYSED = 2
};

typedef struct SfhPool {
    int maxHn;
    int nHn;
    SfhHn *hns;
} SfhPool;

enum {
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
int isEffectiveObj(SfhHn *hn);
SfhStm *searchStmId(SfhHdr *hdr, int id);
char *convAsciiToDigit(char *text, int *value);
void *getElemInfPtr(SfhHn *hn, int id);
int isEnableAudFtr(int id, SfhAudioStm *stm);
int isEnableVidFtr(int id, SfhVideoStm *stm);
int chkStmId(int id);

extern char SFH_sbver_str[];
extern char D_00222A68[];
extern char D_00222A88[];

/* Gives the movie-header reader's version text.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfh.c SFH_GetSbverStr
char *SFH_GetSbverStr(void) {
    return SFH_sbver_str /* "\nCRI SFH/PS2EE Ver.1.15 Build:Jul 29 2003 15:13:47\n" */;
}

/* Says whether a header's state number is 2, "read and valid". The name speaks of a size check, but that is not what
   the code does.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfh.c SFH_CheckStructSiz
int SFH_CheckStructSiz(int stat) {
    return stat == SFH_STAT_ANALYSED;
}

/* Starts the movie-header reader with room for a number of headers in the memory given. Only the first call does
   anything. In: how many headers; the work memory.
   Games: Both games; File 2 also has its own copy in SFH_Init_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/sfh.c SFH_Init
void SFH_Init(int maxHn, SfhHn *hns) {
    char **verstr;

    if (sfh_init_cnt > 0) {
        return;
    }
    sfh_init_cnt++;
    /* match: the address is taken before the call. */
    verstr = &sfh_verstr_ptr;
    *verstr = SFH_GetSbverStr();
    initLibWork(maxHn, hns);
    initObjInf(&sfh_pool, maxHn, hns);
}

/* Counts one user of the movie-header reader out; the last one clears its list of records.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfh.c SFH_Finish
void SFH_Finish(void) {
    if (--sfh_init_cnt <= 0) {
        clearObjInf(&sfh_pool);
    }
}

/* Takes a free header record for a movie header at the place given. In: where the header is and how many bytes are
   there. Out: the record, not yet checked; 0 when all are in use.
   Games: Both games.
   Versions: Japanese. */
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

/* Frees a header record.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfh.c SFH_Destroy
void SFH_Destroy(SfhHn *hn) {
    initSfhObj(hn);
    sfh_pool.nHn--;
}

/* Clears the header reader's list of records.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfh.c clearObjInf
void clearObjInf(SfhPool *pool) {
    pool->maxHn = 0;
    pool->nHn = 0;
    pool->hns = 0;
}

/* Sets up the header reader's list of records: where they are and how many there can be.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfh.c initObjInf
void initObjInf(SfhPool *pool, int maxHn, SfhHn *hns) {
    pool->hns = hns;
    pool->maxHn = maxHn;
    pool->nHn = 0;
}

/* Clears one header record and marks it free.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfh.c initSfhObj
void initSfhObj(SfhHn *hn) {
    hn->stat = SFH_STAT_FREE;
    hn->hdr = 0;
    hn->size = 0;
    hn->version = 0;
}

/* Gives a header record its header: taken, but not yet checked.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfh.c setHnCreate
void setHnCreate(SfhHn *hn, SfhHdr *hdr, unsigned int size) {
    hn->stat = 1;
    hn->hdr = hdr;
    hn->size = size;
}

/* Clears every header record.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfh.c initLibWork
void initLibWork(int count, SfhHn *hns) {
    int i;

    for (i = 0; i < count; i++) {
        initSfhObj(&hns[i]);
    }
}

/* Says whether a header record is free.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfh.c isFreeObj
int isFreeObj(SfhHn *hn) {
    return hn->stat == SFH_STAT_FREE;
}

/* Says whether a header has been checked, is valid, and was made by a tool version this library reads (1.07, or 1.10
   and later).
   Games: Both games.
   Versions: Japanese. */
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

/* Says whether a header has been checked and is valid.
   Games: Both games.
   Versions: Japanese. */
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

/* Checks whether a stretch of data is a movie header, and notes the result in the record. A real header is at least
   2,048 bytes, begins with the text "SofdecStream", and names its tool's version. In: the record; `ok`, set to 1
   when it is one. Out: 1 when it is one.
   Games: Both games.
   Versions: Japanese. */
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

/* Says, through `exist`, whether a movie header lists a track with the given number. Out: 1; 0 when the header
   cannot be read.
   Games: Both games.
   Versions: Japanese. */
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

/* Says, through `avail`, whether a movie header carries the further details of a sound or picture track (headers
   from tool version 1.10 on can). Out: 1 when answered; 0 for older headers, a missing track, or another kind of
   track.
   Games: Both games.
   Versions: Japanese. */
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

/* Finds a track's entry among the 26 a movie header can hold. Out: the entry, or 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfh.c searchStmId
SfhStm *searchStmId(SfhHdr *hdr, int id) {
    SfhStm *found = 0;
    int i;

    for (i = 0; i < 26; i++) {
        SfhStm *stm = &hdr->stm[i];

        if (stm->id == id) {
            found = stm;
            break;
        }
    }
    return found;
}

/* Copies a 12-byte text field out of a movie header, with an ending zero byte added. Out: 1; 0 when the header
   cannot be read.
   Games: Both games.
   Versions: Japanese. */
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

/* Finds the word "Ver." in a tool's name text and reads the two numbers after it (as in "Ver.1.08"). Out: 1, or 0
   when the word is not there.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfh.c getToolVer
int getToolVer(char *text, int *major, int *minor) {
    char *found = strstr(text, D_00222A88 /* "Ver." */);

    if (found == 0) {
        return 0;
    }
    convAsciiToDigit(convAsciiToDigit(found + 4, major) + 1, minor);
    return 1;
}

/* Reads a run of digits as a number. Out: the place just after them.
   Games: Both games.
   Versions: Japanese. */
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

/* Gives a movie header's entry for a track number; 0 when there is none or the header cannot be read.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfh.c getElemInfPtr
void *getElemInfPtr(SfhHn *hn, int id) {
    SfhHdr *hdr = hn->hdr;

    if (isEffectiveVer(hn) == 0) {
        return 0;
    }
    return searchStmId(hdr, id);
}

/* Says whether a header entry belongs to a sound track and carries its further details.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfh.c isEnableAudFtr
int isEnableAudFtr(int id, SfhAudioStm *stm) {
    unsigned char avail;

    if (chkStmId(id) != SFH_STM_AUDIO) {
        return 0;
    }
    avail = stm->avail;
    /* match: avail == 1, asked in two steps; the game compares twice. */
    return (avail < 2) ? (avail != 0) : 0;
}

/* Says whether a header entry belongs to a picture track and carries its further details.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfh.c isEnableVidFtr
int isEnableVidFtr(int id, SfhVideoStm *stm) {
    unsigned char avail;

    if (chkStmId(id) != SFH_STM_VIDEO) {
        return 0;
    }
    avail = stm->avail;
    /* match: avail == 1, asked in two steps; the game compares twice. */
    return (avail < 2) ? (avail != 0) : 0;
}

/* Says what kind of track a number stands for: sound (0xC0 to 0xDF), pictures (0xE0 to 0xEF), other data (0xBD and
   0xBF), or 0 for none of these.
   Games: Both games.
   Versions: Japanese. */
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
