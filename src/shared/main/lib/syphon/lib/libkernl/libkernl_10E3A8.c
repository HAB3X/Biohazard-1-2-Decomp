// cc: ee-gcc2.9-991111-01 -O2 -G0
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libkernl/libkernl_10E3A8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "syphon/types.h"
extern int Deci2Call(int cmd, void* arg);

int sceDeci2GrpClose(int a);

typedef struct { int a; int b; int c; int d; } Request_0010E3D0;
#if 0 /* merge_units */
extern void Deci2Call(int kind, Request_0010E3D0* req);
#endif /* merge_units */
#define Deci2Call(a0, a1) ((void)Deci2Call((a0), (void *)(a1))) /* merge_units */

void sceDeci2ExRecv(int a, int b, unsigned short c);
#undef Deci2Call /* merge_units */

#if 0 /* merge_units */
extern void Deci2Call(int command, int* params);
#endif /* merge_units */
#define Deci2Call(a0, a1) ((void)Deci2Call((a0), (void *)(a1))) /* merge_units */

void sceDeci2ExSend(int a, int b, unsigned short c);
#undef Deci2Call /* merge_units */

#if 0 /* merge_units */
extern void Deci2Call(int command, int* params);
#endif /* merge_units */
#define Deci2Call(a0, a1) ((void)Deci2Call((a0), (void *)(a1))) /* merge_units */

void sceDeci2ExReqSend(int a, signed char b);
#undef Deci2Call /* merge_units */

#if 0 /* merge_units */
extern void Deci2Call(int kind, void* req);
#endif /* merge_units */
#define Deci2Call(a0, a1) ((void)Deci2Call((a0), (a1))) /* merge_units */

void sceDeci2ExLock(int a);
#undef Deci2Call /* merge_units */

#if 0 /* merge_units */
extern void Deci2Call(int command, int* params);
#endif /* merge_units */
#define Deci2Call(a0, a1) ((void)Deci2Call((a0), (void *)(a1))) /* merge_units */

void sceDeci2ExUnLock(int a);
#undef Deci2Call /* merge_units */

#if 0 /* merge_units */
extern void Deci2Call(int kind, void* req);
#endif /* merge_units */
#define Deci2Call(a0, a1) ((void)Deci2Call((a0), (a1))) /* merge_units */

void kputs(int a);
#undef Deci2Call /* merge_units */

typedef struct { int size; int count; unsigned char* rd; unsigned char* wr; unsigned char buf[1]; } Ring_0010E4E8;
extern Ring_0010E4E8 D_0023CF80;

// src: SYPHON src/lib/libkernl/libkernl_10E3A8.c QueueInit
Ring_0010E4E8* QueueInit(int size) {
    Ring_0010E4E8* r = &D_0023CF80;
    r->count = 0;
    r->wr = r->buf;
    r->rd = r->buf;
    r->size = size;
    return r;
}

typedef struct { int size; int count; unsigned char* rd; unsigned char* wr; unsigned char buf[1]; } Ring_0010E510;
void QueuePeekWriteDone(Ring_0010E510* r);

typedef struct { int size; int count; unsigned char* rd; unsigned char* wr; unsigned char buf[1]; } Ring_0010E550;
void QueuePeekReadDone(Ring_0010E550* r);

