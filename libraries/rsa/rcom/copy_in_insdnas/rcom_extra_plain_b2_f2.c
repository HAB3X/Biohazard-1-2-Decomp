// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > rcom_extra_plain_b2_f2.c */
/* INSDNAS.BIN, File 2's DNAS installer: RC6's 20-round scrambling step, from RSA's RCOM library (the body is the
   library's own; the #define below stands for this program's address name). RC6 is a block scrambler RSA made: it
   works on 16-byte blocks as four 32-bit numbers (A, B, C, D). The DNAS check (Sony's disc and network check, run
   before File 2 goes online) carries it in its crypto library; the player sees only the check's progress. Words such
   as block scrambler, round and round keys are explained in libraries/README.md. One round (RC6_ROUND below): t = B
   times (2B + 1), turned left 5 bits; u the same from D. A is mixed with t ("exclusive or"), turned left by u's low
   5 bits and added to the next round key; C the same with u, turned by t. Then the four numbers move round one
   place, so each round works on a different pair. "Turned left" moves the bits up, and the bits that fall off the
   top come back in at the bottom.
   Games: File 2 only.
   Versions: Japanese. */

#define A_RC6Encrypt_20 func_006C51C0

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

/* Scrambles one 16-byte block with RC6: 20 rounds, using the 44 round keys (S) worked out from the key when RC6 was
   set up (2 before the rounds, 2 for each round, 2 after). In: the RC6 record (its round keys), where the 16
   scrambled bytes go, and the 16 bytes to scramble. Out: 0. Runs during the DNAS check, once for each block an RC6
   scrambler scrambles.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 A_RC6Encrypt_20
int A_RC6Encrypt_20(key, out, in)
RC6_KEY *key;
unsigned int *out;
unsigned int *in;
	{
	unsigned int *S;
	unsigned int B,A,C,D,t,u;

	S = key->S;
	/* Load the block as four 32-bit numbers and add the first two round keys to B and D. */
	A = in[0];
	B = in[1];
	C = in[2];
	D = in[3];
	B = B + S[0];
	D = D + S[1];

	/* Round 1, written out: t from B, u from D, mix them into A and C, add round keys 2 and 3. */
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
	/* Rounds 2 to 19: each moves the four numbers round one place and uses the next two round keys. */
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
	/* Round 20, written out, then add the last two round keys (42 and 43) to A and C. */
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
	/* Store the four numbers as the scrambled block. */
	out[0] = A;
	out[1] = B;
	out[2] = C;
	out[3] = D;
	return(0);
	}
