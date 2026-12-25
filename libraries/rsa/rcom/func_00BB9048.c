// cc: ee-gcc2.9-991111 -O2
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BB9048.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   OP_CTX_init_meth: clears a coder context, starts its BER item stack and sets its operation table.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/types_5.h"

typedef struct {
    s32 first, second, id, flags;
} OpItemStack;

typedef struct OpMethods OpMethods;

typedef struct {
    const OpMethods *methods;
    u32 reserved04;
    OpItemStack context;
    u8 reserved18[0xe8 - 0x18];
} OpContext;

extern void *memset(void *dst, s32 value, u32 size);

extern void BER_ITEMS_SK_init(OpItemStack *state, s32 id, s32 first, s32 second);

/* Clears a script-runner record, gives it an empty list of packed items, and installs the given set of script steps.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB9048.c func_00BB9048
void OP_CTX_init_meth(OpContext *context, const OpMethods *methods) {
    memset(context, 0, sizeof(*context));
    BER_ITEMS_SK_init(&context->context, 0, 0, 0);
    context->methods = methods;
}
