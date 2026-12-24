/* BOTH GAMES | include > dnas2.h */
/* netdnas: the DNAS library's context and the EE kernel calls it makes. Members keep offset names. */
#ifndef DNAS2_H
#define DNAS2_H

#include "http/types_5.h"

/* EE kernel calls and the thread record (include/kernel.h has them too, but it includes common.h, whose 128-bit
   type ee-gcc doesn't parse). */
typedef struct DnasThreadParam {
    s32 status;          /* 0x00 */
    void *entry;         /* 0x04 */
    void *stack;         /* 0x08 */
    s32 stackSize;       /* 0x0C */
    void *gpReg;         /* 0x10 */
    s32 initPriority;    /* 0x14 */
    s32 currentPriority; /* 0x18 */
    u32 attr;            /* 0x1C */
    u32 option;          /* 0x20 */
    s32 unk24[3];        /* 0x24 */
} DnasThreadParam;       /* size 0x30 */

s32 CreateThread(DnasThreadParam *param);
s32 StartThread(s32 id, void *arg);
s32 TerminateThread(s32 id);
s32 DeleteThread(s32 id);
s32 ReferThreadStatus(s32 id, DnasThreadParam *info);
s32 GetThreadId(void);
s32 WaitSema(s32 id);
s32 SignalSema(s32 id);
s32 PollSema(s32 id);
s32 DeleteSema(s32 id);

/* Result of sceDNAS2GetStatus: 16 bytes. */
typedef struct DnasStatus {
    s32 code;     /* 0x0: where the check is: 2 cancelled, 5 a step failed, 6 network failure, 7 server failure ... */
    s32 subCode;  /* 0x4: the detail of a failure (DnasErrSub's number, or the network's answer) */
    s32 progress; /* 0x8: how far the check has come */
    s32 unkC; /* 0xC: kept as the caller left it by sceDNAS2GetStatus */
} DnasStatus; /* size 0x10 */

/* The DNAS library's context. */
typedef struct DnasWork {
    u8 unk0[0x200];
    s32 unk200;             /* 0x200: set once the request thread has started */
    char unk204[0x200];     /* 0x204: proxy host name */
    s32 unk404;             /* 0x404: proxy mode, 1 = use the proxy */
    u16 unk408;             /* 0x408: proxy port */
    u8 unk40A[6];
    u64 unk410;             /* 0x410 */
    s32 unk418;             /* 0x418: request thread */
    s32 unk41C;             /* 0x41C: second thread */
    s32 unk420;             /* 0x420 */
    u8 unk424[0x10120];
    u8 secretWork[0x20];    /* 0x10544: working data wiped at the end of each request (func_006C0080) */
    u8 unk10564[0x120];
    u8 unk10684;            /* 0x10684 */
    u8 unk10685;            /* 0x10685 */
    u8 unk10686;            /* 0x10686 */
    u8 unk10687;            /* 0x10687 */
    u64 unk10688_0 : 8;     /* 0x10688: request flags; widths from the masks in the asm */
    u64 unk10688_8 : 3;
    u64 unk10688_11 : 3;
    u64 unk10688_14 : 2;
    s32 unk1068C;           /* 0x1068C: argument of sceDNAS2AuthRecordData */
    u32 *unk10690;          /* 0x10690: argument of sceDNAS2AuthDataDownload(2) */
    s32 unk10694;           /* 0x10694: argument of func_006C1F38 */
    u8 unk10698[0x1C];
    s32 stage;              /* 0x106B4: the worker's stage in the check (_sce_dnas2_symbol15) */
    s32 unk106B8;           /* 0x106B8 */
    s32 unk106BC;           /* 0x106BC: semaphore */
    s32 startSema;          /* 0x106C0: wakes the worker to start a request (a semaphore: a counted wake-up signal) */
    s32 resumeSema;         /* 0x106C4: wakes the worker to carry on after a pause */
    s32 statusSema;         /* 0x106C8: the lock on the stage, the asks and the status below */
    s32 unk106CC;           /* 0x106CC: semaphore */
    s32 unk106D0;           /* 0x106D0: semaphore */
    s32 unk106D4;           /* 0x106D4: semaphore */
    s32 abortSema;          /* 0x106D8: wakes the cancel helper job (func_006C07A8) */
    s32 unk106DC;           /* 0x106DC: error of the request thread's start */
    s32 unk106E0;           /* 0x106E0 */
    s32 waitingToStart;     /* 0x106E4: above 0 while the worker waits for a request */
    s32 waitingToResume;    /* 0x106E8: above 0 while the worker waits to carry on */
    s32 unk106EC;
    s32 shutdownAsked;      /* 0x106F0: above 0 once the game asks the library to shut down */
    s32 cancelAsked;        /* 0x106F4: above 0 once the game asks to cancel the check */
    s32 abortedFromOutside; /* 0x106F8: 1 once the cancel helper job has cancelled the request */
    s32 unk106FC;
    DnasStatus status;      /* 0x10700: what sceDNAS2GetStatus hands the game */
    s32 (*unk10710)(void);                     /* 0x10710: connection routines, set at start */
    u8 unk10714[0xC];
    void (*tidyUp)(void);                      /* 0x10720: run at the end of each request */
    s32 (*unk10724)(void);                     /* 0x10724 */
    s32 (*unk10728)(void);                     /* 0x10728 */
    s32 (*unk1072C)(struct DnasWork *, s32);   /* 0x1072C */
    s32 (*unk10730)(s32);                      /* 0x10730 */
    u8 unk10734[0xC];
} DnasWork; /* size 0x10740 */

/* A random byte, for overwriting memory. Files that use it declare func_0072E218, which behaves like rand(). */
#define DNAS_RANDOM_BYTE() ((u8)(func_0072E218() / 2147483647.0f * 256.0f))

extern DnasWork _sce_dnas2_symbol110;
extern s32 D_0074412C; /* nonzero once the library is initialised */

#endif
