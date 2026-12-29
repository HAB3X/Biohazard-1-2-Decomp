/* FILE 2 ONLY | include > plaza_cursor_f2_decls.h */
#ifndef PLAZA_CURSOR_F2_DECLS_H
#define PLAZA_CURSOR_F2_DECLS_H

#include "common.h"

typedef struct { s16 y[10]; } F2BarRows;
typedef struct { u16 pos[10][2]; } F2CursorRows;
extern F2BarRows D_005D40E0;
extern F2CursorRows D_005D41C0;

#endif
