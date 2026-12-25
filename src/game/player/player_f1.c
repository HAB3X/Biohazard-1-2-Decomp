/* FILE 1 ONLY | game > player > player_f1.c */
/* File 1's own pieces of the player and NPC code that have no better home yet: combining two items on the item
   screen, the sounds of one enemy type's animations, the online claim on a room's switch or spot, two effect
   updates, taking an NPC out of the room's list, the updates of NPC models 0x64 and 0x6A, and the step that uses the
   item in hand at a door spot. Frames: 30 a second.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "thing.h"
#include "ver.h"
#include "gamedecl.h"
#include "vu0.h"
#include "camera.h"
#include "actor_motion_step.h"
#include "actor_step.h"
#include "effect_parts.h"
#include "enemy_update.h"
#include "hurt_terminal_step.h"
#include "game_effects_pool_decls.h"
#include "game_items_inventory_decls.h"
#include "game_player_commands_decls.h"
#include "game_player_types.h"
#include "crow_actions.h"
#include "game_player_f1_decls.h"
#include "game_player_decls.h"
#include "player_f1_decls.h"




/* The animation speed factor (1, or 0.5 when the actor's flag is set) and the blend length factor (1 or 2). */

/* The NPC cycle record at 0x10A4 of an NPC (game/other_characters/scripted_jobs/scripted_jobs.c). */
typedef struct NpcCycle NpcCycle;

/* An actor as the motion dispatchers read it: its motion layers and the few members their conditions test. */
typedef struct {
    u8 pad0[0x2 - 0x0];
    u8 unk2;                    /* 0x2 */
    u8 pad3[0x8 - 0x3];
    u8 unk8;                    /* 0x8 */
    u8 pad9[0x92 - 0x9];
    s16 unk92;                  /* 0x92 */
    u8 pad94[0x148 - 0x94];
    u8 unk148;                  /* 0x148 */
    u8 pad149[0x1E4 - 0x149];
    ThingLayer layers[4];       /* 0x1E4 */
    u8 pad264[0x520 - 0x264];
    s16 unk520;                 /* 0x520 */
    u8 pad522[0x54F - 0x522];
    u8 unk54F;                  /* 0x54F */
    u8 pad550[0xCA8 - 0x550];
    u16 unkCA8;                 /* 0xCA8: the weapon in hand */
} MotionActor;
void Enemy_PlaySoundAtFrame(s32 frame, MotionActor *t, s32 sound, s32 range, f32 speed);

/* The slot update message: the slot, whether it is set, and how often it was set. */

/* The table of an effect's parts: their ids and the parts themselves. */
typedef struct {
    s16 ids[16];
    void *parts[16];
} PartTable;
void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);

typedef struct {
    u8 pad[0x1124];
    Vec3 goal;
} GoalView;

f32 Char_GetDistance(void *a, void *b);
void Npc_NextPhase(Npc *n);

/* Combines two carried items after the player picks them on the item screen (the partner AI uses it too). Some pairs
   combine at once, with no animation: the combine kinds 7, 8, 0x16 and 0x17 that Item_GetCombineKind gives (which
   item pairs those are is in the game's combine table, not here); the second item goes when it is used up.
   Otherwise, when Item_FindPairAction finds a loading action (such as loading ammunition into a gun), the character
   starts it: action 1, step 0x40 (Char_StepCombineItems; others see motion kind 0x1C, not named yet), with the way to
   load in act[3].
   In: o, the character; first and second, the two item slots. Out: 1 when it is over (nothing to do, or done at
   once), 0 when the loading action started.
   Name: worked out from what it does. The name is in lower case, unlike its neighbours; it is listed for a rename.

   Games: File 1 only.
   Versions: Japanese. */
s32 combine_items(DrawObjFull *o, u8 first, u8 second) {
    s32 kind;
    u8 pending;

    /* Either item gone: nothing to do. */
    if (gRoomItems[first].active == 0) {
        return 1;
    }
    if (gRoomItems[second].active == 0) {
        return 1;
    }
    /* The combinations that happen at once, with no animation. */
    kind = Item_GetCombineKind(first, second) & 0xFF;
    switch (kind) {
    case 7:
    case 8:
    case 0x16:
    case 0x17:
        switch (Item_Combine(first, second)) {
        case 3:
            Char_LetGoOfItem(o, second);
            break;
        }
        o->weaponKind = Char_GetHeldWeaponKind(o);
        return 1;
    }
    /* A loading action? (0: none, 0xFF: not now) */
    pending = Item_FindPairAction(o, &first, &second);
    switch (pending) {
    case 0:
    case 0xFF:
        return 1;
    }

    /* Start the loading step (action 1, step 0x40), with the two items and the way to load. */
    o->motionKind = 0x1C; /* what others see it doing: number 0x1C (not named yet) */
    o->act[0] = 1;
    o->act[1] = 0x40;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o); /* remember where it stands as this begins */
    o->loadItem = first;
    o->loadWith = second;
    o->act[3] = pending;
    return 0;
}

/* Does nothing: the empty entry of File 1's character step table (action_tables_f1.c).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Noop_Void(void) {
}

/* Runs Char_StepFaceMotions (by its name, the characters' face animations). Runs once a frame in File 1's phase 4,
   while a message plays (game_phase_play_message_f1.c), with the other updates that keep the room moving.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Face_UpdateMotion(void) {
    Char_StepFaceMotions();
}

/* The animation events of File 1's enemy type 18 (not identified yet): the sounds tied to frames of its animations.
   Enemy_RunMotionEvents runs it once a frame for each such monster.
   How to read the lines below: for the animation the monster's main layer is playing (0x68, 0x96 and so on, numbers
   in its animation set), each Enemy_PlaySoundAtFrame(frame, t, sound, bank, speed) plays sound number `sound` of
   sound bank `bank` when the animation passes animation frame `frame`. What each sound is (a footstep, a cry) is not
   known yet: they are numbers in the game's sound lists.
   In: t, the monster; speed, how fast its animation plays. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Enemy18_PlayMotionEvents(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x68:
        Enemy_PlaySoundAtFrame(0, t, 8, 2, speed);
        Enemy_PlaySoundAtFrame(0x40, t, 8, 2, speed);
        break;
    case 0x69:
        Enemy_PlaySoundAtFrame(0x46, t, 8, 2, speed);
        break;
    case 0x96:
        Enemy_PlaySoundAtFrame(0xA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3A, t, 0, 2, speed);
        break;
    case 0x97:
        Enemy_PlaySoundAtFrame(0x14, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x36, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x40, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x50, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x5C, t, 0, 2, speed);
        break;
    case 0x98:
    case 0x99:
        Enemy_PlaySoundAtFrame(8, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2C, t, 0, 2, speed);
        break;
    case 0x9A:
        Enemy_PlaySoundAtFrame(0xA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x22, t, 0, 2, speed);
        break;
    case 0x9B:
    case 0x9C:
        Enemy_PlaySoundAtFrame(6, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xC, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x18, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0, 2, speed);
        break;
    case 0x9E:
        Enemy_PlaySoundAtFrame(4, t, 2, 0, speed);
        break;
    case 0x9D:
    case 0x9F:
    case 0xA0:
    case 0xA1:
        Enemy_PlaySoundAtFrame(2, t, 3, 0, speed);
        break;
    case 0xA2:
    case 0xA5:
    case 0xA7:
    case 0xA9:
        Enemy_PlaySoundAtFrame(0, t, 0xE, 0, speed);
        break;
    case 0xA4:
        Enemy_PlaySoundAtFrame(0, t, 2, 0, speed);
        break;
    case 0xAB:
    case 0xAC:
    case 0xAD:
        Enemy_PlaySoundAtFrame(0x14, t, 2, 0, speed);
        break;
    case 0xAE:
        Enemy_PlaySoundAtFrame(0x10, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x22, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x30, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x42, t, 0, 2, speed);
        break;
    case 0xC8:
        Enemy_PlaySoundAtFrame(0xA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x18, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x24, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3A, t, 0, 2, speed);
        break;
    case 0xC9:
        Enemy_PlaySoundAtFrame(0x10, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x24, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3C, t, 0, 2, speed);
        break;
    case 0xFA:
        Enemy_PlaySoundAtFrame(6, t, 0xA, 0, speed);
        break;
    case 0xFC:
        Enemy_PlaySoundAtFrame(0x38, t, 2, 0, speed);
        break;
    case 0xFD:
        Enemy_PlaySoundAtFrame(0x28, t, 0xC, 0, speed);
        break;
    case 0x136:
    case 0x141:
        Enemy_PlaySoundAtFrame(4, t, 4, 0, speed);
        break;
    case 0x137:
        Enemy_PlaySoundAtFrame(0x1A, t, 2, 0, speed);
        break;
    case 0x138:
        Enemy_PlaySoundAtFrame(0x22, t, 4, 0, speed);
        break;
    case 0x139:
        Enemy_PlaySoundAtFrame(0x14, t, 2, 0, speed);
        break;
    case 0x13B:
        Enemy_PlaySoundAtFrame(0xA, t, 7, 0, speed);
        break;
    case 0x13C:
        Enemy_PlaySoundAtFrame(0x46, t, 7, 0, speed);
        break;
    case 0x192:
        Enemy_PlaySoundAtFrame(0x32, t, 0xC, 0, speed);
        break;
    case 0x196:
        Enemy_PlaySoundAtFrame(4, t, 0xA, 0, speed);
        break;
    case 0x1F6:
        Enemy_PlaySoundAtFrame(0x1E, t, 0xC, 0, speed);
        break;
    case 0x1FE:
        Enemy_PlaySoundAtFrame(0, t, 0xA, 0, speed);
        break;
    }
}

/* Takes or lets go of a claim: a room thing (such as a switch or a spot to stand on) that only one player may use at a
   time. The room's interaction jobs and scripts call it when a player starts or stops using such a thing.
   In: slot, the claim (one of 16); set, 1 to take and 0 to let go; time, how long the claim lasts, in frames (30 a
   second); owner, the player. Online (session sub-mode 1 or 2, not offline) it only notes the time, counts one more
   request when taking (gClaimCounts), and sends the change to the others (message kind 2); the holder is set when the
   answer comes back. When someone else holds it, the time is cleared and then at once set again by the next line, so
   the clear has no effect (its twin Claim_RequestOrRelease stops there instead). Offline it sets the holder at once
   (0xFF: none), unless another player holds it, which clears the time instead.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Claim_TakeOrRelease(s32 slot, s32 set, s16 time, u8 owner) {
    ClaimMsg msg;
    u8 *claimed;
    u8 held;

    /* Online: note the time (and, when taking it, count one more request), then send the change to the others. */
    if (is_session_submode_1_or_2() == 1 && is_session_offline() == 0) {
        if (set != 0) {
            held = gClaimHolders[slot];
            if (held != 0xFF && held != gGamePlayerNo[0]) {
                gClaimTimes[slot] = 0;
            }
            gClaimTimes[slot] = time;
            gClaimCounts[slot]++;
        } else {
            gClaimTimes[slot] = time;
        }
        msg.slot = slot;
        msg.kind = 2;
        msg.size = 8;
        msg.type = 3;
        msg.set = set;
        msg.count = gClaimCounts[slot];
        Session_SendMessage(5, &msg, 1, 4);
        return;
    }
    /* Offline: take it unless someone else holds it, or let it go. */
    if (set != 0) {
        claimed = &gClaimHolders[slot];
        held = *claimed;
        if (held != 0xFF && held != owner) {
            gClaimTimes[slot] = 0;
            return;
        }
        *claimed = owner;
        return;
    }
    gClaimHolders[slot] = 0xFF;
}

/* The once-a-frame update of an effect (a short-lived picture such as smoke, sparks or a glow) that rides on something.
   Its settings word (unk23C) holds yes-or-no choices, one per bit: with bit 1 it copies where the followed thing is
   and how it is turned (its matrix, the table of numbers that places and turns a model), then adds its own offset;
   with bit 8 also its own turn. Each frame it works out how each of its parts looks now (each part's own animation,
   unk23E picks how); its life (timer1) counts down by 2 a frame, so it is in sixtieths of a second at 30 frames a
   second. When the life runs out the effect starts again from its full life (unk240) with bit 2, stays as it is with
   bit 4, or is freed. Which effects use it is not shown here.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void tick_follow_effect(Obj250L *e) {
    Mat44 m;
    PartTable *pt;
    s32 i;

    if (e->act[0] == 0) {
        e->act[0] = 1;
        e->visible = 1; /* drawn */
    }
    if (e->unk23C & 1) {
        e->mtxCopy = *(Mat44 *)e->target;
        if (e->unk23C & 8) {
            flmatInit((f32 *)&m);
            Mtx_SetAngles(*(s16 *)e->unk90, e->unk92, *(s16 *)e->unk94, (Mat44 *)&m);
            flmatMul33_2((f32 *)&e->mtxCopy, (f32 *)&m);
        }
        flvecApplyMat33(e->ofs, (f32 *)&e->unkC0[0x18], (f32 *)&e->mtxCopy);
    }
    if (e->timer1 < 0 && (e->unk23C & 2)) {
        e->timer1 = e->unk240;
        e->timer2 = 0;
    }
    pt = (PartTable *)e->partIds;
    if (e->timer1 < 0) {
        if (!(e->unk23C & 4)) {
            Effect_ReleaseParts(e);
            Effect_Free(e);
        }
    } else {
        for (i = 0; i < e->nparts; i++) {
            /* match: (kept this way to rebuild the original exactly) the part's number is read into its own variable
               first, which keeps the original's order. */
            s32 id = pt->ids[i];

            e->unkF4[i] = evaluate_render_effect_child_transform_scalar_tracks_and_camera_adjustment(
                e, pt->parts[i], id, e->unk23E);
        }
        e->timer1 -= 2;
        e->timer2 += 2;
    }
}

/* The once-a-frame update of an effect that always faces the camera (as tick_follow_effect, but kept in front of the
   camera: its offset is turned the way the camera looks and added to the camera's place, so it stays at the same spot
   on screen, turned to face the viewer). Its life counts down by 2 a frame (sixtieths of a second); when it runs out
   the effect stays as it is (bit 4 of its settings word) or is freed. Which effects use it (something drawn over the
   view) is not shown here.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Effect_TickFacingCamera(Obj250L *e) {
    Mat44 m;
    Vec3 dir;
    PartTable *pt;
    s32 i;

    flmatInit(&m);
    if (e->act[0] == 0) {
        e->act[0] = 1;
        e->visible = 1; /* drawn */
        e->mtxCopy = m;
        e->mtx = NULL;
        e->pos = *(Vec3 *)e->ofs;
    }
    dir.x = -(gCamera.target.x - gCamera.pos.x);
    dir.y = -(gCamera.target.y - gCamera.pos.y);
    dir.z = -(gCamera.target.z - gCamera.pos.z);
    Mat_MakeBasisZAxisZY(&m, &dir, &gCamera.up);
    flvecApplyMat33(e->ofs, (f32 *)&e->pos, (f32 *)&m);
    e->mtxCopy = m;
    e->mtx = &e->mtxCopy;
    e->ofs[0] += gCamera.pos.x;
    e->ofs[1] += gCamera.pos.y;
    e->ofs[2] += gCamera.pos.z;
    pt = (PartTable *)e->partIds;
    if (e->timer1 < 0) {
        if (!(e->unk23C & 4)) {
            Effect_ReleaseParts(e);
            Effect_Free(e);
        }
    } else {
        for (i = 0; i < e->nparts; i++) {
            /* match: (kept this way to rebuild the original exactly) as in tick_follow_effect. */
            s32 id = pt->ids[i];

            e->unkF4[i] = evaluate_render_effect_child_transform_scalar_tracks_and_camera_adjustment(
                e, pt->parts[i], id, 0);
        }
        e->timer1 -= 2;
        e->timer2 += 2;
    }
}

/* Takes an NPC out of the room's list of NPCs, so the game stops running and drawing it. The list is a chain: each
   NPC points to the one before and after it (gNpcList is the first, D_0023BE00 the last). It notes the NPC in a list
   of up to 10 free NPC records for later use (D_00386BA0, counted by D_0023BDFC), then wipes its whole record (0x1170
   bytes, 4,464) to zero, keeping only its kind. func_00652820 runs it when an NPC is swapped for an enemy that copies
   its pose. Out: 1 when done, 0 when the free list is full.

   Games: File 1 only.
   Versions: Japanese. */
s32 func_006511E0(Thing *t) {
    u8 kind;

    /* The note list holds 10. */
    if (D_0023BDFC == 0xA) {
        return 0;
    }
    kind = t->kind;
    D_00386BA0[D_0023BDFC] = t;
    D_0023BDFC++;
    /* Take it out of the chain: as the first, the last, or one in the middle (its neighbours are joined); then
       wipe it. */
    if (gNpcList == t) {
        if (t->next == NULL) {
            D_0023BE00 = NULL;
            gNpcList = NULL;
        } else {
            t->next->prev = NULL;
            gNpcList = t->next;
        }
        memset(t, 0, 0x1170);
        t->kind = kind;
        return 1;
    } else if (D_0023BE00 == t) {
        if (t->prev == NULL) {
            D_0023BE00 = NULL;
            gNpcList = NULL;
        } else {
            t->prev->next = NULL;
            D_0023BE00 = t->prev;
        }
        memset(t, 0, 0x1170);
        t->kind = kind;
        return 1;
    } else {
        t->prev->next = t->next;
        t->next->prev = t->prev;
        memset(t, 0, 0x1170);
        t->kind = kind;
        return 1;
    }
}

/* Command state 0 of the NPCs with models 0x64 and 0x6A (two of File 1's computer-run survivors; which characters is
   not known yet; Npc64_Update runs the states): sets the NPC up once. It sets flag bits 1 and 8 of its record in
   gNpcRecords (what they mark is not known yet), clears its script and action steps, puts it in command state 1,
   shows it unless status bit 0x80000 is on, and picks the script phase it starts in from its byte 0x1040 (what sets it
   is not known yet): phase 0x14 (20) for 6, 0x28 (40) for 9, else 0.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc_InitCommandStep1(Npc *n) {
    Actor78F *a;

    a = &gNpcRecords[n->slot];
    a->flags |= 9;
    n->scriptStep[3] = 0;
    n->scriptStep[2] = 0;
    n->scriptStep[1] = 0;
    n->scriptStep[0] = 0;
    n->act[0] = 0;
    n->act[1] = 0;
    n->act[2] = 0;
    n->act[3] = 0;
    n->wayStep[0] = 0;
    n->way = 0;
    n->state = 1;
    if (!(n->status & 0x80000)) {
        if (n->way != 0) {
            n->act[0] = 0;
            n->act[1] = 0;
            n->act[2] = 0;
            n->act[3] = 0;
            n->wayStep[0] = 0;
        }
        n->way = 0;
        n->visible = 1; /* drawn */
    }
    switch (n->unk1040[0]) {
    case 3:
    default:
        n->phase = 0;
        break;
    case 6:
        n->phase = 0x14;
        break;
    case 9:
        n->phase = 0x28;
        break;
    }
}

/* Command state 1 of the NPCs with models 0x64 and 0x6A: moves on to state 2, shows the NPC and runs one turn of its
   conversation (Npc_StepConversationTurn, with the NPC's talk record kept at byte 0x10A4 of the NPC). A "command
   state" is the NPC's top-level state (Npc64_Update picks the function by it).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc_EnterCommandStep2(Npc *n) {
    n->state = 2;
    n->visible = 1; /* drawn */
    Npc_StepConversationTurn(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* Command state 5 of the NPCs with models 0x64 and 0x6A: runs Npc_StepRestoreSavedPose, which puts back the pose the
   NPC had when its pose was last saved (when that is, is in that function).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc_StepRestorePoseCmd(Npc *n) {
    Npc_StepRestoreSavedPose(n);
}

/* Command state 6 of the NPCs with models 0x64 and 0x6A: runs Npc_WalkRouteToNextRoom, the NPC walking its route to
   the next room.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc64_WalkToNextRoom(Npc *n) {
    Npc_WalkRouteToNextRoom(n);
}

/* Command state 3 of the NPCs with models 0x64 and 0x6A, the hurt state: runs Npc_WaitForLifeToSettle. Online the
   machine that runs the NPC first tells the others; then the NPC waits. When it lives again it goes back to state 2
   (shown); when it dies it goes to state 4 (dead, Npc_DeadNoop) and the others are told.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc64_WaitForLife(Npc *n) {
    Npc_WaitForLifeToSettle(n);
}

/* Command state 7 of the NPCs with models 0x64 and 0x6A: runs one turn of the NPC's conversation
   (Npc_StepConversationTurn, with its talk record kept inside the NPC at byte 0x10A4).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc64_ConversationTurn(Npc *n) {
    Npc_StepConversationTurn(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* Command state 4 of NPC models 0x64 and 0x6A (dead, by the name): does nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc_DeadNoop(Npc *n) {
}

/* Moves an NPC's room script on to its next phase and clears the phase's own steps. The script steps of the NPCs
   (such as select_motion_nine below) call it when a phase is over.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc_NextPhase(Npc *n) {
    n->scriptStep[0] = 0;
    n->phase++;
    n->scriptStep[2] = 0;
    n->scriptStep[3] = 0;
}

/* A script phase of the room script of the NPC with model 0x64 (phases 0, 3, 6, 9 and 12; its list of phases is
   dispatch_class64_script_phases): the NPC switches to its ninth way of moving (way 9, which runs in action 2; what it
   looks like is not known yet) and looks for a character of the kind its search 8 picks (Npc_FindWantedTarget). When
   the one it finds is under 300 game units away, it tells the other players' machines and moves on to the next phase.
   With the phases below this makes a loop: wait for someone, walk to the next of five spots, wait again.
   Name: worked out from what it does. The name is made of code words; it is listed for a rename.

   Games: File 1 only.
   Versions: Japanese. */
void select_motion_nine(Npc *n) {
    DrawObjFull *p;

    switch (n->scriptStep[2]) {
    case 0:
        if (n->way != 9) {
            n->act[0] = 2;
            n->act[1] = 0;
            n->act[2] = 0;
            n->act[3] = 0;
            n->wayStep[0] = 0;
        }
        n->visible = 1; /* drawn */
        n->way = 9;
        n->findKind = 8;
        n->scriptStep[2]++;
    case 1:
        Npc_FindWantedTarget(n);
        p = n->found;
        if (p != NULL && !(300.0f <= Char_GetDistance(n, p->pos))) {
            Npc_SendActionToOthers(n, 1);
            Npc_NextPhase(n);
        }
        break;
    }
}

/* A script phase of the same NPC's room script (phases 1, 4, 7, 10 and 13): the NPC walks (its seventh way of moving,
   way 7) to spot idx (0 to 4) of five fixed spots of its room (the table D_006FB800). Once it is under 100 game
   units from the spot, it tells the other players' machines and moves on to the next phase.
   Name: worked out from what it does. The name is made of code words; it is listed for a rename.

   Games: File 1 only.
   Versions: Japanese. */
void steer_motion_seven(Npc *n, s32 idx) {
    Pos5 p = D_006FB800;
    GoalView *g = (GoalView *)n;

    g->goal.x = p.v[idx].x;
    g->goal.y = p.v[idx].y;
    g->goal.z = p.v[idx].z;
    Npc_WalkTo(n, (f32 *)&p.v[idx]);
    if (!(n->status & 0x80000)) {
        if (n->way != 7) {
            n->act[0] = 0;
            n->act[1] = 0;
            n->act[2] = 0;
            n->act[3] = 0;
            n->wayStep[0] = 0;
        }
        n->way = 7;
        n->visible = 1; /* drawn */
    }
    /* Close enough: tell the others and move on. match: (kept this way to rebuild the original exactly) the test is
       written with the 100 first; the other way round builds a different comparison. */
    if (100.0f > Char_GetDistance(n, &g->goal)) {
        Npc_SendActionToOthers(n, 1);
        Npc_NextPhase(n);
        return;
    }
}

/* Phase 20 of the same NPC's room script: the NPC walks (its second way of moving, way 2) to one fixed spot of its
   room (kept in D_006FB840; where in the room is not known yet). Once it is under 100 game units from the spot, it
   tells the other players' machines and moves on to the next phase.
   Name: worked out from what it does. The name is made of code words; it is listed for a rename.

   Games: File 1 only.
   Versions: Japanese. */
void steer_motion_two(Npc *n) {
    Vec3 p = D_006FB840;
    GoalView *g = (GoalView *)n;

    n->visible |= 1;
    g->goal.x = p.x;
    g->goal.y = p.y;
    g->goal.z = p.z;
    Npc_WalkTo(n, (f32 *)&p);
    if (!(n->status & 0x80000)) {
        if (n->way != 2) {
            n->act[0] = 0;
            n->act[1] = 0;
            n->act[2] = 0;
            n->act[3] = 0;
            n->wayStep[0] = 0;
        }
        n->way = 2;
        n->visible = 1; /* drawn */
    }
    if (100.0f > Char_GetDistance(n, &g->goal)) {
        Npc_SendActionToOthers(n, 1);
        Npc_NextPhase(n);
        return;
    }
}

/* Answers 0 at once: an entry of File 1's pointer tables (game_ptr_tables_f1.c) that has nothing to do.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 Always_Zero(void) {
    return 0;
}

void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);

/* A step of File 1's character step table (game_extra_tables_f1.c; others see motion kind 0x43, not named yet): the
   character steps to a door spot, then plays one animation (kept in D_0023B3E8) with the item in its hand hidden,
   shows the item again and stands. Which door use this is is not known yet.
   Runs once a frame while the step lasts; nothing can hit the character meanwhile.
   Pieces (act[2]): 0 start the step to the spot (standPos, facing standHeading); any piece number other than 0 to 3
   (the stepping keeps its own): keep stepping until there (Char_StepToDoorSpot), then piece 1; 1 the animation, item
   hidden; 2 wait for it to end; 3 show the item, stand again (animation 0x2050 blended in over 20 animation frames,
   action 1).
   A change of animation from outside sets the character back to standing (action 1, step 0, piece 1) but does not
   stop there: the code runs on into piece 1 in the same frame, which starts the door animation again and hides the
   item in hand.
   @bug: after a change of animation from outside, the step falls into piece 1, so the door animation restarts and
   the item in hand is hidden although the character was just sent back to standing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Char_UseHandItemAtDoorSpot(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        /* no return here: piece is now 1, so the switch below starts the door animation again (see @bug above) */
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x43; /* what others see it doing: number 0x43 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0x43; /* what others see it doing: number 0x43 (not named yet) */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_0023B3E8);
        ItemSlot_SetModelShown(o->handItem, 0);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        ItemSlot_SetModelShown(o->handItem, 1);
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 20.0f); /* the standing animation, blended in over 20 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    }
}
