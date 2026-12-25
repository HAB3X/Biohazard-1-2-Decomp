// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > not sorted yet > model_component_parameters.c */
/* The copy of a model part's settings into a model's own copy. Its own file because it rebuilds only with -O4,s.
   Games: Both games.
   Versions: Japanese. */
#include "common.h"

typedef struct {
    u8 pad0[0xC6];
    u16 id;
    u8 padC8[0xD4 - 0xC8];
    s32 paramD4;
    s32 paramD8;
    u8 padDC[0x15C - 0xDC];
    s16 table[10];
} CompBank;
typedef struct {
    CompBank **models;
    CompBank **bank;
    u8 pad8[0x816 - 8];
    u16 count;
} CompSet;
typedef struct {
    u8 pad0[0x34];
    CompSet *set;
} CompOwner;

/* When a character's walk starts from a move of the same kind (Char_StartWalkMotion), copies the settings of model
   part `id` (two numbers at 0xD4 and 0xD8 and a list of ten at 0x15C; what they hold is not known yet) from the
   model's shared part list into the character's own copy of each part with that id, so the walk carries on from
   where the last move left off. Nothing happens when the character has no copies.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Model_CopyPartParameters(CompOwner *o, u16 id) {
    CompSet *s = o->set;
    CompBank **models = s->models;
    CompBank **bank = s->bank;
    u8 i;
    u8 j;

    if (*bank != 0) {
        for (i = 0; i < s->count; i++) {
            if (id == models[i]->id) {
                bank[i]->paramD4 = models[i]->paramD4;
                bank[i]->paramD8 = models[i]->paramD8;
                for (j = 0; j < 10; j++) {
                    bank[i]->table[j] = models[i]->table[j];
                }
            }
        }
    }
}
