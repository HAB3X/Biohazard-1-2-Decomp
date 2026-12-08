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

typedef struct {
    s32 unk0;
} CngDevRec;

extern CngDevRec *CurDevice;
extern u8 DeviceWork[];
extern s32 UsbDeviceNum, TotalDeviceNum;
extern u8 LoadedDeviceType, MyDialType, PppRecognize;
extern s8 D_0023BC38;
extern u8 D_0023BC44, D_0023BC28;
extern u16 D_0023BC3C;
extern s32 D_0023BC40, D_0023BC30, D_0023BC2C, D_0023BC20, D_0023BC1C, D_0023BC18, D_0023BC14;
extern u8 D_0031FC70[], D_0031FB80[], D_0031FB70[], D_0031FA70[], D_0031F970[], D_0031F870[];
void *memset(void *, int, u32);
void InetConnectInitialize(void);
int net_supervisor_ready_stub_001CCE30(void);
int CpInetInterfaceProblem(s32 id, s32 ether);
int InetDisconnectAll(s8 *a, s8 *b);
void DeviceRollbackDriver(void);
#ifdef VERSION_F2
int CpInetGetStatus(void);
extern s32 MySnapHandle, MySnapPerformance;
extern u8 MySnapRegWeb[];
#endif

/* Stores this machine's local IP address. */
// src: MH1 0x0022E000
void CpInetSetLocalIpAddr(int a) {
    _local_ip_address = a;
}

/* Sets the network library's TCP environment value. */
// src: MH1 0x0022E010
void CnInetNetworkAveTcpEnvSet(s8 v) {
    ave_env[0] = v;
}

/* One step of bringing the network up from the menu: 0 starts, 1 waits for the connection, 2 watches the link,
   3 disconnects; 4 and 5 are the failed and closed states. */
// src: mh1-xbox CnInetNetworkAveTcpPoll
int CnInetNetworkAveTcpPoll(void) {
    switch (ave_env[0]) {
    case 0:
        InetConnectInitialize();
        ave_env[0]++;
        break;
    case 1:
        switch (net_supervisor_ready_stub_001CCE30()) {
        case 2:
            CpInetSetLocalIpAddr(D_0023BC20);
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
#ifdef VERSION_F2
        if (CpInetGetStatus() != 0) {
#else
        if (CpInetInterfaceProblem(CurDevice->unk0, D_0023BC38 == 1) != 0) {
#endif
            ave_env[0] = 4;
            return 4;
        }
        break;
    case 3:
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

/* Initialises the network device module and waits for it to finish. */
void init_network_device_module(void) {
    DeviceModuleInitialize_blocking();
}

/* Clears the online library's device table and connection settings. */
// src: mh1-xbox InetSramInitialize
void InetSramInitialize(void) {
    CurDevice = 0;
    memset(DeviceWork, 0xFF, 0x3D4);
    UsbDeviceNum = -1;
    TotalDeviceNum = -1;
    LoadedDeviceType = 0;
    D_0023BC44 = 0;
    memset(D_0031FC70, 0, 0x100);
    D_0023BC40 = 0;
    D_0023BC3C = 0;
    D_0023BC38 = 0;
    MyDialType = 0;
    memset(D_0031FB80, 0, 0xF0);
    memset(D_0031FB70, 0, 0x10);
    memset(D_0031FA70, 0, 0x100);
    D_0023BC30 = 0;
    D_0023BC2C = 0;
    memset(D_0031F970, 0, 0x100);
    memset(D_0031F870, 0, 0x100);
#ifdef VERSION_F2
    MySnapHandle = -1;
#endif
    D_0023BC28 = 0;
    PppRecognize = 0;
    D_0023BC20 = 0;
    D_0023BC1C = 0;
    D_0023BC18 = 0;
#ifdef VERSION_F2
    MySnapPerformance = 0;
    memset(MySnapRegWeb, 0, 0x100);
#else
    D_0023BC14 = 0;
#endif
}
