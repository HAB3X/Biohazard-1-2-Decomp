// cc: ee-gcc2.9-991111 -O2 -G0
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BC0A88 func_006F0A40
#include "pes6/types.h"

typedef struct {
    u8 reserved00[12];
    void *data;
    u8 reserved10[4];
    u32 flags;
} HttpsParameter;

extern void func_00BC0A88(void *allocation);

// src: PES6 src/overlays/https/func_00BBFCF0.c func_00BBFCF0
void func_006EFCA8(HttpsParameter *parameter) {
    if ((parameter->flags & 2) && parameter->data)
        func_00BC0A88(parameter->data);
    if (parameter->flags & 1)
        func_00BC0A88(parameter);
}
