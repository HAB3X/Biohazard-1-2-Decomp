/* BOTH GAMES | engine > files and disc > overlays.c */
/* Code overlays: parts of the program (GAME, NETWK, NETDNAS, NETHTTP and others, the .BIN files in PROG) that the game
   reads from the disc into one of three fixed memory ranges only when it needs them, since all of them would not fit at
   once. load_overlay reads one, applies its patches and starts it; is_overlay_loaded says which are in.

   The overlay numbers (also in task.c): 0 SUBMAIN, 1 DEMO, 2 GAME, 3 NETWK (these at 0x540000), 4 NETDNAS, 5 NETHTTP
   (at 0x6C0000), 6 EDITOR, 7 NETAQ, 8 SINGLE (at 0x820000). File 2 has 6 INSDNAS (at 0x6C0000), no 7, 8 SINGLE and 9
   NETAQ.

   Games: Both games.
   Versions: Japanese. */
#include "cri.h"
#include "sce.h"
#include "ps2mem.h"
#include "ver.h"
#include "fs.h"
#include "options.h"
#include "object.h"
#include "model.h"
#include "engine_files_and_disc_decls.h"

typedef struct {
    u32 magic;          /* 0x00: "MWo3" */
    u32 id;             /* 0x04 */
    u32 load;           /* 0x08: where it runs (the header is part of the image) */
    u32 textSize;       /* 0x0C */
    u32 dataSize;       /* 0x10 */
    u32 bssSize;        /* 0x14 */
    u32 end;            /* 0x18: end of text and data */
    u32 sinitEnd;       /* 0x1C */
    char name[0x20];    /* 0x20 */
} OvlHeader;

void MWo3_Init(void *image, s32 size);   /* Metrowerks runtime: clears bss, runs static initialisers */

#ifdef VERSION_F2
extern const char D_0022A798[];    /* "BIN\\%d.DAT": File 2 names its overlays by number */
#endif
#if defined(VERSION_F1_PAL)
#define OVL_GAME 5
#define CASE_OVL_LOW case 1: case 2: case OVL_GAME
#define CASE_OVL_MID case 6: case 7
#define OVL_MID_IN_GAME 8
#define CASE_OVL_HIGH case 3: case 4: case 9
#define OVL_NETDNAS 6
#define IS_PACKED(ovl) ((ovl) != 6 && (ovl) != 7 && (ovl) != 8)
#elif defined(VERSION_F1_US)
#define OVL_GAME 3
#define CASE_OVL_LOW case 1: case 2: case OVL_GAME
#define CASE_OVL_MID case 4: case 5
#define OVL_MID_IN_GAME 6
#define CASE_OVL_HIGH case 7: case 8: case 9
#define OVL_NETDNAS 6
#define IS_PACKED(ovl) ((ovl) != 4 && (ovl) != 5 && (ovl) != 6)
#elif defined(VERSION_F2_PAL)   /* 10 on: the languages' overlays, in a slot of their own */
#define OVL_GAME 3
#define CASE_OVL_LOW case 2: case OVL_GAME
#define CASE_OVL_MID case 4: case 6
#define OVL_MID_IN_GAME 5
#define CASE_OVL_HIGH case 7: case 8: case 9
#define OVL_NETDNAS 4
#elif defined(VERSION_F2)
#define OVL_GAME 3
#define CASE_OVL_LOW case 1: case 2: case OVL_GAME
#define CASE_OVL_MID case 4: case 6
#define OVL_MID_IN_GAME 5
#define CASE_OVL_HIGH case 7: case 8: case 9
#define OVL_NETDNAS 4
#else
#define OVL_GAME 3
#define CASE_OVL_LOW case 1: case 2: case OVL_GAME
#define CASE_OVL_MID case 4
#define OVL_MID_IN_GAME 5
#define CASE_OVL_HIGH case 6: case 7: case 8
#define OVL_NETDNAS 4
#endif

extern const char *gOverlayPaths[];   /* overlay file names */
extern u32 gOverlayAddrs[];           /* where each is read to */
extern s8 gOverlayLow;              /* overlay at 0x540000, -1 none */
extern s8 gOverlayHigh;              /* overlay at 0x820000 */
extern s8 gOverlayMid;              /* overlay at 0x6C0000 */
#ifdef VERSION_F2_PAL
extern s8 gOverlayLanguage;         /* the language's overlay */
#endif
extern u8 gLastNetOverlay[];     /* the network overlay last loaded (4 to 6), also the one to come back to */


/* Copies an overlay (a program part loaded from the disc only while it is needed, as the game moves between its big
   parts) just read from the disc to the address it runs at and starts it: MWo3_Init clears its working memory (the part
   of it that starts empty) and runs its start-up code. Answers 1 when done, 0 when the file is not an overlay (it must
   start with "MWo") or is empty. load_overlay runs it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 load_mwo_image_and_init(OvlHeader *h) {
    s32 size;
    u32 load;

    if ((h->magic & 0xFFFFFF) != 0x6F574D) {   /* "MWo" */
        return 0;
    }
    load = h->load;
    size = h->end - load;
    if (size <= 0) {
        return 0;
    }
    memcpy(PS2_RAM(load), h, size);
    MWo3_Init(PS2_RAM(load), size);
    return 1;
}

/* Reads a whole file from the disc into buf, waiting until it is open and then until it is read (no other work goes on
   meanwhile). Always answers 1. load_overlay runs it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 read_whole_file_polled(const char *name, void *buf) {
    char path[2048];
    ADXF adxf;

    strcpy(path, name);
    /* Try to open the file until it opens, read all its sectors (2,048 bytes each), wait until the read is done. */
    while ((adxf = ADXF_Open(path, NULL)) == NULL) {
    }
    ADXF_ReadNw(adxf, ADXF_GetFsizeSct(adxf), buf);
    while (ADXF_GetStat(adxf) != 3) {
    }
    ADXF_Close(adxf);
    return 1;
}

/* Loads overlay ovl (the numbers are at the top of this file) into its memory range and notes it there. Runs when the
   game moves between its big parts: start-up, the title, the game itself, the online screens.

   Overlay 0 is SUBMAIN: loading it also notes the three ranges as empty. Loading overlay 2 empties the middle range
   (0x6C0000), since overlay 2 covers it too. NETDNAS (and File 2's INSDNAS) loads only when GAME is not in, since GAME
   also covers their range; NETHTTP loads only with NETWK. An overlay already in is not loaded again.
   Name: worked out from what it does.

   How the games differ: File 1 reads each overlay by its name from gOverlayPaths; File 2 reads "BIN\N.DAT", with N the
   overlay's number. The numbers of the last three differ (see the top of this file).

   Games: Both games.
   Versions: Japanese. */
void load_overlay(u32 ovl) {
    s8 *slot;
    void *buf;
    s32 ok;
#ifdef VERSION_F2
    char path[32];
#endif

    /* Pick the overlay's range, and leave when it cannot or need not be loaded. */
    switch (ovl) {
    case 0:
        gOverlayLow = -1;
        gOverlayHigh = -1;
        gOverlayMid = -1;
        break;
#ifdef VERSION_F2_PAL
    case 1:
        gOptions.ovl82 = 0;
        gOverlayHigh = -1;
#endif
    CASE_OVL_LOW:
        slot = &gOverlayLow;
        if (ovl == gOverlayLow) {
            return;
        }
        if (ovl == 2) {
            gOverlayMid = -1;
        }
        break;
    CASE_OVL_MID:
        /* NETDNAS (File 2 also INSDNAS): only while DEMO, NETWK or nothing is in the lowest range. */
        if (gOverlayLow != OVL_GAME && gOverlayLow != 1 && gOverlayLow != -1) {
            return;
        }
#ifdef VERSION_F2_PAL
        if (gOptions.unkF4 == 0) {
            return;
        }
#endif
        slot = &gOverlayMid;
        break;
    case OVL_MID_IN_GAME:
        /* NETHTTP: only with NETWK. */
        if (gOverlayLow != OVL_GAME) {
            return;
        }
#ifdef VERSION_F2_PAL
        if (gOptions.unkF4 == 0) {
            return;
        }
#endif
        slot = &gOverlayMid;
        break;
    CASE_OVL_HIGH:
        slot = &gOverlayHigh;
        if (ovl == gOverlayHigh) {
            return;
        }
        break;
#ifdef VERSION_F2_PAL
    case 10: case 11: case 12: case 13: case 14:
        slot = &gOverlayLanguage;
        if (ovl == gOverlayLanguage) {
            return;
        }
        break;
#endif
    }
    /* Read the file to its place, start it and patch it; note it in its range when it started. */
    buf = PS2_RAM(gOverlayAddrs[ovl]);
#ifdef VERSION_F2
    sprintf(path, D_0022A798, ovl); /* D_0022A798: File 2's file name pattern "BIN\N.DAT" */
#endif
    if (read_whole_file_polled(VER(gOverlayPaths[ovl], path), buf) != 0) {
        ok = load_mwo_image_and_init(buf);
        /* The update's records number the program parts from 1 (0 is the main program), so overlay ovl is ovl + 1. */
        apply_overlay_patch(ovl + 1);
        if (ovl != 0 && ok == 1) {
            *slot = ovl;
        }
    }
}

/* Answers 1 when overlay id is in the range slot names (0 the one at 0x540000, 1 the one at 0x820000, 2 the network
   overlay last loaded), else 0. The text, save and online code asks it before calling code that lives in an overlay.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 is_overlay_loaded(s32 id, s32 slot) {
    switch (slot) {
    case 0:
        if (gOptions.ovl54 == id) {
            return 1;
        }
        break;
    case 1:
        if (gOptions.ovl82 == id) {
            return 1;
        }
        break;
    case 2:
        if (gLastNetOverlay[0] == id) {
            return 1;
        }
        break;
    }
    return 0;
}

/* Loads overlay 4 (NETDNAS, the online disc check) and notes it as the network overlay to come back to. Runs before the
   disc check, from the title and the network screens.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void load_netdnas_overlay(void) {
    load_overlay(OVL_NETDNAS);
    gLastNetOverlay[0] = OVL_NETDNAS;
}

/* Loads overlay 5 (NETHTTP, the web pages) and notes it as the network overlay to come back to. Runs when the network
   screens open the web pages.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void load_overlay_5_and_record(void) {
    load_overlay(5);
    gLastNetOverlay[0] = 5;
}
