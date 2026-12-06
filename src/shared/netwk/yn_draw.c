/* NETWK.BIN: drawing the network settings screens' sprites, opening their keyboard, and leaving them for the next
 * program. */
#include "common.h"
#include "netwk_yn.h"
#include "netwk_ver.h"

/* One sprite: where it goes and which picture it takes. */
typedef struct YnSprite {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    s16 picture;        /* the index into D_005EB1E0 */
    s16 flip;           /* 1 mirrors it left to right, 2 top to bottom, 3 both */
} YnSprite;

/* One screen part: its sprites and the ones that pulse over them. */
typedef struct YnPart {
    u8 first;
    u8 count;
    u8 pulseFirst;
    u8 pulseCount;
} YnPart;

typedef struct YnRect {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    s32 colour;
    s16 u0;
    s16 v0;
    s16 u1;
    s16 v1;
} YnRect;

extern YnSprite D_005EB380[];
extern s16 D_005EB1E0[];        /* each picture's left, top, width and height in the texture */
extern YnPart D_005EBC90[];
extern s32 flPs2VIF1Control[];        /* the DMA channel's handler record */
extern s32 D_0023BA70;          /* the GS handler's ID */
extern char *D_0023B8E0[2];     /* the next program's arguments */
extern char D_005FE140[];       /* the next program's path */

void flSetRenderState(s32 state, s32 value);
f32 func_00191B60(f32 angle);
void emit_scaled_browser_textured_sprite_packet_with_caller_depth(YnRect *rect, s32 arg);
void func_005CD370(void);
void func_005CD350(s32 z);
void tail_alias_texture_palette_residency_list_admission_candidate();
void func_005CD380(s32 part, s32 x, s32 y);
void func_005CD550(YnSprite *sprite, s32 count, s32 x, s32 y, s32 colour);
void func_005CA990(void);
void func_005CB310(void);
void func_005CC1D0(void);
void forward_network_font_draw_order();
void stop_three_stream_channels_in_status_three_candidate(void);
void func_001A83F0(void);
void flPS2DmaWait(void);
int sceGsSyncPath(s32 mode, u16 timeout);
void func_001BF860(void);
void flPADDestroy(void);
void func_001BBAD0(void);
void func_001A8430(void);
int DIntr(void);
int EIntr(void);
int DisableDmac(s32 channel);
int DisableIntc(s32 cause);
int RemoveDmacHandler(s32 channel, s32 id);
int RemoveIntcHandler(s32 cause, s32 id);
int sceGsSyncVCallback(void *func);
int sceCdInit(s32 mode);
void sceSifExitCmd(void);
void LoadExecPS2(char *path, s32 argc, char **argv);
void *memset();
char *strcpy();
int strlen();
int printf();
void SoftKeyboard_pos_set(f32 x, s16 y);
void func_00553470(s32 type, u8 mode, u16 maxLength, char *text);
extern char D_005FE0E8[];       /* "length:text" */

void func_005CD260(void) {
    flSetRenderState(0x61, 0x01000000);
    flSetRenderState(0x5E, 0x32);
    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, 0);
    flSetRenderState(0x63, BY_GAME(0x10000, 0));
    flSetRenderState(0x6C, 1);
    func_005CD370();
    func_005CD350(-0x30);
#ifndef VERSION_F2
    tail_alias_texture_palette_residency_list_admission_candidate(1, (u8 *)D_0023C224 + 0xC);
    flSetRenderState(4, *(s32 *)((u8 *)D_0023C224 + 0xC));
    func_005CD380(0x20, 0, -0x20);
#endif
    tail_alias_texture_palette_residency_list_admission_candidate(1, (u8 *)D_0023C224 + 8);
    flSetRenderState(4, *(s32 *)((u8 *)D_0023C224 + 8));
    func_005CA990();
    func_005CB310();
    func_005CD350(-0x18);
    func_005CC1D0();
    forward_network_font_draw_order(-0x10);
}

extern f32 D_00239EB0;     /* pi, kept as data in small data */

/* A screen part: its sprites, then the ones that pulse. */
void func_005CD380(s32 part, s32 x, s32 y) {
    YnSprite *sprite;
    u32 frame;
    s32 count;
    f32 level;

    count = D_005EBC90[part].count;
    func_005CD550(&D_005EB380[D_005EBC90[part].first], count, x, y, -1);
    count = D_005EBC90[part].pulseCount;
    if (count != 0) {
        flSetRenderState(0x5E, 0x12);
        sprite = &D_005EB380[D_005EBC90[part].pulseFirst];
        frame = D_0023C224->unk29;
        level = 128.0f + 127.0f * func_00191B60(D_00239EB0 * (f32)frame / 2.0f / 16.0f);
        func_005CD550(sprite, count, x, y, ((u8)(u32)level << 24) | 0xFFFFFF);
        flSetRenderState(0x5E, 0x32);
    }
}

/* Opens the soft keyboard on a copy of text; kind picks its character set. */
void func_005CCF60(s32 kind, char *text) {
    char *copy = (char *)D_0023C224 + 0x58;

    memset(copy, 0, 0x200);
    *(char **)((u8 *)D_0023C224 + 0x54) = text;
    strcpy(copy, text);
    printf(D_005FE0E8, strlen(text), text);
    printf(D_005FE0E8, strlen(copy), copy);
    SoftKeyboard_pos_set(64.0f, 0x12C);
    switch (kind) {
    case 0:
        func_00553470(0, 8, 0xFF, text);
        break;
    case 1:
        func_00553470(0, 9, 0xFF, text);
        break;
    case 2:
        func_00553470(0, 0xA, 0xFF, text);
        break;
    }
}

void func_005CDB50(void) {
    stop_three_stream_channels_in_status_three_candidate();
    func_001A83F0();
    flPS2DmaWait();
    sceGsSyncPath(0, 0);
    func_001BF860();
    flPADDestroy();
    func_001BBAD0();
    DIntr();
    DisableDmac(flPs2VIF1Control[0]);
    RemoveDmacHandler(flPs2VIF1Control[0], flPs2VIF1Control[2]);
    DisableIntc(0);
    RemoveIntcHandler(0, D_0023BA70);
    EIntr();
    func_001A8430();
    sceGsSyncVCallback(0);
    sceCdInit(5);
    sceSifExitCmd();
    LoadExecPS2(D_005FE140, 2, D_0023B8E0);
}
