// cc: ee-gcc2.9-991111 -O2
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > netgui > func_002DA590.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/netcnfif/func_002DA590.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "http/m2c.h"

M2C_UNK func_001C7F58__as_strcpy(void *, s32) __asm__("strcpy");
M2C_UNK func_001C7F58__as_strcpy(void *, s32);
extern s32 sceNetcnfifInit(void);
M2C_UNK sce_call_rpc(M2C_UNK *, M2C_UNK *, M2C_UNK);
extern char _f_no_decode[];
extern char D_006B9780[];
extern char buf[];


/* Asks the network settings driver to change a saved connection setting (request 4). In: `fname`, the settings file;
   `type`, the kind; `name`, the entry's name; `newName`, its new name. Out: nothing; the answer is collected later
   with sceNetcnfifSync and sceNetcnfifGetResult.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/sdk/netcnfif/sceNetcnfifEditEntry.c sceNetcnfifEditEntry
void sceNetcnfifEditEntry(s32 fname, s32 type, s32 name, s32 newName) {
    s32 *newNamePtr;
    s8 *typeField;
    char *request;
    /* Fill in the request area: the kind 8 bytes in, the file 0x10 in, the entry's name 0x110 in, the new name 0x210
       in (`- -0x210` is +0x210, written that way because it gives the game's exact code), and the no-unscramble switch (_f_no_decode: 1 when saved
       settings are not encoded) 4 bytes in. Then send it as request 4. */
    sceNetcnfifInit();
    request = buf;
    func_001C7F58__as_strcpy(((void *)request) + 0x10, fname);
    typeField = ((s8 *)((void *)request)) + 8;
    *((s32 *)typeField) = type;
    func_001C7F58__as_strcpy(((void *)buf) + 0x110, name);
    newNamePtr = &newName;
    func_001C7F58__as_strcpy(((void *)request) - -0x210, *newNamePtr);
    *((s32 *)(((s8 *)((void *)buf)) + 4)) = (s32)(*((s32 *)_f_no_decode));
    sce_call_rpc((void *)D_006B9780, (void *)request, 4);
}
