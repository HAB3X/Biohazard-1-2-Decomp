/* BOTH GAMES | online > connection > cpinet_layers.c */
/* CpInet, Capcom's thin layer over AVE (the network library that drives the PlayStation 2's network adaptor): starting,
   checking and stopping the three ways the console connects. PPP is dial-up (a modem, or broadband that logs in the
   same way); NDG is the network cable (Ethernet); DHCP is the network giving the console its address by itself. Each
   call notes which layer is started (Initialized_flags) or that the connection is stopping (Inet_interface_status). The
   connection's step functions (prot_00 and prot_01, net_connection.c) and InetDisconnectAll call them.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/main/net/cpinet06.c.

   Games: Both games.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "capcom/net_state.h"
#include "cpinet_layers_decls.h"

int Ave_NdgPolling();

/* match: declared returning int here, not s16 (its definition): the original sign-extends the
   result again before returning it. */
int Ave_DhcpGetGateway(s32 *out);

/* CpInetPppFinish: CpInet stands for network layer, Ppp for dial-up connection (PPP).
   Ends the dial-up connection and marks the connection as stopping. Answers AVE's result. Runs when the game goes
   offline (InetDisconnectAll).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00236370
s16 CpInetPppFinish(void) {
    s16 r = Ave_PppFinish();

    Inet_interface_status[0] = NET_IF_STOPPING;
    return r;
}

/* CpInetPppCleanup: CpInet stands for network layer, Ppp for dial-up connection (PPP).
   Lets go of the dial-up part and notes it as no longer started. Answers AVE's result. Runs when the game goes offline.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x002363A0
s16 CpInetPppCleanup(void) {
    s16 r = Ave_PppDisp();

    Initialized_flags[NET_STARTED_PPP] = 0;
    return r;
}

/* CpInetNdgInitialize: CpInet stands for network layer, Ndg for Ethernet (NDG).
   Starts the network cable's layer and notes it as started. Answers AVE's result. Runs as a cable connection starts
   (prot_01).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x002363D0
s16 CpInetNdgInitialize(void) {
    s16 r = Ave_NdgInit();

    Initialized_flags[NET_STARTED_ETH] = 1;
    return r;
}

/* CpInetNdgPolling: CpInet stands for network layer, Ndg for Ethernet (NDG).
   Asks the network cable's layer whether the link is up yet; not 0 is up. Runs each step while a cable connection
   starts (prot_01).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00236480
s16 CpInetNdgPolling(void) {
    return Ave_NdgPolling();
}

/* CpInetNdgFinish: CpInet stands for network layer, Ndg for Ethernet (NDG).
   Stops the network cable's link and marks the connection as stopping. Answers AVE's result. Runs when the game goes
   offline.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00236560
s16 CpInetNdgFinish(void) {
    s16 r = Ave_NdgFinish();

    Inet_interface_status[0] = NET_IF_STOPPING;
    return r;
}

/* CpInetNdgCleanup: CpInet stands for network layer, Ndg for Ethernet (NDG).
   Lets go of the network cable's layer and notes it as no longer started. Answers AVE's result. Runs when the game goes
   offline.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00236590
s16 CpInetNdgCleanup(void) {
    s16 r = Ave_NdgDisp();

    Initialized_flags[NET_STARTED_ETH] = 0;
    return r;
}

/* CpInetDhcpInitialize: CpInet stands for network layer, Dhcp for automatic network address (DHCP).
   Starts the DHCP part and notes it as started. Answers AVE's result. Runs at step 22 of a cable connection, before it
   asks for an address (prot_01).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00236650
s16 CpInetDhcpInitialize(void) {
    s16 r = Ave_DhcpInit();

    Initialized_flags[NET_STARTED_DHCP] = 1;
    return r;
}

/* Asks the network for an address for this console without waiting for the answer ("Nb", non-blocking: the game goes on
   and looks for the answer later). The two settings go to AVE unchanged; the game passes 0 and 5, and what each is is
   not known yet. Answers AVE's result; below 0 is a failure. Runs at step 22 of a cable connection (prot_01).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x002366B0
s16 CpInetDhcpRequestNb(s32 dhcpArg1, s32 dhcpArg2) {
    return Ave_DhcpRequestNb(dhcpArg1, dhcpArg2);
}

/* Reads the gateway address DHCP gave (the machine that links the home network to the internet) into *out. Answers
   AVE's result; below 0 is a failure, and *out is then left as it was. Runs once DHCP has answered (prot_01).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00236770
s16 CpInetDhcpGetGateway(s32 *out) {
    return Ave_DhcpGetGateway(out);
}

/* CpInetTcpDelayCloseReset: CpInet stands for network layer.
   Sets back to 0 the count of connections waiting to close after a short delay (TCP: the set of rules that carries
   the game's data over a connection). Runs when TCP starts (CpInetTcpInitialize).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x002368B0
void CpInetTcpDelayCloseReset(void) {
    tcp_delay_close_num[0] = 0;
}
