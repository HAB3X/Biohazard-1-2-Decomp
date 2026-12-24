// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > alg.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (alg.c).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/alg.c
/*
 * The RSA context of the algae layer (ALG_RSA*): the key, and a buffer that collects the input in
 * blocks of the size of the modulus, each one transformed with the modular exponentiation.
 */

#include "rcom/cmp.h"
#include "rcom/bsafe_kitype.h"
#include "rcom/bsafe.h"


#include "rcom/alg.h"


/* Converts the modulus and the exponent of the key into ctx (an exponent of 1 is error 17) and
 * allocates the block buffer. Errors go through ALG_ErrorCode. */
static int alg_rsa_block(ALG_RSAContext *ctx, unsigned char *out,
			 unsigned int *produced, int outmax,
			 const unsigned char *in, void *surrender);

/* Sets the RSA working record up from a key: turns the modulus and the exponent into big numbers and takes memory
   for one block. An exponent of 1 is refused. Out: 0, or an error.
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


/* Feeds data to RSA in blocks the size of the key: a piece that does not fill a block is only held; otherwise the
   held block is completed and put through the power sum, then whole blocks, and the rest is held. Out: 0, or an
   error.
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

	if (ctx->bufSize > ctx->used + inlen) {
		T_memcpy((unsigned char *)ctx->buf + ctx->used, in, inlen);
		ctx->used = ctx->used + inlen;
		return 0;
	}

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

/* Finishes RSA. Data left over that never filled a block is an error. Out: 0, or 6.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int ALG_RSAFinal(ALG_RSAContext *ctx)
{
	if (ctx->used != 0)
		return 6;
	ctx->used = 0;
	return 0;
}

/* Puts one block through RSA: the bytes become a big number, it is raised to the key's exponent with the remainder
   taken by the key's modulus, and the answer is written back as bytes the size of the modulus. Out: 0, or an error.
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

/* Cleans an RSA working record up: wipes and frees its modulus, exponent and block memory.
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
