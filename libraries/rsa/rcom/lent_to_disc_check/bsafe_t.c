// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > bsafe_t.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_t.c).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/bsafe_t.c
/*
 * The platform layer of BSAFE (T_*): thin wrappers of the C library. Each one returns at once on a
 * zero length (T_malloc never passes a size of 0 to malloc).
 */
#include <string.h>

#include <stdlib.h>

/* Fills memory with one byte value, through the library's fill function; nothing for a length of 0.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void T_memset(void *s, int c, unsigned int n)
{
    if (n != 0)
        memset(s, c, n);
}

/* Copies memory through the library's copy function; nothing for a length of 0.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void T_memcpy(void *dst, const void *src, unsigned int n)
{
    if (n != 0)
        memcpy(dst, src, n);
}

/* Copies memory that may overlap; nothing for a length of 0.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void T_memmove(void *dst, const void *src, unsigned int n)
{
    if (n != 0)
        memmove(dst, src, n);
}

/* Compares two stretches of memory through the library's compare function. Out: 0 when equal (also for a length of
   0).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int T_memcmp(const void *a, const void *b, unsigned int n)
{
    if (n == 0)
        return 0;
    return memcmp(a, b, n);
}

/* Takes memory for the scrambler library, from the game's ordinary memory; a request for 0 bytes is treated as 1.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void *T_malloc(unsigned int size)
{
    if (size == 0)
        size = 1;
    return malloc(size);
}

/* Changes the size of a block of the scrambler library's memory; with no block given, takes a new one.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void *T_realloc(void *ptr, unsigned int size)
{
    void *result;
    if (ptr == 0)
        return T_malloc(size);
    result = realloc(ptr, size != 0 ? size : 1);
    if (result == 0)
        free(ptr);
    return result;
}

/* Gives a block of the scrambler library's memory back; nothing when no block is given.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void T_free(void *p)
{
    if (p != 0)
        free(p);
}

/* Gives the length of a text.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
unsigned int T_strlen(const char *s)
{
    return strlen(s);
}

/* Copies a text.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
char *T_strcpy(char *dst, const char *src)
{
    return strcpy(dst, src);
}

/* Compares two texts.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int T_strcmp(const char *a, const char *b)
{
    return strcmp(a, b);
}
