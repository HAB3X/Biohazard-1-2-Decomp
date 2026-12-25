// cc: ee-gcc2.96 -O2 -G8
/* FILE 1 ONLY | libraries > sony > not identified > obj_001265F0.gcc_g8_f1.c */
/* Memory card library (libmc2): the card worker's wait for its next job.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_001265F0.gcc_g8.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

extern int D_0026DDC4[];       /* the card library's job semaphore: its number from the system */

int WaitSema(int sema);

/* Puts the memory card worker to sleep until a job is waiting. The worker (basic_thread) runs beside the game; when
   the game asks for a save, load or other card job, a job starter writes the job down and wakes it (mc2_WakeWorker).
   It waits on the card library's job semaphore (a counter the system keeps: waiting on it sleeps until someone
   signals it).
   Name: worked out from what it does (WaitSema on the card library's job semaphore; basic_thread calls it).
   The game calls it whenever its card worker has finished one job, before every save or load.
   Games: File 1 only.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_001265F0.gcc_g8.c mc2_WaitForJob
void mc2_WaitForJob(void) {
    WaitSema(D_0026DDC4[0]);
}
