// cc: ee-gcc2.96 -O2 -G8
/* FILE 1 ONLY | libraries > sony > not identified > obj_001265F0.gcc_g8_1_f1.c */
/* Memory card library (libmc2): waking the card worker for a new job.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_001265F0.gcc_g8.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

extern int D_0026DDC4[];       /* the card library's job semaphore: its number from the system */

int SignalSema(int sema);

/* Wakes the memory card worker so it picks up the job just written down. Every sceMc2...Async job starter calls it
   last. It signals the card library's job semaphore (a counter the system keeps: waiting on it sleeps until someone
   signals it), which ends the worker's wait in mc2_WaitForJob.
   Name: worked out from what it does (SignalSema on the card library's job semaphore).
   The game calls it each time it starts a save, a load or another card job.
   Games: File 1 only.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_001265F0.gcc_g8.c mc2_WakeWorker
void mc2_WakeWorker(void) {
    SignalSema(D_0026DDC4[0]);
}
