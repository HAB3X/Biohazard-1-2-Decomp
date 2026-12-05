/* NETWK.BIN: short functions at the end of the overlay (File 1 only). */
#include "common.h"
#include "mh1/types.h"
#include "netwk_front.h"
#include "netwk_browser.h"

extern s8 D_0062E230[];
extern s8 D_0062E240[];
extern u8 D_0062E65B[];
int func_001AD470();
int func_001B39B0();
int free_channel_slots_4200_and_flush();

void func_005D2E90(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == 0xC) {
        if (res.val == 0 || res.val == -1) {
            D_0062E65B[0] = 0;
            D_0062E240[0]++;
        }
    }
}

void func_005D3170(void) {
    if ((D_0062E230[0] != 6) && (D_0062E65B[0] == 0xB)) {
        D_0062E65B[0] = 0;
        D_0062E240[0] += 1;
    }
}

void func_005D31C0(void) {
    if ((D_0062E230[0] != 6) && (D_0062E65B[0] == 0xD)) {
        D_0062E65B[0] = 0;
        D_0062E240[0] += 1;
    }
}

extern u16 D_0062E682[], D_0062E684[];
void cnetGet_Room_LastRecvNumber(u16 *);
void cnLBS_Get_MatchEntryJoinUser(u16, u16 *, u16 *);

void func_005D3380(NetResult res) {
    if (res.val == 0) {
        cnetGet_Room_LastRecvNumber((u16 *)((u8 *)&res + 6));
        cnLBS_Get_MatchEntryJoinUser(res.unk6, D_0062E682, D_0062E684);
    } else {
        D_0062E682[0] = 0;
        D_0062E684[0] = 0;
    }
}

void func_005D3700(void) {
    func_001AD470();
    free_channel_slots_4200_and_flush(0x1B);
    func_001B39B0(7);
}

void func_001AE430(s32 a, s32 b);
void func_001AE290(void);
void func_0019CD60(s32 n, s32 *handles);
typedef struct {
    s16 x, y, w, h;
    u32 color;
    s16 u0, v0, u1, v1;
} Sprite2D;
s32 func_001AAB10(Sprite2D *s);
void flSetRenderState(s32 cmd, u32 arg);

typedef struct { u8 pad0[0xBE]; s16 unkBE; u8 unkC0; } ObRowView;

void func_005D4060(u8 *w) {
    s32 i;

    w[0x738] = 0;
    w[0x780] = 0;
    *(s16 *)(w + 0x736) = 0;
    *(s16 *)(w + 0x77E) = 0;
    for (i = 0; i < 8; i++) {
        ((ObRowView *)(w + i * 0x48))->unkC0 = 0;
        ((ObRowView *)(w + i * 0x48))->unkBE = 0;
    }
}

extern u8 *D_003065FC[];
void *memset(void *, int, unsigned int);
void func_001D5400(void *);

void func_005D4A10(s32 v) {
    u8 *w = D_003065FC[0];

    memset(w, 0, 0x218);
    *(s32 *)(w + 0x214) = v;
    if (*(s32 *)(w + 0x214) == 0) {
        func_001D5400(w + 0x1D4);
    }
}

/* The same code as func_005415E0, other symbols. */
void func_005D4BD0(s32 tex, Sprite2D *s) {
    if (tex != 0) {
        func_001AE290();
        flSetRenderState(0xD, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x63, 0);
        flSetRenderState(0x6C, 0);
        func_0019CD60(1, &tex);
        flSetRenderState(4, tex);
        func_001AE430(4, 5);
        func_001AAB10(s);
    }
}

void func_005D5B30(u8 v) {
    D_0023C08C->unk68E85 = 4;
    D_0023C08C->unk68E87 = v;
}
