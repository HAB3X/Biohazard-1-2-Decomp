/* BOTH GAMES | include > mathf_decls.h */
#ifndef MATHF_DECLS_H
#define MATHF_DECLS_H

#include "common.h"

f32 modff(f32 x, f32 *ip); /* not in libm.h */
extern f32 gPi; /* pi */
extern f32 gMinusTwoPi; /* -2 pi */

#endif
