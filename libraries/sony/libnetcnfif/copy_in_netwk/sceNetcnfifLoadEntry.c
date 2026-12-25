// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libnetcnfif > copy in netwk > sceNetcnfifLoadEntry.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_0027C720.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
char * Libc_Strcpy__as_strcpy(char *, const char *) __asm__("strcpy");
#include "sdk/sif.h"
extern sceSifClientData netcnfif_driver; /* the driver's connection record, filled in by sceNetcnfifSetup */
#include "sdk/libnetcnfif.h"
extern NetcnfifRequest buf;
extern int _f_no_decode;
extern int sceNetcnfifInit(void);
extern int sce_call_rpc(sceSifClientData *, NetcnfifRequest *, int);
extern char *Libc_Strcpy__as_strcpy(char *, const char *);

/* Asks the network settings driver to load one saved connection setting. The settings screens call it when the player
   picks a connection. In: `fname`, the settings file; `type`, the kind; `entry`, the setting's name; `dest`, where
   the loaded setting goes. Out: the request's result.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: SYPHON src/lib/func_0027C720.c sceNetcnfifLoadEntry
int sceNetcnfifLoadEntry(const char *fname, int type, const char *entry, int dest) {
    NetcnfifRequest *p;
    /* Wipe the request area and fill it in. The no-unscramble switch goes with it (Sony's driver keeps settings
       files on the card in a scrambled form; while this switch, set by sceNetcnfifSetFNoDecode, is on, the driver
       reads them as they are). */
    sceNetcnfifInit();
    p = &buf;
    Libc_Strcpy__as_strcpy(p->fname, fname);
    p->type = type;
    Libc_Strcpy__as_strcpy(p->name, entry);
    p->addr = dest;
    p->noDecode = _f_no_decode;
    return sce_call_rpc(&netcnfif_driver, p, NETCNFIF_REQ_LOAD_ENTRY);
}
