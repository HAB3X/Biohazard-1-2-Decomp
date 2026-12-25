/* FILE 2 ONLY | game > player > player_36_f2.c */
/* File 2's pieces of characters and monsters, not yet sorted: per-frame runners of several monsters (bosses among
   them), the scissortail's attack and falls, a character's dying or recovery (Char_PickEndAction), finding a person by
   type and number, the virus percentage, riding on moving room objects, the NPC updates in our room, and copies of
   Thanatos's choices for other monsters.

   A character or monster runs one action at a time (act[0]), a step of it (act[1]) and pieces of the step (act[2]).
   Ticks: a sixtieth of a second; the game runs at 30 frames a second, two ticks a frame. Distances and places are in
   game units.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "options.h"
#include "rwork.h"
#include "enemy.h"
#include "savedtarget.h"
#include "actor_f2.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "message.h"
#include "ctrl.h"
#include "vu0.h"
#include "collection_f2.h"
#include "hit_shapes.h"
#include "actor_step.h"
#include "game_enemies_common_decls.h"
#include "game_setup.h"
#include "motionm.h"
#include "game_player_f2_decls.h"
#include "game_items_item_actions_decls.h"
#include "player_36_f2_decls.h"
#include "enums/floor_kind.h"
#include "enums/actor_type.h"

extern void (*jtbl_0071C470[])(ActorD *a);
extern void (*jtbl_0071F6D0[])(ActorD *a);
extern void (*jtbl_0071F6F0[])(ActorD *a);
s8 Actor_AdvanceMotionTracks(ActorD *a, f32 speed);
typedef struct ChildTrackPart ChildTrackPart;
s32 Eff_SampleChildTrack(Obj250L *e, ChildTrackPart *p, s32 id, s32 flags);
void Actor_SetTrackRestartMarks(ActorD *a);
void Enemy_SendChangedMessage(ActorD *a, s32 action);
void Enemy_SetSpawnSpot(ActorD *a, s32 i);
void Scissortail_StartMotion(ActorD *a, s32 motion);
void Sound_StartFromBank(ActorD *a, s32 x, s32 y);
s32 func_0063E440(RoomObjRec *rec, f32 *out);
s32 func_0063E600(RoomObjRec *rec, f32 *out);
void Scissortail_ReactToTarget(ActorD *a);

f32 Virus_GetPercent(DrawObjFull *o);
/* A thing in the room's pool: 0xDB0 bytes, 4 more than Thing has for File 2. */

extern void (*f2_D_00720130[])(ActorF2 *a);
s32 Enemy_PickTarget(ActorF2 *a, s32 range);
f32 Enemy_GetScale(ActorF2 *a);
void Enemy_UpdatePlayerInterest(ActorF2 *a, f32 c, s32 n, f32 d, s32 m);

void Zone_CheckFloorSwitches(void *a);
void update_held_item(void *a);
void Char_UpdateHeadLook(void *a, u8 mode);
void Char_UpdateFace(void *a);

/* A job that sends one player's actor an interaction code: its step at 4, a countdown at 0xC, the proxy id at 0x60 and
   the player at 0x100. */
typedef struct {
    u8 pad00[4];
    s8 step; /* 0x04 */
    u8 pad05[7];
    s16 timer; /* 0x0C */
    u8 pad0E[0x60 - 0xE];
    u8 proxy; /* 0x60 */
    u8 pad61[0x100 - 0x61];
    u8 player; /* 0x100 */
} ProxyJob;
extern void (*D_00750160[])(ActorF2 *a);
void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
void Enemy_StartMotionBlended(ActorF2 *a, s32 motion);
void Enemy_ResetShapesAndDecide(ActorF2 *a);
s32 Player_OwnsActorRoom(ActorF2 *a);
s32 Enemy_NoticesIfRunHere(ActorF2 *a, void *p, s32 c, s32 d, f32 range);
void Job_Clear(void *j);
void Effect_SpawnForEnemy();
void Zone_FindKind1ById(s32 id, s32 player);
void Actor_QueueReaction(ActorF2 *a, s32 code);

/* An effect job: the values it was started with are the words from 0x60; 0x68 and 0x100 are read by one handler
   each. */
typedef struct {
    u8 pad00[0x60];
    s32 w[6]; /* 0x60 */
} EffectJob;
void func_00709C60(Thing *t, s32 motion, f32 start);
s8 Enemy_AdvanceTracksAndLoop(DrawObjFull *o, f32 speed);
void EnemySet_MoveThroughLinkAndTell(ActorF2 *a, void *b, s32 c, s16 d);
void Model_SetBoneAngles(Actor *t, u8 node, s16 *ang);
extern void (*D_00750150[])(ActorF2 *);

/* Runs the handler for the actor's current step; on the first tick it first sets the actor's alpha (0xCE7) to full and
   its 0x115 flag. Runs from table D_0071C3E0[0x5].
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Boss_UpdateTable1(ActorD *a) {
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (a->act[2] == 0) {
        a->unkCE7 = 0xFF;
        a->contactFlags |= 1;
    }
    jtbl_0071C470[a->act[1]](a);
}

/* Holds the actor hidden: piece 0 hides it, piece 1 ends the action when the scene flags ask for it, otherwise, once
   we own its room and the flag of its enemy set is raised, it places the actor and starts action 5 step 1. Runs from
   table D_0071C470[0x0].
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void hold_actor_hidden_until_scene_ready(ActorD *a) {
    u32 flags;

    a->moveFlags |= 5; /* for this frame: walls do not stop it, nothing can hit it */
    a->unkCB0 |= 0x301;
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->visible = 0; /* not drawn */
        break;
    case 1:
        flags = gWorldState.flagBanks[6][1];
        if ((flags & 0x100000) != 0 || (flags & 0x10000000) != 0) {
            a->act[2] = 0xFF;
            break;
        }
        if ((flags & 0x400000) != 0 && (flags & 0x800000) == 0) {
            break;
        }
        if (gGamePlayerNo[0] == get_first_room_owner(a->room)) {
            if (gEnemySets[a->set].released != 0) {
                Enemy_SetSpawnSpot(a, 2);
                a->unkC48 = 2;
                gEnemySets[a->set].hiddenStep = 2;
                Enemy_SendChangedMessage(a, 0x32);
                Actor_SetAction(a, 5, 1);
            }
        }
        break;
    }
}

/* Render work that follows an actor's pose: it starts with a 60 tick pause, then shows only while the source actor is
   in action 1 step 0xB6 or 0x40 with motion 0x125, copies the target's offset, samples each child's transform and
   winds down by 2 a tick.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void update_pose_following_effect(RenderWork *rw) {
    ActorD *target;
    ActorD *src;
    RenderChild **list;
    s32 i;

    if (rw->state == 0) {
        rw->state++;
        rw->visible = 0; /* not drawn */
        rw->unkC = 0x3C;
        rw->unk1F8 = (s32)rw->unk1F4->data;
        rw->unkBC = 0.5f;
        rw->unkB8 = 0.5f;
        rw->unkB4 = 0.5f;
    }
    if (rw->unkC > 0) {
        rw->unkC--;
        return;
    }
    src = rw->unk28;
    target = rw->unk24;
    if (src->act[0] != 1 || (src->act[1] != 0xB6 && src->act[1] != 0x40) || src->unk212 != 0x125) {
        rw->visible = 0; /* not drawn */
        rw->unkE = -1;
    } else {
        rw->visible = 1; /* drawn */
        *(Vec3 *)rw->ofs = *(Vec3 *)target->unk200;
    }
    list = rw->list;
    if (rw->unkE < 0) {
        Effect_ReleaseParts(rw);
        Effect_Free(rw);
        return;
    }
    for (i = 0; i < rw->count; i++) {
        s32 id = *((s16 *)list + i);

        rw->unkF4[i] = Eff_SampleChildTrack((Obj250L *)rw,
                (ChildTrackPart *)list[i + 8], id, 4);
    }
    rw->unkE -= 2;
    rw->unk10 += 2;
}

/* While the actor has a target, plays motion 0x12 with a contact descriptor, waits for the animation (timed from a
   table) and then responds to the target. Runs from table jtbl_006DE630[0x0], jtbl_006DE630[0x0].
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Scissortail_AttackTarget(ActorD *a) {
    if (a->target != NULL) {
        switch (a->act[2]) {
        case 0:
            a->act[2]++; /* on to the next piece */
            a->contactFlags &= 0xFE;
            Scissortail_StartMotion(a, 0x12);
            Sound_StartFromBank(a, 0x17, 1);
            break;
        case 1:
            if (Actor_AdvanceMotionTracks(a, gEnemySpeedsColumn2[a->unkBB8.byte[1]][0]) > 0) {
                Scissortail_ReactToTarget(a);
            }
            break;
        }
    }
}

/* Runs the handler for the actor's current step after flagging its enemy set (0x10), marking it when it has no health
   left and, on the first tick, showing it with full colour. Runs from table D_0071F660[0x3].
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Boss_UpdateTable2(ActorD *a) {
    if (a->hp <= 0) {
        a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    }
    gEnemySets[a->set].dead |= 0x10;
    if (a->act[2] == 0) {
        a->visible = 1; /* drawn */
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
    }
    jtbl_0071F6D0[a->act[1]](a);
}

/* Starts a category motion chosen by the action's variant, waits for the animation to end, then switches to the
   follow-up action. Runs from table jtbl_0071F6D0[0x0].
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void play_category_motion_then_follow_up(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        Scissortail_StartMotion(a, a->act[3] + 0x1C);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            Scissortail_PickNextStep(a);
        }
        break;
    }
}

/* Plays reaction motion 0x21 and, when the animation ends, switches to action 4 step 0. Runs from table
   jtbl_006DE640[0x2], jtbl_0071F6D0[0x2].
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Scissortail_RecoilThenFall(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        Scissortail_StartMotion(a, 0x21);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            Scissortail_SetAction(a, 4, 0);
        }
        break;
    }
}

/* Runs the handler for the actor's current step after marking it when it has no health left and, on the first tick,
   showing it with full colour. Runs from table D_0071F660[0x4].
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Boss_UpdateTable3(ActorD *a) {
    if (a->hp <= 0) {
        a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    }
    if (a->act[2] == 0) {
        a->visible = 1; /* drawn */
        a->unkBB8.byte[3] = 0;
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
    }
    jtbl_0071F6F0[a->act[1]](a);
}

/* Reaction action: piece 0 starts the motion (turning the actor a little when it was playing motion 0x23 or 0x24; an
   actor with no health left goes to step 2), step 1 counts down and starts action 4 step 1 or 2 by its health, step 2
   waits for the animation to end. Runs from table D_0071F6F0[0x0].
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void run_reaction_motion_steps(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        if (a->motion == 0x23 || a->motion == 0x24) {
            a->rot[1] += 0xE39;
        }
        Scissortail_StartMotion(a, 0x25);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        if (a->hp <= 0) {
            a->act[2] = 2;
        }
        break;
    case 1:
        if (--a->timer1 < 0) {
            if (a->hp > 0) {
                Scissortail_SetAction(a, 4, 1);
            } else {
                Scissortail_SetAction(a, 4, 2);
            }
        }
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            Scissortail_SetAction(a, 4, 2);
        }
        break;
    }
}

/* Sends the actor to its dying state or to a recovery state by its flags, drops what it holds and tells the others.
   Called by Char_CheckDeath, Char_HeldAtBone, Char_HeldByDog, Char_HeldByNeptune, Char_HeldByZombie and others.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Char_PickEndAction(DrawObjFull *o, s32 step) {
    if ((o->status & 0x200000) || (o->hitFlags & 8)) {
        o->hp = 0; /* no health left */
        o->status |= 0x210000;
        Char_DropHeldItems(o, 0); /* drop what it holds */
        o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = step;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
        Char_DropHeldItems(o, 0); /* drop what it holds */
    } else {
        o->hp = 0; /* no health left */
        o->status &= ~0x68;
        o->status |= 0x8;
        o->act[0] = 1;
        o->act[1] = 0x60;
        o->act[2] = step;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
    }
}

/* Returns a character by type and number: 0 a player, 1 an NPC, 2 the enemy that an enemy set placed. Called by
   Actor_StepHitByOwner, Actor_StepHitThenDie, Actor_StepHitThenDieB, Actor_StepHitTurnAway, Char_BittenByPattern and
   others.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void *Char_Get(u8 type, u8 n) {
    void *p = NULL;

    switch (type) {
    case 0:
        p = &gPlayers[n];
        break;
    case 1:
        p = &gNpcPool[n];
        break;
    case 2:
        p = &gEnemyPool[gEnemySets[n].obj];
        break;
    }
    return p;
}

/* Returns the current player's virus percentage. Called by Char_ChangeVirusGauge, Char_SendUpdate,
   Inventory_DrawVirusPercent, Player_GetVirusBandLocal, ResultScreen_DrawStatsPage and others.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
f32 Player_GetVirusPercent(void) {
    return Virus_GetPercent(&gPlayers[gGame.playerNo]);
}

/* Tells whether the actor is hidden, flagged out, or in one of the action 1 states that must not be broken off. Called
   by Enemy30_PickFreeSlot, TentacleTip_ClingAndBite, TentacleTip_PickAttachNode, func_0065A490, update_attachment.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Char_CannotBeDisturbed(DrawObjFull *o) {
    if (o->visible == 0) {
        return 1;
    }
    if (o->status & 0x1C8) {
        return 1;
    }
    if (o->act[0] != 1) {
        return 0;
    }
    switch (o->motionKind) {
    case 8:
    case 0xA:
    case 0xB:
    case 0xD:
    case 0x1A:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x27:
    case 0x2B:
    case 0x30:
    case 0x31:
    case 7:
    case 0x44:
    case 0x46:
        return 1;
    }
    return 0;
}

/* Carries the actor along with the room object it stands on (one whose word at 0x2C is set), unless its flags forbid
   it; returns whether it moved. Called by Players_RoomStart, Players_Update.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 nudge_actor_by_surface_offset(ActorD *a) {
    RoomObjRec *rec;
    f32 delta[3];

    if ((a->unkBB8.word & 0x1000000) != 0) {
        return 0;
    }
    if ((a->moveFlags & 1) != 0) {
        return 0;
    }
    rec = func_0063E290(a);
    if (rec == NULL) {
        return 0;
    }
    if (rec->used == 0) {
        return 0;
    }
    if (rec->unk2C == 0) {
        return 0;
    }
    delta[0] = 0.0f;
    delta[1] = 0.0f;
    delta[2] = 0.0f;
    if (func_0063E440(rec, delta) == 0) {
        if (func_0063E600(rec, delta) == 0) {
            a->pos[0] += delta[0];
            a->pos[1] += delta[1];
            a->pos[2] += delta[2];
            return 1;
        }
    }
    if (func_0063E650(rec, a->pos, delta) == 0) {
        a->pos[0] += delta[0];
        a->pos[1] += delta[1];
        a->pos[2] += delta[2];
        return 1;
    }
    return 0;
}

/* State dispatcher of an enemy's free actions: runs Enemy_UpdatePlayerInterest, which counts how often it came close
   to a player, looks for a target in steps 3 to 6, 0xB and 0xC, and on the first step shows the enemy at its type's
   size and sets its collision mask and its value from D_00720940. Every frame it runs the handler for its step from
   f2_D_00720130, and below step 7 it may go after an item pickup. Runs from table D_00720110[0x1].
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_Update(ActorF2 *a) {
    f32 size;

    Enemy_UpdatePlayerInterest(a, a->unkBE4, a->unkCA8, a->unkBE8, 0x11);
    if ((a->act[1] >= 3 && a->act[1] <= 6) || a->act[1] == 0xB || a->act[1] == 0xC) {
        Enemy_PickTarget(a, 0xFA);
    }
    if (a->act[2] == 0) {
        a->visible = 1; /* drawn */
        a->castsShadow = 1;
        a->unkCE7 = 0xFF;
        if (a->unk5 != 2 && a->act[1] < 0xA) {
            if (((ActorAltF2 *)a)->unkBBB >= a->unkBC4 + 1) {
                Enemy_ChangeShape(a, 1);
            } else {
                Enemy_ChangeShape(a, 0);
            }
            size = Enemy_GetScale(a);
            a->scaleX = a->scaleY = a->scaleZ = size;
        }
        if (is_session_offline() == 1 && a->unk5 != 2) {
            a->weight = Actor_GetPushWeight(a);
        }
        if (a->unk5 == 0) {
            a->shadowDef = D_00720940[a->unk5];
        }
    }
    f2_D_00720130[a->act[1]](a);
    if (a->act[1] < 7) {
        Enemy_GoToNearestItem(a);
    }
}

/* Once a frame, for each NPC in our player's room: its floor switches, held item, step, head and face. Called by
   Game_UpdateFrame, Room_FinishLoading.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Actors_UpdateInOurRoom(void) {
    ActorFlagsF2 *n = gNpcList;

    while (n != NULL) {
        /* @bug: the list does not advance here, so an inactive actor in it would hang the game. */
        if (n->active == 0) {
            continue;
        }
        if (n->unk1E2 != gPlayers[gGamePlayerNo[0]].room) {
            n = n->next;
            continue;
        }
        Zone_CheckFloorSwitches(n);
        n->unkBBC &= ~0x80;
        if (n->unkBB8 & 0x80000000) {
            update_held_item(n);
        }
        Char_SwapWadingWalkF2((struct Character *)n);
        Char_UpdateHeadLook(n, 6);
        n->unkFBB = 0;
        Char_UpdateFace(n);
        n = n->next;
    }
}

/* Marks the first free record of an NPC model as not placed (File 2 skips records with the byte at 3 set). Called by
   script_op_object_release_and_notify.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Npc_UnplaceModel(u32 model) {
    u8 i;

    for (i = 0; i < 64; i++) {
        if (model == gNpcRecords[i].unk4) {
            if (gNpcRecords[i].unk3 == 0) {
                gNpcRecords[i].unk7 &= 0xFE;
                break;
            }
        }
    }
    return 0;
}

/* Once, hands the player's actor the interaction proxy named by the job (its own position and heading become the place
   to stand), then waits 150 frames and ends the job. Runs from table D_006D5D30[0x11].
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Job_PlacePlayerAtProxy(ProxyJob *job) {
    ActorF2 *a;

    if (job->step == 0) {
        a = (ActorF2 *)&gPlayers[job->player];
        Zone_FindKind1ById(job->proxy, job->player);
        a->standHeading = a->rot[1];
        *(Vec3 *)a->standPos = *(Vec3 *)a->pos;
        a->walkOn = 100.0f;
        a->unkAEA = 0;
        Actor_QueueReaction(a, 0x1D);
        job->step = 1;
        job->timer = 0x96;
    }
    if (--job->timer < 0) {
        Job_Clear(job);
    }
}

/* Puts the actor into its start pose: builds its matrix from its rotation, clears its counters and flags and starts
   action 4 (hidden) when event flag 0x55 is up, otherwise action 1.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Npc_InitActor(ActorF2 *a) {
    Mtx_SetAngles(a->rot[0], a->rot[1], a->rot[2], (Mat44 *)a->mtx);
    a->visible = 1; /* drawn */
    a->unkC9C = 0;
    a->motion = -1;
    a->shadowDef = 0;
    a->hitShape = 0;
    memset(&a->unkBFC, 0, 4);
    memset(&a->timer0, 0, 8);
    Enemy_StartMotionBlended(a, 0);
    if (gWorldState.flagBanks[6][2] & 0x200000) {
        a->act[0] = 4;
        a->act[1] = 0;
        a->act[2] = 0;
        a->act[3] = 0;
        a->visible = 0; /* not drawn */
        return;
    }
    a->act[0] = 1;
    a->act[1] = 0;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Moves to the next action step, sets a blend length from the frame rate and spreads its velocity and the return to
   level pitch over that time.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Actor_BeginSlide(ActorF2 *a) {
    a->act[2]++; /* on to the next piece */
    a->contactFlags |= 1;
    a->timer1 = 0xA / gFrameStep;
    Vec3_Scale(((ActorAltF2 *)a)->accel, &a->unkD18, 1.0f / (f32)(a->timer1 + 1));
    a->unk98 = (f32)-a->rot[0] / (f32)a->timer1;
}

/* Keeps the actor at or above its floor limit, finds the floor 500 units above its position down to it, and starts
   Effect_SpawnForEnemy when it dropped through that floor this frame. Called by Enemy_StepKnockedBack,
   Enemy_StepThrown.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Actor_CheckSpecialFloor(ActorF2 *a) {
    u8 kind;
    Vec3 probe;

    if (a->floorKind != FLOOR_KIND_NONE) {
        if (!(a->floorY < a->pos[1])) {
            a->pos[1] = a->floorY;
        }
    }
    probe = *(Vec3 *)a->pos;
    probe.y += 500.0f;
    a->unkD40 = Coll_GetFloorHeight(&probe.x, &kind, 0x81);
    if (kind == 0x81) {
        if (!(a->prevPos[1] <= a->unkD40) && a->pos[1] <= a->unkD40) {
            Effect_SpawnForEnemy(a, 0);
        }
    }
}

/* Chooses what the actor does about its target, as Crow_ChooseActionF2 does for the crow: keeps going (action 1, step
   8) when the target is in a state it ignores, is not noticed within 800 units or interests it little; otherwise
   action 2, with step 0 ten times in 16. With its timer set, action 1 step 10.

   Games: File 2 only.
   Versions: Japanese. */
void func_006F6F10(Thing *t) {
    DrawObjFull *target = t->target;

    if (target != NULL) {
        t->prevAct[0] = t->act[0];
        t->prevAct[1] = t->act[1];
        t->act[2] = 0;
        t->act[3] = 0;
        if (t->timer3 != 0) {
            t->act[0] = 1;
            t->act[1] = 0xA;
        } else {
            if (t->interest[(u8)t->unkC25][t->targetIndex] < 250 || (target->status & 0x8DC8)) {
                t->act[0] = 1;
                t->act[1] = 8;
            } else if (Enemy_Notices(t, target, 0x10000, 10, 800.0f) == 0) {
                t->act[0] = 1;
                t->act[1] = 8;
            } else if ((random_number(1) & 0xF) < 10) {
                t->act[0] = 2;
                t->act[1] = 0;
            } else {
                t->act[0] = 2;
                t->act[1] = 1;
            }
        }
        Enemy_InitStepTimer(t);
        t->tellOthers = 1; /* (online) tell the other players' machines */
    }
}

/* Saves the actor's action and step, enters a new action and step and sets its control value (0x20 in action 10, 1
   otherwise). Called by Crow_ThreePartMotion, Enemy_RunFallAction, Enemy_StepKnockedBack, Enemy_StepLunge,
   Enemy_ThreePartMotion and others.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_EnterActionStep(Thing *t, s32 act, s32 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    Enemy_InitStepTimer(t);
    if ((u8)act == 10) {
        t->tellOthers = 0x20;
    } else {
        t->tellOthers = 1; /* (online) tell the other players' machines */
    }
}

/* Starts effect 12 at four positions, giving each the job's first two values, then ends the job. Runs from table
   D_0074EE20[0x13].
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Job_SpawnFourEffects(EffectJob *job) {
    f32 m[16];
    s32 i;
    s16 *e;

    flmatInit(m);
    for (i = 0; i < 4; i++) {
        e = (s16 *)Shot_CreateAt(0, m, &D_0074FD70[i], 12);
        if (e != NULL) {
            e[6] = job->w[0];
            e[7] = job->w[1];
        }
    }
    Job_Clear(job);
}

/* Returns 1 while motion 0x82 is between frame 0 and 28 or motion 0xD3 is between frame 150 and 168, otherwise 0.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Motion_IsInHitWindow(ActorF2 *a) {
    f32 frame;

    switch (a->unk1F2) {
    case 0x82:
        frame = a->motionTracks;
        if (!(frame < 0.0f) && frame <= 28.0f) {
            return 1;
        }
        break;
    case 0xD3:
        frame = a->motionTracks;
        if (!(frame < 150.0f) && frame <= 168.0f) {
            return 1;
        }
        break;
    }
    return 0;
}

/* Samples a node's first route point, which it does not use, and updates the actor's record with a random descriptor
   index 0 to 7. Called by Enemy_LeaveByDoor.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Npc_PickRouteSpot(ActorF2 *a, s32 node, s32 slot) {
    Vec3 pos;

    Enemy_PickRoutePoint(&pos, (s8)node, (s8)a->room);
    EnemySet_MoveThroughLinkAndTell(a, (void *)slot, 0x23,
                                                                              (s16)(random_number(1) & 7));
}

/* Thanatos_PickSpottedAction's copy without the room check and with its own random pick (D_24B2C8) and counter
   (D_24B2D0): picks one of sixteen actions at random from D_00750050, with its wait from D_24A598. Called by
   Enemy_UpdateBrain.

   Games: File 2 only.
   Versions: Japanese. */
void func_00702220(ActorF2 *a) {
    s32 i;

    D_24B2C8 = random_number(1) & 0xF;
    for (D_24B2D0 = 0; (i = D_24B2D0) < 3; D_24B2D0++) {
        a->act[i] = D_00750050[D_24B2C8][i];
    }
    a->act[2] = 0xFF;
    a->act[3] = 0;
    a->unkD6B = D_00750053[D_24B2C8 * 4];
    a->timer1 = D_24A598[random_number(1) & 3];
    a->timer1 = a->timer1 / gFrameStep;
}

/* Tells whether the actor's motion at 0x1F2 is 0x6E, 0x6F or 0x70 and differs from the one at 0x212.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Npc_IsInSpecialMotion(ActorF2 *a) {
    u16 second = a->unk1F2;

    if (second == a->unk212) {
        return 0;
    }
    if ((u32)(second - 0x6E) <= 1U || second == 0x70) {
        return 1;
    }
    return 0;
}

/* Applies the actor's two stored angle triples (at 0xD2C and 0xD3E) to model nodes (the first to the node at 0xD3D and
   to node 4, the second to the node at 0xD4F), or switches both off when the byte at 0xD51 is 0.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Npc_ApplyBoneAngles(ActorF2 *a) {
    if (a->unkD51 == 0) {
        a->unkD2C = 0;
        a->unkD3E = 0;
        return;
    }
    if (a->unkD2C != 0) {
        Model_SetBoneAngles(&a->actor, a->unkD3D, &a->unkD2C);
        Model_SetBoneAngles(&a->actor, 4, &a->unkD2C);
    }
    if (a->unkD3E != 0) {
        Model_SetBoneAngles(&a->actor, a->unkD4F, &a->unkD3E);
    }
}

/* Runs the handler for the NPC's current phase (four phases). Called by Npc_RunTalk.

   Games: File 2 only.
   Versions: Japanese. */
void func_007037C0(ActorF2 *t) {
    switch (t->unk1168) {
    case 0:
        Npc_StartConversation(t);
        break;
    case 1:
        func_007038F0(t);
        break;
    case 2:
        func_007039B0(t);
        break;
    case 3:
        func_00703A00(t);
        break;
    }
}

/* Runs the handler of the actor's current step; while the byte at 0xD6B is 0 and it finds a target it goes to
   Thanatos_PickAttackSecondCopy or func_007086A0 instead. Runs from table D_00750110[0x5].
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Npc_UpdateBrainA(ActorF2 *a) {
    if (a->unkD6B == 0 && Enemy_PickTarget(a, 0xFA) != 0) {
        if (Enemy_NoticeBrainTargetB(a, 0x8000, 150.0f) != 0) {
            Thanatos_PickAttackSecondCopy(a);
            return;
        }
        func_007086A0(a);
        return;
    }
    D_00750150[a->act[1]](a);
}

/* Follows the actor's target: with no target runs Enemy_ResetShapesAndDecide; when the target gate admits it hands
   over to Thanatos_PickAttackSecondCopy; otherwise runs the handler for the current step. Runs from table
   D_00750110[0x6].
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Npc_UpdateBrainB(ActorF2 *a) {
    void *target = a->target;

    D_24B2EC = target;
    if (target == NULL) {
        Enemy_ResetShapesAndDecide(a);
        return;
    }
    if (Player_OwnsActorRoom(a) != 0 && a->unk1F2 != D_0071A140[0] && a->unk1F2 != D_0071A146[0]
        && Enemy_NoticesIfRunHere(a, D_24B2EC, 0x4718, 0xE, 100.0f) != 0) {
        Thanatos_PickAttackSecondCopy(a);
        return;
    }
    D_00750160[a->act[1]](a);
}

/* 1 when the target in D_24B2EC should be dropped: a player or NPC who is out of the game, has bit 0x400 or 8 of 0xBB8
   set or is in motion kind 0xA; any other target when the actor's flag 0xC4A is clear. Caterpillar_ShouldDropTarget
   for this target.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00705AA0(ActorF2 *a) {
    ActorF2 *t;

    t = D_24B2EC;
    switch (t->type) {
    case ACTOR_TYPE_PLAYER:
    case ACTOR_TYPE_NPC:
        if (Char_IsOutOfGame((DrawObjFull *)t, 0) == 0) {
            t = D_24B2EC;
            if (!(t->unkBB8 & 0x400)) {
                if (t->motionKind != 0xA && !(t->unkBB8 & 8)) {
                    break;
                }
            }
        }
        return 1;
    default:
        if (a->unkC4A == 0) {
            return 1;
        }
        break;
    }
    return 0;
}

/* Thanatos_PickSpottedAction's copy without the room check and with its own random pick (D_24B2F0) and counter
   (D_24B2F8): picks one of sixteen actions at random from D_00750240, with its wait from D_24A5D0. Called by
   Enemy_StepAction, Npc_UpdateBrainA.

   Games: File 2 only.
   Versions: Japanese. */
void func_007086A0(ActorF2 *a) {
    s32 i;

    D_24B2F0 = random_number(1) & 0xF;
    for (D_24B2F8 = 0; (i = D_24B2F8) < 3; D_24B2F8++) {
        a->act[i] = D_00750240[D_24B2F0][i];
    }
    a->act[2] = 0xFF;
    a->act[3] = 0;
    a->unkD6B = D_00750243[D_24B2F0 * 4];
    a->timer1 = D_24A5D0[random_number(1) & 3];
    a->timer1 = a->timer1 / gFrameStep;
}

/* Same test as Npc_IsInSpecialMotion, for another kind's table.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Npc_IsInSpecialMotion2(ActorF2 *a) {
    u16 second = a->unk1F2;

    if (second == a->unk212) {
        return 0;
    }
    if ((u32)(second - 0x6E) <= 1U || second == 0x70) {
        return 1;
    }
    return 0;
}

/* Counts the frames in which Player_OwnsActorRoom holds and after 30 of them sets byte 0xC54 to 0x47 and starts again.
   Called by Enemy_StepAction.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Npc_TickLoopTimer(ActorF2 *a) {
    if (Player_OwnsActorRoom(a) != 0) {
        a->unkD66++;
        if (a->unkD66 >= 0x1E) {
            a->unkC54 = 0x47;
            a->unkD66 = 0;
        }
    }
}

/* Same as Npc_ApplyBoneAngles, for another kind.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Npc_ApplyBoneAngles2(ActorF2 *a) {
    if (a->unkD51 == 0) {
        a->unkD2C = 0;
        a->unkD3E = 0;
        return;
    }
    if (a->unkD2C != 0) {
        Model_SetBoneAngles(&a->actor, a->unkD3D, &a->unkD2C);
        Model_SetBoneAngles(&a->actor, 4, &a->unkD2C);
    }
    if (a->unkD3E != 0) {
        Model_SetBoneAngles(&a->actor, a->unkD4F, &a->unkD3E);
    }
}

/* Piece 0 sets the x and z scales to 1.0 and calls func_00709C60, piece 1 runs Enemy_AdvanceTracksAndLoop, any other
   piece hides the actor. Runs from table D_007502E0[0x1].
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Actor_PlayThenHide(ActorF2 *a) {
    switch (a->act[1]) {
    case 0:
        a->act[1]++;
        a->scaleZ = 1.0f;
        a->scaleX = 1.0f;
        func_00709C60((Thing *)a, 0, 0.0f);
        break;
    case 1:
        Enemy_AdvanceTracksAndLoop((DrawObjFull *)a, 1.0f);
        break;
    default:
        a->visible = 0; /* not drawn */
        break;
    }
}

/* Looks up the first live actors of kind 0xF and 0x2A in the actor list and links them at 0xD38 and 0xD3C when not
   linked yet.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_FindLinkedKinds(ActorLinksF2 *a) {
    ActorF2 *p;

    if (a->unkD38 == NULL) {
        for (p = gEnemyList; p != NULL; p = p->next) {
            if (p->active != 0 && p->kind == 0xF) {
                a->unkD38 = p;
                break;
            }
        }
    }
    if (a->unkD3C == NULL) {
        for (p = gEnemyList; p != NULL; p = p->next) {
            if (p->active != 0 && p->kind == 0x2A) {
                a->unkD3C = p;
                return;
            }
        }
    }
}

/* Whether, in motion 0 or 1, neither linked actor (kinds 0xF and 0x2A) is in motion 1 or 2 (a missing one counts as
   not).

   Games: File 2 only.
   Versions: Japanese. */
s32 func_0070F8F0(ActorLinksF2 *a) {
    s8 n;
    ActorF2 *p;

    if (a->motion == 0 || a->motion == 1) {
        n = 0;
        if ((p = a->unkD38) == NULL) {
            n++;
        } else if (p->motion != 1 && p->motion != 2) {
            n++;
        }
        if ((p = a->unkD3C) == NULL) {
            n++;
        } else if (p->motion != 1 && p->motion != 2) {
            n++;
        }
        if (n == 2) {
            return 1;
        }
    }
    return 0;
}

/* Switches the actor to action 4 (step 2 when it has no health left, step 0 when Enemy44_HurtSecondPart allows);
   returns 1 when it switched. Called by func_0070C2B0, func_0070D990.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Enemy_CheckDeathOrHit(ActorF2 *a) {
    if (a->hp <= 0) {
        func_0070DE40(a, 4, 2);
        return 1;
    }
    if (Enemy44_HurtSecondPart(a, 0, 0) != 0) {
        func_0070DE40(a, 4, 0);
        return 1;
    }
    return 0;
}

/* Wakes the first live actor of kind 0x3E whose unk4 is id: one frame less on its timer than this one, its angles
   cleared and, when byte 0xC56 names a player in the game, its heading turned to that player; then action 3.

   Games: File 2 only.
   Versions: Japanese. */
void func_0070FDC0(ActorF2 *a, u8 id) {
    ActorF2 *p;
    ActorF2 *found = NULL;

    for (p = gEnemyList; p != NULL; p = p->next) {
        if (p->active != 0 && p->kind == 0x3E && p->unk4 == id) {
            found = p;
            break;
        }
    }
    if (found != NULL) {
        found->timer1 = a->timer1 - 1;
        found->rot[2] = 0;
        found->rot[1] = 0;
        found->rot[0] = 0;
        if (a->unkC56 < gCharacterCount) {
            found->rot[1] = Enemy_GetBearingToPlayer((Thing *)a, a->unkC56);
        }
        found->act[0] = 3;
        found->act[3] = 0;
        found->act[2] = 0;
        found->act[1] = 0;
    }
}
