// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA190.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define func_00BB8B88 D_006E8B78
#define func_00BB8D78 func_006E8D68
#define func_00BB8DD8 func_006E8DC8
#define func_00BB8DE8 func_006E8DD8
#define func_00BB9098 func_006E9088
#define func_00BB9120 func_006E9110
#define func_00BB9180 func_006E9170
#define func_00BB9F50 func_006E9F40
#include "pes6/types.h"
typedef s32 (*OperationCallback)(void *, void *, u64 *, s32, void *, s32);
extern s32 func_00BB8B88(void *, void *, u64 *, s32, void *, s32);
extern void func_00BB8DA8(void *), func_00BB8D78(void *), func_00BB9120(void *),
    func_00BB9098(void *);
extern void func_00BB8DD8(void *, OperationCallback);
extern s32 func_00BB8DE8(void *, void *), func_00BB9F50(void *, void *),
    func_00BB9180(void *, void *, s32 *, s32), func_00BB91F8(void *, void *, s32, s32);

// src: PES6 src/overlays/https/func_00BBA190.c func_00BBA190
s32 func_006EA180(u8 *supplied, void *options, void *operation, void *buffer, s32 *length,
                  s32 mode) {
    int result;
    u8 *context;
    u8 local[240];
    if (supplied == 0) {
        func_00BB8D78(local);
        func_00BB8DD8(local, func_00BB8B88);
        context = local;
    } else {
        func_00BB9120(supplied);
        context = supplied;
    }
    if (((options == 0) || ((result = func_00BB8DE8(context, options), result == 0))) &&
        ((result = func_00BB9F50(context, operation), result == 0))) {
        result = func_00BB9180(context, buffer, length, mode);
    }
    if (supplied == 0) {
        func_00BB9098(local);
    }
    return result;
}
