// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* NETHTTP.BIN: library code: md_ctrl. */

/* the donor headers' and sources' names for these */
#define D_00C3F240 md_rand_sha1
#define func_00BB4858 EVP_MD_CTX_new
#define func_00BB48D0 EVP_MD_CTX_free
#define func_00BC0A38 R_malloc
#define func_00BC0A88 R_free
#define func_00BC6278 md_seed
#include "pes6/https/byte_generator.h"
#include "pes6/https/hmac_state.h"

extern void *func_00BC0A38(u32 size);

extern void func_00BC0A88(void *block);

extern s64 sceGetTime(void);

extern enum {
    BYTE_SOURCE_CLONE = 1,
    BYTE_SOURCE_RELEASE = 2,
    BYTE_SOURCE_GET_RESEED_COUNT = 3,
    BYTE_SOURCE_RESEED = 16
};

// src: PES6 src/overlays/https/func_00BC6428.c func_00BC6428
s32 md_ctrl(HttpsByteSource *source, s32 operation, void *argument) {
    PalRandomState *state;
    switch (operation) {
    case BYTE_SOURCE_CLONE: {
        PalRandomState *copy, *original;
        if (!source) {
            source = &D_00C3F240;
        }
        copy = func_00BC0A38(sizeof(*copy));
        if (!copy) {
            return 1;
        }
        original = source->state;
        copy->secondarySeed = original->secondarySeed;
        __builtin_memcpy(copy->seed, original->seed, sizeof(copy->seed));
        copy->reseeds = original->reseeds;
        copy->counter = 0;
        copy->method = original->method;
        copy->digest = func_00BB4858();
        copy->flags = 1;
        ((HttpsByteSource *)argument)->state = copy;
        return 0;
    }
    case BYTE_SOURCE_RELEASE:
        if (!source) {
            source = &D_00C3F240;
        }
        state = source->state;
        if (state) {
            if (state->digest) {
                func_00BB48D0(state->digest);
                state->digest = 0;
            }
            if (state->flags & 1) {
                func_00BC0A88(source->state);
            }
        }
        return 0;
    case BYTE_SOURCE_GET_RESEED_COUNT:
        state = source->state;
        if (argument) {
            *(s64 *)argument = state->reseeds;
            return 0;
        }
        break;
    case BYTE_SOURCE_RESEED: {
        s64 value;
        state = source->state;
        value = sceGetTime();
        func_00BC6278(source, &value, sizeof(value));
        state->reseeds++;
        return 0;
    }
    }
    return 0;
}
