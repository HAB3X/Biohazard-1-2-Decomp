// cc: ee-gcc2.9-991111 -O2
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > netgui > func_002DAC60.c */
/* The netcnfif library's settings record at its defaults: field offsets and names from the library's own debug print
   (PES6's func_002DACD8, same library). Everything unset is zero, the "not given" values are -1 and 0xFF.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "http/types_5.h"
#include "sdk/libnetcnfif.h"

/* match: declared old-style, returning int: the original code treats bzero's result as an int (as an undeclared
   function would be), though bzero itself returns nothing. Declared void, the compiler orders the -1 and 0xFF
   stores differently. In plain words: this odd declaration is what makes the copy come out the same as the game's. */
int bzero();

/* Fills a connection-settings record with its defaults: every text empty and every choice "not chosen". The settings
   screens start a new connection from this. In: `o`, the record (include/sdk/libnetcnfif.h's NetcnfData).
   Called by yn_netcnf_work_to_ifc, yn_netcnf_work_to_dev, yn_netcnf_net_allload, yn_netcnf_magicno_check_sub.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void sceNetcnfifDataInit(NetcnfData *o) {
    /* Clear the whole record (0x1340 = 4,928 bytes): every text empty. */
    bzero(o, sizeof(NetcnfData));
    /* The seven numbered choices: -1, "not chosen". */
    o->ifcType = -1;
    o->mtu = -1;
    o->ifcIdleTimeout = -1;
    o->devType = -1;
    o->phyConfig = -1;
    o->dialingType = -1;
    o->devIdleTimeout = -1;
    /* The one-byte switches: 0xFF, "not chosen", apart from fAuth (0) and auth (4). */
    o->dhcp = 0xFF;
    o->dns1Nego = 0xFF;
    o->dns2Nego = 0xFF;
    o->fAuth = 0;
    o->auth = 4;
    o->pppoe = 0xFF;
    o->prcNego = 0xFF;
    o->accNego = 0xFF;
    o->accmNego = 0xFF;
}
