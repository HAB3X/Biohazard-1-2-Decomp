/* The fl pad layer's shutdown (flPADDestroy).
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/fl/flpad01.c. */
#include "mh1/g_alias.h"
#include "mh1/types.h"

void tarPADDestroy(void);

/* Shuts the pad system down. */
// src: MH1 0x0018E5E0
void flPADDestroy(void) {
    tarPADDestroy();
}
