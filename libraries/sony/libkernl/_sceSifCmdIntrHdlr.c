// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > _sceSifCmdIntrHdlr.c */
/* From Sly 2's decomp (Komasia/sly2-decomp, used with the author's permission): src/lib/_sceSifCmdIntrHdlr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define D_0044EDD8 D_0023D498
#define func_00234E10 isceSifSetDChain

typedef int qword __attribute__((mode(TI)));

typedef struct { void (*func)(void *, void *); void *data; void *gp; } CmdHandler;

typedef struct { unsigned char size; unsigned char dsize; unsigned short pad; void *dest; int fid; int opt; } CmdHdr;

typedef struct {
    CmdHdr *pktbuf;
    int x4, x8;
    CmdHandler *sys;
    int nsys;
    CmdHandler *usr;
    int nusr;
} CmdData;

extern CmdData D_0044EDD8;

void func_00234E10(void);

static inline void *SetGP(void *gp)  {
    void *old;
    __asm__ volatile("move %0, $gp\n\tmove $gp, %1" : "=&r"(old) : "r"(gp) : "$28", "memory");
    return old;
}

static inline void *SetHandlerGP(void *const *home)  {
    void *old;
    __asm__ volatile("lw $3,%1\n\tmove %0,$gp\n\tmove $gp,$3" : "=&r"(old) : "m"(*home) : "$3", "$28", "memory");
    return old;
}

#define FID (((CmdHdr *)buf)->fid)

#ifdef NON_MATCHING /* _sceSifCmdIntrHdlr: matched only with seven variables pinned to registers, a volatile read of the
   size and two asm blocks of ordinary loads (from the Sly 2 donor); this plain C is 77 instructions for 82 and its
   registers differ throughout */
// src: SLY2 src/lib/_sceSifCmdIntrHdlr.c _sceSifCmdIntrHdlr
int _sceSifCmdIntrHdlr(void) {
    qword buf[7];
    CmdData *cd = &D_0044EDD8;
    CmdHdr *pkt = cd->pktbuf;
    int size = pkt->size;
    void (*func)(void *, void *);
    int id;
    void *old;
    qword *src;
    qword *dest;
    int i;

    if (size == 0)
        return 0;
    size = (size + 15) / 16;
    pkt->size = 0;
    src = (qword *)pkt;
    dest = buf;
    for (i = size; i > 0; i--) {
        *dest++ = *src++;
    }
    func_00234E10();
    if (FID < 0) {
        id = FID & 0x7FFFFFFF;
        if (id < cd->nsys) {
            func = cd->sys[id].func;
            if (func) {
                old = SetHandlerGP(&cd->sys[id].gp);
                func(buf, cd->sys[id].data);
                SetGP(old);
            }
        }
    } else {
        id = FID;
        if (id < cd->nusr) {
            func = cd->usr[id].func;
            if (func) {
                old = SetHandlerGP(&cd->usr[id].gp);
                func(buf, cd->usr[id].data);
                SetGP(old);
            }
        }
    }
    __asm__ volatile("sync\n\tei" : : : "memory");   /* sync and ei: the compiler cannot write these */
    return 0;
}
#endif


typedef char Cmd_Pointer_Width[sizeof(void*)==4?1:-1];

typedef char Cmd_Int_Width[sizeof(int)==4?1:-1];

typedef char Cmd_Short_Width[sizeof(unsigned short)==2?1:-1];

typedef char Cmd_Byte_Width[sizeof(unsigned char)==1?1:-1];

typedef char Cmd_Qword_Width[sizeof(qword)==16?1:-1];

typedef char Cmd_Handler_Size[sizeof(CmdHandler)==12?1:-1];

typedef char Cmd_Header_Size[sizeof(CmdHdr)==16?1:-1];

typedef char Cmd_Data_Size[sizeof(CmdData)==28?1:-1];

typedef char Cmd_Copy_Bytes[sizeof(qword[7])==112?1:-1];
