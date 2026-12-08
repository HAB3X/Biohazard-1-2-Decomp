#include "common.h"
#include "ver.h"
#include "actorf2.h"
#include "gamedecl.h"

/* The actor's rows of ten halfwords from 0xC00, one row per packed group. */
typedef struct {
    u8 pad000[0xC00];
    s16 row[6][10]; /* 0xC00 */
} ActorRows;

u8 *append_low_order_integer_bits_to_byte_stream_candidate(s32 value, u8 *p, s8 bit, s32 width, s8 *outBit);
u8 *read_low_order_integer_bits_from_byte_stream_candidate(s32 *value, u8 *p, s8 bit, s32 width, s8 *outBit);

/* Packs count 13-bit values of one of the actor's rows into the byte stream from the given bit and returns the end of the stream. */
u8 *func_006F0310(ActorF2 *a, u8 *p, s8 bit, s8 *end, u16 group, u16 count) {
    ActorRows *rows = (ActorRows *)a;
    s8 cur = bit;
    u16 i;

    for (i = 0; i < count; i++) {
        p = append_low_order_integer_bits_to_byte_stream_candidate(rows->row[group][i], p, cur, 13, &cur);
    }
    *end = cur;
    return p;
}

/* Reads count 13-bit values from the byte stream into one of the actor's rows and returns the end of the stream. */
u8 *func_006F03B0(ActorF2 *a, u8 *p, s8 bit, s8 *end, u16 group, u16 count) {
    ActorRows *rows = (ActorRows *)a;
    s8 cur = bit;
    s32 value;
    u16 i;

    for (i = 0; i < count; i++) {
        p = read_low_order_integer_bits_from_byte_stream_candidate(&value, p, cur, 13, &cur);
        rows->row[group][i] = value;
    }
    *end = cur;
    return p;
}
