// cc: ee-gcc2.9-991111-01 -O2 -G0
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libgraph/libgraph_1037A8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define Alloc_Lock DisableIntc

extern int scePrintf(const char *fmt, ...);

#define D1_CHCR   (*(volatile unsigned int *)0x10009000)
#define D2_CHCR   (*(volatile unsigned int *)0x1000A000)
#define VIF1_STAT (*(volatile unsigned int *)0x10003C00)
#define GIF_STAT  (*(volatile unsigned int *)0x10003020)

/* match: variables pinned to registers; no form without the pins has been shown to match. */
#define R(a) ({ register unsigned int *p_ asm("$2") = (unsigned int *)(a); __asm__("" : "=r"(p_) : "0"(p_)); *p_; })
#define MAX_CNT 0x1000000

extern char D_00498178[];
extern char D_004981A8[];
extern char D_004981B8[];
extern char D_004981C8[];
extern char D_004981D8[];
extern char D_004981E8[];
extern char D_004981F8[];
extern char D_00498208[];
extern char D_00498218[];
extern char D_00498228[];
extern char D_00498240[];
extern char D_00498258[];
extern char D_00498288[];
extern char D_004982B8[];
extern char D_004982E0[];

int sceGsSyncPath(int mode);

#define F_(b, o, T) (*(T*)((char*)(b) + (o)))
#define NULL 0
#pragma mpwc_relax on
int Alloc_Lock(int);
int EnableIntc(int);
int sceGsGetGParam();
int AddIntcHandler(int, int, int);
int RemoveIntcHandler(int, int);


// src: SYPHON src/lib/libgraph/libgraph_1037A8.c sceGsSyncVCallback
int sceGsSyncVCallback(int arg0) {
    int temp_s2;
    int temp_s0;

    temp_s0 = sceGsGetGParam();
    temp_s2 = F_(temp_s0, 0x8, int);
    if (arg0 == 0) {
        Alloc_Lock(2);
        RemoveIntcHandler(2, F_(temp_s0, 0xC, int));
        F_(temp_s0, 0xC, int) = 0;
        F_(temp_s0, 0x8, int) = 0;
    } else {
        if (temp_s2 != 0) {
            Alloc_Lock(2);
            RemoveIntcHandler(2, F_(temp_s0, 0xC, int));
        }
        F_(temp_s0, 0x8, int) = arg0;
        F_(temp_s0, 0xC, int) = AddIntcHandler(2, arg0, -1);
        EnableIntc(2);
    }
    return temp_s2;
}

typedef unsigned long u_long ;
typedef long s_long ;

typedef struct {
    u_long SCAX0:11; u_long pad11:5;
    u_long SCAX1:11; u_long pad27:5;
    u_long SCAY0:11; u_long pad43:5;
    u_long SCAY1:11; u_long pad59:5;
} sceGsScissor;

typedef struct {
    u_long frame1; u_long frame1addr;
    u_long zbuf1; u_long zbuf1addr;
    u_long xyoffset1; u_long xyoffset1addr;
    sceGsScissor scissor1; u_long scissor1addr;
} sceGsDrawEnv1;

void sceGsSetHalfOffset(sceGsDrawEnv1 *draw, short centerx, short centery, short halfoff);

typedef struct { volatile int chcr; } DmaChan3BE8;
extern int scePrintf(const char *, ...);
extern unsigned int sceDmaPause(DmaChan3BE8 *);

void WaitDma(DmaChan3BE8 *d);

typedef struct { volatile int chcr; int p0[3]; volatile unsigned int madr; } DmaChan3C58;
extern char D_00498308[];
#if 0 /* merge_units */
extern unsigned int sceDmaPause(DmaChan3C58 *);
#endif /* merge_units */
#define sceDmaPause(a0) (sceDmaPause((DmaChan3BE8 *)(a0))) /* merge_units */

void WatchDma(DmaChan3C58 *d, unsigned int a, int n);
#undef sceDmaPause /* merge_units */

