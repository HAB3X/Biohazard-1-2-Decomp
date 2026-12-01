// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00C09670.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00105380 SignalSema
#define func_00C093C0 open_connection
#define func_00C09670 open_thread
#include "pes6/types.h"
typedef struct {
    u8 reserved00[0x44];
    s32 readySemaphore;
    s32 doneSemaphore;
    u8 reserved4C[0x28];
    s32 state;
    u8 reserved78[0xd0];
    s32 requestId;
} NetworkRequest;
extern s32 func_00105380(s32);
extern s32 func_00C093C0(void);

// src: PES6 src/overlays/https/func_00C09670.c func_00C09670
void func_00C09670(NetworkRequest *record) {
    s32 id;
    id = func_00C093C0();
    record->state = 0;
    record->requestId = id;
    func_00105380(record->readySemaphore);
    func_00105380(record->doneSemaphore);
}
