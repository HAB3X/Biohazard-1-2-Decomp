#include "common.h"
#include "ver.h"
#include "sce.h"

/* File 2's actor pool entries are 0xDB0 bytes (0xD90 in File 1) */
typedef struct {
    u8 unk0[0xDB0];
} PoolEntry;

extern PoolEntry D_003FFCA0[0x32];
extern PoolEntry *D_388250[0x32];
extern s32 D_24AFA8;
extern s16 D_24AFA4;
extern s32 D_24AFAC;

/* Empties the actor pool and links every entry into the free table. */
void func_00687E90(void) {
    u8 i;

    memset(D_003FFCA0, 0, sizeof(D_003FFCA0));
    D_24AFA8 = 0;
    D_24AFA4 = 0x32;
    D_24AFAC = 0;
    for (i = 0; i < 0x32; i++) {
        D_388250[i] = &D_003FFCA0[i];
    }
}
