// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -fno-exceptions
/* Sony libdev: a VIF unit's error mask register (VIFn_ERR), set from three flags. */
#include "bokura/common.h"

#define HWREG(a) (*(volatile u32 *)(a))

// src: BOKURA src/Dk271AF8.cpp func_00272728
u32 write_combined_VIF0_error_control_fields_candidate(u32 a, u32 b, u32 c) {
    u32 v = a | (b << 1) | (c << 2);

    HWREG(0x10003820) = v;
    return v;
}

// src: BOKURA src/Dk271AF8.cpp func_00272A58
u32 write_combined_VIF1_error_control_fields_candidate(u32 a, u32 b, u32 c) {
    u32 v = a | (b << 1) | (c << 2);

    HWREG(0x10003C20) = v;
    return v;
}
