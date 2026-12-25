// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adx_xpnd_f2.c */
/* CRI ADX expander (ADXPD): starting the library.
   From fzero-gx-decomp (CC0): src/dol/adx/adx_xpnd.c.
   Words used here: ADX is CRI's way of packing sound to about a quarter of its size.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define ADXPD_Init initialize_sixteen_ADX_predictor_context_pool_candidate

typedef struct AdxXpndParams {
    int channel_count;
    const signed char *input;
    int num_blocks;
    short *output_left;
    short *output_right;
} AdxXpndParams;

typedef struct AdxXpnd {
    int used;
    int index;
    int mode;
    int status;
    int num_decoded_blocks;
    AdxXpndParams params;
    short delay[2][2];
    short coefficients[2];
    short random_state;
    short random_multiplier;
    short random_increment;
    short reserved;
} AdxXpnd;

extern AdxXpnd adxpd_obj[16];

extern void *memset(void *destination, int value, unsigned long size);

/* Starts the workers that expand packed ADX data: clears all 16 records.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/dol/adx/adx_xpnd.c fn_8004E4AC (the same bytes as this function, under the donor's name)
void ADXPD_Init(void) {
    memset(adxpd_obj, 0, sizeof(adxpd_obj));
}
