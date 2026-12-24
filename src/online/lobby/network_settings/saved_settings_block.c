/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > network settings > saved_settings_block.c */
/* NETWK.BIN: checks the saved network settings block and unpacks it into the game's settings.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/image_decode.c.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "capcom/common_9.h"
#include "capcom/html.h"
#include "capcom/texture.h"
#include "capcom/heap.h"
#include "src/engine/memory_cards/save_work.h"
#include "saved_settings_block_decls.h"

/* check_option_flags: checks that the 16 option settings in the saved network settings make sense (each must be 0, 1
   or 2). In: p, the saved settings; the 16 bytes start at 0xC7D. Out: 0 when all are good; -1 when one is not.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
s32 check_option_flags(s8 *p) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (p[i + 0xC7D] < 0 || p[i + 0xC7D] > 2) {
            return -1;
        }
    }
    return 0;
}

/* NetSettings_Unscramble: turns the game's saved data back into readable form, and checks it is undamaged.

   The save is scrambled so it cannot be edited by hand: each two-byte piece is mixed with a key that changes from
   piece to piece. In: block, the save, unscrambled in place. It must start with the mark 0x6756; then come the
   starting key and the total all the pieces should add up to. Out: 0 when good; -1 when the mark is wrong; -2 when
   the total is wrong (the save is damaged or was changed).

   Games: File 1 JP/US only.
   Versions: Japanese. */
s32 NetSettings_Unscramble(u16 *block) {
    u16 key;
    s32 i;
    u16 expected;
    u16 sum;

    if (block[0] != 0x6756) {
        return -1;
    }
    key = block[1];
    sum = 0;
    expected = block[2];
    block += 4;
    for (i = 0; i < 130652; i++) {
        *block ^= key;
        sum += *block;
        block++;
        if (key == 0) {
            key = 1;
        }
        key = key * 0xB0 % 0xFF53;
    }
    if (expected != sum) {
        return -2;
    }
    return 0;
}

/* NetSettings_Unpack: takes the saved data loaded from the memory card and puts each part where the game uses it.

   It unscrambles the block, then copies out: the 16 option settings (and applies them), whether automatic saving is
   on, whether a suspended game is saved (and if so that game and its start-up details; if not, those are wiped), the
   main save, and the game update with its details. Out: 0; -1 when the block is bad.

   Games: File 1 JP/US only.
   Versions: Japanese. */
s32 NetSettings_Unpack(void) {
    u8 *block = (u8 *)(gOptionsWorkMemory[0] + 0x31F000);
    u8 *header = block + 8;
    u8 *data = block + 0x108;

    if (NetSettings_Unscramble((u16 *)block) < 0) {
        return -1;
    }
    memcpy(gSavedOptions, header + 8, 0x10);
    apply_saved_options();
    gAutosaveOn[0] = ((s8 *)header)[0x18];
    gHasSuspendedGame[0] = ((s8 *)header)[0x19];
    memcpy(gSystemSave, data, 0x4234);
    if (gHasSuspendedGame[0] != 0) {
        memcpy(gSuspendedGame, data + 0x10000, 0x7000);
        memcpy(&gBootInfo, data + 0x17000, 0x30);
    } else {
        memset(gSuspendedGame, 0, 0x7000);
        memset(&gBootInfo, 0, 0x30);
    }
    memcpy(gUpdatePatch, data + 0x2FBC0, 0x8000);
    memcpy(gUpdatePatchInfo, data + 0x37BC0, 0x40);
    return 0;
}
