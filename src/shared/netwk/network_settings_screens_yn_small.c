/* NETWK.BIN: short functions of the network settings screens. */
#include "common.h"
#include "mh1/types.h"
#include "netwk_yn.h"

int func_005C71F0();
int func_005C8890();
int func_001B5F80();
int func_001B5F00();

void func_005C8F60(void) {
    func_005C8890(0);
    func_005C71F0(D_0023C224->unk1180);
}

void func_005D0EA0(void);

void func_005CA8E0(s8 v) {
    D_0023C224->unk21 = D_0023C224->unk20;
    D_0023C224->unk20 = v;
    D_0023C224->unk1F = 0;
    D_0023C224->unk4E = 1;
    func_005D0EA0();
}

void func_001B5F40(s32 a, s32 b);

void func_005CCD00(s16 a, s16 b) {
    func_001B5F40(a, b);
}

void func_005CCD20(void) {
    func_001B5F80();
}

void func_005CCD30(void) {
    func_001B5F00();
}

s32 func_005CCD40(void) {
    return 1;
}

void func_005CCDE0(void) {
    strlen();
}

void func_005CCF20(u16 *value) {
    D_0023C224->numTarget = value;
    D_0023C224->numBackup = *value;
    D_0023C224->numStep = 1;
    D_0023C224->numDigitPos = 0;
}

typedef struct { u8 unk00[0x18]; s32 unk18; } ObUnk18;

void func_005CCF50(ObUnk18 *p) {
    D_0023C224->unk30 = p->unk18;
}

void func_005CD370(void) {
}

int delete_mc2_socket();

/* The same code as cnLBS_Answer_LoginWarningMessage, other symbols. */
s32 my_close(void) {
    delete_mc2_socket();
    return 0;
}

int sceNetcnfifDeleteCallbackThread();

/* The same code as cnLBS_Answer_LoginWarningMessage, other symbols. */
s32 func_005CDEE0(void) {
    sceNetcnfifDeleteCallbackThread();
    return 0;
}

typedef struct {
    s16 x, y, w, h;
    u32 color;
    s16 u0, v0, u1, v1;
} Sprite2D;
typedef struct {
    s8 state;
    s8 sub;
    s8 step;
    s8 unk3;
    s8 unk4;
    u8 unk5;
    s8 unk6;
    u8 unk7;
    s16 unk8;
    s16 unkA;
    u8 unkC;
    u8 unkD[3];
    s32 tex[16];
    u16 held;
    u16 pressed;
    u16 repeat;
    u16 heldStick;
    u16 pressedStick;
    u16 any;
    s32 skip;
    s32 unk60;
    s32 unk64;
    s32 unk68;
    s32 unk6C;
    s32 unk70;
    u8 visible[13];
    u8 unk81[3];
    s32 itemTex[13];
    u8 unkB8[0xC];
    Sprite2D items[10];
    u8 unk18C[0x204 - 0x18C];
    s16 sel;
    s16 blink;
    u8 unk208[4];
    s32 unk20C;
    s32 demo;
    u8 unk214[0x224 - 0x214];
} TitleWork;
void sce_sync(TitleWork *w);

/* The same code as func_00542550, other symbols. */
void sceNetcnfifSync(TitleWork *w) {
    sce_sync(w);
}
