// cc: ee-gcc2.9-991111 -O2
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > netgui > func_002DA630.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/netcnfif/func_002DA630.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md. */
#include "netgui/netcnf_string_request.h"

/* Asks the network settings driver to delete one saved connection setting. The settings screens call it when the
   player deletes a connection. In: `fname`, the settings file; `type`, the kind; `name`, the setting's name. Out: the
   request's result.
   Name: from Monster Hunter's symbol table. */
// src: PES6 src/sdk/netcnfif/sceNetcnfifDeleteEntry.c sceNetcnfifDeleteEntry
s32 sceNetcnfifDeleteEntry(const char *fname, s32 type, const char *name) {
    return sendNetcnfStringRequest(fname, type, name, NETCNFIF_REQ_DELETE_ENTRY);
}
