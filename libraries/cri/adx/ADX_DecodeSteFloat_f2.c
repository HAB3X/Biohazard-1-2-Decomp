// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > ADX_DecodeSteFloat_f2.c */
/* From a matched decomp.me scratch (decomp.me/scratch/F2byP): F2byP.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   Words used here: ADX is CRI's way of packing sound to about a quarter of its size; a channel is one track of a sound,
   such as the left or the right; the decoder (unpacker) turns packed sound data back into sound values.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

typedef signed char Sint8;
typedef short Sint16;
typedef int Sint32;

Sint32 ADX_DecodeSteFloatAsMono(Sint8 *ibuf, Sint32 nblk, Sint16 *obuf_l, Sint16 *dly_l, Sint16 *obuf_r, Sint16 *dly_r,
                                Sint16 k0, Sint16 k1);
Sint32 ADX_DecodeSteFloatAsSte(Sint8 *ibuf, Sint32 nblk, Sint16 *obuf_l, Sint16 *dly_l, Sint16 *obuf_r, Sint16 *dly_r,
                               Sint16 k0, Sint16 k1);

extern Sint32 adx_decode_output_mono_flag;

/* Unpacks blocks of two-channel ADX sound: to two channels, or mixed down to one when the library's "mono output"
   switch is on. In: `ibuf`, `nblk`, the packed blocks; the output and carry-over memory for left and right; `k0`,
   `k1`, the unpacking formula's two constants. Out: the blocks done. No function in the game calls it by name.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME F2byP.c ADX_DecodeSteFloat
Sint32 ADX_DecodeSteFloat(Sint8 *ibuf, Sint32 nblk, Sint16 *obuf_l, Sint16 *dly_l, Sint16 *obuf_r, Sint16 *dly_r,
                          Sint16 k0, Sint16 k1)  {
    if (adx_decode_output_mono_flag == 0) {
        return ADX_DecodeSteFloatAsSte(ibuf, nblk, obuf_l, dly_l, obuf_r, dly_r, k0, k1);
    }
    return ADX_DecodeSteFloatAsMono(ibuf, nblk, obuf_l, dly_l, obuf_r, dly_r, k0, k1);
}
