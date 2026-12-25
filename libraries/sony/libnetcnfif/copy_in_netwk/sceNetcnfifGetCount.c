// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libnetcnfif > copy in netwk > sceNetcnfifGetCount.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_0027C628.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
void Libc_Strcpy__as_strcpy(char *, const char *) __asm__("strcpy");
typedef struct { char pad[0x24]; int serve; char pad2[0x18]; } RpcCd;
extern RpcCd netcnfif_driver; /* the driver's connection record, filled in by sceNetcnfifSetup */
#include "sdk/libnetcnfif.h"
extern NetcnfifRequest buf;
extern int sceNetcnfifInit(void);
extern int sce_call_rpc(RpcCd *, NetcnfifRequest *, int);
extern void Libc_Strcpy__as_strcpy(char *, const char *);

/* Asks how many saved connection settings of one kind there are. The settings screens use it to size their list.
   In: `fname`, the settings file; `type`, the kind. Out: the request's result; the count itself is collected with
   sceNetcnfifGetResult once the answer is in.
   Called by yn_netcnf_get_num, sceNetcnfifLoadEntryAuto.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: SYPHON src/lib/func_0027C628.c sceNetcnfifGetCount
int sceNetcnfifGetCount(const char *fname, int type) {
    NetcnfifRequest *p;
    /* Wipe the request area, fill in the file and the kind, and send it. */
    sceNetcnfifInit();
    p = &buf;
    Libc_Strcpy__as_strcpy(p->fname, fname);
    p->type = type;
    return sce_call_rpc(&netcnfif_driver, p, NETCNFIF_REQ_GET_COUNT);
}
