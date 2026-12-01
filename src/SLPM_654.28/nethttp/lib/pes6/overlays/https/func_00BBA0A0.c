// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA0A0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB8B88 OP_default_callback
#define func_00BB8DA8 OP_CTX_init_read
#define func_00BB8DD8 OP_CTX_set_function
#define func_00BB8DE8 OP_CTX_code
#define func_00BB9098 OP_CTX_free
#define func_00BB9120 OP_CTX_reset
#define func_00BB91F8 OP_CTX_decode
#define func_00BB9F50 OP_CTX_run
#define func_00BBA0A0 OP_decode
#include "pes6/types.h"
typedef s32 (*OperationCallback)(void *, void *, u64 *, s32, void *, s32);
extern s32 func_00BB8B88(void *, void *, u64 *, s32, void *, s32);
extern void func_00BB8DA8(void *), func_00BB8D78(void *), func_00BB9120(void *),
    func_00BB9098(void *);
extern void func_00BB8DD8(void *, OperationCallback);
extern s32 func_00BB8DE8(void *, void *), func_00BB9F50(void *, void *),
    func_00BB9180(void *, void *, s32 *, s32), func_00BB91F8(void *, void *, s32, s32);

// src: PES6 src/overlays/https/func_00BBA0A0.c func_00BBA0A0
s32 func_00BBA0A0(u8 *supplied, void *options, void *operation, void *buffer, s32 length,
                  s32 mode) {
    s32 result;
    u8 *context;
    u8 local[240];
    if (supplied == 0) {
        func_00BB8DA8(local);
        func_00BB8DD8(local, func_00BB8B88);
        context = local;
    } else {
        func_00BB9120(supplied);
        context = supplied;
    }
    if (((options == 0) || ((result = func_00BB8DE8(context, options), result == 0))) &&
        ((result = func_00BB91F8(context, buffer, length, mode), result == 0))) {
        result = func_00BB9F50(context, operation);
    }
    if (supplied == 0) {
        func_00BB9098(local);
    }
    return result;
}
