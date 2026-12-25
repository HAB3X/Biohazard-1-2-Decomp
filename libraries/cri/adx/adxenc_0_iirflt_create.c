// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_iirflt_create.c */
/* CRI ADX encoder: taking a decoding filter.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   Words used here: a sound value (a sample) is one measurement of the sound wave (tens of thousands make a second); a
   channel is one track of a sound, such as the left or the right; the sound player (ADXT) plays one sound from its
   start to its end.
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

IirFilt adxsje_iirflt_obj[16] = {0};

/* Finds a free "rebuild" worker among 16. (It rebuilds each sound value the way the sound player will, so the packer
   can check its work.) Out: the worker, or 0.
   pflt_create calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxenc.c iirflt_create
IirFilt *iirflt_create(void) {
    IirFilt *entry;
    int i;

    /* @bug: nothing marks an entry as taken, so this is always the first one and both channels share it. */
    for (i = 0; i < 16; i++) {
        entry = &adxsje_iirflt_obj[i];
        if (entry->used == 0) {
            break;
        }
    }
    if (i < 16) {
        return entry;
    }
    return 0;
}
