// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libnetcnfif > copy in netwk > sceNetcnfifSetEnv.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_0027CFE8.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "sdk/sif.h"
extern sceSifClientData netcnfif_driver; /* the driver's connection record, filled in by sceNetcnfifSetup */
#include "sdk/libnetcnfif.h"
extern NetcnfifRequest buf;
extern int _f_no_decode;
extern int sceNetcnfifInit(void);
extern int sce_call_rpc(sceSifClientData *, NetcnfifRequest *, int);

/* Asks the network settings driver to make the loaded settings the ones the network uses, so the console can go online
   with them. In: `type`, the kind of setting. Out: the request's result.
   No C file in the tree calls it.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: SYPHON src/lib/func_0027CFE8.c sceNetcnfifSetEnv
int sceNetcnfifSetEnv(int type) {
    /* Wipe the request area; send the kind and the no-unscramble switch (Sony's driver keeps settings files on the
       card in a scrambled form; while this switch, set by sceNetcnfifSetFNoDecode, is on, it reads them as they
       are). */
    sceNetcnfifInit();
    buf.type = type;
    buf.noDecode = _f_no_decode;
    return sce_call_rpc(&netcnfif_driver, &buf, NETCNFIF_REQ_SET_ENV);
}
