/* Controllers. */
#include "common.h"
#include "libpad2.h"
#include "pad.h"

extern u8 D_00292B80[];         /* socket buffer */
extern s32 D_00239F08;          /* which controllers to open: -1 port 1 only, 0 every port of a multitap... */
extern u64 D_00239F10;
extern s32 D_0023BAD8;          /* slots per port */
extern u8 D_0023BADC;
extern u8 D_0023BAE0;

void flpad_ram_clear(void *dst, s32 size);
s32 func_001A51A0(void);
void func_001A53B0(s32 i, s16 a, s16 b, s16 c);

// src: MH1 0x00195700
s32 PADDeviceInit(void) {
    if (sceDbcInit() != 1) {
        return 0;
    }
    return scePad2Init(0) == 1;
}

void ps2PADWorkClear(void) {
    flpad_ram_clear(D_00292D80, sizeof(D_00292D80));
    flpad_ram_clear(D_00292D40, sizeof(D_00292D40));
    flpad_ram_clear(D_00292D20, sizeof(D_00292D20));
    flpad_ram_clear(&D_00292D00, sizeof(D_00292D00));
}

// src: MH1 0x00195750
void PADPortOpen(s32 port, s32 slot, PadPort *pp) {
    scePad2SocketParam param;
    u8 socket;

    param.number = 0;
    param.port = port;
    param.slot = slot;
    param.flag = 2;
    socket = scePad2CreateSocket(&param, pp->buffer);
    pp->socket = socket;
    if (socket >= 0) {
        pp->state = 1;
        pp->tries = 0;
        pp->port = port;
        pp->slot = slot;
    }
}

/* likely: tarPADInit (high; PADDeviceInit, ps2PADWorkClear, PADPortOpen: the first call of flPADInitialize as in mh1-xbox) */
#ifdef NON_MATCHING /* the original copies the neutral state through a stack temporary */
s32 func_001A51A0(void) {
    PadData neutral;
    u64 tmp;
    s32 i;

    if (PADDeviceInit() == 0) {
        return 0;
    }
    ps2PADWorkClear();
    D_00292D00.status = 0xFF;
    D_00292D00.buttons = 0xFFFF;
    neutral = D_00292D00;
    D_00292D20[0] = neutral;
    ps2slot[0].state = 0;
    ps2slot[0].tries = 0;
    ps2slot[0].port = 0;
    ps2slot[0].slot = 0;
    ps2slot[0].vibrate = 0;
    ps2slot[0].buffer = D_00292B80;
    if (D_00239F08 == -1) {
        PADPortOpen(0, 0, &ps2slot[0]);
    } else if (D_00239F08 == 0) {
        for (i = 0; i < D_0023BAD8; i++) {
            PADPortOpen(D_00239F08, i, &ps2slot[i]);
        }
        if (i <= 0) {
            PADPortOpen(1, 0, &ps2slot[i]);
        }
    } else {
        PADPortOpen(0, 0, &ps2slot[0]);
        for (i = 0; i < D_0023BAD8; i++) {
            PADPortOpen(D_00239F08, i, &ps2slot[i + 1]);
        }
    }
    tmp = D_00239F10;
    *(u64 *)D_0023BAE8 = tmp;
    D_00292D80[0].port = ps2slot[0].port;
    D_00292D80[0].slot = ps2slot[0].slot;
    D_0023BADC = 0;
    D_0023BAE0 = 0;
    return 1;
}
#endif

/* likely: flPADConfigSetACRtoXX (high; automodellista exact code match) */
void func_001A53B0(s32 i, s16 a, s16 b, s16 c) {
    D_0023BAE8[i].x = a;
    D_0023BAE8[i].y = b;
    D_0023BAE8[i].z = c;
}

/* Input setup: controllers, then the button-mapping table. */
extern Input D_002922C0[1];
typedef struct {
    s16 a, b, c, d;
} PadCfg;
extern PadCfg D_00223780[]; /* default analog setting */
extern PadCfg D_0023BAB0[1];

void func_001A0EA0(void);
void func_001A0EB0(PadCfg *cfg, s32 i);

/* likely: flPADInitialize (high; same steps as mh1-xbox flPADInitialize: tarPADInit, clear, two pointers, default config) */
s32 func_001A0E40(void) {
    s32 ok = func_001A51A0();

    func_001A0EA0();
    D_0023BAB8 = D_002922C0;
    D_0023BABC = D_002922C0;
    func_001A0EB0(D_00223780, 0);
    return ok;
}

/* likely: flPADWorkClear (high; the second call of flPADInitialize, clears the pad view) */
void func_001A0EA0(void) {
    flpad_ram_clear(D_002922C0, sizeof(D_002922C0));
}

/* likely: flPADConfigSet (high; the last call of flPADInitialize: copies a config and applies it) */
void func_001A0EB0(PadCfg *cfg, s32 i) {
    D_0023BAB0[i] = *cfg;
    func_001A53B0(i, D_0023BAB0[i].a, D_0023BAB0[i].b, D_0023BAB0[i].c);
}

/* Pad n is connected (type 0x8000: none). */
s32 func_001A12B0(s32 n);
/* likely: flPADValid (medium; automodellista near match; reports whether pad n is connected) */
#ifdef NON_MATCHING /* the pad base is loaded before the multiply */
s32 func_001A12B0(s32 n) {
    s32 r;

    if (D_0023BAB8[n].status == 0) {
        return 0;
    }
    r = 0;
    if (D_0023BAB8[n].type != 0) {
        r = 1;
        if (D_0023BAB8[n].type == 0x8000) {
            r = 0;
        }
    }
    return r;
}
#endif
