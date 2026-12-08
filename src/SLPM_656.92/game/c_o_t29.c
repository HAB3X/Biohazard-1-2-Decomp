#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

extern char D_00755C40[];
extern u8 D_003967D6[];
char *get_language_text(s32 a);
char *strcpy(char *d, const char *s);

/* Copies one of two language texts (by the item in the slot) into a shared buffer and returns it. */
char *func_005C5A20(u32 slot) {
    strcpy(D_00755C40, get_language_text(0));
    switch (*(u16 *)(D_003967D6 + (u8)slot * 60)) {
    case 0x3201:
    case 0x2B02:
    case 0x2CF4:
        strcpy(D_00755C40, get_language_text(1));
        break;
    }
    return D_00755C40;
}
