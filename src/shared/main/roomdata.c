/* The room's data (.rdt): up to 32 parts {offset, size}, each copied where its handler wants it
   and handed to it. */
#include "common.h"
#include "options.h"

void *memset(void *p, s32 c, u32 n);
s32 sprintf(char *dst, const char *fmt, ...);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 unused);
s32 load_current_scenario_member_by_name(const char *name, void *buf);
void flMemcpy(void *dst, const void *src, s32 n);
extern char D_00238590[];   /* "%s/r%03d%02d%02d.rdt" */
extern char D_002385A8[];   /* "data/rdt" */
extern char D_002385C0[];   /* "r%03d%02d%02d.rdt" */

typedef struct {
    void (*fn)();       /* 0x0 */
    s32 part;           /* 0x4: (99: none) */
    s32 slot;           /* 0x8: where it is copied, 0 or 1 (99: not) */
    s32 call;           /* 0xC: 0 fn(copy 0, size), 1 fn(copy 1), 2 fn(copy 0, copy 1), 99 fn(), 999 end */
} RoomPart;

extern RoomPart D_00218F20[];
void load_relocate_and_dispatch_room_sections_through_owned_callback_table_candidate(void);
extern char D_00238728[]; /* "%s/dm%03d.bin" */
extern char D_00238738[]; /* "data/edit/eve" */
extern char D_00238748[]; /* "dm%03d.bin" */
s32 sprintf(char *s, const char *fmt, ...);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 size);

void read_current_room_rdt_from_disk_or_archive_and_store_byte_count_candidate(void) {
    char name[0x100];
    Options *o = &D_00306590;

    if (D_00306590.unk17 == 0) {
        sprintf(name, D_00238590, D_002385A8, o->unk1A, o->unk1C, o->unk1E);
        o->rdtSize = gfx_decode_image_dispatch(name, o->unk60, 1, 0);
    } else {
        sprintf(name, D_002385C0, o->unk1A, o->unk1C, o->unk1E);
        o->rdtSize = load_current_scenario_member_by_name(name, o->unk60);
    }
}

#ifdef NON_MATCHING /* not matching, and not checked instruction by instruction: some offsets, constants or calls read
   differently from the original */
void load_relocate_and_dispatch_room_sections_through_owned_callback_table_candidate(void) {
    s32 size[2];
    u8 *copy[2];
    u32 *parts;
    u32 *e;
    RoomPart *p;
    u32 i;

    memset(D_00306590.unk60, 0, 0x300000);
    read_current_room_rdt_from_disk_or_archive_and_store_byte_count_candidate();
    for (i = 0, e = (u32 *)D_00306590.unk60; i < 0x20; i++, e += 2) {
        e[0] += (u32)D_00306590.unk60;
    }
    parts = (u32 *)D_00306590.unk60;
    p = D_00218F20;
    size[0] = 0;
    copy[0] = D_00306590.unk60 + 0x180000;
    copy[0] = (u8 *)(((u32)copy[0] + 3) & ~3);
    size[1] = 0;
    for (; p->call != 999; p++) {
        if (p->part != 99 && p->slot != 99) {
            e = &parts[p->part * 2];
            if (e[0] != 0 && e[1] != 0) {
                if (p->slot == 1) {
                    copy[1] = copy[0] + size[0];
                    copy[1] = (u8 *)(((u32)copy[1] + 3) & ~3);
                }
                flMemcpy(copy[p->slot], (void *)e[0], e[1]);
                size[p->slot] = e[1];
            } else {
                size[p->slot] = 0;
            }
        }
        if (p->fn != NULL) {
            switch (p->call) {
            case 99:
                p->fn();
                break;
            case 0:
                if (size[0] != 0) {
                    p->fn(copy[0], size[0]);
                }
                break;
            case 1:
                if (size[1] != 0) {
                    p->fn(copy[1]);
                }
                break;
            case 2:
                if (size[0] != 0 && size[1] != 0) {
                    p->fn(copy[0], copy[1]);
                }
                break;
            }
        }
    }
}
#endif

/* Load the room's dm file (mode 0: to Options.speech, 1: to unk6C + 0x10000); a missing one
   leaves a zero word. */
void load_scenario_dm_event_file_into_selected_workspace_candidate(s32 mode) {
    char name[0x80];
    Options *o = &D_00306590;
    s32 *buf;
    s32 size;

    if (mode != 0) {
        buf = (s32 *)((s32)D_00306590.unk6C + 0x10000);
    } else {
        buf = (s32 *)D_00306590.speech;
    }
    if (D_00306590.unk17 == 0) {
        sprintf(name, D_00238728, D_00238738, o->unk1A);
        size = gfx_decode_image_dispatch(name, buf, 1, 0);
    } else {
        sprintf(name, D_00238748, o->unk1A);
        size = load_current_scenario_member_by_name(name, buf);
    }
    if (size <= 0) {
        *buf = 0;
    }
}
