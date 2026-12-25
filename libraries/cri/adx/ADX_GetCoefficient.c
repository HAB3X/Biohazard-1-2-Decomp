// cc: ee-gcc2.96 -O2 -G0 -g2
/* BOTH GAMES | libraries > cri > adx > ADX_GetCoefficient.c */
/* CRI ADX: the prediction coefficients of the decoder.
   From a matched decomp.me scratch (decomp.me/scratch/80FgB).
   Words used here: ADX is CRI's way of packing sound to about a quarter of its size; a sound value (a sample) is one
   measurement of the sound wave (tens of thousands make a second); a header is the short description at the front of a
   sound file (its rate, channels, loop points and so on); the decoder (unpacker) turns packed sound data back into
   sound values.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

/* sqrtf stays gcc's built-in here: sqrt.s, then a call of the library's sqrtf when that gives a NaN. */
float sqrtf(float arg);
float cosf(float arg);

#define PI 3.14159265f
#define PI_2 (PI * 2)

/* Works out the two constants of the ADX unpacking formula from the filter frequency in the sound's header (the
   cut-off of ADX's sound filter, in cycles a second) and its sampling rate (sound values a second). ADX stores each
   sound value as its difference from a guess based on the two values before; these constants are the guess's weights.
   The results are whole numbers scaled by 4,096. The game uses it when it sets up an ADX sound (ADXPD_Create,
   ADXPD_SetCoef).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DECOMPME 80FgB.c ADX_GetCoefficient
void ADX_GetCoefficient(int highpass_frequency, int sample_rate, short *coef1_ptr, short *coef2_ptr) {
    float f21, f20;
    float r;

    f21 = sqrtf(2) - cosf((PI_2 * highpass_frequency) / sample_rate);
    f20 = sqrtf(2) - 1.0f;

    r = (f21 - sqrtf((f21 + f20) * (f21 - f20))) / f20;

    *coef1_ptr = 2 * r * 4096; /* the first weight, 2r, times 4,096 */
    *coef2_ptr = -r * r * 4096; /* the second weight, minus r squared, times 4,096 */
}
