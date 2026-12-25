// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BC6428.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   md_ctrl: the digest random generator's control call: clone, release, reseed count and reseed from the system
   clock.
   Words: digest: a fingerprint, a short number worked out from data (MD2, MD5 and SHA-1 are three ways). Other words:
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the shared headers below still use these donor placeholders */
#define D_00C3F240 md_rand_sha1
#define func_00BB4858 EVP_MD_CTX_new
#define func_00BB48D0 EVP_MD_CTX_free
#define func_00BC0A38 R_malloc
#define func_00BC0A88 R_free
#define func_00BC6278 md_seed
#include "http/byte_generator.h"
#include "http/hmac_state.h"

extern void *R_malloc(u32 size);

extern void R_free(void *block);

extern s64 sceGetTime(void);

extern enum {
    BYTE_SOURCE_CLONE = 1,
    BYTE_SOURCE_RELEASE = 2,
    BYTE_SOURCE_GET_RESEED_COUNT = 3,
    BYTE_SOURCE_RESEED = 16
};

/* The control function of the library's random-number source that is built on fingerprint sums: copy it, free it,
   say how often it was re-stirred, and re-stir it with the clock time. Out: 0; 1 only when memory for a copy runs
   out (an unknown command also gives 0).
   Name: from Monster Hunter 1's symbols (the same library).
   Used to scramble or fingerprint the data of the game's HTTPS link. Called by R_rand_meth_sha1.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC6428.c func_00BC6428
s32 md_ctrl(HttpsByteSource *source, s32 operation, void *argument) {
    PalRandomState *state;
    switch (operation) {
    /* Command 1: copy the source into a new record for argument (the stock SHA-1 source when none is given): its seeds
       and stir count, a fresh fingerprint record, the count at 0, and flag 1 (this copy owns its memory). No memory:
       answer 1. */
    case BYTE_SOURCE_CLONE: {
        PalRandomState *copy, *original;
        if (!source) {
            source = &md_rand_sha1;
        }
        copy = R_malloc(sizeof(*copy));
        if (!copy) {
            return 1;
        }
        original = source->state;
        copy->secondarySeed = original->secondarySeed;
        __builtin_memcpy(copy->seed, original->seed, sizeof(copy->seed));
        copy->reseeds = original->reseeds;
        copy->counter = 0;
        copy->method = original->method;
        copy->digest = EVP_MD_CTX_new();
        copy->flags = 1;
        ((HttpsByteSource *)argument)->state = copy;
        return 0;
    }
    /* Command 2: free the fingerprint record, and the state itself when it owns its memory. */
    case BYTE_SOURCE_RELEASE:
        if (!source) {
            source = &md_rand_sha1;
        }
        state = source->state;
        if (state) {
            if (state->digest) {
                EVP_MD_CTX_free(state->digest);
                state->digest = 0;
            }
            if (state->flags & 1) {
                R_free(source->state);
            }
        }
        return 0;
    /* Command 3: give how many times the source was re-stirred; with nowhere to put it, the answer is still 0. */
    case BYTE_SOURCE_GET_RESEED_COUNT:
        state = source->state;
        if (argument) {
            *(s64 *)argument = state->reseeds;
            return 0;
        }
        break;
    /* Command 16: re-stir the source with the console's clock time and count it. */
    case BYTE_SOURCE_RESEED: {
        s64 value;
        state = source->state;
        value = sceGetTime();
        md_seed(source, &value, sizeof(value));
        state->reseeds++;
        /* Any other command does nothing: 0. */
        return 0;
    }
    }
    return 0;
}
