#ifndef NETWK_BROWSER_H
#define NETWK_BROWSER_H
/* NETWK.BIN: the browser's work area (0x6A000 bytes; D_0023C08C points at it) and the nodes it keeps there.
 * Members are named by their offset unless the code that uses them shows what they are. */

/* One of the browser's 0x200 work objects: a free list through next, and a list per layer (BsWorkMove calls task,
 * PageObj_DrawLayer calls trans). Monster Hunter's BSWK, larger here. */
typedef struct NetBsWork {
    u8 active;                              /* 0x00 */
    u8 drawn;                               /* 0x01: trans is called while set */
    u8 unk2[0x14 - 0x2];
    void (*task)(struct NetBsWork *);       /* 0x14 */
    void (*trans)(struct NetBsWork *);      /* 0x18 */
    u8 unk1C[0x20 - 0x1C];
    struct NetBsWork *next;                 /* 0x20 */
    u8 unk24[0x80 - 0x24];
} NetBsWork;

/* A cell of the browser's small heap list (BsMemFree, _inet_mem_get_this_cell). */
typedef struct NetMemCell {
    s32 used;                               /* 0x0 */
    s32 id;                                 /* 0x4 */
    struct NetMemCell *next;                /* 0x8 */
} NetMemCell;

typedef struct NetBrowserWork {
    u8 unk00000[0x4BF5C];
    u8 unk4BF5C[0x1000];                    /* 0x4BF5C */
    u8 unk4CF5C[0x100];                     /* 0x4CF5C: the base address of relative links (BsUrlBaseSet) */
    u8 unk4D05C[0x4DB70 - 0x4D05C];
    NetMemCell cells[0x200];                /* 0x4DB70 */
    u8 unk4F370[0x4F47C - 0x4F370];         /* 0x4F370: a name cache (NameCache_Release) */
    u8 unk4F47C[0x4F588 - 0x4F47C];         /* 0x4F47C: a second name cache, also handed to func_0056E5B0 */
    u8 unk4F588[0x4F694 - 0x4F588];         /* 0x4F588: the page history (bs_route_queue_back, _forward) */
    u8 unk4F694[0x4F7A0 - 0x4F694];         /* 0x4F694: the request queue (bs_request_queue_add) */
    u8 unk4F7A0[0x4F97C - 0x4F7A0];         /* 0x4F7A0 */
    u8 unk4F97C[0x4FF6C - 0x4F97C];         /* 0x4F97C: BsUrlSet's work, then the blocks D_0023C090 and D_0023C094
                                             * point at (0x4F980 and 0x4FF48, func_005749A0) */
    NetBsWork works[0x200];                 /* 0x4FF6C */
    NetBsWork *freeWorks;                   /* 0x5FF6C */
    NetBsWork *layers[0x14];                /* 0x5FF70 */
    s32 unk5FFC0[0x1F4];                    /* 0x5FFC0 */
    u8 unk60790[0x607C0 - 0x60790];
    s32 pageTex[0x80];                      /* 0x607C0: PageTex_Get */
    s8 pageTexCount;                        /* 0x609C0 */
    u8 unk609C1[0x68DD0 - 0x609C1];
    char *unk68DD0;                         /* 0x68DD0: the page to parse */
    u8 unk68DD4[0x68E83 - 0x68DD4];
    u8 unk68E83;                            /* 0x68E83 */
    u8 unk68E84;                            /* 0x68E84 */
    u8 unk68E85;                            /* 0x68E85 */
    u8 unk68E86;                            /* 0x68E86 */
    u8 unk68E87;                            /* 0x68E87 */
    u8 unk68E88[0x69014 - 0x68E88];
    s32 unk69014;                           /* 0x69014 */
    u8 unk69018[0x6A000 - 0x69018];
} NetBrowserWork;
typedef char NetBrowserWork_size_check[(sizeof(NetBrowserWork) == 0x6A000) ? 1 : -1];

extern NetBrowserWork *D_0023C08C;

#endif
