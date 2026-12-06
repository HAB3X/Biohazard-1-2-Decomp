// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"

void *memcpy(void *d, const void *s, u32 n);
void decode_ff_xor_message_string_to_destination_candidate(char *text, void *a);
void func_006B6330(void *a, u8 *src, s32 from, s32 to);

void func_006B6330(void *a, u8 *src, s32 from, s32 to) {
    char buf[0x100];
    s32 n = to - from;

    memcpy(buf, src + from, n);
    buf[n] = 0;
    decode_ff_xor_message_string_to_destination_candidate(buf, a);
}
