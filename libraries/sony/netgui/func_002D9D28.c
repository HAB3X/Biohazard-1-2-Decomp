// cc: ee-gcc2.9-991111 -O2
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > netgui > func_002D9D28.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/netcnfif/func_002D9D28.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
void func_001C48E8__as_memset(void *, int, int) __asm__("memset");
extern char buf[];
int sceNetcnfifSetup(void);
void func_001C48E8__as_memset(void *, int, int);


/* Gets the network settings library's request area ready for a new request: takes the lock and wipes the area to
   zeros. Out: the lock step's result.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/sdk/netcnfif/sceNetcnfifInit.c sceNetcnfifInit
int sceNetcnfifInit(void) {
    int result = sceNetcnfifSetup();

    func_001C48E8__as_memset(buf, 0, 0x310);
    return result;
}
