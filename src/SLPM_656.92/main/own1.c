/* File 2's own functions (no File 1 twin), first drafted with m2c, matching. Names and types are placeholders until
   someone works out what they do. */
#include "common.h"
#include "pad.h"
#include "cngnet.h"

s32 ADXF_OpenAfs(s32, s32);
s32 Ave_SifCallRpc(s32, s32, s32);
s32 Ave_SifCallRpcSemaSignal();
s32 Ave_SifCallRpcSemaWait();
s32 CnInetNetworkCleanup_online();
s32 CngNet_MSG_ReadFloat32();
s32 CngNet_MSG_ReadU8();
extern s32 D_0021C000[];
extern s32 D_0021C0B0[];
extern s32 D_0021CC40[];
extern void *D_00239F80;
extern void *D_0023BAFC;
extern void *D_0023BB00;
extern s32 D_0024AC1C;
extern s32 D_0024AD34;
extern s32 D_0024AD48;
extern s32 D_0024ADC0;
extern s32 D_00281E10[];
extern s32 D_002F8894[];
extern s32 D_00301D60[];
extern s32 D_00306390[];
extern s32 D_00306590[];
extern s8 D_0030659C[];
extern u8 D_003065A5[];
extern s8 D_003065BB[];
extern s32 D_00306654[];
extern s32 D_00308E30[];
extern s16 D_0030909C[];
extern s32 D_003130D8[];
extern s32 D_003130EC[];
extern s32 D_00313100[];
extern s32 D_00313890[];
extern s32 D_00313894[];
extern s32 D_00313898[];
extern s32 D_003160B0[];
extern s32 D_00318334[];
extern s32 D_00325930[];
extern s32 D_0048A810[];
extern u8 D_004948D0[];
extern s32 D_490C24[];
s32 f2_func_001B2B50(s32);
extern s32 flFMS[];
s32 flPS2ReleaseSystemMemory(s32);
s32 flSetRenderState(s32, s32);
s32 func_00189500(s32 *, s32, s32);
s32 func_0019CD60(s32, s32 *);
s32 func_001A0980();
s32 func_001A8AD0(s32, s32);
s32 func_001A90C0(void *, s32);
s32 func_001AAB10(s32 *);
s32 func_001AC210();
s32 func_001AD470();
s32 func_001ADEA0();
s32 func_001AE290();
s32 func_001AE430(s32, s32);
s32 func_001AFE50(s32 *, s32 *, s32);
s32 func_001AFF60(s32);
s32 func_001B0990();
s32 func_001B0A10();
s32 func_001B0C60(void *);
s32 func_001B1DF0();
s32 func_001B2CC0();
s32 func_001B9410();
s32 func_001B9E90();
s32 func_001BA870();
s32 func_001BFFB0(s32, s32 *);
s32 func_001C69D0();
s32 func_001C6D20(s32);
s32 func_001C7230(s32, s32, s32);
s32 func_001CFC50();
s32 func_001DD9C0(s32, s32, s32);
s32 func_344AD0();
s32 func_34ACC0();
s32 func_34D600(u8);
s32 func_5BE900();
s32 func_5BF7B0(s32, s32);
s32 group_table_free_all();
s32 iSignalSema();
s32 memcpy(s32 *, s32, s32);
s32 memset(s32 *, s32, s32);
s32 plmemRelease(s32 *, s32);
s32 release_list_channels_and_flush();
s32 rescache_lookup_current(s32);
extern s32 sysmemmgr[];
s32 tarPADFixedAnalogSelectSwitch();

void flAllocMemoryS(s32 arg0);
void func_001A0A20(s32 arg0);
void func_001A19F0(void);
void func_001A7960(void);
void func_001A8960(void);
s32 func_001A9770(s32 arg0, s32 arg1);
void func_001AE540(void);
void func_001AEC20(void);
void func_001AEFE0(s8 arg0);
void func_001AFF00(void);
s32 func_001B0CE0(void);
void func_001B1BD0(void);
void func_001B2A80(void);
void func_001B2B20(void);
void func_001B4710(void);
void func_001B5030(s32 arg0);
s32 func_001BB080(void);
void func_001BC1B0(void);
void func_001BC200(void);
void func_001BC740(void);
s32 *func_001C1B20(s32 arg0);
s32 *func_001C1B70(s32 arg0);
void func_001C2920(void);
s32 func_001C6AF0(void *arg0);
void func_001C6C80(s32 arg0);
void func_001C6CB0(s32 arg0);
s32 func_001C6E20(void *arg0);
s32 func_001C6E50(void *arg0);
s32 func_001C6EA0(void *arg0);
s32 func_001C7AB0(s16 sock);
s32 func_001C7FA0(void);
s32 func_001C7FE0(void);
s32 func_001C8130(void);
s32 func_001C8340(void);
s32 func_001C8380(void);
s32 func_001C8420(void);
s32 func_001C8460(void);
s32 func_001C84A0(void);
s32 func_001C8750(void);
s32 func_001CE5C0(void);
void func_001CE810(void);
void func_001CE820(void);
void func_001CF870(void);
s8 func_001CFC40(CNGP2P *s);
void func_001D30B0(void);

void flAllocMemoryS(s32 arg0) {
    func_00189500(flFMS, arg0, 1);
}

/* likely: mflRelease (high; only releases a handle of the block memory, as File 1 func_001A0330) */
void func_001A0A20(s32 arg0) {
    plmemRelease(sysmemmgr, arg0);
}

/* likely: flPADFixedAnalogSelectSwitch (high; only forwards to tarPADFixedAnalogSelectSwitch) */
void func_001A19F0(void) {
    tarPADFixedAnalogSelectSwitch();
}

/* likely: cb_sifRpc (high; a SIF RPC end callback that signals the semaphore; mh1 symbols neighbour) */
void func_001A7960(void) {
    iSignalSema();
}

/* likely: updateSyncCounter (low; reof2 description only) */
void func_001A8960(void) {
    if (D_0024AC1C == 0) {
        D_00281E10[0] = 1;
        return;
    }
    D_0024AC1C -= 1;
}

s32 func_001A9770(s32 arg0, s32 arg1) {
    s32 fid;
    void *part;

    if (arg1 == 0) {
        part = D_0023BAFC;
    } else {
        part = D_0023BB00;
    }
    fid = func_001A90C0(part, arg0);
    if (fid == -1) {
        return 0;
    }
    return ADXF_OpenAfs(*(s32 *)((u8 *)part + 0x20), fid);
}

void func_001AE540(void) {
    memset(D_00306590, 0, 0x100);
    func_001ADEA0();
}

void func_001AEC20(void) {
    if (func_001A8AD0(2, 0) != 0) {
        func_5BF7B0(2, -1);
        group_table_free_all();
    }
    func_001CFC50();
    func_001B0990();
    func_001B1DF0();
    func_001B0A10();
    if (func_001A8AD0(2, 0) != 0) {
        func_5BE900();
    }
    func_001AC210();
    func_001AD470();
    func_344AD0();
    func_001CFC50();
    func_001B9E90();
    func_34ACC0();
    func_001B2CC0();
    func_001BA870();
}

void func_001AEFE0(s8 arg0) {
    func_001A0980();
    D_0030659C[0] = arg0;
}

void func_001AFF00(void) {
    func_001AFE50(D_0021C000, D_003130EC, 0x1F);
    func_001AFE50(&D_0024AD34, D_00313100, 1);
    func_001AFE50(D_0021C0B0, D_003130D8, 0x2D);
}

/* Whether pad 0 is a DualShock 2 (analog with pressure: flags 0x73). */
s32 func_001B0CE0(void) {
    if ((D_0023BAB8->type == 1) && (D_0023BAB8->flags == 0x73)) {
        return 1;
    }
    return 0;
}

void func_001B1BD0(void) {
    s32 i;

    i = 0;
    do {
        func_001B0C60(D_004948D0 + (i * 0x1F48));
        i += 1;
    } while (i < 0xA);
}

void func_001B2A80(void) {
    *(s16 *)0x490C1E = 0;
    *(s16 *)0x490C20 = 0;
    *(s16 *)0x490C22 = 0;
    memset(D_490C24, 0, 4);
    memset(D_0048A810, 0xFF, 0x600);
}

void func_001B2B20(void) {
    f2_func_001B2B50(1);
    f2_func_001B2B50(2);
    f2_func_001B2B50(3);
}

void func_001B4710(void) {
    if (D_0024AD48 != 0) {
        flPS2ReleaseSystemMemory(D_0024AD48);
        D_0024AD48 = 0;
        D_003065BB[0] = 0;
    }
}

void func_001B5030(s32 arg0) {
    *(s32 *)((u8 *)D_00239F80 + 0xA4) = arg0;
}

s32 func_001BB080(void) {
    return D_002F8894[0] == 0x63;
}

void func_001BC1B0(void) {
    if (D_0024ADC0 == 0) {
        D_0024ADC0 = func_001DD9C0(D_00313890[0], D_00313894[0], D_00313898[0]);
        if (D_0024ADC0 != 0) {
            func_001C69D0();
        }
    }
}

void func_001BC200(void) {
    s32 tex;

    tex = rescache_lookup_current(0xA);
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
        func_001AAB10(D_0021CC40);
    }
}

void func_001BC740(void) {
    release_list_channels_and_flush();
}

s32 *func_001C1B20(s32 arg0) {
    if (D_00306654[0] == 0) {
        return NULL;
    }
    func_001BFFB0(D_00306654[0] + (arg0 * 0x108) + 4, D_00308E30);
    return D_00308E30;
}

s32 *func_001C1B70(s32 arg0) {
    if (D_00306654[0] == 0) {
        return NULL;
    }
    func_001BFFB0(D_00306654[0] + (arg0 * 0x108) + 0x18, D_00308E30);
    return D_00308E30;
}

void func_001C2920(void) {
    D_003160B0[0] = 1;
}

s32 func_001C6AF0(void *arg0) {
    return *(s32 *)((u8 *)arg0 + 0xE8);
}

void func_001C6C80(s32 arg0) {
    memcpy(D_00306390, arg0, 0x10);
    func_001B9410();
}

void func_001C6CB0(s32 arg0) {
    memcpy(D_00301D60, arg0, 0x1474);
}

s32 func_001C6E20(void *arg0) {
    return -(func_001C7230(*(s32 *)((u8 *)arg0 + 0xEC), 0x84D0, *(s32 *)((u8 *)arg0 + 0x20)) < 0);
}

s32 func_001C6E50(void *arg0) {
    s32 base;

    base = *(s32 *)((u8 *)arg0 + 0xEC);
    if (func_001C7230(base, 0x10050, *(s32 *)((u8 *)arg0 + 0x20)) < 0) {
        return -1;
    }
    func_001C6D20(base);
    return 0;
}

s32 func_001C6EA0(void *arg0) {
    s32 base;

    base = *(s32 *)((u8 *)arg0 + 0xEC);
    if (func_001C7230(base, 0x3FCC8, *(s32 *)((u8 *)arg0 + 0x20)) < 0) {
        return -1;
    }
    func_001AFF60(base + 0x108);
    return 0;
}

/* likely: Ave_TcpClose (high; AVE RPC 0xB, matching File 1 Ave_TcpClose, same body as the SifRpc wrappers; mh1 symbols exact) */
s32 func_001C7AB0(s16 sock) {
    s32 r;

    Ave_SifCallRpcSemaWait();
    D_0030909C[0] = sock;
    r = (s16) (Ave_SifCallRpc(0xB, 0x22, 0x20));
    Ave_SifCallRpcSemaSignal();
    return r;
}

/* likely: Ave_PppInit (high; AVE RPC 0x21, same body as the SifRpc wrappers; mh1 symbols exact) */
s32 func_001C7FA0(void) {
    s32 r;

    Ave_SifCallRpcSemaWait();
    r = (s16) (Ave_SifCallRpc(0x21, 0x20, 0x20));
    Ave_SifCallRpcSemaSignal();
    return r;
}

/* likely: Ave_PppDisp (high; AVE RPC 0x22, same body as the SifRpc wrappers; mh1 symbols exact) */
s32 func_001C7FE0(void) {
    s32 r;

    Ave_SifCallRpcSemaWait();
    r = (s16) (Ave_SifCallRpc(0x22, 0x20, 0x20));
    Ave_SifCallRpcSemaSignal();
    return r;
}

/* likely: Ave_PppFinish (high; AVE RPC 0x24, same body as the SifRpc wrappers; mh1 symbols exact) */
s32 func_001C8130(void) {
    s32 r;

    Ave_SifCallRpcSemaWait();
    r = (s16) (Ave_SifCallRpc(0x24, 0x20, 0x20));
    Ave_SifCallRpcSemaSignal();
    return r;
}

/* likely: Ave_NdgInit (high; AVE RPC 0x29, same body as the SifRpc wrappers; mh1 symbols exact) */
s32 func_001C8340(void) {
    s32 r;

    Ave_SifCallRpcSemaWait();
    r = (s16) (Ave_SifCallRpc(0x29, 0x20, 0x20));
    Ave_SifCallRpcSemaSignal();
    return r;
}

/* likely: Ave_NdgDisp (high; AVE RPC 0x2A, same body as the SifRpc wrappers; mh1 symbols exact) */
s32 func_001C8380(void) {
    s32 r;

    Ave_SifCallRpcSemaWait();
    r = (s16) (Ave_SifCallRpc(0x2A, 0x20, 0x20));
    Ave_SifCallRpcSemaSignal();
    return r;
}

/* likely: Ave_NdgPolling (high; AVE RPC 0x2C, same body as the SifRpc wrappers; mh1 symbols exact) */
s32 func_001C8420(void) {
    s32 r;

    Ave_SifCallRpcSemaWait();
    r = (s16) (Ave_SifCallRpc(0x2C, 0x20, 0x20));
    Ave_SifCallRpcSemaSignal();
    return r;
}

/* likely: Ave_NdgFinish (high; AVE RPC 0x2D, same body as the SifRpc wrappers; mh1 symbols exact) */
s32 func_001C8460(void) {
    s32 r;

    Ave_SifCallRpcSemaWait();
    r = (s16) (Ave_SifCallRpc(0x2D, 0x20, 0x20));
    Ave_SifCallRpcSemaSignal();
    return r;
}

/* likely: Ave_DhcpInit (high; AVE RPC 0x2E, same body as the SifRpc wrappers; mh1 symbols exact) */
s32 func_001C84A0(void) {
    s32 r;

    Ave_SifCallRpcSemaWait();
    r = (s16) (Ave_SifCallRpc(0x2E, 0x20, 0x20));
    Ave_SifCallRpcSemaSignal();
    return r;
}

/* likely: Ave_DhcpTimer (high; AVE RPC 0x38, same body as the SifRpc wrappers; mh1 symbols exact) */
s32 func_001C8750(void) {
    s32 r;

    Ave_SifCallRpcSemaWait();
    r = (s16) (Ave_SifCallRpc(0x38, 0x20, 0x20));
    Ave_SifCallRpcSemaSignal();
    return r;
}

s32 func_001CE5C0(void) {
    if (D_00318334[0] != 0 || D_00325930[0] != 0) {
        if (D_00318334[0] != 0) {
            return D_00318334[0] + 0x64;
        }
        return D_00325930[0];
    }
    return 0;
}

/* likely: CCnNetMsg_CnReadU8 (high; forwards to CngNet_MSG_ReadU8; mh1 symbols neighbour) */
void func_001CE810(void) {
    CngNet_MSG_ReadU8();
}

/* likely: CCnNetMsg_CnReadNetTime (high; forwards to CngNet_MSG_ReadFloat32; mh1 symbols neighbour) */
void func_001CE820(void) {
    CngNet_MSG_ReadFloat32();
}

/* likely: CngExitSession_online (medium; forwards to CnInetNetworkCleanup_online; mh1 symbols neighbour) */
void func_001CF870(void) {
    CnInetNetworkCleanup_online();
}

/* likely: CngIsHost (high; returns the session host flag, as File 1 CngIsHost) */
s8 func_001CFC40(CNGP2P *s) {
    return s->host;
}

void func_001D30B0(void) {
    if (D_003065A5[0] == 1) {
        func_34D600(D_003065A5[0]);
    }
}
