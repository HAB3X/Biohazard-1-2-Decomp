/* BOTH GAMES | game > enemies > placement > placement_save_room.c */
/* The room's enemies: writing them back into the room's record when the player leaves, and making an enemy for a
   scripted scene.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "actor_step.h"
#include "alpha_hunter_actions.h"
#include "tentacle_tip.h"
#include "enemy_placement.h"
#include "enums/actor_type.h"



/* Writes every enemy's place, heading, health, posture and target back into the room's record, so the room is the same
   when it is entered again.

   When the game runs it: when the player leaves a room (Room_ClearForLeaving). Not when online.
   Name: worked out from what it does.
   Enemies with unkBA6 set are left out (what that byte marks is not known yet). Each enemy's row is found through
   unk27[0] of its set's row: the row number the list file gave it (Placement_LoadEnemyList).

   Games: Both games.
   Versions: Japanese. */
void Enemy_SaveRoomToSets(void) {
    Thing *t;
    EnemySet *e;

    if (is_session_submode_1_or_2() == 1) {
        return;
    }
    for (t = gEnemyList; t != NULL; t = t->next) {
        if ((u8)t->unkBA6 != 0) {
            continue;
        }
        e = &gEnemySets[gEnemySets[t->set].unk27[0]];
        e->pos[0] = t->pos[0];
        e->pos[1] = t->pos[1];
        e->pos[2] = t->pos[2];
        e->rot[0] = t->rot[0];
        e->rot[1] = t->rot[1];
        e->hp = t->hp;
        e->posture = t->posture;
        e->unk21 = t->unkB9E;
        e->target = t->targetIndex;
        if ((u8)t->targetIsNpc == 1) {
            e->target |= 0x80;
        }
    }
}

/* Makes an enemy for a scripted scene or a scripted prop.

   In: slot, which model slot to load into; kind, the enemy type; def and form, which variant. Out: the enemy (not yet
   in use or drawn; its update function is ScriptedEnemy_Update); NULL when the pool is empty. It loads the enemy's
   textures, model and data, shows all its parts at full colour, and for the Leech Man (type 27, 0x1B; File 1) starts
   the task that makes its body pulse. unk_CA0 and unk_CA1 start at "none" (-1, 0xFF), and the model's two pointers at
   unk1464 and unk1460 are cleared (what these hold is not known yet).
   When the game runs it: as a scripted scene sets up its enemies (no decompiled caller found yet).
   Name: worked out from what it does.

   How the games differ: File 2 takes the size from the variant (def), File 1 from the form.

   Games: Both games.
   Versions: Japanese. */
Thing *Enemy_AllocModelNode(u8 slot, u8 kind, s32 def,
        u8 form) {
    Thing *t;
    s32 i;

    if ((t = Enemy_Alloc(1)) == NULL) {
        return NULL;
    }
    t->active = 0;
    t->visible = 0; /* not drawn */
    t->type = ACTOR_TYPE_ENEMY;
    t->kind = kind;
    t->modelSlot = slot;
    t->def = def & 0xFF;
    t->form = form;
    t->update = ScriptedEnemy_Update;
    t->draw = (void (*)(Enemy *))Actor_DrawByKind;
    t->model = &D_0042A2C0[slot];
    t->moveScale = 1.0f;
#ifdef VERSION_F2
    t->scale[0] = t->scale[1] = t->scale[2] = gThingKinds[t->kind].defs[t->def].scale;
#else
    t->scale[0] = t->scale[1] = t->scale[2] = gThingKinds[t->kind].defs[t->form].scale;
#endif
    Enemy_TexLoadHook(t->form, t->modelSlot, t->kind, (u8)t->def);
    load_thing_slot_model(t->form, t->modelSlot, t->kind, (u8)t->def, 0);
    for (i = 0; i < t->model->nparts; i++) {
        t->partShown[i] = 1;
    }
    t->color[0] = 0xFF;
    t->color[1] = 0xFF;
    t->color[2] = 0xFF;
    t->color[3] = 0xFF;
    t->unk_CA0 = -1;
    t->unk_CA1 = 0xFF;
    t->model->unk1464 = NULL;
    t->model->unk1460 = NULL;
    if (Character_LoadDataBlock((DrawObjFull *)t, 2, t->kind) != 0) {
        Char_DataLoadHook(t, t->modelSlot + 4);
    }
#ifndef VERSION_F2
    switch (t->kind) {
    case 0x1B:
        create_callback_task(t, Leechman_UpdatePulses);
        break;
    }
#endif
    return t;
}
