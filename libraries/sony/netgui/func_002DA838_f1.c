// cc: ee-gcc2.9-991111 -O2
/* FILE 1 JP/US ONLY | libraries > sony > netgui > func_002DA838_f1.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/netcnfif/func_002DA838.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese; the USA release also has it. */
#include "http/types_5.h"

char * func_001C7F58__as_strcpy(char *, const char *) __asm__("strcpy");
extern s32 sceNetcnfifInit(void);
extern s32 sce_call_rpc(void *, void *, s32);

extern s32 _f_no_decode[]; /* 1: read settings files as they are (sceNetcnfifSetFNoDecode) */
#include "sdk/sif.h"
extern sceSifClientData netcnfif_driver; /* the driver's connection record, filled in by sceNetcnfifSetup */
#include "sdk/libnetcnfif.h"
extern NetcnfifRequest buf;

/* Asks the network settings driver whether a saved setting is for an internet provider that needs special handling
   (what the driver does differently for them is not in this code; the driver answers).
   In: `fname`, the settings file; `type`, the kind; `name`, the setting's name. Out: the request's result.
   No C file in the tree calls it.
   Name: from Monster Hunter's symbol table.
   Games: File 1 only.
   Versions: Japanese; the USA release also has it. */
// src: PES6 src/sdk/netcnfif/sceNetcnfifCheckSpecialProvider.c sceNetcnfifCheckSpecialProvider
s32 sceNetcnfifCheckSpecialProvider(char *fname, s32 type, char *name) {
    NetcnfifRequest *entry;
    /* Wipe the request area and fill it in. The no-unscramble switch goes with it (Sony's driver keeps settings
       files on the card in a scrambled form; while this switch, set by sceNetcnfifSetFNoDecode, is on, the driver
       reads them as they are). */
    sceNetcnfifInit();
    entry = &buf;
    func_001C7F58__as_strcpy(entry->fname, fname);
    entry->type = type;
    func_001C7F58__as_strcpy(entry->name, name);
    buf.noDecode = _f_no_decode[0];
    return sce_call_rpc(&netcnfif_driver, &buf, NETCNFIF_REQ_CHECK_SPECIAL_PROVIDER);
}
