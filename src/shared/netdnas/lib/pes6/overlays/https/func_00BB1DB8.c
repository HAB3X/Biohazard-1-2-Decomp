// cc: ee-gcc2.9-991111 -O2
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BB18D0 func_006E1D98
#define func_00BB1A28 func_006E1EF0
#define func_00BBFC30 func_006EFBE8
#define func_00BBFFF8 func_006EFFB0
#include "pes6/https/property_context.h"

extern HttpsPropertyContext *func_00BB18D0(void *method);
extern HttpsPropertyList *func_00BBFC30(HttpsPropertyList *dst, HttpsPropertyList *src, u32 group);
extern s32 func_00BBFFF8(HttpsPropertyList *list, u32 group, s32 key, s32 type);
extern void func_00BB1A28(HttpsPropertyContext *context);

// src: PES6 src/overlays/https/func_00BB1DB8.c func_00BB1DB8
HttpsPropertyContext *func_006E2280(HttpsPropertyContext *source) {
    HttpsPropertyContext *copy = func_00BB18D0(source->method);

    if (copy) {
        if (func_00BBFC30(copy->properties, source->properties, 0x12)) {
            func_00BBFFF8(copy->properties, 0x12, 3, 0);
            func_00BBFFF8(copy->properties, 0x12, 4, 0);
            return copy;
        }
        func_00BB1A28(copy);
    }
    return 0;
}
