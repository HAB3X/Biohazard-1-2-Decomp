// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > _sceSifCmdIntrHdlr.c */
/* From Sly 2's decomp (Komasia/sly2-decomp, used with the author's permission): src/lib/_sceSifCmdIntrHdlr.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here. Its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libkernl/eekernel_gp.h"
#include "sdk/eekernel_6.h"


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

/* The message service's record: the arrival area, and the two tables of registered functions (Sony's own kinds and
   the game's). It has no symbol name yet, so it keeps its address name. */
extern CmdData D_0023D498;

/* Sony's isceSifSetDChain: lets the link to the second processor receive the next message. It answers a number
   (Sony's header says int) that nothing reads. */
int isceSifSetDChain(void);

/* Not used: the message handler below uses SetGp from Sony's eekernel.h (eekernel_gp.h) instead; this copy came with
   the donor file and makes no code. It would swap the gp register (the processor register each part of the program
   uses to find its own small data) for `gp` and give back the old value. It is written in assembly (the processor's
   own instructions), because C has no way to name that register.
   Name: from Sly 2's decomp.
   Games: Both games.
   Versions: Japanese. */
static inline void *SetGP(void *gp)  {
    void *old;
    __asm__ volatile("move %0, $gp\n\tmove $gp, %1" : "=&r"(old) : "r"(gp) : "$28", "memory");
    return old;
}

/* Not used, like SetGP above (it makes no code). It would load the gp register (see SetGP) saved at `home` and give
   back the old value, going through register 3 (any free register would do).
   Name: from Sly 2's decomp.
   Games: Both games.
   Versions: Japanese. */
static inline void *SetHandlerGP(void *const *home)  {
    void *old;
    __asm__ volatile("lw $3,%1\n\tmove %0,$gp\n\tmove $gp,$3" : "=&r"(old) : "m"(*home) : "$3", "$28", "memory");
    return old;
}

#define FID (((CmdHdr *)buf)->fid)

/* Written (ng-B, 2026-12-23) in the shape another PS2 decomp gives the same Sony handler (PES6's
   src/sdk/sifcmd/func_00108728.c, which says it is ported from GT4's; read for its shape only): Sony's sceSifCmdHdr
   bit-fields, one `volatile` header pointer that first points at the DMA-written packet buffer and then at the copy
   (lead ruling: genuine, hardware-written memory; the original reads the header's code twice in a row), and
   eekernel.h's SetGp and ExitHandler. Matched (opus-main, 2026-12-24) once isceSifSetDChain returns int, as the SDK
   header declares it: the call's (unused) value in v0 moves the code's first read to v1. */
typedef struct { unsigned int psize:8; unsigned int dsize:24; unsigned int dest; unsigned int fcode; unsigned int opt; } SifHdr;

/* Runs each time a short message arrives from the second processor (the chip that looks after disc, sound, controllers
   and network). Every answer from those devices reaches the game through here: loading from the disc, sound,
   memory cards and the network all wait on it. It finds the function registered for that kind of message and calls
   it. sceSifInitCmd installs it at start-up as the handler for the link's "copy finished" signal.
   Out: always 0.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
int _sceSifCmdIntrHdlr(void) {
    qword buf[7];
    CmdData *cd = &D_0023D498;
    volatile SifHdr *h = (volatile SifHdr *)cd->pktbuf;
    void (*func)(void *, void *);
    qword *src;
    int size, i;

    /* Step 1. Read the message's length in bytes. Nothing there: done. */
    size = h->psize;
    if (size == 0)
        return 0;
    /* Step 2. Copy the message out of the shared arrival area, 16 bytes at a time (at most 7 pieces, 112 bytes), and
       mark the area empty so the next one can arrive. */
    size = (size + 15) / 16;
    h->psize = 0;
    src = (qword *)h;
    for (i = 0; i < size; i++)
        buf[i] = *src++;
    /* Step 3. Tell the link it may receive again. */
    isceSifSetDChain();
    /* Step 4. Read the message's kind. A kind number of 0x80000000 or more (its highest bit on) belongs to Sony's
       libraries, and the rest of the number (0x7FFFFFFF keeps all but that bit) picks the entry; smaller numbers
       belong to the game. Each has its own table of functions. */
    h = (volatile SifHdr *)buf;
    if (h->fcode & 0x80000000) {
        size = h->fcode & 0x7FFFFFFF;
        if (size < cd->nsys) {
            func = cd->sys[size].func;
            /* Step 5. If a function is registered for this kind, call it with its owner's gp register in place (so it
               finds its own data), then put the register back. */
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
    /* Step 6. The end of every interruption handler (code the processor runs when hardware signals it): Sony's
       ExitHandler lets other interruptions in again. */
    ExitHandler();
    return 0;
}


typedef char Cmd_Pointer_Width[sizeof(void*)==4?1:-1];

typedef char Cmd_Int_Width[sizeof(int)==4?1:-1];

typedef char Cmd_Short_Width[sizeof(unsigned short)==2?1:-1];

typedef char Cmd_Byte_Width[sizeof(unsigned char)==1?1:-1];

typedef char Cmd_Qword_Width[sizeof(qword)==16?1:-1];

typedef char Cmd_Handler_Size[sizeof(CmdHandler)==12?1:-1];

typedef char Cmd_Header_Size[sizeof(CmdHdr)==16?1:-1];

typedef char Cmd_Data_Size[sizeof(CmdData)==28?1:-1];

typedef char Cmd_Copy_Bytes[sizeof(qword[7])==112?1:-1];
