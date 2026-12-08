/* NETWK.BIN: short functions of the browser and portal pages. */
#include "common.h"
#include "mh1/types.h"
#include "mh1/g_alias.h"
#include "netwk_browser.h"
#include "netwk_ver.h"

int func_005D5960();
extern s8 D_0023BD3C;
extern s8 D_0023C088;
int Disp_Start_PullDown();

void BsRetValOnly(void) {
}

void func_005667D0(void) {
    D_0023C08C->unk68E84 = 1;
}

extern u8 *D_0023C094;

void func_005667F0(void) {
    D_0023C08C->unk68E83 = 0;
    D_0023C08C->unk68E86 = 1;
    D_0023C094[1] = 0;
}

extern u8 *D_0023C090;

void func_00566BC0(void) {
    D_0023C090[0x33] = 0;
    D_0023C08C->unk68E85 = 1;
    D_0023C08C->unk68E86 = 1;
    D_0023C094[1] = 0;
}

void func_00567200(void) {
    func_005D5960();
}

extern u8 *D_0023C050;
void func_0056CB00(s32);

void func_0056CB70(s32);
void To_ReqCancelWait(s32);
void func_0058D440(void);
void To_QuitMain_Init(u8);
void *memcpy(void *, const void *, unsigned int);
extern u8 *D_0023C09C;
extern u8 D_008B59E0[];
extern s8 D_0023C0C4;

void func_005675E0(void) {
    func_0056CB70(2);
    if ((*(u16 *)((u8 *)D_0023C08C + 0x4F8A4) & 0x20) || D_0023C050[BY_GAME(0x65C, 0x660)] == 0x28) {
        switch (D_0023C094[2]) {
        case 1:
            memcpy(D_008B59E0, D_0023C09C, 0x1D0);
            if (D_0023C090[0x2E] == 8) {
                To_ReqCancelWait(0xB);
                return;
            }
            func_0058D440();
            D_0023C0C4 = 1;
            To_QuitMain_Init(0);
            return;
        case 2:
            func_0056CB00(0);
            break;
        }
    }
    if ((*(u16 *)((u8 *)D_0023C08C + 0x4F8A4) & 0x10) || D_0023C050[BY_GAME(0x65C, 0x660)] == 0x29) {
        func_0056CB00(0);
    }
}

void func_005676F0(void) {
    if ((*(u16 *)((u8 *)D_0023C08C + 0x4F8A4) & 0x20) || D_0023C050[BY_GAME(0x65C, 0x660)] == 0x28) {
        func_0056CB00(1);
    }
    if ((*(u16 *)((u8 *)D_0023C08C + 0x4F8A4) & 0x10) || D_0023C050[BY_GAME(0x65C, 0x660)] == 0x29) {
        func_0056CB00(0);
    }
}

void func_00567910(void) {
}

void func_00567B60(void) {
    D_0023BD3C = 0;
}

void func_0056C780(void) {
}

void func_0056C790(void) {
    *(s32 *)(D_0023C094 + 0x20) = 0;
    D_0023C08C->unk69014 = 0;
    D_0023C090[1] = 1;
    D_0023C090[2] = 0;
    D_0023C090[3] = 0;
}

void To_BodyMain_RcvSrc(void) {
    D_0023C090[0x2C] = 0;
    D_0023C090[0x2E] = 1;
    *(s32 *)(D_0023C094 + 0x20) = 0;
    D_0023C08C->unk69014 = 0;
    D_0023C090[1] = 1;
    D_0023C090[2] = 1;
    D_0023C090[3] = 0;
    if (*((u8 *)D_0023C08C + 0x60DC7) == 0) {
        *(s8 *)(D_0023C090 + 0x3A) = -0x10;
    }
    if (D_0023C08C->unk5FFC0[0] == 0) {
        D_0023C090[0x3A] = 0;
        if (*(s8 *)(D_0023C090 + 0x36) != 0) {
            *(u32 *)(D_0023C090 + 0x14) = 0xFF000000;
        }
    }
}

void To_BodyMain_ActDsp(void) {
    D_0023C090[0x2E] = 0xA;
    D_0023C08C->unk68E85 = 1;
    D_0023C090[1] = 1;
    D_0023C090[2] = 5;
}

int BsSetRenderState(s32, u32);

void To_QuitMain_Init(u8 mode) {
    D_0023C090[0x2E] = mode;
    D_0023C090[1] = 2;
    D_0023C090[2] = 0;
    D_0023C094[0] = 2;
    BsSetRenderState(0x14, 0xFF000000);
}

void To_NetErrorDialog(void) {
    D_0023C094[1] = 7;
#ifdef VERSION_F2
    D_0023C090[0] = 0;
    D_0023C090[1] = 1;
    D_0023C090[2] = 5;
    D_0023C090[3] = 0;
#endif
    D_0023C08C->unk68E85 = 0xB;
    D_0023C08C->unk68E86 = 2;
}

void BsParseCancel(void) {
    D_0023C088 = 0;
}

extern char *D_005E2F40[];
extern char *D_005E2E40[];
extern char *D_005E2C30[];
extern char *D_005E2510[];
extern char *D_23B5C0[2];
extern char *D_005E2578[];
#ifdef VERSION_F2
#define D_23B5F0 D_005E1A00   /* File 2: this table is too big for small data */
extern char *D_005E1A00[];
#else
extern char *D_23B5F0[2];
#endif

void *memset(void *, int, unsigned int);
extern u8 *D_0023C098;
extern u8 D_008B5BB0[];

/* match: opt_propagation off makes the work pointer be read back from D_0023C08C for memset and the offsets, as the
   original does; with it on, the argument is passed straight through. */
#pragma push
#pragma opt_propagation off
void func_005749A0(NetBrowserWork *work) {
    D_0023C08C = work;
    memset(D_0023C08C, 0, sizeof(NetBrowserWork));
    D_0023C098 = D_008B5BB0;
    D_0023C090 = (u8 *)D_0023C08C + 0x4F980;
    D_0023C094 = (u8 *)D_0023C08C + 0x4FF48;
    D_0023C09C = (u8 *)D_0023C08C + 0x60BC4;
}
#pragma pop

// src: MH1 0x005B6B90 (the code of BsStrtblGet)
char *func_00574A10(int kind, int idx) {
    switch (kind) {
    case 2:
        return D_005E2510[idx];
    case 3:
        return D_005E2578[idx];
    case 4:
        return D_23B5C0[idx];
    case 5:
        return D_005E2C30[idx];
    case 6:
        return D_005E2E40[idx];
    case 7:
        return D_005E2F40[idx];
    case 8:
        return D_23B5F0[idx];
    }
    return 0;
}

/* Sets up the browser's heap in the first 0x1A000 bytes of its work: one list from the first cell to the last. */
void func_00574AF0(void) {
    memset(D_0023C08C->cells, 0, sizeof(D_0023C08C->cells));
    D_0023C08C->cells[0].used = 0x10;
    D_0023C08C->cells[0].id = (s32)((u8 *)D_0023C08C - 0x10);
    D_0023C08C->cells[0].next = &D_0023C08C->cells[0x1FF];
    D_0023C08C->cells[0x1FF].used = 1;
    D_0023C08C->cells[0x1FF].id = (s32)((u8 *)D_0023C08C + 0x1A000);
    D_0023C08C->cells[0x1FF].next = 0;
    memset(D_0023C08C, 0, 0x1A000);
}

/* The first unused cell of the browser's heap list. */
/* match: static in the same file, so BsMemAlloc keeps its values in temporary registers across the call */
static NetMemCell *find_free_browser_arena_desc(void) {
    s32 i;
    NetBrowserWork *w = D_0023C08C;

    for (i = 0; i < 0x200; i++) {
        if (w->cells[i].used == 0) {
            return &w->cells[i];
        }
    }
    return 0;
}

NetMemCell *_inet_mem_get_this_cell(s32 id) {
    NetMemCell *c = D_0023C08C->cells;
    NetMemCell *end = &D_0023C08C->cells[0x1FF];

    do {
        if (c->id == id) {
            return c;
        }
        c = c->next;
    } while (c != end);
    return 0;
}

/* Takes size bytes (rounded up to 16) from the first gap in the browser's heap; returns the address or 0. */
s32 BsMemAlloc(u32 size) {
    NetMemCell *c;
    NetMemCell *end;
    NetMemCell *next;
    NetMemCell *n;

    if (size == 0) {
        return 0;
    }
    size += 0x10 - (size & 0xF);
    c = D_0023C08C->cells;
    end = &D_0023C08C->cells[0x1FF];
    for (;;) {
        next = c->next;
        if (size <= (u32)(next->id - (c->id + c->used))) {
            n = find_free_browser_arena_desc();
            if (n == 0) {
                return 0;
            }
            n->used = size;
            n->id = c->id + c->used;
            n->next = c->next;
            c->next = n;
            return n->id;
        }
        if (next == end) {
            return 0;
        }
        c = next;
    }
}

/* Unlinks the heap list cell with the given id. */
void BsMemFree(s32 id) {
    NetMemCell *prev = D_0023C08C->cells;
    NetMemCell *c = prev;
    NetMemCell *end = &D_0023C08C->cells[0x1FF];

    while (1) {
        if (c->next == end) {
            break;
        }
        c = prev->next;
        if (c->id == id) {
            c->used = 0;
            c->id = 0;
            prev->next = c->next;
            c->next = 0;
            break;
        }
        prev = c;
    }
}

s32 tagAct_200(void) {
    Disp_Start_PullDown();
    return 0;
}

void func_005897E0(void) {
}

s32 func_0058E1D0(void);
void func_0058D720(s32);
void func_0058D730(void);
extern s32 D_0068C61C[];
void load_overlay_5_and_record(void);
void load_overlay_4_and_record(void);

s32 func_005897F0(s32 mode) {
    s32 done = 0;

    if (func_0058E1D0() == 0) {
        switch (mode) {
        case 0:
            func_0058D720(0);
            func_0058D730();
            D_0068C61C[0] = 0;
            load_overlay_5_and_record();
            break;
        case 1:
            func_0058D720(0);
            func_0058D730();
            D_0068C61C[0] = 0;
            load_overlay_4_and_record();
            break;
        case 2:
            break;
        }
        done = 1;
    }
    return done;
}

extern void (*jtbl_005E1A00[])(void);

/* Runs the current dialog step through its table, indexed by D_0023C094[1]. */
void func_00566020(void) {
    jtbl_005E1A00[D_0023C094[1]]();
}
