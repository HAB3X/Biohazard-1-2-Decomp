// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > rcom_extra_b2.c */
/* netdnas: the RC6 block scrambler, scrambling one block; the code is RSA's own, as open-bn has it. RC6 is one of RSA's
   block scramblers: it works on 16-byte blocks, as four 4-byte numbers, and mixes them in rounds (one round: each
   number is mixed with the others, turned round by a number of bits that depends on the data, and has a piece of the
   key added). The key is worked out ahead into a table of 44 round keys. The words these comments use are explained in
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#define A_RC6Encrypt_20 func_007247E8

#include "rcom/rc6.h"

#define RC6_ROUND(A,B,C,D,i) \
do { unsigned int m1, m2; \
	t = ((B) + (B)) * (B) + (B); \
	u = ((D) + (D)) * (D) + (D); \
	t = RC6_ROTL(t, 5); \
	u = RC6_ROTL(u, 5); \
	(A) = (A) ^ t; \
	(C) = (C) ^ u; \
	m1 = 32 - u; \
	m2 = 32 - t; \
	(A) = ((A) >> m1 | (A) << u) + S[i]; \
	(C) = ((C) >> m2 | (C) << t) + S[(i) + 1]; \
} while (0)

#ifdef VERSION_F1
/* Scrambles one 16-byte block with RC6 in 20 rounds, using the key's table of 44 round keys. The block is read as four
   4-byte numbers A, B, C and D: two round keys go into B and D, then come 20 rounds (each passes the four numbers along
   one place), and two more round keys go into A and C at the end. Out: 0. File 1 only: File 2's DNAS program does not
   have it.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: File 1 only.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0 A_RC6Encrypt_20
int A_RC6Encrypt_20(key, out, in)
RC6_KEY *key;
unsigned int *out;
unsigned int *in;
	{
	unsigned int *S;
	unsigned int B,A,C,D,t,u;

	/* Read the block as four numbers and add the first two round keys. */
	S = key->S;
	A = in[0];
	B = in[1];
	C = in[2];
	D = in[3];
	B = B + S[0];
	D = D + S[1];

	/* Round 1, written out: B and D are each squared-and-doubled plus themselves and turned round 5 bits; these mix
	   into A and C, which are turned round by the other's amount and get the next two round keys. */
	{ unsigned int m1, m2;
	t = (B + B) * B + B;
	u = (D + D) * D + D;
	t = RC6_ROTL(t, 5);
	u = RC6_ROTL(u, 5);
	A = A ^ t;
	m1 = 32 - u;
	A = (A >> m1 | A << u) + S[2];
	C = C ^ u;
	m2 = 32 - t;
	C = (C >> m2 | C << t) + S[3];
	}
	/* Rounds 2 to 19: the same mixing, each passing the four numbers along one place. */
	RC6_ROUND(B,C,D,A,4);
	RC6_ROUND(C,D,A,B,6);
	RC6_ROUND(D,A,B,C,8);
	RC6_ROUND(A,B,C,D,10);
	RC6_ROUND(B,C,D,A,12);
	RC6_ROUND(C,D,A,B,14);
	RC6_ROUND(D,A,B,C,16);
	RC6_ROUND(A,B,C,D,18);
	RC6_ROUND(B,C,D,A,20);
	RC6_ROUND(C,D,A,B,22);
	RC6_ROUND(D,A,B,C,24);
	RC6_ROUND(A,B,C,D,26);
	RC6_ROUND(B,C,D,A,28);
	RC6_ROUND(C,D,A,B,30);
	RC6_ROUND(D,A,B,C,32);
	RC6_ROUND(A,B,C,D,34);
	RC6_ROUND(B,C,D,A,36);
	RC6_ROUND(C,D,A,B,38);
	/* Round 20 with the last two round keys added to A and C, then the four numbers are the scrambled block. */
	{ unsigned int m1, m2;
	t = (A + A) * A + A;
	u = (C + C) * C + C;
	t = RC6_ROTL(t, 5);
	u = RC6_ROTL(u, 5);
	D = D ^ t;
	A = A + S[42];
	m1 = 32 - u;
	m2 = 32 - t;
	D = (D >> m1 | D << u) + S[40];
	B = B ^ u;
	C = C + S[43];
	B = (B >> m2 | B << t) + S[41];
	}
	out[0] = A;
	out[1] = B;
	out[2] = C;
	out[3] = D;
	return(0);
	}
#endif /* VERSION_F1 */
