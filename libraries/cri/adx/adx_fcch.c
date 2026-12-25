// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adx_fcch.c */
/* Source: decompiled for this project from the game's code; no donor.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* libm: atan2 forwards to the IEEE routine. */

double __ieee754_atan2(double y, double x);

/* Works out the angle of the direction (x, y), in radians (a whole turn is about 6.28), with extra-precise numbers.
   It is the standard maths function atan2 of the C library (the shared toolbox every C program links in), and it
   only hands the work on to __ieee754_atan2, the function that does the sum. The game uses it to work out which way
   the player pushes an analogue stick (compute_stick_angle_and_magnitude).
   Name: the C library's standard name (also in Monster Hunter's symbol list).
   Games: Both games.
   Versions: Japanese. */
double atan2(double y, double x) {
    return __ieee754_atan2(y, x);
}
