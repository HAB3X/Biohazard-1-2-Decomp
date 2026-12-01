// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* From Dark Ages of the Rose's decomp (kira-502/dotr-decomp, CC0): src/sdk/libcdvd_1.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define _Error _sceMpegError
#define _Error1 _sceMpegError1
#define func_0019B648 sprintf
#include "dotr/common.h"

void _clearOnce(void *mp);

void _clearEach(void *mp);

void _ErrMessage(s32 code);

// src: DOTR src/sdk/libcdvd_1.c _Error1
void _Error1(s32 code, void *data, s32 detail) {
    s32 sp0[64];
    func_0019B648(sp0, data, detail);
    _Error(code, sp0);
}

void _Error(s32 code, void *data);

void _sendDataToIPU(s32 buf, u32 data, s32 size);

s32 _RefImageInit(void *ri, s32 width, s32 height);

void _sequenceHeader(void *d);

void _initSeq(void *dIn);

static inline int uncachedAddr_0018FCE8(int addr) {
    return (addr & 0x0FFFFFFF) | 0x20000000;
}

void _initRefImages(int *frame0, int *frame1, int *frame2, int *top0, int *top1, int *top2, int *bot0, int *bot1,
                   int *bot2, int y, int cb, int cr, int width, int height);

void _setDefaultQM(void *d, s32 intra, s32 nonIntra);

void _sequenceExtension(void *dIn);

void _sequenceDisplayExtension(void *d, s32 data);

void _sequenceScalableExtension(s32 d);

void _unknown_extension(s32 d);

void _pictureSpatialScalableExtension(s32 d);

void _pictureTemporalScalableExtension(s32 d);

void _defStopDMA(void *data);

void _defRestartDMA(void *data);

void func_001900C0(s32 arg0);

void func_00190128(s32 arg0);

void func_00190190(s32 arg0);

void func_00190278(s32 arg0);

s32 sceIpuSync(s32 mode, s32 timeout);

void func_00190430(s32 arg0);

extern volatile __int128 D_0028DC10[5];
extern __int128 D_0028DC60[2];

void func_00190498(void);

extern s8 D_002BCBC0;
extern s32 D_00315680;

typedef struct CdCd_001906D0 {
    s32 unk0[9];
    s32 serve;
} CdCd_001906D0;

s32 func_001906D0(void);

s32 func_00190778(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

s32 func_00190800(s32 arg0);

s32 func_00190810(s32 arg, ...);

void func_00190A00(s32 arg0, s32 arg1, s32 arg2);

void sceCdDelayThread(u16 hsync);

s32 func_00190A90(void (*arg0)(void));

#define cbfunc_num_00190AE8 (*(volatile s32 *)&sceCdCbfunc_num)

void cd_callback(void *data);

#undef cbfunc_num_00190AE8

void _Cdvd_cbLoop(void);

typedef struct {
    s32 status;
    void *entry;
    void *stack;
    s32 stackSize;
    void *gpReg;
    s32 initPriority;
} ThParam_00190C48;

extern s32 cb_thid;
extern s32 D_003156D0;
extern s32 D_003156D8;
extern ThParam_00190C48 D_00315708;
extern s32 D_00317EF0;

s32 sceCdInitEeCB(s32 priority, void *stack, s32 size);

typedef struct CdDirBuf_00190D20 {
    s32 n1;
    s32 n2;
    u8 *d1;
    u8 *d2;
    u8 b1[0x40];
    u8 b2[0x40];
} CdDirBuf_00190D20;

void cd_read_intr(void *data);

void cmd_sem_init(void);

void cdvd_exit(void);

s32 func_00190ED8(s32 arg0, s32 arg1);

void func_00190F48(void);

s32 func_00190F88(void);

typedef struct CdClient_00190FF0 {
    void *pkt;
    int pid;
    int sema;
    unsigned int mode;
    unsigned int command;
    unsigned int buff;
    unsigned int cbuff;
    void (*endFunc)(void *);
    void *endParam;
    unsigned int serve;
} CdClient_00190FF0;

typedef struct {
    unsigned char file[0x24];
    char name[0x100];
    void *addr;
} CdSearchReq_00190FF0;

typedef struct {
    unsigned char b[0x24];
} CdlFILE_00190FF0;

extern int ncmd_sema_keep_cmd;
extern s32 D_003156D0;
extern s32 D_003156D8;
extern int D_0028DD00;
extern CdClient_00190FF0 D_003158C0;
extern CdSearchReq_00190FF0 D_00315740;
extern int D_00315880[16];
extern char D_002BCC10[];
extern char D_002BCC30[];
extern char D_002BCC48[];
extern char D_002BCC58[];
extern char D_002BCC68[];

#define scePrintf_00190FF0 ((void (*)(const char *, ...))scePrintf)

s32 sceCdSearchFile(void *arg0, const char *name);

#undef scePrintf_00190FF0

typedef struct CdClient_001912F0 {
    void *pkt;
    int pid;
    int sema;
    unsigned int mode;
    unsigned int command;
    unsigned int buff;
    unsigned int cbuff;
    void (*endFunc)(void *);
    void *endParam;
    unsigned int serve;
} CdClient_001912F0;

extern int ncmd_sema_keep_cmd;
extern int _rd_bind;
#define cd_001912F0 (*(CdClient_001912F0 *)&D_0028EE90)
extern s32 D_003156D0;
extern s32 D_003156D8;
extern char D_002BCC80[];
extern char D_002BCCA8[];

#define scePrintf_001912F0 ((void (*)(const char *, ...))scePrintf)

s32 ncmd_prechk(int cmd);

#undef scePrintf_001912F0
#undef cd_001912F0

s32 func_00191460(void);

s32 sceCdSync(s32 mode);

s32 sceCdSyncS(s32 mode);

typedef struct CdClient_00191608 {
    void *pkt;
    int pid;
    int sema;
    unsigned int mode;
    unsigned int command;
    unsigned int buff;
    unsigned int cbuff;
    void (*endFunc)(void *);
    void *endParam;
    unsigned int serve;
} CdClient_00191608;

extern int scmd_sema_keep_cmd;
extern int _scmd_bind;
#define cd_00191608 (*(CdClient_00191608 *)&D_0028F708)
extern s32 D_003156D0;
extern s32 D_003156D8;
extern char D_002BCCE0[];
extern char D_002BCD08[];

#define scePrintf_00191608 ((void (*)(const char *, ...))scePrintf)

s32 scmd_prechk(int cmd);

#undef scePrintf_00191608
#undef cd_00191608

typedef struct CdClient_00191778 {
    void *pkt;
    int pid;
    int sema;
    unsigned int mode;
    unsigned int command;
    unsigned int buff;
    unsigned int cbuff;
    void (*endFunc)(void *);
    void *endParam;
    unsigned int serve;
} CdClient_00191778;

extern volatile int D_0028DCF4;
extern char D_002BCD20[];
extern char D_002BCD40[];
extern int _rd_bind;
extern int D_0028DD00;
extern int D_0028DD04;
extern int _scmd_bind;
extern int D_0028DD0C;
extern int D_0028DD10;
extern int D_003156D0;
extern CdClient_00191778 D_003158E8;
extern int D_00315940;

s32 func_00191778(s32 mode);

typedef struct CdClient_00191A58 {
    void *pkt;
    int pid;
    int sema;
    unsigned int mode;
    unsigned int command;
    unsigned int buff;
    unsigned int cbuff;
    void (*endFunc)(void *);
    void *endParam;
    unsigned int serve;
} CdClient_00191A58;

extern int D_0028DD04;
extern CdClient_00191A58 D_00315910;
extern int D_00315950;
extern char D_002BCD50[];
extern char D_002BCD60[];
extern char D_002BCD80[];

#define scePrintf_00191A58 ((void (*)(const char *, ...))scePrintf)

s32 func_00191A58(int mode);

#undef scePrintf_00191A58
