// cc: ee-gcc2.9-991111 -O2
/* NETHTTP.BIN: the HTTPS libraries. */
#define func_001C48E8 memset
#define func_00BA1198 BER_ITEMS_SK_init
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

extern void *func_001C48E8(void *dst, s32 value, u32 size);
extern void func_00BA1198(HttpsChannelState *state, s32 id, s32 first, s32 second);

// src: PES6 src/overlays/https/func_00BB9048.c func_00BB9048
void OP_CTX_init_meth(HttpsChannel *channel, const HttpsChannelMethods *methods) {
    func_001C48E8(channel, 0, sizeof(*channel));
    func_00BA1198(&channel->channel, 0, 0, 0);
    channel->methods = methods;
}
