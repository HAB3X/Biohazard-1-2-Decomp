// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_ADXKEY_GetDefKey.c */
/* CRI ADX keys (SKG): the default key.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   Words used here: a scrambled sound needs its key text to unpack, a guard against copying.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define ADXKEY_GenerateKey SKG_GenerateKey
#define ADXKEY_GetDefKey derive_default_adxb_key_triple_from_six_owned_cri_mw_bytes
#define ADXKEY_Init increment_adxb_key_module_reference_word_without_setup
#define CRI_MW D_0021B7E0
#define adxkey_init_cnt skg_init_count

extern int adxkey_init_cnt;
extern const char CRI_MW[];    /* "CRI-MW" */

int ADXKEY_Init(void);
int ADXKEY_GenerateKey(const char *str, int len, unsigned short *k0, unsigned short *k1, unsigned short *k2);

/* Gives the key used for scrambled sounds when the game set none: the one made from the text "CRI-MW". Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxenc.c ADXKEY_GetDefKey
int ADXKEY_GetDefKey(unsigned short *k0, unsigned short *k1, unsigned short *k2) {
    if (adxkey_init_cnt == 0) {
        ADXKEY_Init();
    }
    ADXKEY_GenerateKey(CRI_MW, 6, k0, k1, k2);
    return 0;
}
