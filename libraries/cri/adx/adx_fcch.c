// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adx_fcch.c */
/* Source: decompiled for this project from the game's code; no donor.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* libm: atan2 forwards to the IEEE routine. */

double __ieee754_atan2(double y, double x);

/* Works out the angle of the direction (x, y) in double precision (the C library's atan2), by passing straight on to
   the worker.
   Games: Both games.
   Versions: Japanese. */
double atan2(double y, double x) {
    return __ieee754_atan2(y, x);
}
