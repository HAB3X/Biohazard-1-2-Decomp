// cc: ee-gcc2.9-991111+as210 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > md_rand.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: the SHA-1 random generator (R_rand_meth_sha1), its output and
   seeding. Two 24-byte seeds and a counter are hashed, and each digest is mixed back into both seeds at places the
   counter picks. Written from the original code.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "http/byte_generator.h"
#include "http/hmac_state.h"

RcomEvpDigest *EVP_MD_CTX_new(void);
void EVP_MD_CTX_free(RcomEvpDigest *ctx);
int EVP_MD_size(const EVP_MD *method);
int EVP_DigestInit(RcomEvpDigest *ctx, const EVP_MD *method);
void EVP_DigestUpdate(RcomEvpDigest *ctx, const void *data, unsigned int n);
void EVP_DigestFinal(RcomEvpDigest *ctx, unsigned char *out, unsigned int *size);
int md_seed(HttpsByteSource *source, const void *buf, int n);

/* Fills memory with random bytes from the fingerprint-based source: stirs in what the memory held, then hands out
   fingerprint output half at a time while turning the hidden state over. Out: the count, or 0 when the source is not
   set up.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int md_bytes(HttpsByteSource *source, unsigned char *out, int n) {
    PalRandomState *state = source->state;
    RcomEvpDigest *ctx = state->digest;
    unsigned char digest[32];
    unsigned int len;
    int written;
    int md;
    int i;

    if (ctx == 0) {
        ctx = EVP_MD_CTX_new();
        if (ctx == 0) {
            return 0;
        }
    }
    md_seed(source, out, n);
    written = 0;
    md = EVP_MD_size(state->method);
    while (written < n) {
        EVP_DigestInit(ctx, state->method);
        EVP_DigestUpdate(ctx, state->seed, 24);
        EVP_DigestUpdate(ctx, state->secondarySeed, 24);
        EVP_DigestUpdate(ctx, &state->counter, 4);
        state->counter++;
        EVP_DigestFinal(ctx, digest, &len);
        i = md;
        while (written < n && i != 0) {
            out[written++] = digest[--i];
        }
        EVP_DigestInit(ctx, state->method);
        EVP_DigestUpdate(ctx, state->seed, 24);
        EVP_DigestUpdate(ctx, state->secondarySeed, 24);
        EVP_DigestUpdate(ctx, &state->counter, 4);
        EVP_DigestUpdate(ctx, digest, md);
        EVP_DigestFinal(ctx, digest, &len);
        {
            int seed_at = state->counter * (md / 2) % 24;
            int second_at = (seed_at + md / 2) % 24;

            for (i = 0; i < md / 2; i++) {
                state->seed[(seed_at + i) % 24] ^= digest[i];
                state->secondarySeed[(second_at + i) % 24] ^= digest[i + md / 2];
            }
        }
    }
    if (state->digest == 0) {
        EVP_MD_CTX_free(ctx);
    }
    return n;
}

/* Stirs bytes into the hidden state of the fingerprint-based random source. Out: the count, or 0 when the source is
   not set up.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int md_seed(HttpsByteSource *source, const void *buf, int n) {
    PalRandomState *state = source->state;
    RcomEvpDigest *ctx = state->digest;
    unsigned char digest[32];
    unsigned int len;
    int md;
    int i;

    if (ctx == 0) {
        ctx = EVP_MD_CTX_new();
        if (ctx == 0) {
            return 0;
        }
    }
    md = EVP_MD_size(state->method);
    EVP_DigestInit(ctx, state->method);
    EVP_DigestUpdate(ctx, buf, n);
    EVP_DigestUpdate(ctx, state->seed, 24);
    EVP_DigestUpdate(ctx, state->secondarySeed, 24);
    EVP_DigestUpdate(ctx, &state->counter, 4);
    state->counter++;
    EVP_DigestFinal(ctx, digest, &len);
    {
        int seed_at = state->counter * (md / 2) % 24;
        int second_at = (seed_at + md / 2) % 24;

        for (i = 0; i < md / 2; i++) {
            state->seed[(seed_at + i) % 24] ^= digest[i];
            state->secondarySeed[(second_at + i) % 24] ^= digest[i + md / 2];
        }
    }
    if (state->digest == 0) {
        EVP_MD_CTX_free(ctx);
    }
    return n;
}
