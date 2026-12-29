/* BOTH GAMES | include > text_length.h */
#ifndef TEXT_LENGTH_H
#define TEXT_LENGTH_H

#include "common.h"

/* How many places a menu text takes. PAL File 1 asks the text drawer, because its text has accented letters. */
#ifdef VERSION_F1_PAL
s32 measure_text_width(const u8 *s);
#define TEXT_LENGTH(s) measure_text_width((const u8 *)(s))
#else
#define TEXT_LENGTH(s) strlen(s)
#endif

#endif
