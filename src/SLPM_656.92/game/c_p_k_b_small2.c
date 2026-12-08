#include "common.h"
#include "options.h"
#include "gamedecl.h"
#include "thing.h"

extern Options D_00306590;
void func_006CA7A0(Thing *t);
void func_006CA760(Thing *t);

/* Runs a step only in scenario 0x1A. */
void func_006CA760(Thing *t) {
    switch (D_00306590.unk1A) {
    case 0x1A:
        func_006CA7A0(t);
        break;
    }
}
