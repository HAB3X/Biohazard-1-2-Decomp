// cc: ee-gcc2.96 -O2 -G0
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define DestroyAudio func_006C9CE8
#define EnumChannel func_00728520
#define EnumPlayer func_007284F0
#define rt_audio_destroy func_00728480
#define rt_audio_enum_channel func_007284A8
#define rt_audio_enum_players func_007284C0

void RSADecryptBlock(void *m, void *x, void *y, void *out);

#include "syphon/types.h"

#define RSADecryptBlock(a0, a1, a2, a3) (RSADecryptBlock((void *)(a0), (void *)(a1), (void *)(a2), (void *)(a3)))

#undef RSADecryptBlock

extern int DestroyAudio(int);

// src: SYPHON src/lib/medius/medius_43.c rt_audio_destroy
void rt_audio_destroy(int a0) {
    int v0;
    int cond;

    cond = a0 == 0;
    if (cond) goto L002F50B0;
    v0 = DestroyAudio(a0);
    goto ret;
L002F50B0:;
    goto ret;
ret:;
}

extern int EnumChannel(int, int, int);

// src: SYPHON src/lib/medius/medius_43.c rt_audio_enum_channel
int rt_audio_enum_channel(int a0, int a1, int a2) {
    return EnumChannel(a0, a1, a2);
}

extern int EnumPlayer(int, int, int);

// src: SYPHON src/lib/medius/medius_43.c rt_audio_enum_players
int rt_audio_enum_players(int a0, int a1, int a2) {
    return EnumPlayer(a0, a1, a2);
}
