// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > effects > effect_spawn_held_spray_f2.c */
/* The spray of a weapon that is held down in File 2. */

#include "common.h"
#include "effect.h"
#include "effect_spawn_held_spray_f2.h"

enum {
    EFFECT_KIND_HELD_SPRAY = 9
};

/* Makes the spray of a weapon that is held down. The spray (0 or 4) is the first of four rows, one for each turn. An
   owner has one spray at a time, except that the running spray (Effect_UpdateHeldSpray) adds its next puff with
   HELD_SPRAY_ANOTHER.
   File 2 only. */
void Effect_SpawnHeldSpray(void *owner, Mat44 *m, Vec3 *pos, s32 spray, u32 turnAndSwitch) {
    void *def[2];
    EffectDefinition *definition;
    EffectPartTrack *parts;
    u32 another;
    u32 id;
    u32 turn;
    Obj250L *e;

    if (owner == NULL) {
        return;
    }
    another = turnAndSwitch & HELD_SPRAY_ANOTHER;
    if (another == 0) {
        e = gEffectListHead[0];
        /* match: a for or while loop jumps to its test first; the original tests before the loop instead. */
        if (e != NULL) {
            do {
                if (e->kind == EFFECT_KIND_HELD_SPRAY && e->unk5 == 0 && e->target == owner) {
                    return;
                }
                e = e->next;
            } while (e != NULL);
        }
    }
    turn = turnAndSwitch & ~HELD_SPRAY_ANOTHER;
    id = gHeldSprays[spray + turn].id;
    if ((e = Effect_AllocForId(id)) != NULL) {
        e->kind = EFFECT_KIND_HELD_SPRAY;
        e->unk5 = another != 0;
        Effect_SelectVariant(e, id, gHeldSprays[spray + turn].variant);
        if ((u16)e->unk206 <= 0xFE) {
            Effect_FindDefinition(e, def, (u16)e->unk206);
            definition = def[0];
            parts = def[1];
            e->update = Effect_UpdateHeldSpray;
            e->unk4 = spray;
            e->draw = Effect_DrawQueuedPart;
            e->timer0 = turnAndSwitch & ~HELD_SPRAY_ANOTHER;
            *(Vec3 *)e->ofs = *pos;
            e->mtx = NULL;
            if (m != NULL) {
                flmatCopy(&e->mtxCopy, m);
                e->mtx = &e->mtxCopy;
            }
            e->target = owner;
            e->flags = EFFECT_FLAGS_STANDARD;
            Effect_InitParts(e, definition, parts, gEffectMasks[id]);
        } else {
            Effect_Free(e);
        }
    }
}
