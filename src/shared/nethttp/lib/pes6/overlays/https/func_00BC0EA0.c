// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* NETHTTP.BIN: the HTTPS libraries. */
#define func_00BC0A38 R_malloc
#define func_00BC0A88 R_free
#define func_00BC1088 R_rand_get_default
#include "pes6/https/byte_source.h"

extern void *func_00BC0A38(u32 size);
extern void func_00BC0A88(void *block);
extern void *memset(void *dest, int value, u32 size);

// src: PES6 src/overlays/https/func_00BC0EA0.c func_00BC0EA0
HttpsByteSource *R_rand_new(HttpsByteSource *source) {
    HttpsByteSource *copy;

    if (!source)
        return R_rand_new(func_00BC1088());
    copy = func_00BC0A38(sizeof(*copy));
    if (!copy)
        return 0;
    memset(copy, 0, sizeof(*copy));
    copy->flags |= 1;
    *copy = *source;
    copy->state = 0;
    copy->flags |= 1;
    if (source->control && source->control(source, 1, copy)) {
        func_00BC0A88(copy);
        copy = 0;
    }
    return copy;
}
