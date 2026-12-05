/* NETWK.BIN: copying the chosen connection settings into the globals the network start-up reads. */
#include "common.h"
#include "mh2/common.h"
#include "mh2/yn.h"
#include "netwk_yn.h"

/* The proxy settings, kept at 0xED0 in the network settings work area. */
typedef struct ObProxy {
    s32 use;            /* 1: go through a proxy */
    u16 port;
    u16 securePort;
    char host[0x100];
    u8 secureHost[0x100];
} ObProxy;

extern char D_0031F870[], D_0031F970[], D_0031FA70[];     /* the connection's password, user name and DHCP host name */
extern char D_0031FB70[], D_0031FB80[], D_0031FC70[];
extern s32 D_0023BC18, D_0023BC1C, D_0023BC20;      /* the fixed gateway, netmask and address */
extern s8 PppRecognize;
extern s8 D_0023BC28;                               /* the kind of connection */
extern s32 D_0023BC2C, D_0023BC30;                  /* the second and first name servers */
extern s8 MyDialType;
extern s8 D_0023BC38;                               /* how the address is got: 0 fixed, 1 DHCP, 2 PPPoE */
extern s16 D_0023BC3C;
extern s32 D_0023BC40;
extern s8 D_0023BC44;
extern s8 D_0023C0B8;                               /* BsProxyUseFlag: 1 use the proxy, 2 and the secure one */
extern char BsProxyUrlstr[0x100], BsProxyUrlstr_S[0x100];
extern char D_005FE0F8[], D_005FE108[];             /* "host:port" formats */

void *memset();
char *strcpy();
int sprintf();
s32 parse_ipv4_string(char *text);

void func_005CD7C0(NetcnfData *config) {
    ObProxy *proxy = (ObProxy *)((u8 *)D_0023C224 + 0xED0);

    D_0023BC44 = 0;
    memset(D_0031FC70, 0, 0x100);
    D_0023BC40 = 0;
    D_0023BC3C = 0;
    memset(D_0031FA70, 0, 0x100);
    memset(D_0031F970, 0, 0x100);
    memset(D_0031F870, 0, 0x100);
    D_0023BC20 = 0;
    D_0023BC1C = 0;
    D_0023BC18 = 0;
    D_0023BC30 = 0;
    D_0023BC2C = 0;
    memset(D_0031FB80, 0, 0xF0);
    memset(D_0031FB70, 0, 0x10);
    MyDialType = 0;
    PppRecognize = 3;
    if (config->dhcp == 1) {
        D_0023BC38 = 1;
        strcpy(D_0031FA70, config->dhcpHostname);
    } else if (config->pppoe == 1) {
        D_0023BC38 = 2;
        strcpy(D_0031F970, config->authName);
        strcpy(D_0031F870, config->authKey);
    } else {
        D_0023BC38 = 0;
        D_0023BC20 = parse_ipv4_string(config->address);
        D_0023BC1C = parse_ipv4_string(config->netmask);
        D_0023BC18 = parse_ipv4_string(config->gateway);
    }
    if (config->dns1Address[0] != 0) {
        D_0023BC30 = parse_ipv4_string(config->dns1Address);
    }
    if (config->dns2Address[0] != 0) {
        D_0023BC2C = parse_ipv4_string(config->dns2Address);
    }
    switch (config->phyConfig) {
    default:
    case 1:
        D_0023BC28 = 0;
        break;
    case 2:
        D_0023BC28 = 1;
        break;
    case 3:
        D_0023BC28 = 0;
        break;
    case 5:
        D_0023BC28 = 3;
        break;
    case 6:
        D_0023BC28 = 4;
        break;
    }
    D_0023C0B8 = 0;
    memset(BsProxyUrlstr, 0, 0x100);
    memset(BsProxyUrlstr_S, 0, 0x100);
    if (proxy->use == 1) {
        D_0023C0B8 = 1;
        sprintf(BsProxyUrlstr, D_005FE0F8, proxy->host, proxy->port);
        if (proxy->secureHost[0] != 0) {
            D_0023C0B8 |= 2;
            sprintf(BsProxyUrlstr_S, D_005FE108, proxy->secureHost, proxy->securePort);
        }
    }
}
