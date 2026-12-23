// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* FILE 2 ONLY | game > effects > pool > pool_create_child_f2.c */
/* The pool of effects (File 2): File 2's own function that starts an effect; it drops an effect whose id has no
   definition. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "options.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "vu0.h"
#include "effect_pool.h"
#include "game_effects_pool_decls.h"
#include "game_types.h"
#include "game_effects_shared_types.h"

       /* 0x8 */

Obj250L *Effect_AllocForId(s16 id);
void Effect_FindDefinition(s32 unused, void **out, s32 n);
void Effect_InitParts(Obj250L *p, EffectDef *def, EffectPartDef *parts, s32 mask);
extern u8 Effect_DrawQueuedPart[];

/* Creates a effect for a child effect with its own offset and an optional parent matrix; a resource without a
   track header is dropped again.
   File 2 only. */
Obj250L *Effect_Spawn(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update) {
    void *def[2];
    Obj250L *p;

    if ((p = Effect_AllocForId(id)) != NULL) {
        Effect_SelectVariant(p, id, variant);
        if ((u16)p->unk206 < 0xFF) {
            Effect_FindDefinition((s32)p, def, (u16)p->unk206);
            p->update = update;
            p->unk4 = 0;
            p->draw = Effect_DrawQueuedPart;
            *(Vec3 *)p->ofs = *(Vec3 *)ofs;
            p->mtx = NULL;
            if (m != NULL) {
                flmatCopy(&p->mtxCopy, m);
                p->mtx = &p->mtxCopy;
            }
            p->flags = flags | 0xA000;
            Effect_InitParts(p, def[0], def[1], mask);
            return p;
        }
        Effect_Free(p);
        p = NULL;
    }
    return p;
}
