// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > open source > newlib > copy in netdnas > libc_1.c */
/* netdnas: an empty function.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* Does nothing. An empty stand-in the C library keeps so code that locks and unlocks the settings list has something
   to call. Nothing in our C calls it.
   Maybe newlib's __env_unlock (a guess: Syphon Filter's decomp names these bytes so; nothing here shows a use).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: SYPHON src/lib/libc/libc.c Newlib_EnvUnlock
void func_006C7B68(void) {
}
