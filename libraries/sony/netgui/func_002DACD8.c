// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > netgui > func_002DACD8.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/netcnfif/func_002DACD8.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "sdk/libnetcnfif.h"
#define printf scePrintf

extern void printf(const char *, ...);

/* Prints every field of a connection-settings record to the developer's debug screen: addresses, phone numbers, user
   name and the choices. A player never sees it. In: `p`, the record (include/sdk/libnetcnfif.h's NetcnfData, where each
   field is explained).
   No C file in the tree calls it.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/sdk/netcnfif/sceNetcnfifDataDump.c sceNetcnfifDataDump
void sceNetcnfifDataDump(NetcnfData *p) {
    printf("-----------------------\n");
    printf("attach_ifc       : \"%s\"\n", p->attachIfc);
    printf("attach_dev       : \"%s\"\n", p->attachDev);
    printf("dhcp_host_name   : \"%s\"\n", p->dhcpHostname);
    printf("address          : \"%s\"\n", p->address);
    printf("netmask          : \"%s\"\n", p->netmask);
    printf("gateway          : \"%s\"\n", p->gateway);
    printf("dns1_address     : \"%s\"\n", p->dns1Address);
    printf("dns2_address     : \"%s\"\n", p->dns2Address);
    printf("phone_numbers1   : \"%s\"\n", p->phoneNumbers[0]);
    printf("phone_numbers2   : \"%s\"\n", p->phoneNumbers[1]);
    printf("phone_numbers3   : \"%s\"\n", p->phoneNumbers[2]);
    printf("auth_name        : \"%s\"\n", p->authName);
    printf("auth_key         : \"%s\"\n", p->authKey);
    printf("peer_name        : \"%s\"\n", p->peerName);
    printf("vendor           : \"%s\"\n", p->vendor);
    printf("product          : \"%s\"\n", p->product);
    printf("chat_additional  : \"%s\"\n", p->chatAdditional);
    printf("outside_number   : \"%s\"\n", p->outsideNumber);
    printf("outside_delay    : \"%s\"\n", p->outsideDelay);
    printf("ifc_type         : \"%d\"\n", p->ifcType);
    printf("mtu              : \"%d\"\n", p->mtu);
    printf("ifc_idle_timeout : \"%d\"\n", p->ifcIdleTimeout);
    printf("dev_type         : \"%d\"\n", p->devType);
    printf("phy_config       : \"%d\"\n", p->phyConfig);
    printf("dialing_type     : \"%d\"\n", p->dialingType);
    printf("dev_idle_timeout : \"%d\"\n", p->devIdleTimeout);
    printf("dhcp             : \"%d\"\n", p->dhcp);
    printf("dns1_nego        : \"%d\"\n", p->dns1Nego);
    printf("dns2_nego        : \"%d\"\n", p->dns2Nego);
    printf("f_auth           : \"%d\"\n", p->fAuth);
    printf("auth             : \"%d\"\n", p->auth);
    printf("pppoe            : \"%d\"\n", p->pppoe);
    printf("prc_nego         : \"%d\"\n", p->prcNego);
    printf("acc_nego         : \"%d\"\n", p->accNego);
    printf("accm_nego        : \"%d\"\n", p->accmNego);
    printf("-----------------------\n");
}
