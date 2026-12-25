/* BOTH GAMES | online > connection > net_if.c */
/* Short network calls (Capcom's CpInet layer) over the AVE network library, the code that drives the PlayStation 2's
   network adaptor: opening a TCP connection (the kind the game uses to talk to the server), the dial-up modem (PPP),
   the network cable (Ethernet, NDG), the console's address and DHCP (the service that gives the console its network
   settings by itself). The connection code runs them while the game goes online and leaves.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/net_if.c.

   Games: Both games.
   Versions: Japanese. */

#include "capcom/common_9.h"
#include "capcom/sif_2.h"
#include "capcom/ave.h"
#include "capcom/net_tcp.h"
#include "capcom/net_sockets.h"
#include "net_if_decls.h"

/* match: declared s32 here (ave.h says s16): the call is then a tail call with no sign extension, as in the original */
s32 Ave_PppSetOption(s16 a, s16 len, void *src);

/* CpInetTcpOpen: CpInet stands for network layer.
   Opens a TCP connection to dest's address and port. Answers the connection's number, or a negative AVE error. Runs
   when the game connects to the lobby server (connect_ps2).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00307950
// src: MH1-SYM 0x002355C0
s32 CpInetTcpOpen(NetAddr *dest) {
    return common_error(Ave_TcpOpen(dest->addr, dest->port, dest->openArg));
}

/* CpInetPppSetOption: CpInet stands for network layer, Ppp for dial-up connection (PPP).
   Sets the dial-up connection's option 1 (4 bytes) from *src; the dial-up passes 10. Answers AVE's result. Runs while a
   modem connection starts.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00307F10
// src: MH1 0x00235C20
s16 CpInetPppSetOption(void *src) {
    return Ave_PppSetOption(1, sizeof(s32), src);
}

/* CpInetPppGetUsbDeviceID: CpInet stands for network layer, Ppp for dial-up connection (PPP).
   Answers the USB modem's device number from AVE, or -1 when AVE cannot give one. The dial-up keeps it in its device
   table and stops when it is negative.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x003080F0
// src: MH1 0x00235E00
s32 CpInetPppGetUsbDeviceID(void) {
    s32 deviceId;

    if (Ave_PppGetUsbDeviceId(&deviceId) == 1) {
        return deviceId;
    }
    return -1;
}

/* Sets the console's network address and netmask (which addresses count as the same network) from the pair in addrMask,
   with a broadcast address (the address that reaches every machine on the network) worked out from them (always all
   ones: see the @bug below). Answers 0, or -1 when AVE fails. Runs while a cable connection starts (prot_01). Name:
   from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x003086F0
// src: MH1 0x00236400
s32 CpInetNdgSetConfig(s32 *addrMask) {
    s32 netmask = addrMask[1];
    s32 addr = addrMask[0];

    /* @bug: the broadcast address comes out as all ones (255.255.255.255) for every address and netmask; the subnet's
       own broadcast address would be addr | ~netmask. Monster Hunter has the same line. */
    return -(Ave_Ifconfig(addr, netmask, addr | ~(addr & netmask)) < 0);
}

/* CpInetNdgGetStatus: CpInet stands for network layer, Ndg for Ethernet (NDG).
   Reads the cable connection's status (AVE's interface option 8, 4 bytes) into buf. Answers 0 when exactly 4 bytes came
   back, else -1. Runs while a cable connection starts.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00308810
// src: MH1 0x00236520
s32 CpInetNdgGetStatus(void *buf) {
    return -(Ave_DgGetOption(8, sizeof(s32), buf) != 4);
}

/* Reads the address and netmask DHCP gave the console into the pair in addrMask; the third value AVE gives (a broadcast
   address) is dropped. Answers AVE's result. Runs while a cable connection starts.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00308A00
// src: MH1 0x00236710
s32 CpInetDhcpGetIfInfo(s32 *addrMask) {
    s32 thirdWord;

    return Ave_DhcpGetIfInfo(addrMask, addrMask + 1, &thirdWord);
}

/* Reads the name servers DHCP gave (the computers that turn a name, such as a web site's, into the number needed to
   reach it): the network's own name into domain and the two name servers' addresses into dnsServers[0] and
   dnsServers[1]. Answers AVE's result. Runs when the game sets up its name servers (InetDnsSetAll).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00308A30
// src: MH1 0x00236740
s32 CpInetDhcpGetDns(char *domain, s32 *dnsServers) {
    return Ave_DhcpGetDns(domain, dnsServers, dnsServers + 1);
}

/* Hands back the address the network lent the console. addrMask holds the address first, then its mask; only the
   address is used. The game passes 5 as dhcpParam; what it does is not known yet. Answers AVE's result. Runs when the
   game goes offline (InetDisconnectAll).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00308A90
// src: MH1 0x002367A0
s32 CpInetDhcpReleaseNb(s32 *addrMask, s32 dhcpParam) {
    return Ave_DhcpReleaseNb(*addrMask, dhcpParam);
}

/* Tells AVE to use the network device with this number. Answers AVE's result, 0 when it accepted. Runs when the game
   checks which network device is attached.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00308B70
// src: MH1-SYM 0x00236880
s32 CpInetDevSelect(s32 deviceId) {
    return Ave_DgSelectDevice(deviceId);
}

/* CpInetPppIfUp: CpInet stands for network layer, Ppp for dial-up connection (PPP).
   Notes the dial-up connection as up, with no problem. Always answers 0. Runs once a modem connection is made.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   match: the started flag (Initialized_flags[3]) has a symbol of its own here; written as a member of the array the
   compiler saves an instruction. Games: Both games. Versions: Japanese.

   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00236110 (CpInetPppIfUp: same body and the same place, just before CpInetPppIfDown)
s32 CpInetPppIfUp(void) {
    Inet_interface_problem_status[0] = 0;
    Inet_interface_status[0] = NET_IF_CONNECTED;
    D_003094AB[0] = 1;
    return 0;
}
