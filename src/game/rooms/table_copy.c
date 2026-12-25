/* BOTH GAMES | game > rooms > table_copy.c */
/* Copying the last three tables of a room's effects file (two tables of eight-byte entries, then one of four-byte
   entries) when the room's effects load.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "sce.h"

typedef struct {
    s32 n0;
    s32 n1;
    s32 n2;
    u8 data[1];         /* 0x0C */
} RoomBlk;

typedef struct {
    u8 unk0[8];
    u8 *t0;             /* 0x08 */
    u8 *t1;             /* 0x0C */
    u8 *t2;             /* 0x10 */
} RoomBlkRef;

/* Copies the three tables of the room's effects file in one piece, then notes where each table starts in the copy.

   In: src, the tables as the file holds them (three counts, then the tables); output, the record that gets the three
   start places; dst, where the copy goes. Out: nothing.
   Runs as a room's effects load (load_room_effects, charload.c). What the tables hold is not known yet.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void RoomData_CopyThreeTables(RoomBlk *src, void *output, u8 *dst) {
    s32 n0 = src->n0;
    s32 n1 = src->n1;
    s32 n2 = src->n2;
    RoomBlkRef *out = output;
    s32 size = n0 * sizeof(u64);

    size += n1 * sizeof(u64);
    size += n2 * sizeof(u32);

    memcpy(dst, src->data, size);
    out->t0 = dst;
    out->t1 = out->t0 + n0 * 8;
    out->t2 = out->t1 + n1 * 8;
}
