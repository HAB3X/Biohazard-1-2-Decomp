/* Declarations for the web and secure-connection code in the game's network programs: the names, record layouts and
   function lists that its files share.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games (no C file includes it by name; kept for reference). Versions: Japanese. */
/* NETHTTP.BIN: the POSIX thread calls libhttp's C names. Declarations written for this decomp, only what the
   library C uses. Type sizes are stand-ins unless a matched function's layout depends on them. */
#ifndef NETHTTP_POSIX_PTHREAD_H
#define NETHTTP_POSIX_PTHREAD_H
#include <sys/types.h>
typedef unsigned int pthread_t;
typedef unsigned int pthread_key_t;
typedef unsigned int pthread_mutex_t;
typedef unsigned int pthread_cond_t;
typedef unsigned int pthread_once_t;
typedef struct { int unk0[8]; } pthread_attr_t;
#define PTHREAD_ONCE_INIT 0
void *pthread_getspecific(pthread_key_t key);
int pthread_setspecific(pthread_key_t key, const void *value);
int pthread_mutex_lock(pthread_mutex_t *m);
int pthread_mutex_unlock(pthread_mutex_t *m);
int pthread_mutex_init(pthread_mutex_t *m, const void *a);
int pthread_mutex_destroy(pthread_mutex_t *m);
int pthread_key_create(pthread_key_t *key, void (*destructor)(void *));
int pthread_key_delete(pthread_key_t key);
int pthread_once(pthread_once_t *once, void (*fn)(void));
pthread_t pthread_self(void);
int pthread_create(pthread_t *t, const pthread_attr_t *a, void *(*fn)(void *), void *arg);
int pthread_kill(pthread_t t, int sig);
int pthread_detach(pthread_t t);
int pthread_attr_init(pthread_attr_t *a);
int pthread_attr_destroy(pthread_attr_t *a);
int pthread_cond_init(pthread_cond_t *c, const void *a);
int pthread_cond_destroy(pthread_cond_t *c);
int pthread_cond_signal(pthread_cond_t *c);
int pthread_cond_timedwait(pthread_cond_t *c, pthread_mutex_t *m, const void *t);
int pthread_sigmask(int how, const void *set, void *old);
#endif
