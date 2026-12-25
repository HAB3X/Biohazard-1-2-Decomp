// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_iirflt_put_sig.c */
/* CRI ADX encoder: a step of the decoding filter.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   Words used here: a sound value (a sample) is one measurement of the sound wave (tens of thousands make a second); the
   sound player (ADXT) plays one sound from its start to its end.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

typedef struct IirFilt {
    signed char used;   /* 0x00 */
    char rsv1;          /* 0x01 */
    short rsv2;         /* 0x02 */
    short k0;           /* 0x04 */
    short k1;           /* 0x06 */
    short d0;           /* 0x08 */
    short d1;           /* 0x0a */
} IirFilt;

/* Rebuilds one sound value the way the sound player will: the guess from the last two rebuilt values plus the stored
   difference, kept within the 16-bit range, and remembered as the newest. In: `state`, the worker; `input`, the
   difference. Out: the rebuilt value.
   adxsje_calc_rsig calls it for each sound value.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxenc.c iirflt_put_sig
short iirflt_put_sig(IirFilt *state, short input) {
    int value;
    short output;

    if (state != 0) {
        value = ((state->k0 * state->d0 + state->k1 * state->d1) >> 12) + input;
        if (value < 32767) {
            output = value < -32768 ? -32768 : value;
        } else {
            output = 32767;
        }
        state->d1 = state->d0;
        state->d0 = output;
        return output;
    }
    return input;
}
