/* FILE 2 ONLY | game > player > player_36_f2.c */
/* File 2's pieces of characters and monsters, not yet sorted into their own files: per-frame runners of several
   monsters' actions (the scissortail's among them), the scissortail's attack and falls, a character's dying or knocked-
   out start (Char_PickEndAction), finding a person by type and number, the virus percentage, riding on moving room
   objects, the NPC updates in our room, and copies of Thanatos's choices for two monsters that walk between rooms.

   A character or monster runs one action at a time (act[0]), a step of that action (act[1]) and pieces of the step
   (act[2]). Frames: 30 a second; a count divided by gFrameStep (2 at 30 a second) is in 60ths of a second. Distances
   and places are in game units; turns are 0x10000 to a full turn.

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
#include "room_object_push_f2.h"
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
void Char_UpdateFace(DrawObjFull *o);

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

/* Action 5 of one File 2 monster (entry 5 of its action table D_0071C3E0; which monster is not worked out yet): once a
   frame it runs the action's current step from the step table jtbl_0071C470 (hold_actor_hidden_until_scene_ready is
   step 0). Nothing can hit the monster in this action. On a step's first frame (piece 0) it makes the monster fully
   solid to see (unkCE7 255) and turns its touch test on (contactFlags 1).
   In: a, the monster. Out: nothing.
   Name: worked out from what it does (the "boss" in it is a guess; nothing shows which monster).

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

/* Step 0 of the same monster's action 5: it waits hidden until the room's scene lets it come in. Runs once a frame;
   walls do not stop it and nothing can hit it.
   Pieces (act[2]):
     0     hide it
     1     look at the scene's event flags (bank 6, flags 0x34, 0x3C, 0x36 and 0x37): with 0x34 or 0x3C up it stops for
           good (piece 0xFF, which does nothing); with 0x36 up and 0x37 down it keeps waiting. Otherwise, on the machine
           that runs the room, once its group is let out (gEnemySets released), it is put at spawn spot 2, the
                others are
           told (message 0x32), and it goes on to action 5, step 1
   (What scene these flags belong to is not worked out yet.)
   In: a, the monster. Out: nothing.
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

/* Runs once a frame for effect 0x24 or 0x25, which Effect_LinkRandomPairToActor ties to two characters so it follows
   their pose (Task_MoveItemAlongKeyCurves starts it). The player sees the effect sit on the character while that
   character plays one animation. It first stays hidden for 60 frames (2 seconds: unkC drops by 1 each frame). Then it
   shows only while the first character is in action 1, step 0xB6 or 0x40, playing motion 0x125; it takes its place from
   the other character's point (unk200) and moves each of its parts along their animation (Eff_SampleChildTrack). Its
   life (unkE) drops by 2 each frame; when the character leaves that animation, or the life runs out, the effect is
   freed.
   In: rw, the effect. Out: nothing.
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

/* The scissortail's attack (step 0 of its attack action, in both games' step tables), once a frame while it has a
   target. The player sees it strike (motion 0x12) with its attack sound (sound 0x17).
   Pieces (act[2]):
     0  turn its touch test off, start motion 0x12 and the sound
     1  play the animation at the speed its speed table gives; when it ends, choose what to do about the target
        (Scissortail_ReactToTarget)
   In: a, the scissortail. Out: nothing.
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

/* The File 2 scissortail's action 3 (entry 3 of its action table D_0071F660): once a frame it runs the action's current
   step from jtbl_0071F6D0. Every frame it marks its group as hurt (gEnemySets flag 0x10), and once its health is gone
   nothing can hit it. On a step's first frame (piece 0) it shows it at full colour.
   In: a, the scissortail. Out: nothing.
   Name: worked out from what it does (the "boss" in it is wrong: it is the scissortail's).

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

/* Step 0 of the File 2 scissortail's action 3: it plays one of its animations, motion 0x1C plus the way number
   (act[3]), then picks its next step (Scissortail_PickNextStep). Runs once a frame while the step lasts.
   In: a, the scissortail. Out: nothing.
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

/* The scissortail recoils (motion 0x21), then goes to action 4, step 0 (its dying action). Step 2 of its action 3 in
   File 2 (jtbl_0071F6D0) and of the File 1 table jtbl_006DE640. Runs once a frame while the step lasts.
   In: a, the scissortail. Out: nothing.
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

/* The File 2 scissortail's action 4, its dying (entry 4 of D_0071F660): once a frame it runs the action's current step
   from jtbl_0071F6F0. Once its health is gone nothing can hit it. On a step's first frame (piece 0) it shows it at full
   colour and clears the top byte of its flag word (unkBB8).
   In: a, the scissortail. Out: nothing.
   Name: worked out from what it does (the "boss" in it is wrong: it is the scissortail's).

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

/* Step 0 of the File 2 scissortail's action 4: it is struck down (motion 0x25), lies for a while, and either gets up
   (action 4, step 1, with health left) or dies (action 4, step 2). Runs once a frame while the step lasts.
   Pieces (act[2]):
     0  start motion 0x25, first turning it 0xE39 (about a twentieth of a turn) if it was in motion 0x23 or 0x24;
        with no health left it goes straight to piece 2
     1  count timer1 down (frames, 30 a second); when it passes 0, step 1 with health left, else step 2
     2  when the animation ends, step 2
   In: a, the scissortail. Out: nothing.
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

/* Starts a character's end when it is to die while held or grabbed: Char_CheckDeath and the hold steps (held by a
   zombie, a dog, at a bone, and others) call it. Its health becomes 0 and the other machines are told its new step. If
   it is to die now (status bit 0x200000, or hit flag 8), it drops what it holds and starts dying (action 4, step 0,
   piece step); others see "dying" (motion kind 0xA0). Otherwise it is marked dying (status bit 8) and goes to action 1,
   step 0x60, piece step (not worked out yet).
   In: o, the character; step, the piece to start at. Out: nothing.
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

/* Finds a person by kind and number, for code that only has the two numbers (an online message, a grab): kind 0 a
   player, 1 an NPC, 2 the enemy that enemy group n placed.
   In: type, the kind; n, the number. Out: the person, or NULL for any other kind.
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

/* Gives this machine's player's virus gauge as a percentage, for the item screen's virus readout, the results screen
   and the online updates.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
f32 Player_GetVirusPercent(void) {
    return Virus_GetPercent(&gPlayers[gGame.playerNo]);
}

/* Says whether a monster may not latch onto or pick this character now (the tentacle tip, the type-30 monster ask): 1
   when it is hidden, down or dying (status bits 0x1C8), or in action 1 doing something that must not be broken off, by
   what others see it doing (motion kind): going through a door or lift (0xB, 0xD, 0x1A, 0x21), and kinds 7, 8, 0xA,
   0x22 to 0x24, 0x27, 0x2B, 0x30, 0x31, 0x44 and 0x46 (not named yet).
   In: o, the character. Out: 1 when it must be left alone, else 0.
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

/* Keeps a character on a room object that pushes it, once a frame from Players_Update. The player sees the character
   moved along by the object. It does nothing when the character's flags or this frame's moves forbid it, or when it
   stands on no object (func_0063E290: one within 90 game units of its height) or on one with no model in the room. Else
   it moves the character by the push: the move that keeps it 51 game units from the object (func_0063E440), when that
   move points to no side with a wall next to it (Grid_FindBlockedSides); or else the way func_0063E650 finds
   round the walls.
   In: a, the character. Out: 1 when it moved the character, else 0.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 nudge_actor_by_surface_offset(ActorD *a) {
    RoomExtraSlot *rec;
    Vec3 delta;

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
    if (rec->obj == NULL) {
        return 0;
    }
    delta.x = 0.0f;
    delta.y = 0.0f;
    delta.z = 0.0f;
    if (func_0063E440(rec, &delta) == 0) {
        if (Grid_FindBlockedSides(rec, &delta) == 0) {
            a->pos[0] += delta.x;
            a->pos[1] += delta.y;
            a->pos[2] += delta.z;
            return 1;
        }
    }
    if (func_0063E650(rec, (Vec3 *)a->pos, &delta) == 0) {
        a->pos[0] += delta.x;
        a->pos[1] += delta.y;
        a->pos[2] += delta.z;
        return 1;
    }
    return 0;
}

/* Action 1 of one File 2 monster family (entry 1 of its action table D_00720110): its moving about. Once a frame it
   counts how often it came near each player (Enemy_UpdatePlayerInterest), looks for a target in steps 3 to 6, 0xB and
   0xC, runs the current step from f2_D_00720130, and in steps below 7 may head for an item lying on the floor
   (Enemy_GoToNearestItem). On a step's first frame (piece 0) it shows the monster, runs Enemy_ChangeShape
   and sets its size from its type in steps below 0xA, offline its push weight, and for variant 0 its shadow
   (D_00720940).
   In: a, the monster. Out: nothing.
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

/* Once a frame (Game_UpdateFrame, and once as a room finishes loading), for each NPC in the room this machine's player
   is in: checks the floor switches it stands on, moves its held item (when it holds one), swaps its walk for the wading
   walk at deep water (Char_SwapWadingWalkF2), turns its head to look at this machine's player (look mode 6) and updates
   its face. It also clears two marks each frame (unkBBC bit 0x80 and unkFBB; what they do is not known yet).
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
        Char_UpdateFace((DrawObjFull *)n);
        n = n->next;
    }
}

/* Room script op 0x81's last part (script_op_object_release_and_notify): marks an NPC of the given model as not in the
   room any more, so the room no longer places it. It clears bit 1 of the first of the 64 NPC records for that model
   whose byte 3 is 0 (the records with byte 3 set are skipped).
   In: model, the NPC's model. Out: 0.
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

/* Entry 0x11 of the partner jobs' table (offline room-script jobs): on its first frame it looks up the trigger area
   (zone of kind 1) numbered proxy for the job's player (Zone_FindKind1ById; the answer is not used here), makes the
   player's own place and heading where it stands, sets its walk-on to 100 game units and starts reaction 0x1D
   (Actor_QueueReaction). Then the job waits 150 frames (5 seconds) and ends.
   In: job, the job. Out: nothing.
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

/* Action 0 of a File 2 monster (which one is not worked out yet; nothing names this function): sets it up on its first
   frame. It builds its place-and-turn table (matrix) from its angles, shows it, clears its counters and timers and
   starts its first animation. When event flag 0x55 (bank 6) is up it goes straight to action 4 and is hidden, else to
   action 1.
   In: a, the monster. Out: nothing.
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

/* Starts a monster's slide: moves it on to the next piece, turns its touch test on, and sets the slide's length to 10 /
   gFrameStep frames (a sixth of a second). Its speed (accel) is spread over that length, and its forward tilt is taken
   off a part each frame until it is level. Nothing names this function in the code yet.
   In: a, the monster. Out: nothing.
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

/* While a monster is knocked back or thrown (Enemy_StepKnockedBack, Enemy_StepThrown), once a frame: keeps it from
   sinking below its floor, then looks for a floor of kind 0x81 from 500 game units above it; when the monster has just
   passed down through that floor this frame, Effect_SpawnForEnemy runs. What a kind-0x81 floor is is not
   worked out yet.
   In: a, the monster. Out: nothing.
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

/* Chooses what a monster does about its target, as Crow_ChooseActionF2 does for the crow: with its wait set (timer3),
   it goes on its way (action 1, step 0xA); it keeps moving (action 1, step 8) when its interest in the target is under
   250, the target is down or dying (status bits 0x8DC8), or it does not notice the target within 800 game units; else
   it attacks: action 2, step 0 ten times in 16, step 1 otherwise. It sets the step's timer and tells the other
   machines. Nothing names this function in the code yet.
   In: t, the monster. Out: nothing.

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

/* Starts a monster on a new action and step from its first piece, keeping the old action and step, and sets the step's
   timer. It also marks the change to be sent to the other machines (tellOthers: 0x20 for action 10, 1 otherwise). Many
   monsters' steps call it (the crow, falls, knock-backs, lunges).
   In: t, the monster; act, the action; step, the step. Out: nothing.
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

/* Entry 0x13 of the job table D_0074EE20: starts effect 12 at four fixed places (D_0074FD70), each given the job's
   first two numbers, then ends the job. What the effect looks like is not worked out yet.
   In: job, the job. Out: nothing.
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

/* Says whether a monster's attack animation is at its striking frames: animation frames 0 to 28 of motion 0x82, or 150
   to 168 of motion 0xD3 (animation frames; which monster is not worked out yet, and nothing names this function yet).
   In: a, the monster. Out: 1 at those frames, else 0.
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

/* A monster leaving by a door (Enemy_LeaveByDoor): it looks up the door's first route point (the answer is not used),
   then moves its group's entry to the room behind the door and tells the other machines
   (EnemySet_MoveThroughLinkAndTell, event 0x23, with a random 0 to 7).
   In: a, the monster; node, the route node; slot, the door link. Out: nothing.
   Name: worked out from what it does (the name says NPC; it is a monster's).

   Games: File 2 only.
   Versions: Japanese. */
void Npc_PickRouteSpot(ActorF2 *a, s32 node, s32 slot) {
    Vec3 pos;

    Enemy_PickRoutePoint(&pos, (s8)node, (s8)a->room);
    EnemySet_MoveThroughLinkAndTell(a, (void *)slot, 0x23,
                                                                              (s16)(random_number(1) & 7));
}

/* A copy of Thanatos's move picker (Thanatos_PickSpottedAction) for the monster that walks between rooms
   (Enemy_UpdateBrain): it picks one of sixteen moves at random from the table D_00750050 (action, step and piece; the
   piece is then set to 0xFF, the move's start), the move's wait before it may pick again (unkD6B), and its time
   (timer1) from one of four in D_24A598, given in 60ths of a second (divided by gFrameStep). It keeps its random pick
   and counter in D_24B2C8 and D_24B2D0. It skips Thanatos's room check.
   In: a, the monster. Out: nothing.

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

/* Says whether a monster has just changed to motion 0x6E, 0x6F or 0x70 (its new motion, unk1F2, differs from the last
   one, unk212). Which monster, and what these animations are, is not worked out yet; nothing names this function yet.
   In: a, the monster. Out: 1 or 0.
   Name: worked out from what it does (the name says NPC; monsters use it).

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

/* Turns parts of a monster's model by turns it keeps: the first set (unkD2C) on the bone numbered unkD3D and on bone 4,
   the second (unkD3E) on the bone numbered unkD4F. When unkD51 is 0 both are switched off. Which parts these are (a
   head, a neck) is not worked out yet; nothing names this function yet.
   In: a, the monster. Out: nothing.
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

/* Runs the phase an NPC's conversation has reached (scriptPhase), once a frame from Npc_RunTalk: 0 waits for the story
   to reach the talk (Npc_StartConversation), 1 makes the NPC safe from hits and starts its scripted action
   (func_007038F0), 2 waits for that action to end (func_007039B0), 3 keeps the NPC standing by (func_00703A00).
   In: t, the NPC. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_007037C0(ActorF2 *t) {
    switch (t->scriptPhase) {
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

/* Action 5 of the monster whose action table is D_00750110 (one that walks between rooms; its steps are D_00750150).
   Once a frame it runs the current step, but first, while it is free to pick (unkD6B 0) and finds a target
   (Enemy_PickTarget, interest 250), it attacks (Thanatos_PickAttackSecondCopy) when the target is within 150 game units
   and half a turn of its view (Enemy_NoticeBrainTargetB), else picks one of its random moves (func_007086A0).
   In: a, the monster. Out: nothing.
   Name: worked out from what it does (the name says NPC; it is a monster's).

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

/* Action 6 of the same monster (D_00750110, steps D_00750160), once a frame: with no target it runs
   Enemy_ResetShapesAndDecide (not
   named yet). When this machine runs the room, the monster is not in either of two animations (D_0071A140, D_0071A146)
   and it notices its target within 100 game units, it attacks (Thanatos_PickAttackSecondCopy); else it runs the current
   step.
   In: a, the monster. Out: nothing.
   Name: worked out from what it does (the name says NPC; it is a monster's).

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

/* Says whether a monster should let go of its target (kept in D_24B2EC), the same test as Caterpillar_ShouldDropTarget.
   A player or NPC is let go when out of the game, down or dying (status bits 0x400 or 8) or in motion kind 0xA; any
   other target when the monster's unkC4A is 0 (what it holds is not known yet).
   In: a, the monster. Out: 1 to let go, else 0.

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

/* The same copy of Thanatos's move picker as func_00702220, for the monster of D_00750110 (Npc_UpdateBrainA,
   Enemy_StepAction): one of sixteen moves at random from D_00750240, the wait from D_00750243, the time from one of
   four in D_24A5D0 in 60ths of a second (divided by gFrameStep); its random pick and counter are D_24B2F0 and D_24B2F8.
   In: a, the monster. Out: nothing.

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

/* The same test as Npc_IsInSpecialMotion (just changed to motion 0x6E, 0x6F or 0x70), a second copy for another
   monster. Nothing names this function yet.
   In: a, the monster. Out: 1 or 0.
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

/* Counts the frames while this machine runs the monster's room (Player_OwnsActorRoom); every 30 frames (1 second) it
   sets the monster's message number (unkC54) to 0x47 to send to the others, and starts counting again. Runs once a
   frame from Enemy_StepAction.
   In: a, the monster. Out: nothing.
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

/* The same as Npc_ApplyBoneAngles (turns two parts of the model by the turns it keeps), a second copy for another
   monster. Nothing names this function yet.
   In: a, the monster. Out: nothing.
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

/* Entry 1 of the action table D_007502E0 (a File 2 monster not worked out yet), once a frame. Its step number (act[1])
   says what to do: 0 sets its width and depth sizes to 1, starts its first animation (func_00709C60) and moves on to
   step 1; 1 plays the animation on (Enemy_AdvanceTracksAndLoop); any other step hides it.
   In: a, the monster. Out: nothing.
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

/* Finds the two monsters this one works with: the first live enemy of type 15 (kept in unkD38) and the first of type 42
   (unkD3C), each when it has none yet. Which monsters these types are is not worked out yet; nothing names this
   function yet.
   In: a, the monster. Out: nothing.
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

/* Says whether a monster in motion 0 or 1 is free to act: 1 when neither of its two partner monsters (types 15 and 42,
   found by Enemy_FindLinkedKinds) is in motion 1 or 2; a missing partner counts as free. Nothing names this function
   yet.
   In: a, the monster. Out: 1 or 0.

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

/* Sends a monster to its action 4 when it should be: with no health left to step 2 (its death), or when
   Enemy44_HurtSecondPart says it was hit to step 0. Called by func_0070C2B0 and Enemy44_ChooseNextStep, two of its
   steps.
   In: a, the monster. Out: 1 when it changed action, else 0.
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

/* Starts the first live enemy of type 62 whose number (unk4) is id: its timer one frame behind this monster's, its
   turns cleared, and, when this monster's player (unkC56) is in the game, facing that player; it then starts its action
   3 from the beginning. Which monsters these are is not worked out yet; nothing names this function yet.
   In: a, the monster; id, the number to look for. Out: nothing.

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
