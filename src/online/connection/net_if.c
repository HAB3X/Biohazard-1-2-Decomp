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

/* Code note: declared here with a 4-byte answer (ave.h says 2 bytes), so the answer passes through unchanged, as in the
   original. */
s32 Ave_PppSetOption(s16 a, s16 len, void *src);

/* CpInetTcpOpen (CpInet: the game's set of internet calls, each passed on to AVE, Capcom's network program on the
   PlayStation 2's input/output chip). Opens a line to another computer (a TCP connection: the internet's way of sending
   data in order) at dest's address and port (the number that picks which program on that computer answers). Answers the
   connection's number, or a negative number from AVE when it fails. Runs when the game connects to the lobby server
   (connect_ps2).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00307950
// src: MH1-SYM 0x002355C0
s32 CpInetTcpOpen(NetAddr *dest) {
    return common_error(Ave_TcpOpen(dest->addr, dest->port, dest->openArg));
}

/* CpInetPppSetOption: CpInet stands for network layer, Ppp for dial-up connection (PPP).
   CpInetPppSetOption (CpInet: the game's internet calls; Ppp: dial-up, PPP). Sets one setting of the dial-up
   connection, AVE's setting number 1, to the 4-byte number at src. The dial-up job (prot_00) passes 10 just after it
   starts PPP; what setting 1 controls is not known yet. Answers AVE's result.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00307F10
// src: MH1 0x00235C20
s16 CpInetPppSetOption(void *src) {
    return Ave_PppSetOption(1, sizeof(s32), src);
}

/* CpInetPppGetUsbDeviceID: CpInet stands for network layer, Ppp for dial-up connection (PPP).
   CpInetPppGetUsbDeviceID (CpInet: the game's internet calls; Ppp: dial-up, PPP). Answers the number AVE gave the modem
   plugged into a USB socket, or -1 when AVE cannot give one. The dial-up job (prot_00) keeps it in the device's record
   just before it dials, and stops with "no device" when it is -1.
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

/* Sets the console's network address and netmask (which addresses count as the same home network) from addrMask (the
   address first, then the mask), with a broadcast address (the address that reaches every machine on the network)
   worked out from them (always all ones: see the @bug below). Answers 0, or -1 when AVE fails. Runs while a cable
   connection starts (prot_01).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x003086F0
// src: MH1 0x00236400
s32 CpInetNdgSetConfig(s32 *addrMask) {
    s32 netmask = addrMask[1];
    s32 addr = addrMask[0];

    /* @bug: the broadcast address comes out as all ones (255.255.255.255) for every address and netmask; the home
       network's own broadcast address would keep the address's network part and set every other bit to 1. Monster
       Hunter has the same line. */
    return -(Ave_Ifconfig(addr, netmask, addr | ~(addr & netmask)) < 0);
}

#ifdef VERSION_F1_US
/* CpInetNdgGetStatus: network layer, Ethernet (NDG) get status.
   In the US and PAL builds the wrapper's result is the value itself: *buf gets it, and a negative one is an error.
   Games: File 1 only.
   Versions: The USA releases only. */
s32 CpInetNdgGetStatus(void *buf) {
    s16 result = Ave_DgGetOption();

    if (result < 0) {
        return -1;
    }
    *(s32 *)buf = result;
    return 0;
}
#else

/* CpInetNdgGetStatus (CpInet: the game's internet calls; Ndg: the network cable, Ethernet). Reads the cable link's
   status, AVE's setting number 8 (a 4-byte number), into buf. The Ethernet job (prot_01) reads it once the link is up:
   0 there stops the connection with an error, so a number other than 0 says the link works. Answers 0 when exactly 4
   bytes came back, else -1.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's USA releases. */
// src: MH2 0x00308810
// src: MH1 0x00236520
s32 CpInetNdgGetStatus(void *buf) {
    return -(Ave_DgGetOption(8, sizeof(s32), buf) != 4);
}
#endif

/* Reads the address and netmask that DHCP (the router handing out an address) gave the console: the address into
   addrMask[0], the netmask (which addresses count as the same home network) into addrMask[1]. The third value AVE gives
   (a broadcast address) is dropped. Answers AVE's result. Runs while a cable connection starts (prot_01).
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
   reach it): the home network's own name (its domain) into domain, and the first and second name servers' addresses
   into dnsServers. Answers AVE's result. Runs when the game sets up its name servers (InetDnsSetAll).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00308A30
// src: MH1 0x00236740
s32 CpInetDhcpGetDns(char *domain, s32 *dnsServers) {
    return Ave_DhcpGetDns(domain, dnsServers, dnsServers + 1);
}

/* Hands back the address the network lent the console. addrMask holds the address first, then its mask; only the
   address is used. The game passes 5 as the second number; what it does is not known yet. Answers AVE's result. Runs
   when the game goes offline (InetDisconnectAll).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00308A90
// src: MH1 0x002367A0
s32 CpInetDhcpReleaseNb(s32 *addrMask, s32 dhcpParam) {
    return Ave_DhcpReleaseNb(*addrMask, dhcpParam);
}

/* Tells AVE to use the network adapter with this number. Answers AVE's result, 0 when it accepted. Runs when the
   connection finds the Ethernet adapter was swapped (_device_check); the player sees nothing unless it fails ("no
   device").
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00308B70
// src: MH1-SYM 0x00236880
s32 CpInetDevSelect(s32 deviceId) {
    return Ave_DgSelectDevice(deviceId);
}

/* CpInetPppIfUp: CpInet stands for network layer, Ppp for dial-up connection (PPP).
   CpInetPppIfUp (CpInet: the game's internet calls; Ppp: dial-up, PPP). Notes the dial-up connection as up, with no
   problem, and sets the "started" mark (D_003094AB, the fourth of the Initialized_flags marks). Always answers 0. Runs
   once a dial-up connection is made (prot_00, step 6).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Code note: the "started" mark is written by its own name here, as the original does; written as part of the
   Initialized_flags list the code comes out one instruction shorter.

   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00236110 (CpInetPppIfUp: same body and the same place, just before CpInetPppIfDown)
s32 CpInetPppIfUp(void) {
    Inet_interface_problem_status[0] = 0;
    Inet_interface_status[0] = NET_IF_CONNECTED;
    D_003094AB[0] = 1;
    return 0;
}
