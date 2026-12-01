// cc: mwcps2-3.0b52-030722 -O4,p
/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/net/ave01.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */

#include "mh1/types.h"

typedef struct SEMAP { int cur, max, init, wait, attr, opt; } SEMAP;

extern int Inet_rpc_sema[4];
extern s16 Inet_rpc_non_blocking_call_result[8];
extern s16 Inet_rpc_non_blocking_call_enable[8];
extern u8 SifRpcWork[0x400];
extern struct { u8 x00[0x24]; int serve; } Ave_wrap_sif;

void *memset();
void *memcpy();
int CreateSema();
int sceSifBindRpc();
int sceSifCallRpc();
int sceSifCheckStatRpc();
int WaitSema();
int SignalSema();
void FlushCache();
char *strcpy();
char *strncpy();

s16 Ave_SifCallRpc();
s16 Ave_SifCallRpcNb();
int Ave_SifCallRpcEnd();
int Ave_SifCallRpcSemaWait();
int Ave_SifCallRpcSemaSignal();

#define W16(o) (*(s16 *)(SifRpcWork + (o)))
#define W32(o) (*(s32 *)(SifRpcWork + (o)))

typedef struct PPPST { f32 v[11]; } PPPST;
typedef struct PPPCFG {
    u8 x00;
    u8 x01;
    s16 x02;
    char *s04;
    char *s08;
    char *s0C;
    char *s10;
    char *s14;
    char *s18;
    s16 x1C;
    s16 x1E;
    s16 x20;
    s16 x22;
    s16 x24;
    u8 x26;
    u8 x27;
} PPPCFG;

#define AVE_CALL0(name, cmd)              \
    s16 name(void) {                      \
        s16 r;                            \
        Ave_SifCallRpcSemaWait();         \
        r = Ave_SifCallRpc(cmd, 0x20, 0x20); \
        Ave_SifCallRpcSemaSignal();       \
        return r;                         \
    }

#define AVE_CALL2(name, cmd)              \
    s16 name(int a, int b) {              \
        s16 r;                            \
        int *p;                           \
        Ave_SifCallRpcSemaWait();         \
        p = (int *)(SifRpcWork + 0x1C);   \
        p[0] = a;                         \
        p[1] = b;                         \
        r = Ave_SifCallRpc(cmd, 0x28, 0x20); \
        Ave_SifCallRpcSemaSignal();       \
        return r;                         \
    }


// src: MH1 0x00233B10
s16 Ave_SifBindRpc(void) {
    SEMAP sp;
    volatile int i;

    if (Inet_rpc_sema[0] == 0) {
        memset(&sp, 0, 0x18);
        sp.init = 1;
        sp.max = 1;
        Inet_rpc_sema[0] = CreateSema(&sp);
    }
    Inet_rpc_non_blocking_call_enable[0] = 0;
    Inet_rpc_non_blocking_call_result[0] = 0;
    for (;;) {
        if (sceSifBindRpc(&Ave_wrap_sif, 0x1270030, 0) >= 0 && Ave_wrap_sif.serve != 0) {
            break;
        }
        i = 0x10000;
        while (i != 0) {
            i--;
        }
    }
    return 0;
}

s16 Ave_SifUnBindRpc(void);


// src: MH1 0x00233C10
s16 Ave_SifCallRpc(int cmd, int ssize, int rsize) {
    int r;

    if (Inet_rpc_non_blocking_call_enable[0] != 0) {
        return Ave_SifCallRpcNb(cmd, ssize, rsize);
    }
    r = sceSifCallRpc(&Ave_wrap_sif, cmd, 0, SifRpcWork, (16 - ssize % 16) + ssize, SifRpcWork, (16 - rsize % 16) + rsize, 0, 0);
    if (r < 0) {
        return -33;
    }
    return W16(0x18);
}


// src: MH1 0x00233CD0
s16 Ave_SifCallRpcNb(int cmd, int ssize, int rsize) {
    int r;

    if (Ave_SifCallRpcEnd() == 0) {
        return -33;
    }
    r = sceSifCallRpc(&Ave_wrap_sif, cmd, 1, SifRpcWork, (16 - ssize % 16) + ssize, SifRpcWork, (16 - rsize % 16) + rsize, 0, 0);
    if (r < 0) {
        return -33;
    }
    return 0;
}

int Ave_SifCallRpcEnd(void);

int Ave_SifCallRpcSemaWait(void);

int Ave_SifCallRpcSemaSignal(void);

s16 Ave_TcpInitialize(int a, int b);

s16 Ave_TcpTerminate(void);

s16 Ave_Ifconfig(int a, int b, int c);


s16 Ave_SetOpt(s16 sock, s16 opt, s16 len, void *buf);

int Ave_GetOpt(s16 sock, s16 opt, s16 len, void *buf);

s16 Ave_TcpOpen(int a, u16 b, u16 c);

s16 Ave_TcpClose(s16 sock);

s16 Ave_TcpAbort(s16 sock);

s16 Ave_TcpStat(s16 sock, u16 *a, u16 *b, u16 *c);

