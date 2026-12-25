/* BOTH GAMES | engine > starting up > roomdata.c */
/* Loading a room's data file (.rdt, named rSSSRRVV.rdt from the scenario, room and room variant numbers): it starts
   with up to 32 parts, each an {offset, size} pair, and a table (D_00218F20) says, for each part, where it is copied
   and which function (its handler) is handed it. Also loading the scenario's event file (dmSSS.bin). With
   gOptions.useArchives 0 the files are read loose from data/rdt and data/edit/eve; else from the archives by name.
   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "options.h"
#include "collection_f2.h"
#include "gamedecl.h"

void flMemcpy(void *dst, const void *src, s32 n);
char D_00238590[] = "%s/r%03d%02d%02d.rdt";
char D_002385A8[] = "data/rdt";
char D_002385C0[] = "r%03d%02d%02d.rdt";

typedef struct {
    void (*fn)();       /* 0x0 */
    s32 part;           /* 0x4: (99: none) */
    s32 slot;           /* 0x8: where it is copied, 0 or 1 (99: not) */
    s32 call;           /* 0xC: 0 fn(copy 0, size), 1 fn(copy 1), 2 fn(copy 0, copy 1), 99 fn(), 999 end */
} RoomDataRoomPart;

extern RoomDataRoomPart D_00218F20[];
void load_relocate_dispatch_room_sections(void);
char D_00238728[] = "%s/dm%03d.bin";
char D_00238738[] = "data/edit/eve";
char D_00238748[] = "dm%03d.bin";

/* Reads the current room's .rdt file into the room buffer (gOptions.unk60) and keeps its size in gOptions.rdtSize. Runs
   when a room loads (load_relocate_dispatch_room_sections).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void read_room_rdt(void) {
    char name[256];
    Options *o = &gOptions;

    if (gOptions.useArchives == 0) {
        sprintf(name, D_00238590, D_002385A8, o->scenario, o->room, o->roomVariant);
        o->rdtSize = gfx_decode_image_dispatch(name, o->unk60, 1, 0);
    } else {
        sprintf(name, D_002385C0, o->scenario, o->room, o->roomVariant);
        o->rdtSize = read_room_file(name, o->unk60);
    }
}

/* Loads the current room's .rdt file and hands its parts to their handlers. Runs when a room finishes loading
   (Room_FinishLoading).

   Step map:
     1  clear the 3 MB (0x300000-byte) room buffer and read the file into it.
     2  turn each of the 32 parts' offsets into the part's address in the buffer.
     3  for each row of D_00218F20 (up to the row marked 999): copy its part to one of two places in the second half of
        the buffer (copy 0 at 1.5 MB in, copy 1 right after copy 0's part), each kept on a 4-byte boundary; a part that
        is missing or empty counts as size 0.
     4  call the row's handler: 0 with copy 0 and its size, 1 with copy 1, 2 with both, 99 with nothing; a handler whose
        copy is empty is not called.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void load_relocate_dispatch_room_sections(void) {
    u8 *copy[2];
    s32 size[2];
    Options *o = &gOptions;
    u32 *e;
    u32 *parts;
    RoomDataRoomPart *p;
    u32 i;
    u8 **copy1;
    s32 *size1;

    /* Step 1: clear the buffer and read the file. */
    memset(gOptions.unk60, 0, 0x300000);
    read_room_rdt();
    /* Step 2: offsets become addresses. */
    for (i = 0, e = (u32 *)gOptions.unk60; i < 32; i++, e += 2) {
        e[0] = (u32)(gOptions.unk60 + e[0]);
    }
    parts = (u32 *)o->unk60;
    p = D_00218F20;
    size1 = &size[1];
    copy1 = &copy[1];
    size[0] = 0;
    /* Copy 0 starts 1.5 MB into the buffer, on a 4-byte boundary. */
    copy[0] = (u8 *)((u32)gOptions.unk60 + 0x180000);
    copy[0] = (u8 *)(((u32)copy[0] + 3) & ~3);
    *size1 = 0;
    /* Step 3: each row of the table copies its part. */
    for (; p->call != 999; p++) {
        if (p->part != 99 && p->slot != 99) {
            e = &parts[p->part * 2];
            if (e[0] != 0 && e[1] != 0) {
                if (p->slot == 1) {
                    *copy1 = copy[0] + size[0];
                    *copy1 = (u8 *)(((u32)*copy1 + 3) & ~3);
                }
                flMemcpy(copy[p->slot], (void *)e[0], e[1]);
                size[p->slot] = e[1];
            } else {
                size[p->slot] = 0;
            }
        }
        /* Step 4: hand the copies to the row's handler. */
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
                if (*size1 != 0) {
                    p->fn(*copy1);
                }
                break;
            case 2:
                if (size[0] != 0 && *size1 != 0) {
                    p->fn(copy[0], *copy1);
                }
                break;
            }
        }
    }
}

/* Loads the scenario's event file (dmSSS.bin) into gOptions.unk6C + 0x10000 (mode 1) or the speech buffer (mode 0:
   gOptions.speech). When there is no such file the buffer's first word is set to 0. Runs when the game's messages load
   their resources (Msg_LoadResources, Msg_LoadShown). Name: worked out from what it does (first given by a fan's label
   list).
   Games: Both games.
   Versions: Japanese. */
void load_scenario_dm_event_file(s32 mode) {
    char name[128];
    Options *o = &gOptions;
    s32 *buf;
    s32 size;

    if (mode != 0) {
        buf = (s32 *)((s32)gOptions.unk6C + 0x10000);
    } else {
        buf = (s32 *)gOptions.speech;
    }
    if (gOptions.useArchives == 0) {
        sprintf(name, D_00238728, D_00238738, o->scenario);
        size = gfx_decode_image_dispatch(name, buf, 1, 0);
    } else {
        sprintf(name, D_00238748, o->scenario);
        size = read_room_file(name, buf);
    }
    if (size <= 0) {
        *buf = 0;
    }
}
