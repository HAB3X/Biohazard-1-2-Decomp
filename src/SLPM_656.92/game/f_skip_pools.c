/* File 2 copy of the pool reset: its entries are 0x1180 bytes. */
#include "common.h"
#include "ver.h"
#include "sce.h"

/* File 2's pool entries are 0x1180 bytes (0x1170 in File 1) */
typedef struct {
    u8 unk0[3];
    u8 id;
    u8 unk4[0x1180 - 4];
} Obj1180;

extern Obj1180 D_003E8230[10];
extern Obj1180 *D_00386BA0[10];
extern s32 D_0023BE00;
extern s32 D_0023BE04;
extern s32 D_0023BDF8;
extern s16 D_0023BDFC;

/* Clears a pool of ten records and lists each one in its free table. */
void func_00651040(void) {
    u8 i;
    Obj1180 *p;

    memset(D_003E8230, 0, sizeof(D_003E8230));
    D_0023BE00 = 0;
    D_0023BDFC = 10;
    D_0023BE04 = 0;
    for (i = 0; i < 10; i++) {
        p = &D_003E8230[i];
        D_00386BA0[i] = p;
        p->id = i;
    }
    memset(&D_0023BDF8, 0, 4);
}
