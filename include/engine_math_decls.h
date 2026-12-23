/* BOTH GAMES | include > engine_math_decls.h */
#ifndef ENGINE_MATH_DECLS_H
#define ENGINE_MATH_DECLS_H

#include "common.h"

extern f32 gSinCosMinusPi; /* -pi */
extern f32 gSinCosFold[4]; /* 1/pi, pi, 0, 0: for folding the angle */
extern f32 gSinCosSeries[4]; /* the sine polynomial's coefficients */
/* The identity matrix; declared here because its own header cannot be included with this compiler. */
extern f32 flPS2INITMATRIX[16];
#ifdef VERSION_F2
void flPS2SinCosFastTail(void);     /* File 2: the second piece of flPS2SinCosFast */
#endif

#endif
