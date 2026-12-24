// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 1 JP/US ONLY | libraries > sony > libnetcnfif > copy in netwk > sceNetcnfifGetAddr_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_0027CF38.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese; the USA release also has it. */

extern char D_006B9780[];
extern char buf[];
extern int sceNetcnfifInit(void);
extern int sce_call_rpc(int, int, int);

/* Asks the network settings driver where its copy of the settings record is. Out: the request's result.
   Games: File 1 only.
   Versions: Japanese; the USA release also has it. */
// src: SYPHON src/lib/func_0027CF38.c sceNetcnfifGetAddr
int sceNetcnfifGetAddr(void) {
    int tmp2;

    sceNetcnfifInit();
    tmp2 = sce_call_rpc((int)D_006B9780, (int)buf, 100);
    return tmp2;
}
