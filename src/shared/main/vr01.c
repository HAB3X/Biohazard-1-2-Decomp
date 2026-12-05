/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/fl/vr01.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */

#include "mh1/g_alias.h"
#include "mh1/types.h"

typedef struct VRC {            /* 0x1C bytes */
    struct VRC *prev;           /* 0x00 */
    struct VRC *next;           /* 0x04 */
    struct TEXH *owner;         /* 0x08 */
    int x0C, x10;               /* 0x0C copied from owner +4, +0 */
    s16 page;                   /* 0x14 first VRAM page */
    s16 len;                    /* 0x16 pages */
    s16 align;                  /* 0x18 */
    u8 _pad1A[2];
} VRC;

typedef struct TEXH {
    int x0, x4;
    u8 _pad08[8];
    s16 len;                    /* 0x10 pages */
    s16 align;                  /* 0x12 */
    s16 page;                   /* 0x14 */
    u8 _pad16[0x35 - 0x16];
    s8 resident;                /* 0x35 */
} TEXH;

typedef struct VRAMENT { s16 used; s16 page; int pages; } VRAMENT;

typedef struct FLST { u8 _pad00[0x48]; int vram_top; } FLST;

extern FLST flPs2State;
extern VRAMENT flVramStatic[3];
extern int flVramStaticNum;
extern int flCTH;
extern VRC flVramControl[0x200];
extern int flVramNum;
extern VRC *flVramList;

void flMemset(void *, int, int);
VRC *flPS2PullVramWork();
VRC *flPS2SearchVramList(TEXH *);
int flPS2AddVramList(VRC *, TEXH *);
VRC *flPS2SearchVramSpace(u32, int);

void flPS2VramInit(void);

VRC *flPS2PullVramWork();

void flPS2PushVramWork(VRC *w);

void flPS2ChainVramWork(VRC *after, VRC *w);

VRC *flPS2SearchVramList(TEXH *owner);


// src: MH1 0x0018B5F0
int flPS2AddVramList(VRC *after, TEXH *t) {
    VRC *w;
    s16 page;

    if (after == 0) {
        if ((w = flPS2PullVramWork(flVramControl, 0x200)) == 0) {
            return 0;
        }
        flPS2ChainVramWork(after, w);
        page = flPs2State.vram_top;
    } else {
        int a;

        if ((w = flPS2PullVramWork(flVramControl, 0x200)) == 0) {
            return 0;
        }
        flPS2ChainVramWork(after, w);
        a = t->align - 1;
        page = ~a & (a + (after->page + after->len));
    }
    t->page = page;
    t->resident = 1;
    w->owner = t;
    w->x0C = t->x4;
    w->x10 = t->x0;
    w->page = page;
    w->len = t->len;
    w->align = t->align;
    return 1;
}


// src: MH1 0x0018B6F0
int flPS2RewriteVramList(VRC *at, TEXH *t) {
    if (at == 0) {
        if ((at = flPS2PullVramWork(flVramControl, 0x200)) == 0) {
            return 0;
        }
        flPS2ChainVramWork(0, at);
        at->page = flPs2State.vram_top;
    } else {
        if (at->next != 0) {
            while (at->next->page - at->page < t->len) {
                flPS2PushVramWork(at->next);
                if (at->next == 0) {
                    break;
                }
            }
        }
    }
    if (at->owner != 0) {
        at->owner->resident = 0;
        *(int *)at->owner = 4;
    }
    t->page = at->page;
    t->resident = 1;
    at->owner = t;
    at->x0C = t->x4;
    at->x10 = t->x0;
    at->len = t->len;
    at->align = t->align;
    return 1;
}

int flPS2DeleteAllVramList(void);

int flPS2DeleteVramList(TEXH *owner);

extern TEXH flTexture[];
extern TEXH flPalette[];

int flPS2GetVramFreeArea(u32 *list, int n);


// src: MH1 0x0018BA00
VRC *flPS2SearchVramSpace(u32 len, int align) {
    /* match: goto-shaped loop, kept as matched; no natural loop form has been shown to match. */
    VRC *p = flVramList;
    VRC *next;
    u32 aligned;
    int end;
    int mask;

    if (p == 0) {
        return 0;
    }
    if (p->page != flPs2State.vram_top) {
        if (!((u32)(p->page - flPs2State.vram_top) < len)) {
            return 0;
        }
    }
    goto pre;
loop:
    end = p->page;
    end += p->len;
    next = p->next;
    aligned = mask & (end + align);
    if (next == 0) {
        if (end >= 0x4000) {
            return (VRC *)-1;
        }
        p = (aligned + len >= 0x4000) ? (VRC *)-1 : p;
        return p;
    }
    if (aligned < next->page) {
        if (!((u32)(next->page - aligned) < len)) {
            return p;
        }
    }
    p = next;
    goto loop;
pre:
    align--;
    mask = ~align;
    goto loop;
}

int flPS2SearchVramChange(TEXH *t, u32 *list, int n);
