// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 1 JP/US ONLY | libraries > sony > libnetcnfif > copy in netwk > sceNetcnfifDeleteAll_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_0027CE58.c (the same request with another number).
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese; the USA release also has it. */
void Libc_Strcpy__as_strcpy(char *, const char *) __asm__("strcpy");
typedef struct { char pad[0x24]; int serve; char pad2[0x18]; } RpcCd;
extern RpcCd netcnfif_driver; /* the driver's connection record, filled in by sceNetcnfifSetup */
#include "sdk/libnetcnfif.h"
extern NetcnfifRequest buf; /* the request area; the path goes in its fname, 0x10 bytes in */
extern int sceNetcnfifInit(void);
extern int sce_call_rpc(RpcCd *, NetcnfifRequest *, int);

/* Asks the network settings driver (a helper program on the console's second processor, the IOP) to delete every
   saved network setting in the settings file `name` (request 7). The driver is first made ready if it is not. In:
   `name`, the path the request works on. Out: the driver's answer.
   No C file in the tree calls it. Name: from Monster Hunter's symbol table.
   Games: File 1 only.
   Versions: Japanese; the USA release also has it. */
// src: SYPHON src/lib/func_0027CE58.c sceNetcnfifCheckAdditionalAT (with another request number)
int sceNetcnfifDeleteAll(const char *name) {
    NetcnfifRequest *p;
    /* Wipe the request area, put the path in and send the request. */
    sceNetcnfifInit();
    p = &buf;
    Libc_Strcpy__as_strcpy(p->fname, name);
    return sce_call_rpc(&netcnfif_driver, p, NETCNFIF_REQ_DELETE_ALL);  /* the donor's copy sends 9 */
}
