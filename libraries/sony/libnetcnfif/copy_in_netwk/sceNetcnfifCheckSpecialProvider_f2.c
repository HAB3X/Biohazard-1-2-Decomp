// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libnetcnfif > copy in netwk > sceNetcnfifCheckSpecialProvider_f2.c */
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with the author's permission): src/lib/func_0027CEB0.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here. Its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
char * Libc_Strcpy__as_strcpy(char *, const char *) __asm__("strcpy");
#include "sdk/sif.h"
extern sceSifClientData netcnfif_driver; /* the driver's connection record, filled in by sceNetcnfifSetup */
#include "sdk/libnetcnfif.h"
extern NetcnfifRequest buf;
extern int _f_no_decode;
extern int sceNetcnfifInit(void);
extern int sce_call_rpc(sceSifClientData *, NetcnfifRequest *, int);

/* Asks the network settings driver whether a saved setting is for one of the internet providers that need special
   handling (what the driver does differently for them is not in this code; the driver answers). In: `fname`, the
   settings file; `type`, the kind; `entry`, the setting's name. Out: the request's result.
   No C file in the tree calls it.
   Name: from Monster Hunter's symbol table.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_0027CEB0.c sceNetcnfifCheckSpecialProvider
int sceNetcnfifCheckSpecialProvider(const char *fname, int type, const char *entry) {
    NetcnfifRequest *p;
    /* Wipe the request area and fill it in. The no-unscramble switch goes with it (Sony's driver keeps settings
       files on the card in a scrambled form; while this switch, set by sceNetcnfifSetFNoDecode, is on, the driver
       reads them as they are). */
    sceNetcnfifInit();
    p = &buf;
    Libc_Strcpy__as_strcpy(p->fname, fname);
    p->type = type;
    Libc_Strcpy__as_strcpy(p->name, entry);
    p->noDecode = _f_no_decode;
    return sce_call_rpc(&netcnfif_driver, p, NETCNFIF_REQ_CHECK_SPECIAL_PROVIDER);
}
