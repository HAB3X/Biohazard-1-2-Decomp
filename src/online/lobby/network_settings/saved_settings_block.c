/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > network settings > saved_settings_block.c */
/* NETWK.BIN: checks the saved network settings block and unpacks it into the game's settings.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/image_decode.c.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "netwk_ver.h"
#include "capcom/common_9.h"
#include "capcom/html.h"
#include "capcom/texture.h"
#include "capcom/heap.h"
#include "src/engine/memory_cards/save_work.h"
#include "saved_settings_block_decls.h"

/* check_option_flags: checks that the 16 option settings in the saved network settings make sense (each must be 0, 1
   or 2: every option has three choices at most). It runs after the settings are read from the memory card (File 2's
   CnfWork_TakeReadSettings and NetFile_Load); a bad answer makes the game treat the file as broken. In: p, the saved
   settings; the 16 bytes start 3,197 bytes into them. Out: 0 when all are good; -1 when one is not.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 check_option_flags(s8 *p) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (p[i + 0xC7D] < 0 || p[i + 0xC7D] > 2) {
            return -1;
        }
    }
    return 0;
}

/* Save_Unscramble: turns the game's whole saved data (not only the network settings) back into readable form, and
   checks it is undamaged.

   The save is scrambled so it cannot be edited by hand: each two-byte piece is mixed with a key that changes from
   piece to piece. Save_UnpackBlock calls it first, as File 1's online mode loads the save; when it fails, the player
   sees the broken-save message. In: block, the save, unscrambled in place. It must start with the mark 26,454
   (0x6756, the number that says "this is a save of this game"); then come the starting key and the total all the
   pieces should add up to.
   The 130,652 two-byte pieces after the 8-byte heading are the rest of the save (about 255 KB). Out: 0 when good; -1
   when the mark is wrong; -2 when the total is wrong (the save is damaged or was changed).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 Save_Unscramble(u16 *block) {
    u16 key;
    s32 i;
    u16 expected;
    u16 sum;

    if (block[0] != F1_US(0x6756, 0x5963)) {
        return -1;
    }
    key = block[1];
    sum = 0;
    expected = block[2];
    block += 4;
    /* Each piece: undo the mixing, add it to the total, then make the next key: never 0 (0 becomes 1), times 176
       (0xB0), keeping the remainder after dividing by 65,363 (0xFF53). */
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
#ifdef VERSION_F1_US
extern s8 D_us_00323AF7;
#endif

/* Save_UnpackBlock: takes the saved data loaded from the memory card and puts each part where the game uses it.

   When the game runs it: once, as File 1's online mode starts and its automatic load (NetAutoLoad) has read the save
   from the card. It unscrambles the block, then copies out: the 16 option settings (and applies them), whether
   automatic saving is
   on, whether a suspended game is saved (and if so that game and how it was started: the scenario, difficulty,
   players and characters picked; if not, those are wiped), the
   main save, and the game update with its details. Out: 0; -1 when the block is bad.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 Save_UnpackBlock(void) {
    /* The block was loaded 3,272,704 bytes (3,196 KB) into the options' work memory. After the 8-byte heading comes
       the save's own heading, and from byte 264 the parts. */
    u8 *block = (u8 *)(gOptionsWorkMemory[0] + 0x31F000);
    u8 *header = block + 8;
    u8 *data = block + 0x108;

    if (Save_Unscramble((u16 *)block) < 0) {
        return -1;
    }
    /* The 16 option settings, applied at once; the autosave and suspended-game marks. */
    memcpy(gSavedOptions, header + 8, 0x10);
    apply_saved_options();
    gAutosaveOn[0] = ((s8 *)header)[0x18];
    gHasSuspendedGame[0] = ((s8 *)header)[0x19];
#ifdef VERSION_F1_US    /* US File 1 keeps one more byte of the header */
    D_us_00323AF7 = ((s8 *)header)[0x1A];
#endif
    /* The main save (16,948 bytes) from the start of the parts. */
    memcpy(gSystemSave, data, 0x4234);
    /* The suspended game (28 KB at 64 KB in) and how it was started (48 bytes at 92 KB), or none. */
    if (gHasSuspendedGame[0] != 0) {
        memcpy(gSuspendedGame, data + 0x10000, 0x7000);
        memcpy(&gBootInfo, data + 0x17000, 0x30);
    } else {
        memset(gSuspendedGame, 0, 0x7000);
        memset(&gBootInfo, 0, 0x30);
    }
    /* The game update (32 KB) and its details, near the end. */
    memcpy(gUpdatePatch, data + 0x2FBC0, 0x8000);
    memcpy(gUpdatePatchInfo, data + 0x37BC0, 0x40);
    return 0;
}
