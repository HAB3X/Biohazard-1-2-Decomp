// cc: ee-gcc2.9-991111 -O2
/* NETHTTP.BIN: library code: OP_CTX_init_meth. */

#include "pes6/types.h"

typedef struct {
    s32 first, second, id, flags;
} HttpsChannelState;

typedef struct HttpsChannelMethods HttpsChannelMethods;

typedef struct {
    const HttpsChannelMethods *methods;
    u32 reserved04;
    HttpsChannelState channel;
    u8 reserved18[0xe8 - 0x18];
} HttpsChannel;

extern void *memset(void *dst, s32 value, u32 size);

extern void BER_ITEMS_SK_init(HttpsChannelState *state, s32 id, s32 first, s32 second);

// src: PES6 src/overlays/https/func_00BB9048.c func_00BB9048
void OP_CTX_init_meth(HttpsChannel *channel, const HttpsChannelMethods *methods) {
    memset(channel, 0, sizeof(*channel));
    BER_ITEMS_SK_init(&channel->channel, 0, 0, 0);
    channel->methods = methods;
}
