/* Small functions of this part of netwk, m2c drafts cleaned up until byte-identical (map/online-map.csv: capcom, PNG and BMP decoder). */
#include "mh1/types.h"
typedef long long s64;
typedef unsigned long long u64;

int _zlib_calloc();
void pool_free();

// src: MH1-SYM lobby 0x005ED6E0
void zcalloc(void) {
    _zlib_calloc();
}

void zcfree(void) {
    pool_free();
}

typedef struct { s32 unk_0x0; void *unk_0x4; s32 *unk_0x8; } ImgHeapHead;
extern ImgHeapHead D_006B8270;
extern s32 D_006B8564[];
extern u8 *D_006B8568[];
extern s32 D_006B856C[];
extern u8 *D_0023C08C;
void *memset(void *, int, unsigned int);

/* Clears the image heap's table at D_006B8270 and the 0x10000 bytes at the browser work's 0x1A000, with the first
   block from 0x19FF0. */
void Img_InitHeap(void) {
    memset(&D_006B8270, 0, 0x300);
    D_006B856C[0] = 0;
    D_006B8270.unk_0x0 = 0x10;
    D_006B8270.unk_0x8 = D_006B8564;
    D_006B8564[0] = 1;
    D_006B8270.unk_0x4 = D_0023C08C + 0x19FF0;
    D_006B8568[0] = D_0023C08C + 0x2A000;
    memset(D_0023C08C + 0x1A000, 0, 0x10000);
}
