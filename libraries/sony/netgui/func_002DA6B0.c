// cc: ee-gcc2.9-991111 -O2
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > netgui > func_002DA6B0.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/netcnfif/func_002DA6B0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "netgui/netcnf_string_request.h"

/* Asks the network settings driver to mark one saved connection setting as the last one used, so it comes first
   next time. In: `fname`, the settings file; `type`, the kind; `name`, the setting's name. Out: the request's
   result.
   No C file in the tree calls it.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/sdk/netcnfif/sceNetcnfifSetLatestEntry.c sceNetcnfifSetLatestEntry
s32 sceNetcnfifSetLatestEntry(const char *fname, s32 type, const char *name) {
    return sendNetcnfStringRequest(fname, type, name, NETCNFIF_REQ_SET_LATEST_ENTRY);
}
