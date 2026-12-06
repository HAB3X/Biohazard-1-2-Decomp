/* NETWK.BIN: clearing a player's move work.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/pl/pl78.c.
 * MH1's names stay in the code; the game's
 * symbol lists give the asm the same names; a #define below maps a name to the one the asm uses. */
#include "common.h"
#include "mh1/pl.h"
#include "mh1/game.h"
#include "mh1/plf.h"
void clr_set_work();
#ifdef VERSION_F2
void func_001B4710(void);
#endif
void clr_eft_work();
void clr_shell_work();
void clr_item_work();

// src: MH1 0x00154EE0
void clr_move_work(void) {
#ifdef VERSION_F2
    func_001B4710();
#endif
    clr_set_work();
    clr_eft_work();
    clr_shell_work();
    clr_item_work();
}

u32 strlen(const char *s);

/* The same code as func_006AB960, other symbols. */
void decode_xor_ff_obfuscated_terminated_string(s8 *src, s8 *dst) {
    s32 n = strlen((char *)src);
    s32 i;

    for (i = 0; i < n; i++) {
        if (*src == 0) {
            break;
        }
        *dst++ = *src++ ^ 0xFF;
    }
    *dst = 0;
}

extern u8 *D_00306648[];
extern s8 D_0068C850[];

/* The label of record `id` of the 0x7F records of 0x58 bytes in the file at D_00306648 (the offset of the first is
   at 8 of the file): its text, stored as inverted bytes, is decoded into D_0068C850. 0 if the file is not loaded or
   no record has the id. */
s8 *lookup_obfuscated_88_byte_record_label_by_byte_id(u16 id) {
    s32 i;
    u8 *p;

    i = 0;
    if (D_00306648[0] == 0) {
        return 0;
    }
    p = D_00306648[0] + *(s32 *)(D_00306648[0] + 8);
    id &= 0xFF;
    while (p[1] != id) {
        i++;
        p += 0x58;
        if (i >= 0x7F) {
            return 0;
        }
    }
    decode_xor_ff_obfuscated_terminated_string((s8 *)(p + 8), D_0068C850);
    return D_0068C850;
}
