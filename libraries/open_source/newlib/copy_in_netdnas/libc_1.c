// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > open source > newlib > copy in netdnas > libc_1.c */
/* netdnas: an empty function.
   The words these comments use are explained in libraries/README.md. */

/* Does nothing, and nothing calls it. It may be newlib's __env_lock or __env_unlock, which have the same bytes. */
// src: SYPHON src/lib/libc/libc.c Newlib_EnvUnlock
void func_006C7B68(void) {
}
