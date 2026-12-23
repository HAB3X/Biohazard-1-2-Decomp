/* BOTH GAMES | include > charload_decls.h */
#ifndef CHARLOAD_DECLS_H
#define CHARLOAD_DECLS_H

#include "common.h"
#include "model.h"
#include "options.h"

extern char D_002382D0[]; /* "ef%02d" */
extern char D_002382E0[]; /* "data\\rom\\etc\\efdata%02d.bin" */
extern char D_00238300[]; /* "efdata%02d.bin" */
extern char D_00238218[]; /* "objS%02d" */
extern char D_002380A8[];
extern char D_002380B8[];
extern char D_00238310[];
extern char D_00238320[];
extern char D_00238340[];
extern u8 D_00363910[];
extern u8 D_003632F0[];
extern u8 D_00363310[];
extern u8 D_0037B9B0[];
extern char *D_0023A0F8[]; /* the room files' folder first; a list (the original reads it by lui/lo, not $gp) */
extern char D_00238230[]; /* "%sr%03d\\e%03d%02d%02d.bin" */
extern char D_00238250[]; /* "e%03d%02d%02d.bin" */
extern char D_00238270[]; /* "ROOM EFFECT OVER!! (num %d)" */
extern char D_00238290[]; /* "ROOM EFFECT OVER!! (size %x)" */
extern char D_002382B0[]; /* "    ARE U OK?" */
extern char D_002382C0[]; /* "   PUSH START" */
extern s16 D_0023BB98; /* debug checks */
s32 read_room_file(const char *name, void *buf);
extern char D_002380C0[]; /* "%03d%02d%02d.bin" */
extern char D_002380E0[]; /* "DATA\\ROM\\MODEL\\ST_HIT\\r%03d\\w%s" */
extern char D_00238100[]; /* "w%s" */
extern char D_00238110[]; /* "DATA\\ROM\\MODEL\\ST_HIT\\r%03d\\g%s" */
extern char D_00238130[]; /* "g%s" */
extern u8 *D_003065FC[]; /* (Options) */

#endif
