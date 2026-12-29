/* FILE 2 ONLY | include > enemies_f2_decls.h */
#ifndef ENEMIES_F2_DECLS_H
#define ENEMIES_F2_DECLS_H

#include "common.h"
#include "thing.h"

extern u16 gOptionsRoom[];

int memset();

void Enemy_HideByType(Thing *t);

#endif
