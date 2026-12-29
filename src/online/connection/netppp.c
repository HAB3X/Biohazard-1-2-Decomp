// cc: mwcps2-3.0b52-030722 -O4,p -str readonly
/* BOTH GAMES | online > connection > netppp.c */
/* Starting a dial-up connection (PPP: the way a modem, or broadband that logs in the same way, PPPoE, connects to the
   provider). It sits apart from the thin calls in net_if.c because it was built with a different compiler setting
   (-O4,p, for speed). */
#include "common.h"
#include "capcom/net_tcp.h"
#include "capcom/ave.h"
#include "netppp_decls.h"


#if defined(VERSION_F1_US) || defined(NETFRONT_REGIONAL)
/* CpInetPppStart: network layer, dial-up connection (PPP) start.
   The US and PAL builds pass the settings to the wrapper one by one, and send no modem options.

   Versions: The USA releases only.
   File 1's USA releases only; File 2's USA and PAL releases only. */
int CpInetPppStart(NetDialArg *arg) {
    s16 dialType;
    s16 lineMode;
    int v;

    switch (arg->cfg->dial->dialType) {
    default:
        dialType = 0;
        break;
    case 1:
        dialType = 1;
        break;
    }
    switch (*arg->cfg->lineMode) {
    case 0:
        lineMode = 0;
        break;
    case 1:
        lineMode = 1;
        break;
    case 2:
        lineMode = 2;
        break;
    case 3:
        lineMode = 4;
        break;
    }
    v = Ave_PppStart(1, dialType, arg->cfg->dialNumber, arg->cfg->authName, arg->cfg->authKey,
                     arg->cfg->dial->outsideLine, arg->cfg->chat0, arg->isPppoe, arg->phyMode, lineMode);
    Inet_interface_status[0] = NET_IF_CONNECTING;
    return (s16)v;
}
#else


/* Starts a dial-up connection: copies the player's dial-up settings in arg (whether it is PPPoE, a broadband line that
   logs in the same way as a modem; the line; the modem's dialling scripts; the login name and password) into AVE's
   start request, turning the game's numbers for the modem's settings and the line into AVE's own, then asks AVE
   (Capcom's network program) to start, and marks the connection as connecting. Answers AVE's result. Runs when a
   dial-up connection dials (prot_00, step 3).
   Name: from Monster Hunter 1's symbols.

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH1 0x00235E40
int CpInetPppStart(NetDialArg *arg) {
    AveConfig st;
    char dummy[4];
    int v;
    char **pp;

    /* The settings that copy straight across; an empty text stands in for a missing outside line text. */
    dummy[0] = 0;
    st.unk0 = 1; /* always 1; what AVE uses it for is not known yet */
    st.isPppoe = arg->isPppoe;
    st.phyMode = arg->phyMode;
    st.chat0 = arg->cfg->chat0;
    st.chat1 = arg->cfg->chat1;
    st.dialNumber = arg->cfg->dialNumber;
    st.authName = arg->cfg->authName;
    st.authKey = arg->cfg->authKey;
    pp = &st.outsideLine;
    *pp = arg->cfg->dial->outsideLine;
    if (*pp == 0) {
        *pp = dummy;
    }
    /* The modem's five settings (prot_00 sets them to 4, 0, 0, 1, 1), each turned into AVE's own number for the same
       choice: the game counts some of them differently from AVE, so 4 becomes 5, 3 becomes 4 and so on. An unknown
       value takes the first case's. What each setting controls is not known yet. */
    switch (arg->cfg->modem->opt[0]) {
    case 6:
    default:
        st.modemOpt[0] = 6;
        break;
    case 4:
        st.modemOpt[0] = 5;
        break;
    case 3:
        st.modemOpt[0] = 4;
        break;
    case 2:
        st.modemOpt[0] = 3;
        break;
    case 1:
        st.modemOpt[0] = 2;
        break;
    case 0:
        st.modemOpt[0] = 0;
        break;
    }
    if (arg->cfg->modem->opt[1] != 1) {
        st.modemOpt[1] = 0;
    } else {
        st.modemOpt[1] = 1;
    }
    switch (arg->cfg->modem->opt[2]) {
    case 2:
    default:
        st.modemOpt[2] = 2;
        break;
    case 1:
        st.modemOpt[2] = 1;
        break;
    case 0:
        st.modemOpt[2] = 0;
        break;
    }
    switch (arg->cfg->modem->opt[3]) {
    case 1:
    default:
        st.modemOpt[3] = 3;
        break;
    case 0:
        st.modemOpt[3] = 2;
        break;
    }
    switch (arg->cfg->modem->opt[4]) {
    case 1:
    default:
        st.modemOpt[4] = 1;
        break;
    case 2:
        st.modemOpt[4] = 2;
        break;
    case 0:
        st.modemOpt[4] = 0;
        break;
    }
    /* The dial type; with no outside line to dial for, its text is left empty. */
    if (arg->cfg->dial->dialType != 1) {
        st.dialType = 0;
    } else {
        st.dialType = 1;
    }
    if (arg->cfg->dial->hasOutsideLine != 1) {
        **pp = 0;
    }
    /* The PppRecognize setting: 0, 1 and 2 stay, 3 becomes AVE's 4. */
    switch (*arg->cfg->lineMode) {
    case 0:
        st.lineMode = 0;
        break;
    case 1:
        st.lineMode = 1;
        break;
    case 2:
        st.lineMode = 2;
        break;
    case 3:
        st.lineMode = 4;
        break;
    }
    /* Start, and note the connection as connecting. */
    v = Ave_PppStart(&st);
    Inet_interface_status[0] = NET_IF_CONNECTING;
    return (s16)v;
}
#endif
