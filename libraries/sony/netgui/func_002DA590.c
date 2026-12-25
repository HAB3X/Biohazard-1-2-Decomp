// cc: ee-gcc2.9-991111 -O2
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > netgui > func_002DA590.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/netcnfif/func_002DA590.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "http/m2c.h"
#include "sdk/libnetcnfif.h"

M2C_UNK func_001C7F58__as_strcpy(void *, s32) __asm__("strcpy");
M2C_UNK func_001C7F58__as_strcpy(void *, s32);
extern s32 sceNetcnfifInit(void);
M2C_UNK sce_call_rpc(M2C_UNK *, M2C_UNK *, M2C_UNK);
extern char _f_no_decode[];
#include "sdk/sif.h"
extern sceSifClientData netcnfif_driver;
extern char buf[];


/* Asks the network settings driver to change a saved connection setting (request 4). In: `fname`, the settings file;
   `type`, the kind; `name`, the entry's name; `newName`, its new name. Out: nothing; the answer is collected later
   with sceNetcnfifSync and sceNetcnfifGetResult. No C file in the tree calls it.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/sdk/netcnfif/sceNetcnfifEditEntry.c sceNetcnfifEditEntry
void sceNetcnfifEditEntry(s32 fname, s32 type, s32 name, s32 newName) {
    s32 *newNamePtr;
    s8 *typeField;
    char *request;
    /* Fill in the request area (NetcnfifRequest in include/sdk/libnetcnfif.h): the kind 8 bytes in (type), the file
       0x10 in (fname), the entry's name 0x110 in (name), the new name 0x210 in (name2), and the no-unscramble switch 4
       bytes in (noDecode: a copy of _f_no_decode, 1 when saved settings are not scrambled). Then send it as request 4.
       match: the raw byte counts, `- -0x210` (the same as + 0x210) and reading `newName` through its address are the
       only spelling found that gives the game's exact code; the member names do not. */
    sceNetcnfifInit();
    request = buf;
    func_001C7F58__as_strcpy(((void *)request) + 0x10, fname);
    typeField = ((s8 *)((void *)request)) + 8;
    *((s32 *)typeField) = type;
    func_001C7F58__as_strcpy(((void *)buf) + 0x110, name);
    newNamePtr = &newName;
    func_001C7F58__as_strcpy(((void *)request) - -0x210, *newNamePtr);
    *((s32 *)(((s8 *)((void *)buf)) + 4)) = (s32)(*((s32 *)_f_no_decode));
    sce_call_rpc(&netcnfif_driver, (void *)request, NETCNFIF_REQ_EDIT_ENTRY);
}
