/* The online library's local address and AVE TCP environment setting.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/cng01.c. */
/* The donor's names for symbols the game's lists name otherwise. */
#define CnInetNetworkAveTcpEnvSet func_001CCA10
#define ave_env D_0031E7E0

#include "mh1/types.h"
int DeviceModuleInitialize_blocking(void);

extern s32 _local_ip_address;

extern s8 ave_env[0x10];

// src: MH1 0x0022E000
void CpInetSetLocalIpAddr(int a) {
    _local_ip_address = a;
}

// src: MH1 0x0022E010
void CnInetNetworkAveTcpEnvSet(s8 v) {
    ave_env[0] = v;
}

void func_001CCB50(void) {
    DeviceModuleInitialize_blocking();
}
