/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/lobby_connect.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define NetTcp_Open CpInetTcpOpen
#define Net_Connect connect_ps2

#include "mh2/common.h"
#include "mh2/save.h"
#include "mh2/lobby_globals.h"
#include "mh2/lobby_menu.h"
#include "mh2/lobby_net.h"
#include "mh2/lobby_npc.h"
#include "mh2/lobby_servers.h"
#include "mh2/lobby_state.h"
#include "mh2/lobby_text.h"
#include "mh2/net_tcp.h"
#include "mh2/browser.h"
#include "mh2/chat_log.h"
#include "mh2/lobby_labels.h"
#include "mh2/pad.h"
#include "mh2/net_mode.h"
#include "mh2/lobby_connect.h"
#include "mh2/net_connection.h"
#include "mh2/net_scene.h"
#include "mh2/libkernl.h"
int strncmp(const char *, const char *, unsigned int);

extern u8 gLoginState;
extern u8 gNetScreenStep;

extern s32 (*jtbl_008193D0[])(void);
extern u8 gNetConnStep;

extern u8 gLbsConnectStep;
extern char gLbsHost[64];
extern u16 gLbsPort;
extern u16 gLbsResolveTimer;
extern u8 gLoginConnectStep;
extern s8 gLbsConnectSecs;
extern s8 gLbsConnectTimer;
extern MmbbData gAccountData;
extern char gCurServerId[SERVER_ID_LEN];
s32 strncmp(const char *a, const char *b, u32 n);
char *strncpy(char *dst, const char *src, u32 n);

extern s32 gNetSock;
void *memset(void *dst, s32 c, u32 n);

extern s16 gNetStepTimeout;
extern s8 gNetDisconnectWaiting;
extern s8 gNetSpareStep;
extern s8 gNetDisconnectStep;

extern s32 gLobbyRecvGot;
extern s32 gLobbyRecvSize;
extern s8 gLobbyRecvPart;
extern s8 gLobbyRecvHdrDone;

extern u8 gNetEntryMode;

void NetScene_BackToPortal(void);

s32 LobbyNet_DisconnectWait(void);

void LobbyRecv_Reset(void);


/* Opens a TCP connection to addr and port (NetTcp_Open; openArg is
 * passed on, seen 0) and clears the receive state. The function has no
 * return statement: the game's code returns what v0 still holds,
 * NetTcp_Open's socket (LobbyRecv_Reset leaves v0 alone), and both
 * callers keep it in gNetSock. A port returns NetTcp_Open's value. */
// src: MH2 0x007AF690
// src: MH1 0x005B53F0
s32 Net_Connect(s32 addr, u16 port, u16 openArg) {
    NetAddr dest;

    dest.addr = addr;
    dest.port = port;
    dest.openArg = openArg;
    NetTcp_Open(&dest);
    LobbyRecv_Reset();
}

extern NetTcpStatus gNetTcpStatus;

#define gRecvGot (gLobbyRecvGot)            /* bytes of the payload received */
#define gRecvSize (gLobbyRecvSize)           /* the payload size still to come */
#define gRecvPart (*(u8 *)&gLobbyRecvPart)   /* the part number, from 1 */
#define gRecvHdrDone (*(u8 *)&gLobbyRecvHdrDone) /* 1: the header was received */

#define LOBBY_HDR_RECV_LEN 12   /* the header's bytes on the line (LobbyHdr's first 12) */
#define LOBBY_SEND_SPACE_MIN 1024  /* nothing is read while the send buffer has no more room than this */

s32 Lobby_RecvPacket(s32 sock, u8 *hdr, u8 *data, u32 max);

#define LBS_CONNECT_SECS_MAX 20 /* the connection is given up after 21 seconds */

s32 LobbyNet_ConnectServer(s32 unused);

char *strcpy(char *dst, const char *src);
extern char gBrowserUrl[256];

s32 LobbyKddi_PortalStep(void);

s32 NetScreen_ConnectStep(void);

s32 LobbyConnect_Reset(void);

s32 LobbyConnect_Connect(void);

extern s32 (*jtbl_008193D0[4])(void);
