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
#ifdef VERSION_F2_PAL
char *localize_file_name(char *name);   /* adds the language to a file name */
#define LOCALIZED(name) localize_file_name(name)
#else
#define LOCALIZED(name) (name)
#endif
#ifdef VERSION_F1_PAL
extern char *gLanguageBinSuffixes[];   /* (scenario.c) */
#endif
char D_00238728[] = "%s/dm%03d.bin";
char D_00238738[] = "data/edit/eve";
char D_00238748[] = "dm%03d.bin";

/* Reads the current room's .rdt file (the room's data: its parts, see load_relocate_dispatch_room_sections) into the
   room memory area (gOptions.unk60) and keeps its size in gOptions.rdtSize. It reads a loose file under data/rdt in
   development, else the copy in the archive. load_relocate_dispatch_room_sections runs it when a room loads.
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

#ifdef VERSION_F2_PAL
#define COPY1 copy[1]
#else
#define COPY1 (*copy1)
#endif

/* Loads the current room's .rdt file and hands each of its parts (the room's sound banks, lights, fog and more) to the
   game program function that takes it in. Room_FinishLoading runs it each time a room loads; you then see and hear the
   room.

   Step map:
     1  clear the 3 MB (0x300000-byte) room memory area and read the file into it.
     2  the file starts with a list of its 32 parts, each given by where it starts in the file; turn each into where it
        sits in memory.
     3  for each row of the room part table D_00218F20 (up to the row marked 999; each row names a part and the
        function that takes it in): copy its part to one of two places in the second half of the area (copy 0 at
        1.5 MB in, copy 1 right after copy 0's part), each starting at a place divisible by 4, as the processor needs;
        a part that is missing or empty counts as size 0.
     4  call the row's function: call code 0 gives it copy 0 and its size, 1 copy 1, 2 both, 99 nothing; a function
        whose copy is empty is not called.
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
#ifndef VERSION_F2_PAL
    u8 **copy1;
#endif
    s32 *size1;

    /* Step 1: clear the buffer and read the file. */
    memset(gOptions.unk60, 0, 0x300000);
    read_room_rdt();
    /* Step 2: where each part starts in the file becomes where it sits in memory. */
    for (i = 0, e = (u32 *)gOptions.unk60; i < 32; i++, e += 2) {
        e[0] = (u32)(gOptions.unk60 + e[0]);
    }
    parts = (u32 *)o->unk60;
    p = D_00218F20;
    size1 = &size[1];
#ifndef VERSION_F2_PAL
    copy1 = &copy[1];
#endif
    size[0] = 0;
    /* Copy 0 starts 1.5 MB into the area, at a place divisible by 4. */
    copy[0] = (u8 *)((u32)gOptions.unk60 + 0x180000);
    copy[0] = (u8 *)(((u32)copy[0] + 3) & ~3);
    *size1 = 0;
    /* Step 3: each row of the table copies its part. */
    for (; p->call != 999; p++) {
        if (p->part != 99 && p->slot != 99) {
            e = &parts[p->part * 2];
            if (e[0] != 0 && e[1] != 0) {
                if (p->slot == 1) {
                    COPY1 = copy[0] + size[0];
                    COPY1 = (u8 *)(((u32)COPY1 + 3) & ~3);
                }
                flMemcpy(copy[p->slot], (void *)e[0], e[1]);
                size[p->slot] = e[1];
            } else {
                size[p->slot] = 0;
            }
        }
        /* Step 4: hand the copies to the row's function. */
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
                    p->fn(COPY1);
                }
                break;
            case 2:
                if (size[0] != 0 && *size1 != 0) {
                    p->fn(copy[0], COPY1);
                }
                break;
            }
        }
    }
}

/* Loads the scenario's event file ("dm<scenario>.bin", from data/edit/eve in development) into one of two memory areas:
   mode 1 64 KB (0x10000 bytes) into the messages' work area (gOptions.unk6C), mode 0 into the speech area
   (gOptions.speech). With no file it marks the area empty (first word 0). Msg_LoadResources and Msg_LoadShown run it
   when a message or scene loads. What the file holds is not known yet.
   Name: worked out from what it does (first given by a fan's label list).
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
#ifdef VERSION_F1_PAL
        sprintf(name, D_00238728, o->scenario, gLanguageBinSuffixes[o->language]);
#else
        sprintf(name, D_00238728, D_00238738, o->scenario);
#endif
        size = gfx_decode_image_dispatch(LOCALIZED(name), buf, 1, 0);
    } else {
#ifdef VERSION_F1_PAL
        sprintf(name, D_00238748, o->scenario, gLanguageBinSuffixes[o->language]);
#else
        sprintf(name, D_00238748, o->scenario);
#endif
        size = read_room_file(LOCALIZED(name), buf);
    }
    if (size <= 0) {
        *buf = 0;
    }
}
