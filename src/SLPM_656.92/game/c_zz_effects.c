// cc: mwcps2-3.0b38-030307 -O3 -str readonly
#include "common.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "item.h"
#include "game.h"
#include "gamedecl.h"


typedef struct {
    u8 unk0;
    u8 unk1;            /* 0x1 */
    s16 unk2;           /* 0x2 */
    s32 unk4;           /* 0x4 */
    void *owner;        /* 0x8 */
} EffectPart;
typedef struct {
    s8 used;
    u8 unk1[0x6F];
} EffectPartSlot;
EffectPart *func_00620610(void);
void func_00341EB0(DrawObjFull *obj);
void func_005B99B0(Obj250L *p);
Obj250L *func_00620280(Obj250L *at, u8 list, s8 where);
void func_005B99B0(Obj250L *e);
void construct_actor_attached_type32_effect_unless_definition_excludes_candidate(Thing *t, s8 n);
EffectPart *func_00620610(void);

void construct_actor_attached_type32_effect_unless_definition_excludes_candidate(Thing *t, s8 n) {
    Obj250L *p;

    if (t->kind == 1 && D_00357500[1].defs[t->def].unk5 == 1) {
        return;
    }
    p = func_00620280(NULL, 0, 1);
    if (p != NULL) {
        p->unk0 = 1;
        p->unk1 = 0;
        p->update = func_005B99B0;
        p->draw = func_00341EB0;
        p->kind = 0x32;
        p->unk4 = n;
        p->target = t;
    }
}

EffectPart *func_00620610(void) {
    EffectPartSlot *p;
    s32 i;

    if (D_0023BDBC == 0) {
        return NULL;
    }
    for (p = FIELD(&D_00306590, EffectPartSlot *, 0x90), i = 0; i < 0x100; i++, p++) {
        if (p->used == 0) {
            p->used = 1;
            D_0023BDBC--;
            return (EffectPart *)p;
        }
    }
    return NULL;
}
