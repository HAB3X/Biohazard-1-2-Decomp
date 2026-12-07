// cc: mwcps2-3.0b38-030307 -O3 -str readonly
#include "common.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "item.h"
#include "game.h"
#include "gamedecl.h"

s16 find_resource_id_in_loaded_effect_resource_halfword_catalogue(s32 id);
void func_00627AC0(Obj250L *p, s16 kind);
Obj250L *func_00620280(Obj250L *at, u8 list, s8 where);
Obj250L *func_00661890(s16 id);

Obj250L *func_00661890(s16 id) {
    Obj250L *p;
    s16 k = find_resource_id_in_loaded_effect_resource_halfword_catalogue(id);

    if (k != -1) {
        if ((p = func_00620280(NULL, 0, 1)) != NULL) {
            func_00627AC0(p, k);
        }
        return p;
    }
    return NULL;
}
