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
