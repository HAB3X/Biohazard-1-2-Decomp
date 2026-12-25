// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > not sorted yet > character_common_work.c */
/* Work every character does (players, NPCs, and enemies that share it, such as the scissortail): the collision
   sphere, the hit list, looking for enemies in view, moving by the velocity, the world matrix, the item in hand,
   which way another faces, and picking what to aim at.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "vu0.h"
#include "thing.h"
#include "relation.h"
#include "item.h"
#include "gamedecl.h"
#include "player_movement.h"
#include "thanatos.h"
#include "caterpillar_init_f1.h"
#include "hit_shapes_decls.h"
#include "game_enemies_scissortail_decls.h"
#include "game_enemies_targeting_decls.h"
#include "game_not_sorted_yet_decls.h"
#include "character_common_work_decls.h"
#include "enums/actor_type.h"
#ifdef VERSION_F2
#include "actor_f2.h"
#endif

/* A character's skeleton: its bones by number (0x14 the neck, 0x15 the head); none when [0] is. */
#define ACTOR_BONES(o) ((FlBone **)((u8 *)(o)->model + 0x820))

typedef struct {
    f32 v[4];
} F32x4;     /* four floats copied as one (four loads, then four stores) */


extern Thing gEnemyPool[50];

s32 apply_item_use_result(DrawObjFull *o, u8 item);
s8 ItemSlot_CanUseByTypeFlag(u8 item, DrawObjFull *o);
s32 Char_PickAimTarget(DrawObjFull *o);

/* Keeps last frame's collision sphere (0x1AC) and, while a change is under way, moves the sphere one step toward the
   new one (0xCB8) each frame for the frames left in 0xCB2; on the last frame it takes the new sphere whole.
   Players_Update and Npcs_RunFrame call it every frame for each player and NPC.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Char_StepCollSphere(DrawObjFull *o) {
    *(F32x4 *)o->unk1BC = *(F32x4 *)o->unk1AC;
    if (o->unkCB1[1] == 0) {
        return;
    }
    if (--o->unkCB1[1] != 0) {
        o->unk1AC[0] += o->sphereStep[0];
        o->unk1AC[1] += o->sphereStep[1];
        o->unk1B4[0] += o->sphereStep[2];
        return;
    }
    *(F32x4 *)o->unk1AC = *(F32x4 *)(u32)o->unkCB8;
}

/* Puts a player or NPC on this frame's hit list (register_hit_entry, group 1): an NPC, or online another player,
   with tag 0; our own player with tag 3. It does nothing while a message scene plays (gGame.msgPlaying) or when move
   flag 4 says not. Players_Update and Npcs_RunFrame call it every frame.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Actor_QueueTagged(Actor *o) {
    if (gGame.msgPlaying != 1 && !(o->moveFlags & 4)) {
        if (is_session_offline() == 0 && o->type == ACTOR_TYPE_PLAYER && o->kind != gGame.playerNo) {
            register_hit_entry(o, 1, 0);
        } else if (o->type == ACTOR_TYPE_NPC) {
            register_hit_entry(o, 1, 0);
        } else {
            register_hit_entry(o, 1, 3);
        }
    }
}

/* NOT USED BY FILE 2: its own is not finished yet. */
#ifdef NON_MATCHING   /* 202 instructions against 209, 170 differ: registers, and where the loop is set up */
/* Finds the nth enemy a character can see, nearest first, or NULL. The enemy must be up and about (enemy flag 1
   clear), within range (game units), at most 300 game units above and 100 below, not hidden, and within half of fov
   of the character's heading (0x10000 a full turn): by the direction kept in the relation tables, or with mode 1 by
   the line from the character's bone 11 to the bone others look at. Char_UpdateHeadLook and Player_SetStickButtons
   call it.
   Name: worked out from what it does.
   How the games differ: File 2 has its own copy, not yet written as C.
   Games: File 1 only.
   Versions: Japanese. */
Thing *Char_FindEnemyInView(DrawObjFull *o, s32 mode, s16 fov, u8 nth, f32 range) {
    Vec3 eye;
    Vec3 to;
    s32 half;
    u8 n;
    u8 i;
    Relation *rel;
    Thing *t;
    u8 *list;

    i = 0;
    n = 0;
    if (o->type == ACTOR_TYPE_PLAYER) {
        list = gEnemiesNearPlayer[o->kind];
        rel = gPlayerRelations[o->kind];
    } else {
        list = gEnemiesNearNpc[o->kind];
        rel = gNpcRelations[o->kind];
    }
    for (half = fov / 2; list[i] != 0xFF && i < 50; i++) {
        t = &gEnemyPool[list[i]];
        if (t == NULL || t->active == 0 || t->model == NULL || (t->enemyFlags & 1)) {
            continue;
        }
        if (!(rel[list[i]].dist <= range) || !(t->pos[1] - o->pos[1] <= 300.0f) ||
            !(o->pos[1] - t->pos[1] <= 100.0f) || (u8)rel[list[i]].hidden != 0) {
            continue;
        }
        if (mode != 1) {
            if (!(flAbs((s16)(rel[list[i]].angle - o->rot[1])) <= flAbs(half))) {
                continue;
            }
        } else {
            eye = *(Vec3 *)ACTOR_BONES(o)[0xB]->world[3];
            if (((FlBone **)t->model->blockTable)[0] != NULL) {
                to = *(Vec3 *)((FlBone **)t->model->blockTable)[t->lookBone]->world[3];
            } else {
                to = *(Vec3 *)t->pos;
            }
            if (!(flAbs((s16)((s16)Geom_HeadingTo(&eye.x, &to.x) - o->rot[1])) <= flAbs(half))) {
                continue;
            }
        }
        if (n == nth) {
            return t;
        }
        n++;
    }
    return NULL;
}
#endif

/* Moves a character by its velocity (0x4E4, game units a frame in its own frame): turned by its angles, scaled by
   its width and depth unless move flag 8 says not (the flag is cleared after), and times its speed factor. Many
   enemy and character updates call it every frame (AlphaHunter_Update, Moth_Update and others).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Char_RotatedDisplacement(DrawObjFull *o) {
    f32 v[4];
    f32 m[16];
    f32 s[16];

    flmatInit(m);
    Mtx_SetAngles(o->unk90, o->rot[1], o->unk94, (Mat44 *)m);
    if (!(o->moveFlags & 8)) {
        flmatMakeScale(s, o->scale[0], 1.0f, o->scale[2]);
        flmatMul2(m, s);
    }
    o->moveFlags &= ~8;
    flvecApplyMat33(v, (f32 *)o->unk4E4, m);
    v[0] *= o->moveScale;
    v[1] *= o->moveScale;
    v[2] *= o->moveScale;
    o->pos[0] += v[0];
    o->pos[1] += v[1];
    o->pos[2] += v[2];
}

/* Builds a character's world matrix (0x50) from its angles and position and its facing direction (0xA8), after it
   adds this frame's pushes (0xD8 in its own frame, 0xE4 in the world's) to its position and clears them; then it
   tilts it to the ground (Char_TiltToGround). Enemy_UpdateAll, ScriptedEnemy_Update and the player updates call it
   every frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Char_UpdateMatrix(DrawObjFull *o) {
    f32 d[4];
    f32 z[4];
    f32 r[16];
    f32 *m = o->mtx;

    flmatInit(m);
    flmatInit(r);
    Mtx_SetAngles(0, o->rot[1], 0, (Mat44 *)r);
    z[2] = 1.0f;
    z[0] = 0.0f;
    z[1] = 0.0f;
    flvecApplyMat33((f32 *)&o->unkA8, z, r);
    Mtx_RotAngles(o->unk90, o->rot[1], o->unk94, m);
    flvecApplyMat33(d, o->pushLocal, m);
    o->pos[0] += d[0] + o->pushWorld[0];
    o->pos[1] += d[1] + o->pushWorld[1];
    o->pos[2] += d[2] + o->pushWorld[2];
    o->pushLocal[2] = 0.0f;
    o->pushLocal[1] = 0.0f;
    o->pushLocal[0] = 0.0f;
    o->pushWorld[2] = 0.0f;
    o->pushWorld[1] = 0.0f;
    o->pushWorld[0] = 0.0f;
    Char_TiltToGround(o);
    m[12] = o->pos[0];
    m[13] = o->pos[1];
    m[14] = o->pos[2];
}

/* Uses the item in hand when status bit 31 asks (the bit is cleared first). Our own player uses it when
   apply_item_use_result allows; an NPC first asks whether it may (ItemSlot_CanUseByTypeFlag: 0 plays a refusal
   sound, 1 needs apply_item_use_result too). The use itself is func_0062CF10. Players_AfterUpdate and
   Actors_UpdateInOurRoom call it every frame.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Char_UpdateHeldItem(DrawObjFull *o) {
    u8 item = o->handItem;

    o->status &= 0x7FFFFFFF;
    if (item == 0) {
        return;
    }
    if (o->type == ACTOR_TYPE_PLAYER && o->kind == gGame.playerNo) {
        if (apply_item_use_result(o, item) != 0) {
            func_0062CF10(o, item);
        }
    } else {
        if (o->type == ACTOR_TYPE_NPC) {
            switch (ItemSlot_CanUseByTypeFlag(item, o)) {
            case 0:
                request_actor_sound_or_class1_remap(o, 1);
                return;
            case 1:
                if (apply_item_use_result(o, item) == 0) {
                    return;
                }
                break;
            }
        }
        func_0062CF10(o, item);
    }
}

/* Answers 1 when, with how 0, p faces within a quarter turn (0x4000; 0x10000 a full turn) of o's heading, or with
   how 1, the direction from o to p is within a quarter turn of o's heading; else 0. The grab steps call it
   (Char_HeldByZombie, Char_HeldByDog, Char_HeldByLeechman, Char_StepSideDrop and others).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Char_IsInFrontOf(DrawObjFull *o, DrawObjFull *p, s8 how) {
    s16 ang[4];

    switch (how) {
    case 0:
        return (u16)(s16)(p->rot[1] - o->rot[1] + 0x4000) < 0x8001;
    case 1:
        get_angles_between_characters(o, p, ang);
        return (u16)(ang[1] - o->rot[1] + 0x4000) < 0x8001;
    }
}

/* For our own player only: records the item in hand as the item in use (useItem, with the player's number in itemA)
   and raises item event 0x20. The fire steps (Char_StepFire, Char_StepBurstFire, Char_StepStyleShot,
   Char_StepShotFollowUp), Char_TakePendingHit and motion events (MotEvent_Effect) call it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Player_PutAwayHandItem(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && o->kind == gGame.playerNo) {
        o->useItem = o->handItem;
        o->itemEvents |= 0x20;
        o->itemA = o->kind;
    }
}

#ifdef VERSION_F2
u8 *func_0063A6B0(DrawObjFull *o, s32 kind, f32 range);
ActorF2 *Char_PickEnemyInReach(ActorF2 *o, f32 range);

/* Picks what a character aims at: the nearest enemy within its weapon's range (the weapon table's byte 0xA times 100
   game units). Answers the target, or 0 for none. Char_StepReadyWeapon, the aim checks and Npc_WayFireRepeatedly
   call it when a gun is raised.
   Name: worked out from what it does.
   How the games differ: this is File 2's copy: for items 0xF to 0x12 and 0x135 it looks with func_0063A6B0 instead
   and keeps the target's kind with bit 7 set (0xFF: none). File 1's copy is the one below.
   Games: File 2 only.
   Versions: Japanese. */
s32 Char_PickAimTarget(DrawObjFull *o) {
    u8 *t;

    if ((u16)o->weaponKind != 0) {
        switch (gRoomItems[o->handItem].itemId) {
        case 0xF:
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x135:
            t = func_0063A6B0(o, 5, 100.0f * gWeapons[(u16)o->weaponKind].unk6[4]);
            if (t != NULL) {
                o->unkCDC = t[3] | 0x80;
            } else {
                o->unkCDC = 0xFF;
            }
            return (s32)t;
        }
    }
    return (s32)Char_PickEnemyInReach((ActorF2 *)o, 100.0f * gWeapons[(u16)o->weaponKind].unk6[4]);
}
#else
/* File 1's copy of Char_PickAimTarget (File 2's is above): the nearest enemy within the weapon's range, by
   Char_FindAimTarget.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Char_PickAimTarget(DrawObjFull *o) {
    return Char_FindAimTarget(o, 100.0f * gWeapons[(u16)o->weaponKind].unk6[4]);
}
#endif
