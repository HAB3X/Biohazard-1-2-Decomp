// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* NETHTTP.BIN: the HTTPS libraries. */
#define func_001C48E8 memset
#define func_00BA5648 BN_MONT_CTX_init
#define func_00BC0A38 R_malloc
#include "pes6/https/montgomery_state.h"

typedef struct {
    int method;
    unsigned char reserved04[12];
    BN_MONT_CTX *mont;
    int field14, field18;
    unsigned char reserved1c[4];
} MontgomeryWork;

typedef struct {
    MontgomeryWork work;
    BN_MONT_CTX storage;
} MontgomeryAllocation;

extern void *func_00BC0A38(size_t size);
extern void *func_001C48E8(void *dst, int value, size_t size);

// src: PES6 src/overlays/https/func_00BA8478.c func_00BA8478
int bn_mont_ctx_new_word(int method, MontgomeryWork **out) {
    MontgomeryAllocation *allocation = func_00BC0A38(sizeof(*allocation));
    if (!allocation)
        return 1;
    func_001C48E8(&allocation->work, 0, sizeof(allocation->work));
    allocation->work.method = method;
    allocation->work.mont = &allocation->storage;
    func_00BA5648(&allocation->storage);
    allocation->work.field14 = 0;
    allocation->work.field18 = 0;
    *out = &allocation->work;
    return 0;
}
