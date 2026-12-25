// cc: mwcps2-3.0b52-030722 -O4,p -str readonly
/* BOTH GAMES | online > connection > netppp.c */
/* Starting a dial-up connection (PPP: the way a modem, or broadband that logs in the same way, PPPoE, connects to the
   provider). It sits apart from the thin calls in net_if.c because it was built with a different compiler setting
   (-O4,p, for speed).
   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "capcom/net_tcp.h"
#include "capcom/ave.h"
#include "netppp_decls.h"


/* Starts a dial-up connection: copies the player's dial-up settings in arg (whether it is PPPoE, the line, the modem's
   dialling scripts, the login name and password) into AVE's start request, turning the game's numbers for the modem's
   options and the line into AVE's own, then asks AVE (the network library) to start, and marks the connection as
   connecting. Answers AVE's result. Runs when a dial-up connection starts (prot_00).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00235E40
int CpInetPppStart(NetDialArg *arg) {
    AveConfig st;
    char dummy[4];
    int v;
    char **pp;

    /* The settings that copy straight across; an empty text stands in for a missing login text. */
    dummy[0] = 0;
    st.unk0 = 1;
    st.isPppoe = arg->isPppoe;
    st.phyMode = arg->phyMode;
    st.chat0 = arg->cfg->chat0;
    st.chat1 = arg->cfg->chat1;
    st.confText = arg->cfg->confText;
    st.authName = arg->cfg->authName;
    st.authKey = arg->cfg->authKey;
    pp = &st.authText;
    *pp = arg->cfg->auth->authText;
    if (*pp == 0) {
        *pp = dummy;
    }
    /* The modem's five options, each turned into AVE's numbers (an unknown value takes the first case's). */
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
    /* The login settings: without login kind 1 the login text is left empty. */
    if (arg->cfg->auth->flag != 1) {
        st.authFlag = 0;
    } else {
        st.authFlag = 1;
    }
    if (arg->cfg->auth->authKind != 1) {
        **pp = 0;
    }
    /* The line's kind: 0, 1 and 2 stay, 3 becomes AVE's 4. */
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
