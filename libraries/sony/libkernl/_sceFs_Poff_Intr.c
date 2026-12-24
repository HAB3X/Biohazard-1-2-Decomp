// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > _sceFs_Poff_Intr.c */
/* From Sly 2's decomp (Komasia/sly2-decomp, used with the author's permission): src/lib/_sceFs_Poff_Intr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define D_0044BE40 sceCbPoff_Gp

typedef struct { void (*func)(void *); void *arg; } PoffCb;
extern void *D_0044BE40;

/* Runs when the second processor reports that the player pressed the console's power button. Calls the function the
   game registered for that, so the game can finish saving or close files before the power goes.
   In: `pkt`, the message (not used); `cb`, the registered function and the value to hand it.
   Games: Both games.
   Versions: Japanese. */
// src: SLY2 src/lib/_sceFs_Poff_Intr.c _sceFs_Poff_Intr
void _sceFs_Poff_Intr(void *pkt, PoffCb *cb) {
    void (*f)(void *) = cb->func;
    /* If a function is registered, call it with the game's data base register in place, then put the register back. */
    if (f) {
        void *gp;
        __asm__ volatile("move %0, $gp\n\tlw $gp, %1" : "=&r"(gp) : "m"(D_0044BE40));
        f(cb->arg);
        __asm__ volatile("move $gp, %0" : : "r"(gp));
    }
    /* End of a signal handler: allow interruptions again. */
    __asm__ volatile("sync");
    __asm__ volatile("ei");
}
