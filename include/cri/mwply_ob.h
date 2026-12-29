/* Declarations for CRI's sound and movie library (ADX sound, Sofdec movies): the names, record layouts and function
   lists that the code in libraries/cri shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md. */
/* The MWSFD player handle (MWPLY) as Outbreak's older Sofdec lays it out: 168 bytes shorter than DW4's
 * (dw4/cri/mwply.h): it has no compoSet, logWrite or picture log; the offsets come from Outbreak's code. It uses
   mwply.h's include guard: a file includes it first, and mwply.h then adds nothing. */
#ifndef DW4_CRI_MWPLY_H
#define DW4_CRI_MWPLY_H

#include "cri/sj.h"
#include "cri/sfmpv_ob.h"

typedef struct MwsfdPly MwsfdPly;

/* the player's function table (mwsfd_if); CRI's mwPly* calls on a handle go through it */
typedef struct MwsfdPlyVtbl {
    void *reserved0[3];
    void (*vsyncProc)(void);                                  /* 12: mwSfdVsync */
    int (*execSvrHndl)(MwsfdPly *ply);                        /* 16: mwPlyExecSvrHndl */
    void (*destroy)(MwsfdPly *ply);                           /* 20: mwSfdDestroy */
    void (*startFname)(MwsfdPly *ply, char *fname);           /* 24: mwPlyStartFname */
    void (*stop)(MwsfdPly *ply);                              /* 28: mwSfdStop */
    int (*getStat)(MwsfdPly *ply);                            /* 32: mwSfdGetStat */
    void (*getTime)(MwsfdPly *ply, int *count, int *unit);    /* 36: mwSfdGetTime */
    void (*pause)(MwsfdPly *ply, int sw);                     /* 40: mwSfdPause */
    void (*setOutVol)(MwsfdPly *ply, int vol);                /* 44: mwSfdSetOutVol */
    int (*getOutVol)(MwsfdPly *ply);                          /* 48: mwSfdGetOutVol */
    void (*setOutPan)(MwsfdPly *ply, int channel, int pan);   /* 52: mwSfdSetOutPan */
    int (*getOutPan)(MwsfdPly *ply, int channel);             /* 56: mwSfdGetOutPan */
    void (*setSj)(MwsfdPly *ply, SfdSj *sj);                  /* 60: mwSfdStartSj; given the input SJ before a file start */
    void (*startMem)(MwsfdPly *ply, char *buf, int size);     /* 64: mwSfdStartMem */
} MwsfdPlyVtbl;

/* the creation parameters (mwPlyCreateSofdec's cprm), copied into the handle */
typedef struct MwsfdCreInf {
    int type;        /* 0 */
    int maxBps;      /* 4: scaled into the input byte rate, capped by inputBufSize */
    int maxWidth;    /* 8 */
    int maxHeight;   /* 12 */
    int nfrmPoolWk;  /* 16: frames in the work pool */
    int nfrm;        /* 20: input size multiplier, at least 1 */
    char *work;      /* 24: the player's malloc pool; 0 needs malloc functions */
    int workSize;    /* 28 */
    int addInfMode;  /* 32: 0 or 0x101 enables the additional-information stream */
    int bufFmt;      /* 36: below 3 */
    int rsv[2];      /* 40: reserved, 0 (crimwsfd.h MwsfdCrePrm) */
} MwsfdCreInf;

/* what mwPlyGetHdrInf reports about a stream header; valid is 0 for anything but a Sofdec stream */
typedef struct MwsfdHdrInf {
    int valid;
    int type;     /* mwsfcre_DecideFtypeByHdrInf */
    int width;
    int height;
    int rate;
    int audioFreq;   /* 20 */
    int audioNch;    /* 24: audio channels */
    int frmnum;      /* 28: total video frames (MWSFFRM_AnalyTotalFrmNum) */
} MwsfdHdrInf;       /* 32 bytes in Outbreak: no composition or mux kinds */

/* the player's own allocation pool */
typedef struct MwsfdMemPool {
    char *base;
    int size;
    char *cur;
    int used;
} MwsfdMemPool;

/* Where the chroma samples sit: SFD's own type. The compiler treats the frame's two positions and the picture
   information's as one type (mwsffrm_SaveFrmDetail's loads wait for the stores). */
typedef SfdChromaPos MwsfdChromaPos;

/* The transparence key of the luminance alpha. */
typedef enum MwsfdLumiKey {
    MWSFD_LUMIKEY_BLACK = 0,
    MWSFD_LUMIKEY_WHITE = 1,
    MWSFD_LUMIKEY_END
} MwsfdLumiKey;

/* The picture details of the frame handed out: the last seven words of the SFD frame (SfdFrameInfo's
 * tail), copied unchanged. */
typedef struct MwsfdFrmTail {
    long long w[7];
} MwsfdFrmTail;

/* The frame mwPlyGetCurFrm hands out. Its first 64 bytes are the public MwsfdFrmObj of CRI's
 * crimwsfd.h, member for member; the picture user data, the frame type and the picture details
 * follow. */
typedef struct MwsfdFrm {
    unsigned char *bufadr;    /* 0: the decoder's output buffer */
    int buffmt;               /* 4: its format (MwsfdBufFmt) */
    int width;                /* 8 */
    int height;               /* 12 */
    int x_mb;                 /* 16 */
    int y_mb;                 /* 20 */
    int ptype;                /* 24: the picture type (MwsfdPtype) */
    int fps;                  /* 28: frames per second times 1000 */
    int fno;                  /* 32 */
    int time;                 /* 36 */
    int tunit;                /* 40 */
    int concat_cnt;           /* 44 */
    int fno_per_file;         /* 48 */
    int time_per_file;        /* 52 */
    int errcnt;               /* 56 */
    int rcvcnt;               /* 60 */
    char *usrdat;             /* 64: the picture user data without its 4-byte header */
    int usrdatlen;            /* 68 */
    int frmType;              /* 72: mwsffrm_DecideFrmType */
    char pad76[4];
    MwsfdFrmTail tail;        /* 80 */
} MwsfdFrm;

/* The picture information of the frame handed out, as SFX takes it (mwsfsfx_SetFrmDetail). */
typedef struct MwsfdPicInf {
    M2vPicStruct pictureStructure; /* 0 */
    M2vChromaFormat chromaFormat;  /* 4 */
    int progressiveFrame;          /* 8 */
    int topFieldFirst;             /* 12 */
    int repeatFirstField;          /* 16 */
    MwsfdChromaPos chromaPosH;     /* 20 */
    MwsfdChromaPos chromaPosV;     /* 24 */
    int rsv;                       /* 28: cleared when the information is taken, read nowhere */
} MwsfdPicInf;

/* one entry of the per-picture log ring (8 entries, slot = position % 8) */
typedef struct MwsfdPicLog {
    int valid;          /* 0: set once the entry holds a picture */
    int picNo;          /* 4 */
    int itemTypeThree;  /* 8: mwply_IsPicItemType3 of the picture */
    int hdrInfo;        /* 12: header info word, -1 when absent */
    int compoMode;      /* 16: composition mode, 17 by default */
} MwsfdPicLog;

/* a picture user buffer: (nfrmPoolWk + 4) units of `unit` bytes */
typedef struct MwsfdPicUsrBuf {
    char *addr;
    int size;
    int unit;
} MwsfdPicUsrBuf;

typedef struct MwsfdUsrBuf {
    char *buf; /* 0 */
    int size;  /* 4 */
    int concatCnt; /* 8: the concatenation count of the last frame taken (-1 after a reset) */
} MwsfdUsrBuf;

typedef struct MwsfdAddInf {
    int valid;  /* 0 */
    char *addr; /* 4 */
    int size;   /* 8 */
} MwsfdAddInf;

/* the MWSST input: an SJ ring over a work buffer fed by the input callback table */
typedef struct MwsfdSst {
    int created;            /* 0: 1 once MWSST_Create succeeded */
    char *work;             /* 4 */
    int workSize;           /* 8 */
    SfdSj *sj;              /* 12: SJRBF over work */
    int stmNo;              /* 16: sound track number; SFD_SetElementOutSj id = 0xC0 + stmNo */
    int extHn;              /* 20: handle from the callback table's create */
} MwsfdSst;

/* the player's state (crimwsfd.h MwsfdStat, mwPlyGetStat) */
typedef enum MwsfdStat {
    MWSFD_STAT_STOP = 0,
    MWSFD_STAT_PREP = 1,
    MWSFD_STAT_PLAYING = 2,
    MWSFD_STAT_PLAYEND = 3,
    MWSFD_STAT_ERROR = 4
} MwsfdStat;

/* Whether the stream header's colour type has been read (volatile: set before the header is parsed) and its
 * result, the colour adjust switch. */
typedef struct MwsfdColAdj {
    volatile int checked; /* 0 */
    int on;               /* 4: 1 when the header's colour type is 3 */
} MwsfdColAdj;

struct MwsfdPly {
    MwsfdPlyVtbl *vtbl;             /* 0 */
    volatile int used;              /* 4: 1 while in use; read by the server thread (mwPlyExecSvrHndl) */
    MwsfdStat stat;                 /* 8 */
    MwsfdCreInf cre;                /* 12 */
    int rsvMade;                    /* 60: set to 1 when the player is made; nothing reads it (RE4 leaves it unnamed, x3c) */
    void *sfd;                      /* 64: the SFD player handle */
    void *stm;                      /* 68: the MWSTM (ADXSTM) file stream */
    void *adxt;                     /* 72: the ADXT handle, mwPlyGetAdxtHn */
    struct LscObj *lsc;             /* 76: the link stream controller of seamless playback */
    int compoMode;                  /* 80 */
    int frmSync;                    /* 84: mwPlySetFrmSync */
    /* 88: the input buffer size mwsfcre_CalcMpvWorkSizes gives (RE4 x5c; medium, from the value stored) */
    int sjbSize;
    int waitingSvr;                 /* 92: set while a caller waits for the server */
    int svrBusy;                    /* 96: set by the server around a pass */
    int inSfdExec;                  /* 100: set by the server around its SFD execution */
    int execFlg;                    /* 104: the server pass's used-state */
    int rsvMade2;                   /* 108: set to 1 when the player is made; nothing reads it (RE4 x70) */
    signed char linkReq;            /* 112: mwPlyLinkStm's switch */
    signed char linkPrev;           /* 113: set on a 1 -> 0 link switch: a term is pending */
    signed char pause;              /* 114: the pause switch, re-applied on start */
    char pad119;
    int nEntry;                     /* 116: files entered by mwPlyEntryFname, cleared by mwSfdStop */
    void *curFrm;                   /* 120: the frame held by mwPlyGetCurFrm */
    int limit;                      /* 124 */
    int count;                      /* 128 */
    int numSkipDisp;                /* 132 */
    MwsfdPicInf pic;                /* 136 */
    void *sfx;                      /* 168 */
    char *sfxWork;                  /* 172 */
    int sfxWorkSize;                /* 176 */
    MwsfdColAdj colAdj;             /* 180: the colour-adjust check of the stream header (mwsffrm_CheckColAdj) */
    MwsfdPicUsrBuf sysPicUsrBuf;    /* 188: carved from the buffer given to mwPlySetSysPicUsrBuf */
    MwsfdPicUsrBuf attPicUsrBuf;    /* 200: the one given to mwPlyAttachPicUsrBuf */
    MwsfdPicUsrBuf *picUsrBuf;      /* 212: the one in use */
    char *udbuf;                    /* 216 */
    int udbufsize;                  /* 220 */
    char *ud;                       /* 224: the current picture's user data */
    int udsize;                     /* 228 */
    SfdSj *addInfSj;               /* 232 */
    char *addInfBase;               /* 236 */
    int addInfSize;                 /* 240 */
    MwsfdUsrBuf usrBuf;             /* 244 */
    MwsfdAddInf addInf;             /* 256 */
    char pad436[4];
    char *fname;                    /* 272 */
    int fnameMax;                   /* 276: capacity of fname */
    int stmReq;                     /* 280: a file read is still to be started on stm */
    void *stmDir;                   /* 284 */
    int stmOfst;                    /* 288 */
    int stmNsct;                    /* 292 */
    SfdSj *sj;                      /* 296: the SJ the SFD reads from */
    SfdSj *defSj;                   /* 300: the player's own input SJ, mwPlyGetInputSj */
    char *inputBuf;                 /* 304: the input ring buffer */
    int inputBufSize;               /* 308 */
    int inputXSize;                 /* 312 */
    int srcType;                    /* 316: SfdSupplyKind of a caller's SJ (2) */
    unsigned int srcBuf;            /* 320: the caller's SJ: buffer address, size and extra size, all 0 */
    int srcSize;                    /* 324 */
    int srcXSize;                   /* 328 */
    SfdSj *memSj;                   /* 332: the SJ made over mwSfdStartMem's buffer */
    char *memBuf;                   /* 336 */
    int memSize;                    /* 340 */
    MwsfdMemPool pool;              /* 344 */
    int mallocCnt;                  /* 360 */
    void *mallocBlk[32];            /* 364: MWSFD_Malloc's blocks, freed together */
    MwsfdSst sst;                   /* 492: the SST input */
    char pad684[8];
    int rsv;                        /* 524: cleared by mwSfdStopDec, read nowhere */
    /* Outbreak's handle ends here (528 bytes): it has no compoSet, logWrite or picture log */
};

#endif
