// cc: ee-gcc2.96 -O2 -G0
/* libm: atan2 forwards to the IEEE routine. */

double __ieee754_atan2(double y, double x);

double atan2(double y, double x) {
    return __ieee754_atan2(y, x);
}
