/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/shared/main/sebank.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
#include "cri.h"
#include "sce.h"
#include "object.h"
/* Look a file name up in a partition's name table (stored XORed with 0xFF). Leading ROM\, RDT\ or
   EDIT\ is dropped and \ / . - become _. */
s32 find_normalized_archive_name_in_complemented_string_pointer_table_candidate(char **table, s32 n, const char *name);
extern char *D_002147F0[];
#define CH_SIZE(c) (*(s32 *)((c) + 8))
#define CH_LAST(c) (*(s32 *)((c) + 0xC))
#define CH_OFF(c, j) (*(s32 *)((c) + 0x10 + (j) * 4))

s32 request_sound_with_default_gain_pan_and_pitch_candidate(s32 bank, s32 id, s32 unused);

/* (the movie player's copy) */
s32 func_001AACC0(const char *name) {
    return find_normalized_archive_name_in_complemented_string_pointer_table_candidate(D_002147F0, 1397, name);
}

void func_001B7FF0(void) {
    request_sound_with_default_gain_pan_and_pitch_candidate(0, 4, 0);
}
