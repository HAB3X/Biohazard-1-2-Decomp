/* NETWK.BIN, File 2: small functions of the work D_0024B4E4 points to. */
#include "netwk_cnfwork.h"

#define NET_CNF_FILE_SIZE 0x1BEC

extern u8 D_0035E270[];      /* the settings file in memory */
void *memcpy(void *, const void *, unsigned int);
void check_sum_set_cn_file(void *);
s32 func_005C7050(u8 *);
void func_005C9870(void);
void func_0058D560(s32);

void func_005C9770(void);
s32 func_005C99F0(void);
void ui_gfx_page_setup(void);
/* Points the work at net_common_w, then clears it, sets it up and runs its page. */
void func_005C97B0(void) {
    D_0024B4E4 = &net_common_w;
    switch (D_0024B4E4->unk108) {
    case 0:
        func_005C9770();
        D_0024B4E4->unk108++;
        break;
    case 1:
        if (func_005C99F0() != 0) {
            D_0024B4E4->unk108++;
        }
        break;
    case 2:
        ui_gfx_page_setup();
        break;
    }
}

/* Switches the work to a new mode, step 0. */
void func_005C9850(u8 mode) {
    D_0024B4E4->mode = mode;
    D_0024B4E4->step = 0;
}

void func_005C99A0(void) {
    if (D_0024B4E4->unk158 != 0) {
        func_005C9870();
    }
    if (!(D_0024B4E4->unkE & 2)) {
        func_0058D560(0);
    }
}

void clr_set_work(void);
void func_005431E0(void);
s32 ObjAttach_FreeUnkept(void);

void func_0058D720(s32);
void func_0058D730(void);
void func_0058D680(void);
void func_005C8890(u8);
s32 func_005C88C0(void);
/* A card step: starts func_005C8890 and follows func_005C88C0's answer; 1 done, -1 failed. */
s32 func_005CA3D0(void) {
    s32 r = 0;
    u8 *step = &D_0024B4E4->step;

    switch (*step) {
    case 0:
        (*step)++;
        func_0058D720(0);
        func_0058D730();
        func_0058D680();
        break;
    case 1:
        (*step)++;
        func_005C8890(D_0024B4E4->unk10);
        break;
    case 2:
        switch (func_005C88C0()) {
        case 0:
            break;
        case 2:
            D_0024B4E4->unk28 = 1;
        case 1:
            D_0024B4E4->step = 3;
            break;
        case -1:
            D_0024B4E4->step = 4;
            break;
        }
        break;
    case 3:
        r = 1;
        break;
    case 4:
        r = -1;
        break;
    }
    return r;
}

extern u32 D_003063E8[];
extern s16 D_0031F866[];
extern u8 D_0031F86D[];
void InetConnectInitialize(void);
s32 InetConnectAll(void);
void Ncm_spr_CON_AN_set(s32);
void Ncm_spr_set_diarog_b(void);
void Ncm_spr_kill_all(void);
void func_0058DC60(void);
s32 func_005CAA60(void);
/* The connection step (File 1's func_005983D0 on this work): connects, then waits for func_005CAA60; 1 done,
   -1 failed. */
s32 func_005CA4E0(void) {
    s32 r = 0;
    s32 state;

    switch (D_0024B4E4->step) {
    case 0:
        InetConnectInitialize();
        Ncm_spr_CON_AN_set(0);
        func_0058DC60();
        Ncm_spr_set_diarog_b();
        D_0024B4E4->unk4 = 0;
        D_0024B4E4->step++;
        break;
    case 1:
        if (D_003063E8[0] & 0x8000) {
            D_0031F866[0] += 2;
        } else {
            D_0031F866[0] = 0;
        }
        state = InetConnectAll();
        D_0024B4E4->unk4 = D_0031F86D[0];
        switch (state) {
        case 2:
            D_0024B4E4->step++;
            break;
        case 4:
            D_0024B4E4->step = 3;
            D_0024B4E4->unk2 = 0;
            break;
        }
        r = 0;
        break;
    case 2:
        Ncm_spr_kill_all();
        r = 1;
        break;
    case 3:
        if (func_005CAA60() != 0) {
            D_0024B4E4->step++;
        }
        break;
    case 4:
        Ncm_spr_kill_all();
        r = -1;
        break;
    }
    return r;
}

extern s32 D_003065DC[];
extern u8 D_0023BD3C, D_0023C0C8;
extern u8 *D_0023C090;
extern char D_0068C4A0[];
extern char f2_D_005FCFE0[];
void *memset(void *, int, unsigned int);
char *strcpy(char *, const char *);
void func_0058D680(void);
void func_005749A0(u8 *);
void func_00560F90(s32);
s32 func_005615F0(void);
void func_00561350(void);

/* A page fetch step: waits 10 frames, asks for f2_D_005FCFE0's page, then follows func_005615F0; returns 1 or 2
   by D_0023C090's byte 0x2E, -1 on failure, and starts over on -100. */
s32 func_005CA6C0(void) {
    s32 r = 0;

    switch (D_0024B4E4->step) {
    case 0:
        D_0024B4E4->step++;
        D_0024B4E4->unk4 = 10;
    case 1:
        if (--D_0024B4E4->unk4 == 0) {
            func_0058D680();
            D_0024B4E4->step++;
        }
        break;
    case 2:
        func_005749A0((u8 *)(D_003065DC[0] + 0x2FF000));
        memset(D_0068C4A0, 0, 0x100);
        strcpy(D_0068C4A0, f2_D_005FCFE0);
        D_0023BD3C = 0;
        D_0023C0C8 = 0;
        func_00560F90(0);
        D_0024B4E4->step++;
        break;
    case 3:
        switch (func_005615F0()) {
        case 0:
            break;
        case 1:
            if (D_0023C090[0x2E] == 0) {
                D_0023BD3C = 0;
                func_00561350();
                r = 2;
            } else {
                D_0023BD3C = 1;
                func_00561350();
                r = 1;
            }
            break;
        case -1:
            D_0023BD3C = 0;
            func_00561350();
            r = -1;
            break;
        case -100:
            D_0023BD3C = 0;
            func_00561350();
            D_0024B4E4->step = 2;
            break;
        }
        break;
    }
    return r;
}

/* Waits unk2 frames, then clears the settings and returns ObjAttach_FreeUnkept's answer. */
s32 func_005CA860(void) {
    s32 r = 0;
    u8 *step = &D_0024B4E4->step;

    switch (*step) {
    case 0:
        (*step)++;
        break;
    case 1:
        if (--D_0024B4E4->unk2 == 0) {
            clr_set_work();
            D_0024B4E4->step++;
            func_005431E0();
        }
        break;
    case 2:
        r = ObjAttach_FreeUnkept();
        break;
    }
    return r;
}

#pragma push
#pragma opt_common_subs off /* match: loads the buffer offsets first, reloads the work for each store */
void McActInit(s32);
/* Resets the work for a card operation: x kept at 0x168, three buffers carved from D_003065DC's. */
void func_005CAC90(s32 x) {
    D_0024B4E4->unkD = 0;
    D_0024B4E4->unk79 = 0;
    D_0024B4E4->unk160 = 0;
    D_0024B4E4->unk161 = 0;
    D_0024B4E4->unk162 = 0;
    D_0024B4E4->unk163 = 0;
    D_0024B4E4->unk164 = 0;
    D_0024B4E4->unk168 = x;
    D_0024B4E4->unk170 = (u8 *)(D_003065DC[0] + 0x2FF000);
    D_0024B4E4->unk174 = (u8 *)(D_003065DC[0] + 0x31F000);
    D_0024B4E4->unk178 = (u8 *)(D_003065DC[0] + 0x33F000);
    McActInit(1);
}
#pragma pop

/* Copies the settings file out to the work's write buffer and sets its checksum. */
void func_005CB820(void) {
    memcpy(D_0024B4E4->unk170, D_0035E270, NET_CNF_FILE_SIZE);
    check_sum_set_cn_file(D_0024B4E4->unk170);
}

/* Takes the settings file from the work's read buffer if func_005C7050 passes it; 1 when it does not. */
s32 func_005CB860(void) {
    if (func_005C7050(D_0024B4E4->unk174) != 0) {
        return 1;
    }
    memcpy(D_0035E270, D_0024B4E4->unk174, NET_CNF_FILE_SIZE);
    return 0;
}
