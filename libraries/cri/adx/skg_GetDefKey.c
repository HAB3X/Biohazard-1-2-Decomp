// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > skg_GetDefKey.c */
/* CRI ADX key module SKG, the copy the sound decoder (ADXB) uses; the copy for the sound encoder (ADXSJE) is ADXKEY, in
   adxenc_1.c. Here: the default key. From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's
   permission): src/cri/skg.c. Words used here: a scrambled sound needs its key text to unpack, a guard against copying.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define CRI_MW D_0021B7E0

extern int skg_init_count;
extern const char CRI_MW[];    /* "CRI-MW" */

int SKG_Init(void);
int SKG_GenerateKey(const char *str, int len, unsigned short *k0, unsigned short *k1, unsigned short *k2);

/* Gives the key used for scrambled sounds (sound stored mixed up as a guard against copying) when the game set no key
   text: the one made from the text "CRI-MW". Out: 0. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/skg.c SKG_GetDefKey
int SKG_GetDefKey(unsigned short *k0, unsigned short *k1, unsigned short *k2) {
    if (skg_init_count == 0) {
        SKG_Init();
    }
    SKG_GenerateKey(CRI_MW, 6, k0, k1, k2);
    return 0;
}
