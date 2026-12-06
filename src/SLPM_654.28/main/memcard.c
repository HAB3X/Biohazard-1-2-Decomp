// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* Memory cards (libmc2). */
#include "sce.h"
#include "mcjob.h"

extern u8 D_00308C80[][0x100];  /* each socket's buffer */
extern u8 D_0023BBD0[8];        /* the clock when the cards were opened */

void initialize_card_work_context_and_create_slot_handles_until_backend_ready_candidate(void) {
    sceMc2SocketParam p;
    s32 i;
    McJob *mc = &MemcardWork;

    memset(mc, 0, sizeof(McJob));
    MemcardWork.ports = 1;
    while (sceMc2Init(0) < 0) {
    }
    for (i = 0; i < mc->ports; i++) {
        p.type = 2;
        p.port = i + 2;
        p.slot = 0;
        D_0023BBD8[i] = sceMc2CreateSocket(&p, D_00308C80[i]);
    }
    sceCdReadClock(D_0023BBD0);
}
