// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxf_0_adxf_wait_1ms.c */
/* CRI ADXF: a short wait.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

/* Waits a short while by counting to 50,000; about a thousandth of a second, going by its name.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c adxf_wait_1ms
void adxf_wait_1ms(void) {
    int i;
    for (i = 0; i < 50000; i++) {
    }
}
