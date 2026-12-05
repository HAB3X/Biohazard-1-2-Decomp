// cc: ee-gcc2.96 -O2 -G0
/* main: Sony and C runtime library code (medius). */
#define D_0048C49C D_001FED4C
#define D_0048C4A0 D_001FED50
#define NetISetBufferSize func_0012D730
#define stubDecode func_0012D728

#include "syphon/types.h"

// src: SYPHON src/lib/medius/medius_7.c stubDecode
int stubDecode(void) {
    return 0;
}

extern int NetGetConnInfo(unsigned int, void **);

#define NetGetConnInfo(a0, a1) (NetGetConnInfo((a0), (void * *)(a1)))

#undef NetGetConnInfo

unsigned short DmeToRtMsgConnectionIndex(int a);

extern int D_0048C49C;
extern int D_0048C4A0;

// src: SYPHON src/lib/medius/medius_7.c NetISetBufferSize
int NetISetBufferSize(int a0, int a1) {
    *(int*)((char*)&D_0048C49C) = a0;
    *(int*)((char*)&D_0048C4A0) = a1;
    return 0;
}

int NetGetClientPingInfo(unsigned int, void*);
#define NetGetClientPingInfo(a0, a1) (NetGetClientPingInfo((a0), (void *)(a1)))

#undef NetGetClientPingInfo

#define NetGetClientPingInfo(a0, a1) (NetGetClientPingInfo((a0), (void *)(a1)))

#undef NetGetClientPingInfo

#define DmeToRtMsgConnectionIndex(a0) ((int)DmeToRtMsgConnectionIndex((int)(a0)))

#undef DmeToRtMsgConnectionIndex
