// cc: ee-gcc2.9-991111 -O2 -G0
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_001C48E8 memset
#define func_00BC0A38 func_006F09F0
#include "pes6/https/property_record.h"

extern void *func_00BC0A38(u32 size);

// src: PES6 src/overlays/https/func_00BBFD50.c func_00BBFD50
HttpsPropertyRecord *func_006EFA10(void) {
    HttpsPropertyRecord *record = func_00BC0A38(sizeof(*record));

    if (!record)
        return 0;
    func_001C48E8(record, 0, sizeof(*record));
    record->flags = 1;
    return record;
}
