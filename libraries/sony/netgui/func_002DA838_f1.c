// cc: ee-gcc2.9-991111 -O2
/* FILE 1 JP/US ONLY | libraries > sony > netgui > func_002DA838_f1.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/netcnfif/func_002DA838.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese; the USA release also has it. */
#include "http/types_5.h"

s8 * func_001C7F58__as_strcpy(s8 *, s8 *) __asm__("strcpy");
extern s32 sceNetcnfifInit(void);
extern s32 sce_call_rpc(void *, void *, s32);

extern s32 _f_no_decode[];
extern char D_006B9780[];
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s8 unk10[0x100];
    s8 unk110[0x100];
} NetcnfifArg;
extern NetcnfifArg buf;

/* Asks the network settings driver whether a saved setting is for an internet provider that needs special handling
   (request 10). In: the settings file, the kind, and the entry's name. Out: the request's result.
   Games: File 1 only.
   Versions: Japanese; the USA release also has it. */
// src: PES6 src/sdk/netcnfif/sceNetcnfifCheckSpecialProvider.c sceNetcnfifCheckSpecialProvider
s32 sceNetcnfifCheckSpecialProvider(s8 *arg0, s32 arg1, s8 *arg2) {
    NetcnfifArg *entry;
    sceNetcnfifInit();
    entry = &buf;
    func_001C7F58__as_strcpy(entry->unk10, arg0);
    entry->unk8 = arg1;
    func_001C7F58__as_strcpy(entry->unk110, arg2);
    buf.unk4 = _f_no_decode[0];
    return sce_call_rpc(D_006B9780, &buf, 0xA);
}
