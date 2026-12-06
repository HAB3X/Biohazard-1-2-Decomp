/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/shared/main/sebank.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
#include "cri.h"
#include "sce.h"
#include "object.h"
#define CH_SIZE(c) (*(s32 *)((c) + 8))
#define CH_LAST(c) (*(s32 *)((c) + 0xC))
#define CH_OFF(c, j) (*(s32 *)((c) + 0x10 + (j) * 4))

void func_0058AD50(void);

void func_0058AD50(void) {
    request_stream_identifier_or_begin_prior_stream_transition_candidate(0, 10, 0);
}
