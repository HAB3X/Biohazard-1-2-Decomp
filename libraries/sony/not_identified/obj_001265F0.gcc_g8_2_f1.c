// cc: ee-gcc2.96 -O2 -G8
/* FILE 1 ONLY | libraries > sony > not identified > obj_001265F0.gcc_g8_2_f1.c */
/* Memory card library (libmc2): a second copy of the wait on the card library's job semaphore.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_001265F0.gcc_g8.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

extern int D_0026DDC4[];       /* the card library's job semaphore: its number from the system */

int WaitSema(int sema);

/* Waits until the card library's job semaphore is signalled. Its code is the same as mc2_WaitForJob's (a second copy
   the library keeps); the card transfer waits SyncDma and SyncDmaForRead call it, not the worker. A semaphore is a
   counter the system keeps: waiting on it sleeps until someone signals it.
   Name: worked out from what it does (WaitSema on the card library's job semaphore; SyncDma and SyncDmaForRead call it).
   The game reaches it while a save or load moves data to or from the card.
   Games: File 1 only.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_001265F0.gcc_g8.c mc2_WaitForJobSignal
void mc2_WaitForJobSignal(void) {
    WaitSema(D_0026DDC4[0]);
}
