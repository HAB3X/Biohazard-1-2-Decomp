// cc: mwcps2-3.0b52-030722 -O4,p -str readonly
/* The network interface's PPP dial-up start (built for speed, unlike the thin calls in net_if.c). */
#include "common.h"

extern s32 Inet_interface_status[];

/* The PPP connect request Ave_PppStart takes, and the settings it is built from. */
typedef struct {
    s16 unk0;
    s16 unk2;
    s8 *unk4;
} CpPppAccount;

typedef struct {
    s16 unk0[5];
} CpPppModes;

typedef struct {
    CpPppModes *modes;      /* 0x00 */
    CpPppAccount *ppp;      /* 0x04 */
    s16 *unk8;              /* 0x08 */
    s32 unkC[5];            /* 0x0C */
} CpPppCfg;

typedef struct {
    CpPppCfg *cfg;          /* 0x00 */
    u8 unk4[2];
    s8 unk6;
    s8 unk7;
} CpPppArg;

typedef struct {
    s8 unk0;
    s8 unk1;
    s16 unk2;
    s32 unk4[5];
    s8 *unk18;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s8 unk26;
    s8 unk27;
} CpPppStartReq;            /* 0x28 */

short Ave_PppStart();

/* Builds the AVE PPP start request from the stored dial-up settings and starts the connection. */
// src: mh1-xbox CpInetPppStart
/* likely: CpInetPppStart (high; mh1-xbox's near-match, finished here) */
int CpInetPppStart(CpPppArg *arg) {
    CpPppStartReq st;
    s8 dummy[4];
    int v;
    s8 **pp;

    dummy[0] = 0;
    st.unk0 = 1;
    st.unk26 = arg->unk6;
    st.unk1 = arg->unk7;
    st.unk4[0] = arg->cfg->unkC[0];
    st.unk4[1] = arg->cfg->unkC[1];
    st.unk4[2] = arg->cfg->unkC[2];
    st.unk4[3] = arg->cfg->unkC[3];
    st.unk4[4] = arg->cfg->unkC[4];
    pp = &st.unk18;
    *pp = arg->cfg->ppp->unk4;
    if (*pp == 0) {
        *pp = dummy;
    }
    switch (arg->cfg->modes->unk0[0]) {
    case 6:
    default:
        st.unk1C = 6;
        break;
    case 4:
        st.unk1C = 5;
        break;
    case 3:
        st.unk1C = 4;
        break;
    case 2:
        st.unk1C = 3;
        break;
    case 1:
        st.unk1C = 2;
        break;
    case 0:
        st.unk1C = 0;
        break;
    }
    if (arg->cfg->modes->unk0[1] != 1) {
        st.unk1E = 0;
    } else {
        st.unk1E = 1;
    }
    switch (arg->cfg->modes->unk0[2]) {
    case 2:
    default:
        st.unk20 = 2;
        break;
    case 1:
        st.unk20 = 1;
        break;
    case 0:
        st.unk20 = 0;
        break;
    }
    switch (arg->cfg->modes->unk0[3]) {
    case 1:
    default:
        st.unk22 = 3;
        break;
    case 0:
        st.unk22 = 2;
        break;
    }
    switch (arg->cfg->modes->unk0[4]) {
    case 1:
    default:
        st.unk24 = 1;
        break;
    case 2:
        st.unk24 = 2;
        break;
    case 0:
        st.unk24 = 0;
        break;
    }
    if (arg->cfg->ppp->unk0 != 1) {
        st.unk2 = 0;
    } else {
        st.unk2 = 1;
    }
    if (arg->cfg->ppp->unk2 != 1) {
        **pp = 0;
    }
    switch (*arg->cfg->unk8) {
    case 0:
        st.unk27 = 0;
        break;
    case 1:
        st.unk27 = 1;
        break;
    case 2:
        st.unk27 = 2;
        break;
    case 3:
        st.unk27 = 4;
        break;
    }
    v = Ave_PppStart(&st);
    Inet_interface_status[0] = 2;
    return (s16)v;
}
