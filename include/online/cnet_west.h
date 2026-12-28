/* BOTH GAMES | include > online > cnet_west.h */
#ifndef CNET_WEST_H
#define CNET_WEST_H
#if defined(VERSION_F2) && defined(NETFRONT_REGIONAL)
#define CNET_WEST_F2 1 /* the US and PAL builds of File 2 */
#endif
#if defined(VERSION_F1_US) || defined(CNET_WEST_F2)
#define CNET_WEST 1    /* the builds whose lobby client has the western work area */
#endif
/* A callback's result: by value in Japan, by address on the US and PAL discs, whose callbacks copy it first. Write one as
   f(CNET_RES_ARG(res)) { CNET_RES_TAKE(res) ... }, and its type in a prototype as CNET_RES_T. */
#ifdef CNET_WEST
#define CNET_RES_T CNET_RES *
#define CNET_RES_ARG(res) CNET_RES *res##_at
#define CNET_RES_TAKE(res) CNET_RES res = *res##_at;
#else
#define CNET_RES_T CNET_RES
#define CNET_RES_ARG(res) CNET_RES res
#define CNET_RES_TAKE(res)
#endif
#endif
