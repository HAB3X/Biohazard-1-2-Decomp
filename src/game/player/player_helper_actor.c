// cc: mwcps2-3.0b52-030722 -O3 -sdatathreshold 0 -str readonly
/* BOTH GAMES | game > player > player_helper_actor.c */
/* Making the extra people of a message (a scripted cutscene) from the NPC model table.

   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "gamedecl.h"
#include "options.h"
#include "model.h"
#include "game_game_flow_game_setup_decls.h"
#include "player_npc_pool_decls.h"
#include "player_helper_actor_decls.h"
#include "actor_step.h"
#include "enums/actor_type.h"

/* Makes an extra person of NPC model `model` for a message: takes a free NPC, gives it the model's health, size and
   motion sets, and puts it at the origin, facing ahead, in the room the game is in. In form 1 it also gets one of the
   four attachment slots (a second model that goes with it) and shows its model part 1, which other forms hide. The NPC
   is updated and drawn as it stands, without the thinking of a room's NPC. Msg_PlaceCast calls it.
   Out: the NPC, or nothing (NULL) when the pool is full.
   Name: worked out from what it does.

   How the games differ: File 1 also copies the model's byte 3 (unkB9A).

   Games: Both games.
   Versions: Japanese. */
Npc *Npc_NewWithOptionalAttachment(u16 model, u8 form) {
    Npc *n;
    NpcModelInfo *info;
    f32 **look;
    u8 i;

    if ((n = Npc_Alloc(1)) == NULL) {
        return NULL;
    }
    info = &gNpcModelTable[(u16)model];
    n->active = 1;
    n->character = info->shared == 0 ? 3 : 5;
    n->npcModel = model;
    n->unk_4 = info->shared == 0 ? 3 : 5;
    n->type = ACTOR_TYPE_NPC;
    n->update = reset_player_frame_and_step;
    n->draw = (void *)Actor_DrawByKind;
    n->model = (ObjModel *)D_003F3090[n->kind];
    n->form = form;
    n->held = form == 1 ? Npc_ClaimAttachmentSlot() : 0xFF;
    Npc_LoadModelSlot(n->kind, (u8)n->npcModel, n->form, n->held);
    n->motionGroup = info->shared;
#ifndef VERSION_F2
    n->unkB9A = info->unk3;
#endif
    n->hp = info->hp;
    n->maxHp = n->hp;
    n->gravity = info->unkC;
    for (i = 0; i < ((Slot1468 *)n->model)->nparts; i++) {
        n->partShown[i] = 1;
    }
    if (n->form != 1) {
        n->partShown[1] = 0;
    }
    n->pos[2] = 0.0f;
    n->pos[1] = 0.0f;
    n->pos[0] = 0.0f;
    n->rot[2] = 0;
    n->rot[1] = 0;
    n->rot[0] = 0;
    n->scale[0] = n->scale[1] = n->scale[2] = info->scale;
    n->pushLocal[2] = 0.0f;
    n->pushLocal[1] = 0.0f;
    n->pushLocal[0] = 0.0f;
    n->pushWorld[2] = 0.0f;
    n->pushWorld[1] = 0.0f;
    n->pushWorld[0] = 0.0f;
    n->moveScale = 1.0f;
    n->shadowDef = (void *)D_006E7C30[0];
    look = D_006E7C50[0];
    *(Vec4f *)n->sphere = *(Vec4f *)*look;
    *(Vec4f *)n->prevSphere = *(Vec4f *)n->sphere;
    n->sphereGoal = *look;
    n->unkAB0 = D_0023AE88;
    n->hitShape = (void *)D_006E2480[info->unk4];
    n->unk1DC = n->unk_AEC;
    n->flags |= 2;
    /* its motion sets: the messages' own, the one its model shares, and its type's */
    n->motions[0] = D_0048D990;
    n->motions[1] = (u8)n->motionGroup != 0 ? D_004B7BA0 : D_004B9AF0;
    n->layerCount = 1;
    n->motions[2] = gCharacterMotionSets[n->unk_4];
    n->room = gOptionsScenario[1];
#ifdef VERSION_F2
    n->f2_unkFF5 = 1;
#else
    n->unkFD7 = 1;
#endif
    return n;
}
