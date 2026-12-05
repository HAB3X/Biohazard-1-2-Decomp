/* NETHTTP.BIN: the semaphore calls libhttp's C names. Declarations written for this decomp, only what the library
   C uses. Type sizes are stand-ins unless a matched function's layout depends on them. */
#ifndef NETHTTP_POSIX_SEMAPHORE_H
#define NETHTTP_POSIX_SEMAPHORE_H
typedef struct { int unk0[4]; } sem_t;
int sem_init(sem_t *s, int shared, unsigned int value);
int sem_wait(sem_t *s);
int sem_post(sem_t *s);
int sem_destroy(sem_t *s);
#endif
