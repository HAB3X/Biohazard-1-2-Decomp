/* BOTH GAMES | include > online_decls.h */
#ifndef ONLINE_DECLS_H
#define ONLINE_DECLS_H

#include "common.h"

extern s32 gConnSocket[];
extern s32 D_008B910C[];

struct Character; /* (object.h; named here so files that do not include it can still read this header) */
s32 func_0063A750(struct Character *o, s32 mode, f32 bound);
#endif
