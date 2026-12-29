// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libnetcnfif > copy in netwk > sceNetcnfifAddEntry_f2.c */
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with the author's permission): src/lib/func_0027CB80.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here. Its data stays in the game's data.
   The words these comments use are explained in libraries/README.md. */
char * strcpy(char *, const char *);
#include "sdk/sif.h"
extern sceSifClientData netcnfif_driver; /* the driver's connection record, filled in by sceNetcnfifSetup */
#include "sdk/libnetcnfif.h"
extern NetcnfifRequest buf;
extern int _f_no_decode;
extern int sceNetcnfifInit(void);
extern int sce_call_rpc(sceSifClientData *, NetcnfifRequest *, int);

/* Asks the network settings driver to save a new connection setting. The settings screens call it when the player
   saves a new connection. In: `fname`, the settings file; `type`, the kind (provider or network device); `entry`,
   the setting's name. Out: the request's result.
   Name: from Monster Hunter's symbol table. */
// src: SYPHON src/lib/func_0027CB80.c sceNetcnfifAddEntry
int sceNetcnfifAddEntry(const char *fname, int type, const char *entry) {
    NetcnfifRequest *p;
    /* Wipe the request area and fill it in. The no-unscramble switch goes with it (Sony's driver keeps settings
       files on the card in a scrambled form; while this switch, set by sceNetcnfifSetFNoDecode, is on, the driver
       reads them as they are). */
    sceNetcnfifInit();
    p = &buf;
    strcpy(p->fname, fname);
    p->type = type;
    strcpy(p->name, entry);
    p->noDecode = _f_no_decode;
    return sce_call_rpc(&netcnfif_driver, p, NETCNFIF_REQ_ADD_ENTRY);
}
