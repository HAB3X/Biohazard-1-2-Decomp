/* The global pointer in libhttp: the application's callbacks and allocators run with its own $gp, which the library
   saves when they are set, switches to around the call and switches back. */
#ifndef NETHTTP_LIBHTTP_GP_H
#define NETHTTP_LIBHTTP_GP_H

/* match: only asm reads or writes $gp; the memory clobber makes the function pointer be read again after the switch */
#define GET_GP(v) __asm__ __volatile__("move %0, $gp" : "=r"(v))
#define SET_GP(v) __asm__ __volatile__("move $gp, %0" : : "r"(v) : "memory")

#endif
