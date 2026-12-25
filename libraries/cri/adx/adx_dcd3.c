// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adx_dcd3.c */
/* From Resident Evil Code: Veronica X's decomp (recvx-decomp, MIT licence: see LICENSE):
   src/cri/mwlib/ee/lib/libadxe/adx_dcd3.c. The functions below compile to the same bytes as Outbreak's. Their names
   stay in the code. Everything else of the file is a declaration here. Words used here: ADX is CRI's way of packing
   sound to about a quarter of its size; a sound value (a sample) is one measurement of the sound wave (tens of
   thousands make a second); a channel is one track of a sound, such as the left or the right; a header is the short
   description at the front of a sound file (its rate, channels, loop points and so on); the decoder (unpacker) turns
   packed sound data back into sound values. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

typedef signed char Sint8;
typedef unsigned char Uint8;
typedef signed short Sint16;
typedef unsigned short Uint16;
typedef signed int Sint32;
typedef unsigned int Uint32;
typedef float Float32;

/* Reads the two-byte number at p with its bigger byte first (the order ADX stores a block's scale in).
   Code note: written as the second byte joined to the first moved up, only so it rebuilds the game's exact bytes. */
#define LOAD_BE16(p) ((Uint16)(((Uint8 *)(p))[1] | ((*(Uint16 *)(p) << 8) & 0xFF00)))

const Float32 AdxQtblFloat0[256] = {
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    65536.0f, 65536.0f, 65536.0f, 65536.0f, 65536.0f, 65536.0f, 65536.0f, 65536.0f,
    65536.0f, 65536.0f, 65536.0f, 65536.0f, 65536.0f, 65536.0f, 65536.0f, 65536.0f,
    131072.0f, 131072.0f, 131072.0f, 131072.0f, 131072.0f, 131072.0f, 131072.0f, 131072.0f,
    131072.0f, 131072.0f, 131072.0f, 131072.0f, 131072.0f, 131072.0f, 131072.0f, 131072.0f,
    196608.0f, 196608.0f, 196608.0f, 196608.0f, 196608.0f, 196608.0f, 196608.0f, 196608.0f,
    196608.0f, 196608.0f, 196608.0f, 196608.0f, 196608.0f, 196608.0f, 196608.0f, 196608.0f,
    262144.0f, 262144.0f, 262144.0f, 262144.0f, 262144.0f, 262144.0f, 262144.0f, 262144.0f,
    262144.0f, 262144.0f, 262144.0f, 262144.0f, 262144.0f, 262144.0f, 262144.0f, 262144.0f,
    327680.0f, 327680.0f, 327680.0f, 327680.0f, 327680.0f, 327680.0f, 327680.0f, 327680.0f,
    327680.0f, 327680.0f, 327680.0f, 327680.0f, 327680.0f, 327680.0f, 327680.0f, 327680.0f,
    393216.0f, 393216.0f, 393216.0f, 393216.0f, 393216.0f, 393216.0f, 393216.0f, 393216.0f,
    393216.0f, 393216.0f, 393216.0f, 393216.0f, 393216.0f, 393216.0f, 393216.0f, 393216.0f,
    458752.0f, 458752.0f, 458752.0f, 458752.0f, 458752.0f, 458752.0f, 458752.0f, 458752.0f,
    458752.0f, 458752.0f, 458752.0f, 458752.0f, 458752.0f, 458752.0f, 458752.0f, 458752.0f,
    -524288.0f, -524288.0f, -524288.0f, -524288.0f, -524288.0f, -524288.0f, -524288.0f, -524288.0f,
    -524288.0f, -524288.0f, -524288.0f, -524288.0f, -524288.0f, -524288.0f, -524288.0f, -524288.0f,
    -458752.0f, -458752.0f, -458752.0f, -458752.0f, -458752.0f, -458752.0f, -458752.0f, -458752.0f,
    -458752.0f, -458752.0f, -458752.0f, -458752.0f, -458752.0f, -458752.0f, -458752.0f, -458752.0f,
    -393216.0f, -393216.0f, -393216.0f, -393216.0f, -393216.0f, -393216.0f, -393216.0f, -393216.0f,
    -393216.0f, -393216.0f, -393216.0f, -393216.0f, -393216.0f, -393216.0f, -393216.0f, -393216.0f,
    -327680.0f, -327680.0f, -327680.0f, -327680.0f, -327680.0f, -327680.0f, -327680.0f, -327680.0f,
    -327680.0f, -327680.0f, -327680.0f, -327680.0f, -327680.0f, -327680.0f, -327680.0f, -327680.0f,
    -262144.0f, -262144.0f, -262144.0f, -262144.0f, -262144.0f, -262144.0f, -262144.0f, -262144.0f,
    -262144.0f, -262144.0f, -262144.0f, -262144.0f, -262144.0f, -262144.0f, -262144.0f, -262144.0f,
    -196608.0f, -196608.0f, -196608.0f, -196608.0f, -196608.0f, -196608.0f, -196608.0f, -196608.0f,
    -196608.0f, -196608.0f, -196608.0f, -196608.0f, -196608.0f, -196608.0f, -196608.0f, -196608.0f,
    -131072.0f, -131072.0f, -131072.0f, -131072.0f, -131072.0f, -131072.0f, -131072.0f, -131072.0f,
    -131072.0f, -131072.0f, -131072.0f, -131072.0f, -131072.0f, -131072.0f, -131072.0f, -131072.0f,
    -65536.0f, -65536.0f, -65536.0f, -65536.0f, -65536.0f, -65536.0f, -65536.0f, -65536.0f,
    -65536.0f, -65536.0f, -65536.0f, -65536.0f, -65536.0f, -65536.0f, -65536.0f, -65536.0f,
};

const Float32 AdxQtblFloat1[256] = {
    0.0f, 65536.0f, 131072.0f, 196608.0f, 262144.0f, 327680.0f, 393216.0f, 458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f, -65536.0f,
    0.0f, 65536.0f, 131072.0f, 196608.0f, 262144.0f, 327680.0f, 393216.0f, 458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f, -65536.0f,
    0.0f, 65536.0f, 131072.0f, 196608.0f, 262144.0f, 327680.0f, 393216.0f, 458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f, -65536.0f,
    0.0f, 65536.0f, 131072.0f, 196608.0f, 262144.0f, 327680.0f, 393216.0f, 458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f, -65536.0f,
    0.0f, 65536.0f, 131072.0f, 196608.0f, 262144.0f, 327680.0f, 393216.0f, 458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f, -65536.0f,
    0.0f, 65536.0f, 131072.0f, 196608.0f, 262144.0f, 327680.0f, 393216.0f, 458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f, -65536.0f,
    0.0f, 65536.0f, 131072.0f, 196608.0f, 262144.0f, 327680.0f, 393216.0f, 458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f, -65536.0f,
    0.0f, 65536.0f, 131072.0f, 196608.0f, 262144.0f, 327680.0f, 393216.0f, 458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f, -65536.0f,
    0.0f, 65536.0f, 131072.0f, 196608.0f, 262144.0f, 327680.0f, 393216.0f, 458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f, -65536.0f,
    0.0f, 65536.0f, 131072.0f, 196608.0f, 262144.0f, 327680.0f, 393216.0f, 458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f, -65536.0f,
    0.0f, 65536.0f, 131072.0f, 196608.0f, 262144.0f, 327680.0f, 393216.0f, 458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f, -65536.0f,
    0.0f, 65536.0f, 131072.0f, 196608.0f, 262144.0f, 327680.0f, 393216.0f, 458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f, -65536.0f,
    0.0f, 65536.0f, 131072.0f, 196608.0f, 262144.0f, 327680.0f, 393216.0f, 458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f, -65536.0f,
    0.0f, 65536.0f, 131072.0f, 196608.0f, 262144.0f, 327680.0f, 393216.0f, 458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f, -65536.0f,
    0.0f, 65536.0f, 131072.0f, 196608.0f, 262144.0f, 327680.0f, 393216.0f, 458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f, -65536.0f,
    0.0f, 65536.0f, 131072.0f, 196608.0f, 262144.0f, 327680.0f, 393216.0f, 458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f, -65536.0f,
};

/* Unpacks blocks of one-channel ADX sound into 16-bit sound values (each a number that takes 16 bits, a bit being one
   on-off value: -32,768 to 32,767). Each block is a 2-byte scale and 32 values of 4 bits each (a number from -8 to
   7). No function in the game calls it by name. Every value is the guess from the two values before, plus the stored 4
   bits times the scale. In: `ibuf`, `nblk`, the packed blocks; `obuf_l`, where the sound goes; `dly_l`, the two
   carried-over values, updated; `k0`, `k1`, the guess's weights. Out: the blocks done; fewer when the end-of-data mark
   is met.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: RECVX src/cri/mwlib/ee/lib/libadxe/adx_dcd3.c ADX_DecodeMonoFloat
Sint32 ADX_DecodeMonoFloat(Sint8 *ibuf, Sint32 nblk, Sint16 *obuf_l, Sint16 *dly_l, Sint16 k0, Sint16 k1)
{
	Sint32 qsig;
	Sint32 dt16;
	Float32 gain;
	Float32 kf0;
	Float32 kf1;
	Float32 d0_l;
	Float32 d1_l;
	Float32 qsigf;
	Sint32 sno;
	Sint32 blkno2;
	Uint8 *ibufdt;
	Sint16 code;
    Float32 dt_l;

    ibufdt = (Uint8*)ibuf;
    
    /* Step 1. Take up the two values carried over from the block before, and the weights. */
    d0_l = dly_l[0] * 65536;
    d1_l = dly_l[1] * 65536;
    
    kf0 = (k0 * 16) / 65536.0f;
    kf1 = (k1 * 16) / 65536.0f;
    
    for (blkno2 = 0; blkno2 < nblk; blkno2++) 
    {
        /* Step 2. For each block: read the scale. A scale of 0x8000 or more (its highest bit on) marks the end of the
           data. */
        code = LOAD_BE16(ibufdt);
        
        if ((code & 0x8000)) 
        {
            return blkno2;
        }
        
        gain = (code & 0x1FFF) + 1;
        
        ibufdt += 2;
        
        /* Step 3. For each byte, two values: look each half of the byte up, add the guess, and write the result out cut
           down to a 16-bit value (the working number is bigger, for accuracy). */
        for (sno = 0; sno < 32; sno += 2)
        {
            qsig = *ibufdt++;
            
            qsigf = AdxQtblFloat0[qsig];
            
            dt_l = (kf0 * d0_l) + (kf1 * d1_l) + (qsigf * gain);
            
            d1_l = d0_l;
            d0_l = dt_l;
            
            dt16 = d0_l;
            
            *obuf_l++ = dt16 >> 16;
            
            qsigf = AdxQtblFloat1[qsig];
            
            dt_l = (kf0 * d0_l) + (kf1 * d1_l) + (qsigf * gain);
            
            d1_l = d0_l;
            d0_l = dt_l;
            
            dt16 = d0_l;
            
            *obuf_l++ = dt16 >> 16;
        }
    }
    
    /* Step 4. Keep the last two values for the next block. */
    dly_l[0] = (Sint32)d0_l >> 16;
    dly_l[1] = (Sint32)d1_l >> 16;
    
    return nblk;
}

/* Unpacks blocks of two-channel ADX sound into two channels of 16-bit sound values (see ADX_DecodeMonoFloat), by the
   same formula as ADX_DecodeMonoFloat. ADX_DecodeSteFloat runs it while the mono switch is off. In: `ibuf`, `nblk`, the
   packed blocks; output and carried-over values for left and right; `k0`, `k1`, the guess's weights. Out: the blocks
   done; fewer when the end-of-data mark is met.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: RECVX src/cri/mwlib/ee/lib/libadxe/adx_dcd3.c ADX_DecodeSteFloatAsSte
Sint32 ADX_DecodeSteFloatAsSte(Sint8 *ibuf, Sint32 nblk, Sint16 *obuf_l, Sint16 *dly_l, Sint16 *obuf_r, Sint16 *dly_r, Sint16 k0, Sint16 k1) 
{
	Sint32 qsig;
	Sint32 qsig_r;
	Sint32 dt16;
	Float32 gain;
	Float32 gain_r;
	Float32 kf0;
	Float32 kf1;
	Float32 d0_l;
	Float32 d1_l;
	Float32 d0_r;
	Float32 d1_r;
	Float32 qsigf;
	Float32 qsigf_r;
	Sint32 sno;
	Sint32 blkno2;
	Uint8 *ibufdt;
	Uint8 *ibufdt_r;
	Sint16 code;
    Float32 dt_l;
    Float32 dt_r;

    /* Step 1. Take up the two carried-over values of each channel, and the weights. */
    d0_l = dly_l[0] * 65536;
    d1_l = dly_l[1] * 65536;
    
    d0_r = dly_r[0] * 65536;
    d1_r = dly_r[1] * 65536;
    
    kf0 = (k0 * 16) / 65536.0f;
    kf1 = (k1 * 16) / 65536.0f;
    
    ibufdt_r = (Uint8*)ibuf;
    
    /* Step 2. The channels' blocks alternate, 18 bytes each: left, right, left, right. Read both scales; a scale of
       0x8000 or more (its highest bit on) in either marks the end of the data. */
    for (blkno2 = 0; blkno2 < (nblk / 2); blkno2++) 
    {
        ibufdt = ibufdt_r;
        
        ibufdt_r += 18;
        
        code = LOAD_BE16(ibufdt);
        
        if ((code & 0x8000)) 
        {
            return blkno2 * 2;
        }
        
        gain = (code & 0x1FFF) + 1;
        
        code = LOAD_BE16(ibufdt_r);
        
        if ((code & 0x8000))
        {
            return blkno2 * 2;
        }

        gain_r = (code & 0x1FFF) + 1;
        
        ibufdt += 2;
        ibufdt_r += 2;
        
        /* Step 3. For each byte of each channel, two values: look each half of the byte up, add the guess, and write
           the result out cut down to a 16-bit value. */
        for (sno = 0; sno < 32; sno += 2)
        {
            qsig = *ibufdt++;
            qsigf = AdxQtblFloat0[qsig];
            
            qsig_r = *ibufdt_r++;
            qsigf_r = AdxQtblFloat0[qsig_r];

            dt_l = (kf0 * d0_l) + (kf1 * d1_l) + (qsigf * gain);
            
            d1_l = d0_l;
            d0_l = dt_l;
            
            dt_r = (kf0 * d0_r) + (kf1 * d1_r) + (qsigf_r * gain_r);
            
            d1_r = d0_r;
            d0_r = dt_r;
            
            dt16 = d0_l;
            
            *obuf_l++ = dt16 >> 16;
            
            dt16 = d0_r;
            
            *obuf_r++ = dt16 >> 16;

            qsigf = AdxQtblFloat1[qsig];
            qsigf_r = AdxQtblFloat1[qsig_r];
            
            dt_l = (kf0 * d0_l) + (kf1 * d1_l) + (qsigf * gain);
            
            d1_l = d0_l;
            d0_l = dt_l;
            
            dt_r = (kf0 * d0_r) + (kf1 * d1_r) + (qsigf_r * gain_r);
            
            d1_r = d0_r;
            d0_r = dt_r;
            
            dt16 = d0_l;
            
            *obuf_l++ = dt16 >> 16;
            
            dt16 = d0_r;
            
            *obuf_r++ = dt16 >> 16;
        }
    }
    
    /* Step 4. Keep each channel's last two values for the next block. */
    dly_l[0] = (Sint32)d0_l >> 16;
    dly_l[1] = (Sint32)d1_l >> 16;
    
    dly_r[0] = (Sint32)d0_r >> 16;
    dly_r[1] = (Sint32)d1_r >> 16;
    
    return nblk;
}

/* Unpacks blocks of two-channel ADX sound and mixes the two channels into one: each output value is left plus right,
   times 0.7. The same value is written to both outputs. ADX_DecodeSteFloat runs it while the mono switch is on (the
   game's options set it through ADXT_SetOutputMono). In: as ADX_DecodeSteFloatAsSte. Out: the blocks done; fewer
   when the end-of-data mark is met.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: RECVX src/cri/mwlib/ee/lib/libadxe/adx_dcd3.c ADX_DecodeSteFloatAsMono
Sint32 ADX_DecodeSteFloatAsMono(Sint8 *ibuf, Sint32 nblk, Sint16 *obuf_l, Sint16 *dly_l, Sint16 *obuf_r, Sint16 *dly_r, Sint16 k0, Sint16 k1) 
{
	Sint32 qsig;
	Sint32 qsig_r;
	Sint32 dt16;
	Float32 gain;
	Float32 gain_r;
	Float32 kf0;
	Float32 kf1;
	Float32 d0_l;
	Float32 d1_l;
	Float32 d0_r;
	Float32 d1_r;
	Float32 qsigf;
	Float32 qsigf_r;
	Sint32 sno;
	Sint32 blkno2;
	Uint8 *ibufdt;
	Uint8 *ibufdt_r;
	Sint16 code;
    Float32 dt_l;
    Float32 dt_r;

    /* Step 1. Take up the two carried-over values of each channel, and the weights. */
    d0_l = dly_l[0] * 65536;
    d1_l = dly_l[1] * 65536;
    
    d0_r = dly_r[0] * 65536;
    d1_r = dly_r[1] * 65536;
    
    kf0 = (k0 * 16) / 65536.0f;
    kf1 = (k1 * 16) / 65536.0f;
    
    ibufdt_r = (Uint8*)ibuf;
    
    /* Step 2. The channels' blocks alternate, 18 bytes each: left, right, left, right. Read both scales; a scale of
       0x8000 or more (its highest bit on) in either marks the end of the data. */
    for (blkno2 = 0; blkno2 < (nblk / 2); blkno2++) 
    {
        ibufdt = ibufdt_r;
        
        ibufdt_r += 18;
        
        code = LOAD_BE16(ibufdt);
        
        if ((code & 0x8000)) 
        {
            return blkno2 * 2;
        }
        
        gain = (code & 0x1FFF) + 1;
        
        code = LOAD_BE16(ibufdt_r);
        
        if ((code & 0x8000))
        {
            return blkno2 * 2;
        }

        gain_r = (code & 0x1FFF) + 1;
        
        ibufdt += 2;
        ibufdt_r += 2;
        
        /* Step 3. For each byte of each channel, two values: unpack both channels, mix, and write. */
        for (sno = 0; sno < 32; sno += 2)
        {
            qsig = *ibufdt++;
            qsigf = AdxQtblFloat0[qsig];
            
            qsig_r = *ibufdt_r++;
            qsigf_r = AdxQtblFloat0[qsig_r];

            dt_l = (kf0 * d0_l) + (kf1 * d1_l) + (qsigf * gain);
            
            d1_l = d0_l;
            d0_l = dt_l;
            
            dt_r = (kf0 * d0_r) + (kf1 * d1_r) + (qsigf_r * gain_r);
            
            d1_r = d0_r;
            d0_r = dt_r;
            
            dt16 = (Sint32)((d0_l + d0_r) * 0.7f) >> 16;
            
            *obuf_l++ = *obuf_r++ = dt16;
            
            qsigf = AdxQtblFloat1[qsig];
            qsigf_r = AdxQtblFloat1[qsig_r];
            
            dt_l = (kf0 * d0_l) + (kf1 * d1_l) + (qsigf * gain);
            
            d1_l = d0_l;
            d0_l = dt_l;
            
            dt_r = (kf0 * d0_r) + (kf1 * d1_r) + (qsigf_r * gain_r);
            
            d1_r = d0_r;
            d0_r = dt_r;
            
            dt16 = (Sint32)((d0_l + d0_r) * 0.7f) >> 16;
            
            *obuf_l++ = *obuf_r++ = dt16;
        }
    }
    
    /* Step 4. Keep each channel's last two values for the next block. */
    dly_l[0] = (Sint32)d0_l >> 16;
    dly_l[1] = (Sint32)d1_l >> 16;
    
    dly_r[0] = (Sint32)d0_r >> 16;
    dly_r[1] = (Sint32)d1_r >> 16;
    
    return nblk;
}

