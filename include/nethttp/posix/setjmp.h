/* Declarations for the web and secure-connection code in the game's network programs: the names, record layouts and
   function lists that its files share.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games (no C file includes it by name; kept for reference). Versions: Japanese. */
/* NETHTTP.BIN: the jump buffer calls libhttp's C names. Declarations written for this decomp, only what the
   library C uses. Type sizes are stand-ins unless a matched function's layout depends on them. */
#ifndef NETHTTP_POSIX_SETJMP_H
#define NETHTTP_POSIX_SETJMP_H
struct __jmp_buf_tag { int unk0[40]; };
typedef struct __jmp_buf_tag jmp_buf[1];
typedef struct __jmp_buf_tag sigjmp_buf[1];
int sigsetjmp(sigjmp_buf env, int savemask);
void siglongjmp(sigjmp_buf env, int value);
#endif
