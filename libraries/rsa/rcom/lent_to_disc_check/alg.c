// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > alg.c */
/* NETDNAS.BIN and NETHTTP.BIN: the inner RSA sums, from RSA's scrambling library (BSAFE). RSA works on blocks the size
   of the key: each block, read as one big number (too long for the processor, kept as a row of pieces), is raised to a
   power (the key's exponent) and only the remainder after dividing by the key's modulus is kept, the way a clock wraps
   around at 12. This is the power sum. The inner routines use their own error numbers (6 input too short, 10 no room
   for output, 16 out of memory, 17 an exponent of 1), which ALG_ErrorCode turns into the library's.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/alg.c

#include "rcom/cmp.h"
#include "rcom/bsafe_kitype.h"
#include "rcom/bsafe.h"


#include "rcom/alg.h"


static int alg_rsa_block(ALG_RSAContext *ctx, unsigned char *out,
			 unsigned int *produced, int outmax,
			 const unsigned char *in, void *surrender);

/* Sets up an RSA working record from a key: turns its modulus and exponent (stored as bytes, highest first) into big
   numbers, and takes memory for one block of the modulus's size in bytes. An exponent of 1 is refused (it would leave
   the data as it was). Out: 0, or an error number (out of memory, or exponent of 1).
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int ALG_RSAInit(ALG_RSAContext *ctx, A_RSA_KEY *key)
{
	CMPInt one;
	int status;

	CMP_Constructor(&ctx->modulus);
	CMP_Constructor(&ctx->exponent);
	CMP_Constructor(&one);
	ctx->buf = 0;

	do {
		if ((status = CMP_OctetStringToCMPInt
		     (key->modulus.data, key->modulus.len, &ctx->modulus)) != 0)
			break;
		if ((status = CMP_OctetStringToCMPInt
		     (key->exponent.data, key->exponent.len, &ctx->exponent)) != 0)
			break;
		if ((status = CMP_CMPWordToCMPInt(1, &one)) != 0)
			break;
		if (CMP_Compare(&ctx->exponent, &one) == 0) {
			status = 17;
			break;
		}
		ctx->bufSize = (CMP_BitLengthOfCMPInt(&ctx->modulus) + 7) / 8;
		if ((ctx->buf = T_malloc(ctx->bufSize)) == 0) {
			status = 16;
			break;
		}
		ctx->used = 0;
	} while (0);

	CMP_Destructor(&one);
	if (status == 0)
		return 0;
	return ALG_ErrorCode(status);
}


/* Feeds data to RSA in blocks the size of the key: a piece that does not fill a block is only held; otherwise the held
   block is finished with the first new bytes and put through the power sum, then each whole block of the rest, and the
   bytes left over are held. Out: 0, or an error number (no room for output, say).
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int ALG_RSAUpdate(ALG_RSAContext *ctx, unsigned char *out,
		  unsigned int *outlen, int outmax, const unsigned char *in,
		  unsigned int inlen, void *surrender)
{
	unsigned int avail;
	unsigned int produced;
	int r;

	*outlen = 0;

	/* Not enough for a block yet: hold it. */
	if (ctx->bufSize > ctx->used + inlen) {
		T_memcpy((unsigned char *)ctx->buf + ctx->used, in, inlen);
		ctx->used = ctx->used + inlen;
		return 0;
	}

	/* Finish the held block and put it through. */
	if (ctx->used != 0) {
		avail = ctx->bufSize - ctx->used;
		T_memcpy((unsigned char *)ctx->buf + ctx->used, in, avail);
		in += avail;
		r = alg_rsa_block(ctx, out, &produced, outmax,
				  (unsigned char *)ctx->buf, surrender);
		inlen -= avail;
		if (r != 0)
			return ALG_ErrorCode(r);
		outmax -= produced;
		out += produced;
		*outlen = *outlen + produced;
	}

	/* Each whole block of the new data, then hold what is left. */
	while (inlen >= ctx->bufSize) {
		r = alg_rsa_block(ctx, out, &produced, outmax, in, surrender);
		if (r != 0)
			return ALG_ErrorCode(r);
		in += ctx->bufSize;
		inlen -= ctx->bufSize;
		*outlen = *outlen + produced;
		out += produced;
		outmax -= produced;
	}

	{
		void *dst = ctx->buf;

		ctx->used = inlen;
		T_memcpy(dst, in, inlen);
	}
	return 0;
}

/* Finishes RSA. Data left over that never filled a block is an error. Out: 0, or 6 (input too short).
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int ALG_RSAFinal(ALG_RSAContext *ctx)
{
	if (ctx->used != 0)
		return 6;
	ctx->used = 0;
	return 0;
}

/* Puts one block through RSA: the block's bytes become a big number, the power sum raises it to the key's exponent with
   the remainder taken by the key's modulus, and the answer is written back as bytes, as many as the modulus has. Out:
   0, or an error number (10 when the output room is smaller than a block).
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static int alg_rsa_block(ALG_RSAContext *ctx, unsigned char *out,
			 unsigned int *produced, int outmax,
			 const unsigned char *in, void *surrender)
{
	CMPInt src;
	CMPInt dst;
	int status;
	int bits;

	CMP_Constructor(&dst);
	CMP_Constructor(&src);

	do {
		*produced = ctx->bufSize;
		if (outmax < *produced) {
			status = 10;
			break;
		}
		if ((status = CMP_OctetStringToCMPInt
		     (in, ctx->bufSize, &src)) != 0)
			break;
		if ((status = ctx->modOps[0](&src, &ctx->exponent, &ctx->modulus, &dst, surrender)) != 0)
			break;
		bits = CMP_BitLengthOfCMPInt(&ctx->modulus);
		status = CMP_CMPIntToFixedLenOctetStr(&dst, (bits + 7) / 8, outmax,
						      produced, out);
	} while (0);

	CMP_Destructor(&src);
	CMP_Destructor(&dst);
	if (status == 0)
		return 0;
	return ALG_ErrorCode(status);
}

/* Cleans an RSA working record up: frees its modulus and exponent big numbers, and wipes its block memory to zeros
   before giving it back.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void ALG_RSAContextDestroy(ALG_RSAContext *ctx)
{
	CMP_Destructor(&ctx->modulus);
	CMP_Destructor(&ctx->exponent);
	if (ctx->buf != 0) {
		T_memset(ctx->buf, 0, ctx->bufSize);
		T_free(ctx->buf);
	}
}
