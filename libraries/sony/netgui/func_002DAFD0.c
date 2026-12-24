// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > netgui > func_002DAFD0.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/netcnfif/func_002DAFD0.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
extern int g_sema_callrpc;
int DIntr(void);
void EIntr(void);
void DeleteSema(int);


/* Deletes the lock that keeps requests to the network settings driver one at a time. Out: 0.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/sdk/netcnfif/sce_delete_sema.c sce_delete_sema
int sce_delete_sema(void) {
    /* With interruptions off, take the lock's number and mark it gone; then delete it. */
    int intr = DIntr();
    int sema = g_sema_callrpc;

    g_sema_callrpc = -1;
    if (intr) {
        EIntr();
    }
    if (sema >= 0) {
        DeleteSema(sema);
    }
    return 0;
}
