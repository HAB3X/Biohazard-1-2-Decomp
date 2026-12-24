/* BOTH GAMES | game > enemies > placement > placement_save_room.c */
/* Keeping the room's enemies in their enemy sets when the player leaves the room (Enemy_SaveRoomToSets), and making
   an enemy node for a cutscene or scripted prop (Enemy_AllocModelNode). */

#include "common.h"
#include "thing.h"
#include "actor_step.h"
#include "alpha_hunter_actions.h"
#include "tentacle_tip.h"
#include "enemy_placement.h"
#include "enums/actor_type.h"



/* Leaving a room (not as a guest online): each enemy's place, health and target go back into its enemy set, for
   when the room is entered again.
   Both games. */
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

/* Allocates an enemy node for a cutscene or scripted prop, loads its textures and model, shows all of its parts, and
   starts the phase-fraction task for kind 0x1B (File 1; File 2 takes the size from the descriptor, not the form).
   Both games. */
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
