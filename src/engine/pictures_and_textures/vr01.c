/* BOTH GAMES | engine > pictures and textures > vr01.c */
/* Capcom's list of the textures (pictures) held in the graphics chip's memory (VRAM): putting a texture into the list
   and finding room for one (flPS2AddVramList, flPS2RewriteVramList, flPS2SearchVramSpace). VRAM is counted in 256-byte
   units, 0x4000 of them (4 MB); textures go after the fixed blocks, from flPs2State.vramNext. The records and the fixed
   blocks are in vram.c, the choice of what to throw out in vram_slots.c.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/main/fl/vr01.c.

   Games: Both games.
   Versions: Japanese. */
#include "system.h"

/* vram.c's definition takes no arguments.
   match: the calls below pass the record table and its size (0x200) anyway, as the original does; without the two
   arguments the compiled calls are shorter and the function no longer matches. */
TexEntry *flPS2PullVramWork();
void flPS2PushVramWork(TexEntry *w);
void flPS2ChainVramWork(TexEntry *after, TexEntry *w);

/* flPS2AddVramList: flPS2 stands for Capcom's PS2 hardware code, Vram for graphics memory.
   Puts texture t into VRAM's list just after record after (or first, at the start of the texture room, when after is
   0), at the first address after it that is a whole multiple of t's alignment (both counted in 256-byte units). Notes
   the texture as in VRAM at that address. Answers 1, or 0 when no record is free. Runs when a texture is loaded into
   VRAM (flPS2GetVramFreeArea, flPS2ReloadTexture); the player then sees it drawn.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0018B5F0
s32 flPS2AddVramList(TexEntry *after, FlTexture *t) {
    TexEntry *w;
    s16 addr;

    if (after == NULL) {
        if ((w = flPS2PullVramWork(flVramControl, 0x200)) == NULL) {
            return 0;
        }
        flPS2ChainVramWork(after, w);
        addr = flPs2State.vramNext;
    } else {
        s32 a;

        if ((w = flPS2PullVramWork(flVramControl, 0x200)) == NULL) {
            return 0;
        }
        flPS2ChainVramWork(after, w);
        a = t->block_align - 1;
        /* Just after the record before, rounded up to the texture's lining-up. */
        addr = ~a & (a + (after->addr + after->size));
    }
    /* The texture's VRAM address and "in VRAM" mark; the record keeps the texture, its kind and owner marks, its
       place, size and alignment. */
    t->tbp = addr;
    t->vram_on_flag = 1;
    w->tex = t;
    w->flags = t->desc;
    w->owner = t->flag;
    w->addr = addr;
    w->size = t->block_size;
    w->align = t->block_align;
    return 1;
}

/* Puts texture t in record at's place in VRAM. The texture record at held before is thrown out, and so are the
   records after it, one by one, until t fits before the next one. With no record given, it takes a new one at the
   start of the texture room. Answers 1, or 0 when no record is free. Runs when a texture is loaded again over others
   (flPS2ReloadTexture).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0018B6F0
s32 flPS2RewriteVramList(TexEntry *at, FlTexture *t) {
    if (at == NULL) {
        if ((at = flPS2PullVramWork(flVramControl, 0x200)) == NULL) {
            return 0;
        }
        flPS2ChainVramWork(NULL, at);
        at->addr = flPs2State.vramNext;
    } else {
        if (at->next != NULL) {
            /* Throw out the following textures until t fits before the next one. */
            while (at->next->addr - at->addr < t->block_size) {
                flPS2PushVramWork(at->next);
                if (at->next == NULL) {
                    break;
                }
            }
        }
    }
    /* The texture that was here is no longer in VRAM (flag 4: it must be sent again before it is drawn). */
    if (at->tex != NULL) {
        at->tex->vram_on_flag = 0;
        at->tex->flag = 4;
    }
    t->tbp = at->addr;
    t->vram_on_flag = 1;
    at->tex = t;
    at->flags = t->desc;
    at->owner = t->flag;
    at->size = t->block_size;
    at->align = t->block_align;
    return 1;
}

/* flPS2SearchVramSpace: flPS2 stands for Capcom's PS2 hardware code, Vram for graphics memory.
   Looks along VRAM's list for a gap of len 256-byte units, lined up on align. Answers the record the gap follows; 0
   when the list is empty or the gap is before its first record (at the start of the texture room); -1 when there is
   no such gap before VRAM's end (0x4000). Runs when a texture needs room before it can be drawn
   (flPS2GetVramFreeArea, flPS2ReloadTexture).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0018BA00
TexEntry *flPS2SearchVramSpace(u32 len, s32 align) {
    TexEntry *p = flVramList;
    TexEntry *next;
    u32 aligned;
    s32 end;

    if (p == NULL) {
        return NULL;
    }
    /* A gap before the first record, at the start of the texture room. */
    if (p->addr != flPs2State.vramNext) {
        if (!((u32)(p->addr - flPs2State.vramNext) < len)) {
            return NULL;
        }
    }
    for (;;) {
        end = p->addr + p->size;
        next = p->next;
        aligned = ~(align - 1) & (end + (align - 1));
        /* The last record: room before VRAM's end? */
        if (next == NULL) {
            if (end >= 0x4000) {
                return (TexEntry *)-1;
            }
            if (aligned + len >= 0x4000) {
                return (TexEntry *)-1;
            }
            return p;
        }
        /* A gap between this record and the next. */
        if (aligned < next->addr) {
            if (!((u32)(next->addr - aligned) < len)) {
                return p;
            }
        }
        p = next;
    }
}
