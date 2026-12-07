#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

extern char D_00755C40[];
extern u8 D_003967D6[];
char *func_1C16E0(s32 a);
char *strcpy(char *d, const char *s);

char *func_005C5A20(u32 slot) {
    strcpy(D_00755C40, func_1C16E0(0));
    switch (*(u16 *)(D_003967D6 + (u8)slot * 60)) {
    case 0x3201:
    case 0x2B02:
    case 0x2CF4:
        strcpy(D_00755C40, func_1C16E0(1));
        break;
    }
    return D_00755C40;
}
