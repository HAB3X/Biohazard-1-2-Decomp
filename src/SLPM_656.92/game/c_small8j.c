/* GAME.BIN (File 2): resets the room item tables. */

#include "common.h"
#include "item.h"
#include "enemy.h"

void *memset(void *dst, s32 c, u32 n);

/* One entry of the 0x81-entry table at D_00716100 (8 bytes). */
typedef struct {
    s16 value;          /* 0x00 */
    s16 unk2;
    s16 unk4;
    s16 unk6;
} ItemValue;

extern s32 D_0023BE5C;
extern s16 D_0023BF6C;
extern u8 D_007177A0[];
extern u8 D_007175A0[];
extern u8 D_00716770[];
extern u8 D_00716510[];
extern ItemValue D_00716100[];
extern u8 D_491146[];

/* Clears the room's item tables for a new scene: the items, the item type and combination tables, the 0x81 default
   values (0x32 each), and the fact words; then marks the last-picked id (0x491190) as none. */
void func_005657C0(void) {
    s32 i;

    memset(D_003967D0, 0, 0x3C00);
    D_0023BE5C = 0;
    D_0023BF6C = 0;
    memset(D_007177A0, 0, 0x300);
    memset(D_007175A0, 0, 0x40);
    memset(D_00716980, 0, 0xC18);
    memset(D_00716770, 0, 0x204);
    memset(D_00716510, 0xFF, 0x258);
    for (i = 0; i < 0x81; i++) {
        D_00716100[i].value = 0x32;
        D_00716100[i].unk4 = 0;
        D_00716100[i].unk2 = 0;
        D_00716100[i].unk6 = 0;
    }
    memset(D_491146, 0, 0x20);
    for (i = 3; i >= 0; i--) {
        *(u16 *)((u8 *)&D_0048AC10 + 0x1318 + i * 2) = 0;
    }
    *(u16 *)0x491190 = 0xFFFF;
}
