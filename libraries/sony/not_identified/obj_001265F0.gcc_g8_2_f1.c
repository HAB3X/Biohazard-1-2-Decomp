// cc: ee-gcc2.96 -O2 -G8
/* FILE 1 ONLY | libraries > sony > not identified > obj_001265F0.gcc_g8_2_f1.c */
/* Memory card library (libmc2): waiting for the semaphore of its requests, a second copy.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_001265F0.gcc_g8.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

extern int D_0026DDC4[];       /* the semaphore's ID */

int WaitSema(int sema);

/* Lets go of the lock on the C library's memory pool.
   Games: File 1 only.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_001265F0.gcc_g8.c wait_libmc2_shared_work_dispatch_semaphore_second_entry
void wait_libmc2_shared_work_dispatch_semaphore_second_entry(void) {
    WaitSema(D_0026DDC4[0]);
}
