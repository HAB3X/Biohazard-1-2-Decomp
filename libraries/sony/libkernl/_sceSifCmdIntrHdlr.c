// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > _sceSifCmdIntrHdlr.c */
/* From Sly 2's decomp (Komasia/sly2-decomp, used with the author's permission): src/lib/_sceSifCmdIntrHdlr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#include "sdk/libkernl/eekernel_gp.h"
#include "sdk/eekernel_6.h"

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

#ifdef NON_MATCHING /* _sceSifCmdIntrHdlr: 2 words off (82 of 82): the first read of the command's function code goes
   to v0, the original's to v1. Written (ng-B, 2026-12-23) in the shape another PS2 decomp gives the same Sony handler
   (PES6's src/sdk/sifcmd/func_00108728.c, which says it is ported from GT4's; read for its shape only): Sony's
   sceSifCmdHdr bit-fields, one `volatile` header pointer that first points at the DMA-written packet buffer and then
   at the copy, and eekernel.h's SetGp and ExitHandler. NEEDS THE LEAD'S RULING before it can count: the volatile
   (hardware-written memory; the original reads the header's code twice in a row, which only a volatile read gives).
   Also tried: fcode as int, `< 0`, `>> 31`, `!= 0` tests (all 2), ee-gcc 2.9 builds 991111, 991111a, 991111-01 (2),
   2.96 (72). The earlier draft (plain C from Sly 2's shape) was 77 instructions for 82. */
typedef struct { unsigned int psize:8; unsigned int dsize:24; unsigned int dest; unsigned int fcode; unsigned int opt; } SifHdr;
int _sceSifCmdIntrHdlr(void) {
    qword buf[7];
    CmdData *cd = &D_0044EDD8;
    volatile SifHdr *h = (volatile SifHdr *)cd->pktbuf;
    void (*func)(void *, void *);
    qword *src;
    int size, i;

    size = h->psize;
    if (size == 0)
        return 0;
    size = (size + 15) / 16;
    h->psize = 0;
    src = (qword *)h;
    for (i = 0; i < size; i++)
        buf[i] = *src++;
    func_00234E10();
    h = (volatile SifHdr *)buf;
    if (h->fcode & 0x80000000) {
        size = h->fcode & 0x7FFFFFFF;
        if (size < cd->nsys) {
            func = cd->sys[size].func;
            if (func) {
                void *gp = SetGp(cd->sys[size].gp);
                func(buf, cd->sys[size].data);
                SetGp(gp);
            }
        }
    } else {
        size = h->fcode;
        if (size < cd->nusr) {
            func = cd->usr[size].func;
            if (func) {
                void *gp = SetGp(cd->usr[size].gp);
                func(buf, cd->usr[size].data);
                SetGp(gp);
            }
        }
    }
    ExitHandler();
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
