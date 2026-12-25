// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libnetcnfif > copy in netwk > sceNetcnfifGetList.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_0027C690.c.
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

/* Asks for the list of saved connection settings of one kind, to show on the settings screen. In: `fname`, the
   settings file; `type`, the kind; `dest`, where the list goes; `count`, how many entries it holds. Out: the
   request's result.
   Called by yn_netcnf_get_list, sceNetcnfifLoadEntryAuto.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: SYPHON src/lib/func_0027C690.c sceNetcnfifGetList
int sceNetcnfifGetList(const char *fname, int type, int dest, int count) {
    NetcnfifRequest *p = &buf;
    /* Wipe the request area, fill it in and send it. */
    sceNetcnfifInit();
    Libc_Strcpy__as_strcpy(p->fname, fname);
    p->data = count;
    p->type = type;
    p->addr = dest;
    return sce_call_rpc(&netcnfif_driver, p, NETCNFIF_REQ_GET_LIST);
}
