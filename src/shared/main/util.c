/* A byte fill, and free lists: a singly linked list threaded through the free items (bit 0 marks the last one). */
#include "common.h"

/* Fills size bytes with a value. */
void fill_signed_count_bytes_with_low_byte(void *p, u8 value, s32 size) {
    u8 *dst = p;
    s32 i;

    for (i = 0; i < size; i++) {
        *dst++ = value;
    }
}

/* Free lists: a singly linked list threaded through the free items; bit 0 marks the last one. */
// src: MH1 0x00194890
void plplInit(s32 count, u32 *items, s32 unused) {
    s32 i;

    for (i = 0; i < count - 1; i++) {
        items[i] = (u32)&items[i + 1];
    }
    items[i] = 0;
}

/* Pushes an item on the front of a tagged linked list. */
// src: MH1 0x00194990
void plplAdd(u32 *item, u32 *list) {
    u32 head = *list;
    *list = (u32)item | 1;
    *item = head;
}

/* Returns the next item of a tagged linked list, or 0 at the end. */
// src: MH1 0x001949B0
u32 plplNext(u32 *list) {
    u32 *item;
    u32 next;

    while (1) {
        item = (u32 *)*list;
        if (item == NULL) {
            return 0;
        }
        next = *item;
        if (next & 1) {
            return *list = next & ~1;
        }
        *list = next;
    }
}
