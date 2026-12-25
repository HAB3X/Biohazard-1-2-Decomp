/* BOTH GAMES | engine > pictures and textures > vram.c */
/* The graphics chip's memory (VRAM, where a picture must sit before the chip can draw it), shared out by three files
   that work as one. Here: up to 6 fixed blocks taken in a stack (each new block goes after the last; freeing one goes
   back to where it started), and the 512 records of the list of textures (pictures painted on models and menus) now in
   VRAM (flPS2PullVramWork takes a record, flPS2PushVramWork gives one back). vr01.c puts a texture into that list and
   finds room for it; vram_slots.c keeps the list in address order and picks textures to throw out when there is no
   room. fltex.c's flPS2GetVramFreeArea uses them.
   Games: Both games.
   Versions: Japanese. */
#include "system.h"

/* flPS2PullVramWork: flPS2 stands for Capcom's PS2 hardware code, Vram for graphics memory.
   Takes the first unused texture record (one whose address is 0) and counts it in gVramNodeCount; 0 when all 512 are in
   use. Runs when a texture is put into VRAM (flPS2AddVramList, flPS2RewriteVramList).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0018B450
TexEntry *flPS2PullVramWork(void) {
    s32 i;

    for (i = 0; i < 512; i++) {
        if (flVramControl[i].addr == 0) {
            gVramNodeCount++;
            return &flVramControl[i];
        }
    }
    return NULL;
}

/* flPS2PushVramWork: flPS2 stands for Capcom's PS2 hardware code, Vram for graphics memory.
   Takes texture record e off the list, joining its neighbours up, marks its texture as no longer in VRAM (flag 4: kept
   in main memory until it is next drawn), clears the record and counts it out of gVramNodeCount. Runs whenever a
   texture leaves VRAM.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0018B4C0
void flPS2PushVramWork(TexEntry *e) {
    TexEntry *prev = e->prev;
    TexEntry *next = e->next;

    /* Take it out of the chain: the one before now leads to the one after; with none before, the one after becomes
       the list's first. */
    if (prev != NULL) {
        prev->next = next;
    } else if (next != NULL) {
        flVramList = next;
    } else {
        flVramList = NULL;
    }
    if (next != NULL) {
        next->prev = prev;
    }
    /* The texture is no longer in VRAM. */
    if (e->tex != NULL) {
        e->tex->vram_on_flag = 0;
        e->tex->flag = 4;
    }
    flMemset(e, 0, sizeof(TexEntry));
    gVramNodeCount--;
}

/* flPS2SearchVramList: flPS2 stands for Capcom's PS2 hardware code, Vram for graphics memory.
   Answers the record holding texture t in VRAM, or 0 (none) when t is not there. Runs when a picture is let go
   (flPS2DeleteVramList).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0018B5A0
TexEntry *flPS2SearchVramList(FlTexture *t) {
    TexEntry *e;

    for (e = flVramList; e != NULL; e = e->next) {
        if (e->tex == t) {
            return e;
        }
    }
    return NULL;
}

/* flPS2DeleteVramList: flPS2 stands for Capcom's PS2 hardware code, Vram for graphics memory.
   Takes texture t out of VRAM, when it is there. Always answers 1. Runs when a picture's colour table is let go
   (flReleasePaletteHandle).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0018B870
s32 flPS2DeleteVramList(FlTexture *t) {
    TexEntry *e = flPS2SearchVramList(t);

    if (e != NULL) {
        flPS2PushVramWork(e);
    }
    return 1;
}

/* flPS2DeleteAllVramList: flPS2 stands for Capcom's PS2 hardware code, Vram for graphics memory.
   Throws every texture out of VRAM, record by record, until the list is empty. Always answers 1. Runs before a fixed
   block is taken or freed, and for movie.c (Vram_DeleteAllTextures).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0018B820
s32 flPS2DeleteAllVramList(void) {
    while (flVramList != NULL) {
        flPS2PushVramWork(flVramList);
    }
    return 1;
}

/* Takes the next fixed block of VRAM of size bytes and answers its address, or 0 when all 6 are taken. The size is
   counted in the chip's 256-byte units and rounded up to whole pages of 32 units (8 KB). Every texture is thrown out
   of VRAM first, as the block takes their room (they are sent again when next drawn). Runs when the screen is set up
   (Gs_SetupDisplay), for the font's picture, when a movie starts and when File 2's COLLECTION pictures open.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese. */
u32 Vram_AllocBlock(u32 size) {
    s32 i;
    u32 blocks;
    VramBlock *b;

    if (gVramBlockCount >= 6) {
        return 0;
    }
    flPS2DeleteAllVramList();
    /* The size in 256-byte units, rounded up to 32 (one 8 KB page). */
    blocks = (((size + 0xFF) >> 8) + 0x1F) & ~0x1F;
    /* Use the first free record of the six. */
    for (b = gVramBlocks, i = 0; i < 6; b++, i++) {
        if (b->used == 0) {
            break;
        }
    }
    b->used = 1;
    b->addr = flPs2State.vramNext;
    b->size = blocks;
    gVramBlockCount++;
    flPs2State.vramNext += blocks;
    return b->addr;
}

/* release_vram_block: vram stands for graphics memory.
   Frees the fixed block at addr. Blocks are a stack, so the next block taken starts at addr again; every texture is
   thrown out first. Runs when a movie ends (Movie_FreeGsMemory) and when File 2's COLLECTION pictures close.
   Name: worked out from what it does.

   @bug: the search looks through 512 entries of the 6-entry table, and only stopping at entry 6 counts as "not found",
   so an address with no match clears memory past the table. It also compares only the address's low 2 bytes, read as
   a signed number, so an address of 0x8000 or more never matches.

   Games: Both games.
   Versions: Japanese. */
void release_vram_block(u32 addr) {
    s32 i;
    VramBlock *b;

    for (b = gVramBlocks, i = 0; i < 512; b++, i++) {
        if (*(s16 *)&b->addr == (u16)addr) {
            break;
        }
    }
    if (i != 6) {
        flPS2DeleteAllVramList();
        flMemset(b, 0, sizeof(VramBlock));
        gVramBlockCount--;
        flPs2State.vramNext = (u16)addr;
    }
}
