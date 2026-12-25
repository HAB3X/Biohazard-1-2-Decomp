/* BOTH GAMES | online > connection > cpinet_connect.c */
/* CpInet: connects with the stored connection settings. Start here to follow the online code.

   How the online code stacks up, from the bottom:
   1. AVE (ave_*.c): the EE side of Capcom's AVE TCP module on the IOP. Each Ave_* call fills one shared buffer
      (SifRpcWork) and sends it over SIF RPC. Its layers: TCP, PPP (modems), NDG (Ethernet), DHCP and DNS.
   2. CpInet (cpinet_*.c, net_if.c, net_interface_ave.c): one call per AVE call, with the interface state
      (Inet_interface_status, Initialized_flags; capcom/net_state.h names the values).
   3. Devices (net_devices.c, device_and_session_start.c): loading the IOP driver modules and the device table.
   4. Connecting: the lobby calls InetConnectAll each frame. It runs one step of the handler for the device kind
      (prot_00 for PPP, prot_01 for Ethernet, prot_02 to disconnect; InetConnectAllCore in net_connection.c).
   5. Sockets (net_sockets*.c): BSD-style calls over AVE for the HTTP library.
   6. The game session over the lobby's socket: the mcs session (mcs_session_*.c; mcsls_move each frame runs
      the state's step from _jump_tbl), its messages (session_message*.c, message_buffer_*.c), and the packet
      queue on top (packet_queue_*.c, the "AQ" functions) that carries the players' data.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cpinet24.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "capcom/net_tcp.h"
#include "capcom/net_connection.h"
#include "cpinet_connect_decls.h"


/* InetConnectAll: does one small piece of the work of connecting the console to the internet.

   Connecting takes many frames (dialling, logging in, getting an address), so the lobby calls this every frame until
   it gives an answer. Out: 0 while still busy; otherwise how it ended: 2 connected, 4 stopped, 5 "dial again". The work
   is done by InetConnectAllCore (net_connection.c), given the connection's notes.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00237EF0
s32 InetConnectAll(void) {
    return InetConnectAllCore(&InetSys.handler, &InetSys.step, &InetSys.discStep, &InetSys.timer, &InetSys.cancelHold,
                              &InetSys.retries, &InetSys.retries2, &InetSys.err);
}
