/* BOTH GAMES | include > chat_window_decls.h */
#ifndef CHAT_WINDOW_DECLS_H
#define CHAT_WINDOW_DECLS_H

#include "common.h"

/* The chat's word filter: */
extern s8 D_00218290[];     /* the two-byte letters that separate words */
extern char *D_00218300[];  /* the banned words */
char *strstr(const char *, const char *);

#endif
