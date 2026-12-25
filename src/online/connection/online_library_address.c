/* BOTH GAMES | online > connection > online_library_address.c */
/* The online library's console address and its connection steps over AVE (the network library that drives the
   PlayStation 2's network adaptor), and clearing the connection settings. An IP address is the number that names a
   machine on the network.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/main/net/cng01.c.

   Games: Both games.
   Versions: Japanese. */

#include "capcom/types_4.h"
#include "capcom/net_state.h"
#include "collection_f2.h"
#include "online_connection_decls.h"
#include "shared_decls.h"
#include "capcom/net_devices.h"
#include "online_library_address_decls.h"


int InetDisconnectAll(s8 *a, s8 *b);

/* Keeps this console's own IP address (a: its number address on the internet, the one other consoles send to). Runs
   when the connection comes up (CnInetNetworkAveTcpPoll).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022E000
void CpInetSetLocalIpAddr(int a) {
    _local_ip_address = a;
}

/* Sets the step CnInetNetworkAveTcpPoll runs next. Two callers use it: CnInetNetworkInitialize_online sets 2 (go
   straight to watching the link) as online play starts, and CnInetNetworkCleanup_online sets 5 (the "closed" step,
   which does nothing and stays) as online play ends. Step 3, which does the closing, is not set through here.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022E010
void CnInetNetworkAveTcpEnvSet(s8 v) {
    ave_env[0] = v;
}

/* Runs one step of the network connection and answers the step it is now on. Runs each time the game checks the
   connection (CnInetNetworkStatusCheck).

   Steps (ave_env[0], set from outside by CnInetNetworkAveTcpEnvSet):
     0  clear the connection's state, then go on.
     1  wait for InetConnectStart's answer: 2 the link is up (keep the console's address), 4 it failed. InetConnectStart
        always answers 1 in this game, so this step waits for ever; the library starts at step 2 instead.
     2  watch the link: a problem goes to step 4.
     3  close every connection (InetDisconnectAll), then put the device's driver back; on to 5.
     4  failed; 5 closed. Both stay.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   How the games differ: in step 2 File 2 asks CpInetGetStatus; File 1 asks CpInetInterfaceProblem with the device's
   kind and whether the cable gets its address from the router (DHCP: MyEtherInitMode 1).

   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022E090
int CnInetNetworkAveTcpPoll(void) {
    switch (ave_env[0]) {
    case 0:
        /* Step 0: clear the connection's state. */
        InetConnectInitialize();
        ave_env[0]++;
        break;
    case 1:
        /* Step 1: wait for the link (never reached: see above). */
        switch (InetConnectStart()) {
        case 2:
            /* The link is up: keep this console's address and go on to step 2. */
            CpInetSetLocalIpAddr(MyIPAddr);
            ave_env[0]++;
            break;
        case 4:
            ave_env[0] = 4;
            break;
        case 0:
            break;
        }
        break;
    case 2:
        /* Step 2: watch the link; a problem goes to step 4 (failed). */
#ifdef VERSION_F2
        if (CpInetGetStatus() != 0) {
            ave_env[0] = 4;
            return 4;
        }
#else
        if (CpInetInterfaceProblem(CurDevice->type, MyEtherInitMode == 1) != 0) {
            ave_env[0] = 4;
            return 4;
        }
#endif
        break;
    case 3:
        /* Step 3: close everything, then the device's driver. */
        if (InetDisconnectAll(ave_env + 3, ave_env + 4) != 0) {
            DeviceRollbackDriver();
            ave_env[0] = 5;
        }
        break;
    case 4:
    case 5:
        break;
    }
    return ave_env[0];
}

/* CngNetPS2ModuleBootInitialize: Cng stands for in-game network library.
   CngNetPS2ModuleBootInitialize (Cng: Capcom's online library). Loads the network modules (the programs that drive the
   network hardware) and reads the list of network devices, waiting for each step (DeviceModuleInitialize_blocking).
   Runs when the game sets up its network side (configure_network_backend).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022E1B0
void CngNetPS2ModuleBootInitialize(void) {
    DeviceModuleInitialize_blocking();
}

/* Clears the online library's device table and the player's connection settings: the device, the server's name, address
   and port (the number that picks which program on the server answers), the dial-up number and login, the name servers
   (DNS), the user name and password, and the console's address, netmask (which addresses count as the home network) and
   gateway (the machine that links the home network to the internet). Runs when the network modules are loaded
   (DeviceModuleInitialize_blocking), before the saved settings are read.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   How the games differ: File 2 also clears three settings named "Snap" (MySnapHandle, set to -1 for none;
   MySnapPerformance; and a 256-byte text, MySnapRegWeb); what they are for is not known yet. File 1 clears one 4-byte
   value instead (D_0023BC14), which no other C code in File 1 reads.

   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022E1C0
void InetSramInitialize(void) {
    CurDevice = 0;
    memset(DeviceWork, 0xFF, sizeof(DeviceWork));
    UsbDeviceNum = -1;
    TotalDeviceNum = -1;
    LoadedDeviceType = 0;
    SrvType = 0;
    memset(SrvDomain, 0, 256);
    SrvIPAddress = 0;
    SrvPort = 0;
    MyEtherInitMode = 0;
    MyDialType = 0;
    memset(MyDialNumber, 0, 240);
    memset(MyDialOutline, 0, 16);
    memset(MyDomain, 0, 256);
    MyDns1 = 0;
    MyDns2 = 0;
    memset(MyUserName, 0, 256);
    memset(MyPassword, 0, 256);
#ifdef VERSION_F2
    MySnapHandle = -1;
#endif
    NdgNegoMode = 0;
    PppRecognize = 0;
    MyIPAddr = 0;
    MyNetmask = 0;
    MyGateway = 0;
#ifdef VERSION_F2
    MySnapPerformance = 0;
    memset(MySnapRegWeb, 0, 256);
#else
    D_0023BC14 = 0;
#endif
}
