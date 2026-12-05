// cc: ee-gcc2.96 -O2 -G0
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define GetCodecType func_006E4B40

extern int NetGetClientInfo(unsigned int, unsigned int, void **);

#define NetGetClientInfo(a0, a1, a2) (NetGetClientInfo((a0), (unsigned int)(a1), (void * *)(a2)))

#undef NetGetClientInfo

#include "syphon/types.h"

// src: SYPHON src/lib/medius/medius_17.c GetCodecType
int GetCodecType(int a0) {
    int tmp0;

    tmp0 = *(int*)(char*)a0;
    return tmp0;
}
