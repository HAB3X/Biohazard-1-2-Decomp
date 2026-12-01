// cc: ee-gcc2.9-991111-01 -O2 -G0
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libkernl/libkernl_1108C8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00486248 _fs_iob_semid
#define D_0048624C _fs_fsq_semid

typedef struct N08C8 { char pad[0x38]; struct N08C8 *next; } N08C8;
typedef struct { char pad[0x8]; struct N08C8 *head; } L08C8;
extern int DIntr(void);
extern int EIntr(void);

N08C8 *sceSifRemoveRpc(N08C8 *it, L08C8 *l);

typedef struct N0960 { char pad[0x14]; struct N0960 *next; } N0960;
typedef struct { char pad[0x28]; struct N0960 *head; } L0960;
extern L0960 D_004E4780;

N0960 *sceSifRemoveRpcQueue(N0960 *it);

typedef struct N09F0 { char pad[0x3C]; struct N09F0 *next; } N09F0;
typedef struct { int x0; int busy; int x8; N09F0 *head; } Q09F0;

N09F0 *sceSifGetNextRequest(Q09F0 *q);

typedef struct { int src; int dest; int size; int attr; } DmaT;
typedef struct { int x0; int (*func)(int, int, int); int buf; int size; int x10; int x14; int x18; void *client; int pkt_addr; int rpc_number; int receive; int rsize; int rmode; unsigned int rid; } Srv;
typedef struct { int x0[4]; int rec_id; int x14; int rpc_id; void *client; int cid; } Rend;
#if 0 /* merge_units */
extern char D_004E4780[];
#endif /* merge_units */
#define D_004E4780 ((char*)&D_004E4780) /* merge_units */

extern void sceSifWriteBackDCache(int, int);
extern Rend *_sceRpcGetFPacket2(void *, int);
extern Rend *_sceRpcGetFPacket(void *);
extern int sceSifSendCmd(unsigned int, void *, int, int, int, int);
extern unsigned int sceSifSetDma(DmaT *, int);
void sceSifExecRequest(Srv *sd);
#undef D_004E4780 /* merge_units */

#if 0 /* merge_units */
extern void *sceSifGetNextRequest(void *);
#endif /* merge_units */
#define sceSifGetNextRequest(a0) ((void *)sceSifGetNextRequest((Q09F0 *)(a0))) /* merge_units */

#if 0 /* merge_units */
extern void sceSifExecRequest(void *);
#endif /* merge_units */
#define sceSifExecRequest(a0) (sceSifExecRequest((Srv *)(a0))) /* merge_units */

extern void SleepThread(void);

void sceSifRpcLoop(void *q);
#undef sceSifGetNextRequest /* merge_units */
#undef sceSifExecRequest /* merge_units */

typedef struct { int currentCount; int maxCount; int initCount; int numWaitThreads; unsigned int attr; unsigned int option; } SemaParam0C50;
extern int CreateSema(SemaParam0C50 *);
extern int D_00486248;
extern int D_0048624C;


// src: SYPHON src/lib/libkernl/libkernl_1108C8.c _sceFsIobSemaMK
void _sceFsIobSemaMK(void) {
    SemaParam0C50 p;
    if (D_00486248 == -1) {
        p.option = 0;
        p.initCount = 1;
        p.maxCount = 1;
        D_00486248 = CreateSema(&p);
        D_0048624C = CreateSema(&p);
    }
}

typedef struct { int x0; int x4; int x8; int xC; } Ent0CB0;
extern Ent0CB0 D_004E5D00[];
extern int D_00486248;
extern void _sceFsIobSemaMK(void);
extern int WaitSema(int);
extern int SignalSema(int);

Ent0CB0 *new_iob(void);

typedef struct { int a[4]; } Ent0D38;
#if 0 /* merge_units */
extern Ent0D38 D_004E5D00[];
#endif /* merge_units */
#define D_004E5D00 ((Ent0D38*)&D_004E5D00) /* merge_units */

Ent0D38 *get_iob(unsigned int idx);
#undef D_004E5D00 /* merge_units */

