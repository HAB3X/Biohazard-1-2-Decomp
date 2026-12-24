/* BOTH GAMES | online > connection > cpinet_layers.c */
/* CpInet: PPP, NDG and DHCP calls, each noting which layer is up.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cpinet06.c. */
#include "capcom/types_4.h"
#include "capcom/net_state.h"
#include "cpinet_layers_decls.h"

int Ave_NdgPolling();

/* match: declared returning int here, not s16 (its definition): the original sign-extends the
   result again before returning it. */
int Ave_DhcpGetGateway(s32 *out);

/* CpInetPppFinish: network layer, dial-up connection (PPP) finish.
   Finishes the PPP connection and marks the interface as stopping.
   Both games. */
// src: MH1 0x00236370
s16 CpInetPppFinish(void) {
    s16 r = Ave_PppFinish();

    Inet_interface_status[0] = NET_IF_STOPPING;
    return r;
}

/* CpInetPppCleanup: network layer, dial-up connection (PPP) cleanup.
   Releases the PPP module and clears its started flag.
   Both games. */
// src: MH1 0x002363A0
s16 CpInetPppCleanup(void) {
    s16 r = Ave_PppDisp();

    Initialized_flags[NET_STARTED_PPP] = 0;
    return r;
}

/* CpInetNdgInitialize: network layer, Ethernet (NDG) initialize.
   Starts the Ethernet (NDG) layer and sets its started flag.
   Both games. */
// src: MH1 0x002363D0
s16 CpInetNdgInitialize(void) {
    s16 r = Ave_NdgInit();

    Initialized_flags[NET_STARTED_ETH] = 1;
    return r;
}

/* CpInetNdgPolling: network layer, Ethernet (NDG) polling.
   Asks the Ethernet (NDG) layer whether the link is up.
   Both games. */
// src: MH1 0x00236480
s16 CpInetNdgPolling(void) {
    return Ave_NdgPolling();
}

/* CpInetNdgFinish: network layer, Ethernet (NDG) finish.
   Stops the Ethernet (NDG) link and marks the interface as stopping.
   Both games. */
// src: MH1 0x00236560
s16 CpInetNdgFinish(void) {
    s16 r = Ave_NdgFinish();

    Inet_interface_status[0] = NET_IF_STOPPING;
    return r;
}

/* CpInetNdgCleanup: network layer, Ethernet (NDG) cleanup.
   Releases the Ethernet (NDG) layer and clears its started flag.
   Both games. */
// src: MH1 0x00236590
s16 CpInetNdgCleanup(void) {
    s16 r = Ave_NdgDisp();

    Initialized_flags[NET_STARTED_ETH] = 0;
    return r;
}

/* CpInetDhcpInitialize: network layer, automatic network address (DHCP) initialize.
   Starts the DHCP module and sets its started flag.
   Both games. */
// src: MH1 0x00236650
s16 CpInetDhcpInitialize(void) {
    s16 r = Ave_DhcpInit();

    Initialized_flags[NET_STARTED_DHCP] = 1;
    return r;
}

/* CpInetDhcpRequestNb: asks the network for an address for this console, without waiting for the answer.

   Going online, a console needs an address on the network. With "DHCP" the network's router hands one out when
   asked. "Nb" in the name is "non-blocking": the game carries on and looks for the answer later. "AVE" is the
   network program on the console's second processor that does the asking.
   Nothing in either game calls this; the games ask through another function.
   In: two settings handed on unchanged; what each is has not been worked out (nothing calls it to show).
   Out: the network program's answer; below 0 is a failure.

   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x002366B0
s16 CpInetDhcpRequestNb(s32 dhcpArg1, s32 dhcpArg2) {
    return Ave_DhcpRequestNb(dhcpArg1, dhcpArg2);
}

/* CpInetDhcpGetGateway: network layer, automatic network address (DHCP) get gateway.
   Reads the gateway (router) address that DHCP assigned into *out. Returns the AVE result code,
   negative on failure (*out is then left alone). Nothing in either game calls it.
   Both games. */
// src: MH1 0x00236770
s16 CpInetDhcpGetGateway(s32 *out) {
    return Ave_DhcpGetGateway(out);
}

/* CpInetTcpDelayCloseReset: network layer, TCP delay close reset.
   Resets the count of TCP sockets closing with a delay.
   Both games. */
// src: MH1 0x002368B0
void CpInetTcpDelayCloseReset(void) {
    tcp_delay_close_num[0] = 0;
}
