// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > player > player_46_f2.c */
/* Players, File 2: answering a hit (Char_TakePendingHit), and the animation events of enemy type 44 with their three
   helpers (camera shake, helper parts, effects at a bone). Frames are 30 a second.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "doormot.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "vu0.h"
#include "thing.h"
#include "relation.h"
#include "zone.h"
#include "item.h"
#include "gamedecl.h"
#include "motionm.h"
#include "actor_step.h"
#include "batch_gameplay_step.h"
#include "collection_f2.h"
#include "crow_actions.h"
#include "enemy_update.h"
#include "partner_ai_file2.h"
#include "room_change_decls.h"
#include "shared_decls.h"
#include "game_player_f2_decls.h"
#include "game_partner_ai_decls.h"
#include "game_player_push_and_scripted_decls.h"
#include "game_items_item_actions_decls.h"
#include "game_player_decls.h"
#include "player_46_f2_decls.h"
#include "enums/item_id.h"
#include "enums/actor_type.h"

void Item_RemoveFromRoomForActor(DrawObjFull *o, s32 a, u8 b);
void func_00631C50(DrawObjFull *o);
void func_0063A420(void *o);
void func_0063E180(DrawObjFull *o);
void Char_CancelHitReactionOnEasy(DrawObjFull *o);
s32 Char_ChangeHealthIfOurs(DrawObjFull *o, s32 amount, s32 b);
void Char_Heal(DrawObjFull *o, s32 a);
void func_0068FCB0(Actor *o, s32 a);

/* The character's hit fields as Char_TakePendingHit reads them: syncFlags (contactFlags in actor_fields.h), damage,
   reaction (the hurt step), hitPending, hitStrength, hitFlags, the attacker's kind and slot, gaugeChange (the virus
   gauge change), floorKind, effectBits, and bleedHealth (File 1's deathWait, 0x10 further on).
   Code note: match: (kept this way to rebuild the original exactly) each byte the function reads has its own name
   here; read by its place instead, the compiler builds different code. */
typedef struct {
    u8 pad115[0x115];
    u8 syncFlags;
    u8 pad138[0x22];
    s32 damage;
    u8 pad13D[0x1];
    u8 reaction;
    u8 pad13F[0x1];
    u8 hitPending;
    u8 hitStrength;
    u8 pad143[0x2];
    u8 hitFlags;
    u8 pad148[0x4];
    u8 attackerKind;
    u8 attackerSlot;
    u8 attackerKind2;
    u8 pad14E[0x3];
    u16 gaugeChange;
    u8 floorKind;
    u8 effectBits;
    u8 padC5E[0xC6E - 0x152];
    u16 bleedHealth;
} HitView;

/* One phase of an effect (its mode, step, sub-step and timer). */
typedef struct Phase {
    u8 pad0[8];
    u8 mode;   /* 0x08 */
    u8 step;   /* 0x09 */
    u8 sub;    /* 0x0A */
    u8 padB[3];
    s16 timer; /* 0x0E */
} Phase;

/* A thing of kind 0x2C as its motion events read it: its motion layers, its health and its two phases. */
typedef struct CharActor {
    u8 pad0[0x1E4];
    ThingLayer layers[6]; /* 0x1E4 */
    u8 pad2A4[0x540 - 0x2A4];
    s16 unk540; /* 0x540: health */
    s16 unk542; /* 0x542: maximum health */
    u8 pad544[0xD38 - 0x544];
    struct Phase *phaseA; /* 0xD38 */
    struct Phase *phaseB; /* 0xD3C */
} CharActor;

typedef struct Pair {
    f32 f[2];
} Pair;

extern Pair D_0024A610;

s32 Motion_PassesFrame(void *o, s32 layer, f32 frame, f32 speed);
void func_00595390(s32 a, s32 b, s32 c, s32 d, f32 e);
void Actor_ShakeCameraAtFrame(s32 frame, void *o, s32 idx, f32 speed);
void Enemy_TriggerHelperAtFrame(s32 frame, CharActor *o, s32 kind, s32 second, f32 speed);

/* File 2's answer to the hit a character took this frame (hitPending), so you see it flinch, fall or die.
   When it runs: once a frame for each character, as File 1's copy (player.c).
   In: o, the character. Out: nothing.
   Steps:
     1. While a message or cut-scene plays (the two game-wide bytes D_0048BF88 and D_0048C01D are set then), the hit
        is thrown away. No hit: nothing.
     2. A player hit while on floor kind 2 with hurt step 9 (a fall into a pit, as a good guess) dies at once (action
        4, the "dead" action) and tells the others.
     3. It takes no hit while status bit 8 or 0x1000 is set (what those two are in File 2 is not known yet), for a
        computer character this machine does not run, for a player's hit during a scripted reaction (unkBD0 set), or,
        when game rule bit 2 is on (one of the options of the game's rules, gRuleBits), a hit from a player or a
        computer partner (attacker kinds 0 and 1) while it is already being hurt or is down (action 3 or later), so
        players cannot keep hitting a character that is down.
     4. Hurt steps 0x10 to 0x3F become 0. A character already dying (status bit 0x20; File 1's 0x80) only loses some of
        the time it has left before it falls (bleedHealth): the table D_00249E28 gives how much for the hit's strength,
        never below 1. It plays the hurt step (0x10 and up become 1) and nothing else happens.
     5. Otherwise: a play-log entry (event 0x25) when the hit came from a dying player (status bit 0x20); poison or
        bleeding from the hit's flags 2 and 4 (no bleeding while it carries a tourniquet); the hit's effect bits (1 and
        2 heal by Char_Heal kinds 3 and 2; 4 sets flag 8); waiting door and reaction requests dropped; the item menu
        closed; a pick-up (action 1, step 0x16), an item use (step 0x24) or action 2, step 0xB given up; four more
        checks not turned into words yet (func_0063A420, func_0063AAE0, func_0063E180, func_0063CA10); the virus gauge
        change (Char_ChangeVirusGauge); the virus meter shown on this machine.
     6. A strong hit (hurt step 0x80 and up) starts action 5 at that step less 0x80 (a hold), unless
        status bit 0x2000 or 0x68, or Char_AnswerHitByMotion, stops it. Any other hit shakes the controller (only when
        it does damage, or when the hurt step is not 0xA), takes the damage, keeps 1 health point when the damage took
        it all but it had more than 1, and starts action 3 (the hurt action) at the hurt step; on Easy the game may
        cancel the hurt animation (Char_CancelHitReactionOnEasy).
     7. Online, a computer character's hit is sent to the others.
   Name: worked out from what it does (File 1's copy has the same name).
   Code note: match: (kept this way to rebuild the original exactly) the hit's bytes are read by name through HitView,
   the attacker tests are written as switches and the early stops as separate tests.
   How the games differ: File 1's copy (player.c) has no rule-bit test, no effect bits and no virus meter; some of its
   status bits are other numbers.

   Games: File 2 only.
   Versions: Japanese. */
void Char_TakePendingHit(DrawObjFull *o) {
    HitView *hit = (HitView *)o;
    s16 hp;
    s32 id;

    /* 1. A message plays: drop the hit. No hit: nothing. */
    if (D_0048BF88[0] != 0 || D_0048C01D[0] != 0) {
        hit->hitPending = 0;
        return;
    }
    if (hit->hitPending == 0) {
        return;
    }
    hit->hitPending = 0;
    hit->syncFlags |= 1;
    /* 2. A fall into a pit: dead at once. */
    if (o->type == ACTOR_TYPE_PLAYER && hit->floorKind == 2 && hit->reaction == 9) {
        o->status |= 0x210000;
        o->hp = 0; /* no health left */
        o->status |= 0x40;
        Char_DropHeldItems(o, 0); /* drop what it holds */
        o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        hit->syncFlags |= 1;
        Char_SendUpdate(o, 5); /* (online) tell the other players' machines (update kind 5) */
        return;
    }
    /* 3. The cases that take no hit. */
    if (o->status & 0x1008) {
        return;
    }
    if (o->type == ACTOR_TYPE_NPC && test_first_room_owner_by_session_mode(gGame.playerNo) == 0) {
        return;
    }
    if (o->unkBD0 != 0 && hit->attackerKind == 0) {
        return;
    }
    if ((gRuleBits[0] & 2) && o->act[0] >= 3) {
        switch (hit->attackerKind) {
        case 0:
        case 1:
            return;
        }
        switch (hit->attackerKind2) {
        case 0:
        case 1:
            return;
        }
    }
    /* 4. Hurt steps 0x10 to 0x3F become 0; with status bit 0x20 the hit shortens bleedHealth instead of health. */
    if (hit->reaction >= 0x10 && hit->reaction < 0x40) {
        hit->reaction = 0;
    }
    if (o->status & 0x20) {
        if ((s16)hit->bleedHealth - D_00249E28[hit->hitStrength] <= 0) {
            hit->bleedHealth = 1;
        } else {
            hit->bleedHealth -= D_00249E28[hit->hitStrength];
        }
        if (hit->reaction >= 0x10) {
            hit->reaction = 1;
        }
        o->act[0] = 3;
        o->act[1] = hit->reaction;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        hit->syncFlags |= 1;
        return;
    }
    /* 5. What the hit brings with it. */
    if (hit->attackerKind == 0 && is_locally_controlled_actor(o) == 1
            && (gPlayers[hit->attackerSlot & 3].status & 0x20)) {
        Log_EventRecordWithValues(0x25, (u16)(((gPlayers[hit->attackerSlot].character & 0xF) << 12)
                | (gPlayers[hit->attackerSlot].npcModel & 0xFFF)), 0);
    }
    if ((hit->hitFlags & 2) && !(o->status & 0x10000000)) {
        set_status_bit_or_start_poison(o, 1);
    }
    if ((hit->hitFlags & 4) && !(o->status & 0x10000000) && Char_FindItemSlot(o, ITEM_TOURNIQUET) == 0) {
        set_status_bit_or_start_poison(o, 2);
    }
    if (hit->effectBits & 1) {
        Char_Heal(o, 3);
        func_0068FCB0(&o->actor, 1);
    }
    if (hit->effectBits & 2) {
        Char_Heal(o, 2);
        func_0068FCB0(&o->actor, 2);
    }
    if (hit->effectBits & 4) {
        o->flags |= 8;
        func_0068FCB0(&o->actor, 0);
    }
    if (hit->damage < 0) {
        func_0068FCB0(&o->actor, 3);
    }
    /* Waiting requests dropped, the item menu closed, a pick-up, item use or action 2 step 0xB given up. */
    o->unkC64 = 0;
    o->doorPending = 0;
    o->reactionPending = 0;
    if (is_locally_controlled_actor(o) == 1) {
        ItemMenu_CloseStatus();
    }
    if (o->type == ACTOR_TYPE_PLAYER && o->act[0] == 1 && o->act[1] == 0x16) {
        if (o->type == ACTOR_TYPE_PLAYER) {
            id = o->kind + 1;
        } else {
            id = o->npcModel + 5;
        }
        {
            /* match: (kept this way to rebuild the original exactly) the owner is read into its own variable before
               the test. Someone else now holds the item it was picking up: the pick-up is called off. */
            u16 owner = gRoomItems[o->pickUpItem].owner;

            if (owner != id) {
                clear_answer_and_send_item_message(o, 2, o->pickUpItem);
            }
        }
    }
    if (o->type == ACTOR_TYPE_PLAYER && o->act[0] == 1 && o->act[1] == 0x24) {
        clear_answer_and_send_item_message(o, 1, o->useItem);
        Item_RemoveFromRoomForActor(o, 0, o->useItem);
    }
    if (o->type == ACTOR_TYPE_PLAYER && o->act[0] == 2 && o->act[1] == 0xB) {
        o->status |= 0x80000000;
        func_00631C50(o);
    }
    /* Checks not named yet, then the virus gauge change and the virus meter. */
    func_0063A420(o);
    func_0063AAE0(o);
    func_0063E180(o);
    if (hit->gaugeChange != 0) {
        Char_ChangeVirusGauge(o, hit->gaugeChange, 0);
    }
    if (disabled_feature_query_zero(0xAD) == 0) {
        if (is_locally_controlled_actor(o) == 1) {
            show_virus_meter();
        }
    }
    func_0063CA10(o);
    /* 6. A strong hit: a hold (action 5). */
    if (hit->reaction >= 0x80) {
        if (is_locally_controlled_actor(o) == 1 && !(hit->hitFlags & 1)) {
            D_0038AE14[0] = 1;
        }
        if (o->status & 0x2000) {
            return;
        }
        if (o->status & 0x68) {
            return;
        }
        if (Char_AnswerHitByMotion(o) != 0) {
            return;
        }
        o->act[0] = 5;
        o->act[1] = (s8)hit->reaction - 0x80;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        memset(o->unkB1C, 0, sizeof(o->unkB1C));
    } else {
        /* Any other hit: shake the controller, take the damage (keep 1 health when it had more), react in action 3. */
        hp = o->hp;
        if (hit->damage > 0) {
            if (is_locally_controlled_actor(o) == 1) {
                D_0038AE14[0] = 1;
            }
            Player_StartVibration(o, 3);
        } else {
            if (hit->reaction != 0xA) {
                Player_StartVibration(o, 3);
            }
        }
        if (Char_ChangeHealthIfOurs(o, (s16)hit->damage, 0) != 0) {
            o->hp = 0; /* no health left */
            if (Char_AnswerHitByMotion(o) != 0) {
                return;
            }
            Char_CancelHitReactionOnEasy(o);
            if (hp > 1) {
                o->hp = 1;
            }
            o->act[0] = 3;
            o->act[1] = hit->reaction;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            Char_SendUpdate(o, 5); /* (online) tell the other players' machines (update kind 5) */
        } else {
            if (Char_AnswerHitByMotion(o) != 0) {
                return;
            }
            Char_CancelHitReactionOnEasy(o);
            o->act[0] = 3;
            o->act[1] = hit->reaction;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            Char_SendUpdate(o, 5); /* (online) tell the other players' machines (update kind 5) */
        }
    }
    /* 7. Online, send a computer character's hit to the others. */
    hit->syncFlags |= 1;
    if (is_session_submode_1_or_2() == 1 && o->type == ACTOR_TYPE_NPC) {
        o->status |= 0x80000;
        Char_SendUpdate(o, 5); /* (online) tell the other players' machines (update kind 5) */
        o->status &= ~0x80000;
    }
}

/* The animation events of File 2's enemy type 44, a large monster not identified yet (it has two helper parts that
   move on their own, and its blows shake the camera): row 44 of File 2's list of animation-event functions by enemy
   type (D_00718320). As each listed animation frame passes it plays one of the monster's sounds, switches its attack
   on, starts its two helper parts (phaseA, phaseB), shakes the camera or starts an effect at one of its body parts.
   One animation (0x66) uses other helper moves and another attack once its health is half or
   less. While it lives, it also plays the sounds of animation 0x12D on its 4th animation layer and of 0x192 on its
   5th and 6th (the layers move separate parts of the body).
   How to read the lines below: Enemy_PlaySoundAtFrame(frame, t, sound, bank, speed) plays sound number `sound` of
   sound bank `bank` when the animation passes animation frame
   `frame`; Actor_ShakeCameraAtFrame shakes the camera there (strength 0 or 1); func_00710D60(frame, t, effect, part,
   speed) starts effect `effect` at body part `part`; Enemy_SetAttackAtFrame switches its attack on. What each sound
   and effect is (a roar, a footstep, dust) is not known yet: they are numbers in the game's sound and effect lists.
   When it runs: once a frame for each monster of that type.
   In: t, the monster; speed, how fast its animation plays. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void MotionEvents_007102B0(CharActor *t, f32 speed) {
    /* The events of the animation on the main layer, at their animation frames. */
    switch ((u16)t->layers[0].motion) {
    case 0x64:
    case 0x65:
        Enemy_PlaySoundAtFrame(0xC8, t, 0x35, 2, speed);
        Enemy_PlaySoundAtFrame(0x186, t, 0x35, 2, speed);
        break;
    case 0x66:
        /* More than half its health: helper move 0 and attack sound 0xCC; else helper move 1 and sound 0x1F. */
        if (t->unk540 > t->unk542 / 2) {
            Enemy_TriggerHelperAtFrame(0x8C, t, 0, 0, speed);
            Enemy_TriggerHelperAtFrame(0x8E, t, 0, 1, speed);
            Enemy_SetAttackAtFrame(0x9E, t, 0, 0xCC, speed);
        } else {
            Enemy_TriggerHelperAtFrame(0x8C, t, 1, 0, speed);
            Enemy_TriggerHelperAtFrame(0x8E, t, 1, 1, speed);
            Enemy_SetAttackAtFrame(0x9E, t, 0, 0x1F, speed);
        }
        Enemy_PlaySoundAtFrame(0x46, t, 0x35, 2, speed);
        Enemy_PlaySoundAtFrame(0x9E, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0xD2, t, 0x35, 2, speed);
        Actor_ShakeCameraAtFrame(0x9E, t, 0, speed);
        func_00710D60(0x9E, t, 0xC2, 0xC, speed);
        break;
    case 0x67:
        Enemy_PlaySoundAtFrame(0x46, t, 0x35, 2, speed);
        Enemy_PlaySoundAtFrame(0xA6, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0xD2, t, 0x35, 2, speed);
        Actor_ShakeCameraAtFrame(0xA6, t, 0, speed);
        func_00710D60(0xA6, t, 0x92, 6, speed);
        break;
    case 0x68:
        Enemy_PlaySoundAtFrame(0x30, t, 2, 2, speed);
        Enemy_PlaySoundAtFrame(0x40, t, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x4A, t, 2, 2, speed);
        Enemy_PlaySoundAtFrame(0x54, t, 1, 0, speed);
        Actor_ShakeCameraAtFrame(0x54, t, 0, speed);
        Actor_ShakeCameraAtFrame(0x40, t, 0, speed);
        func_00710D60(0x30, t, 0x92, 0x26, speed);
        func_00710D60(0x40, t, 0x92, 6, speed);
        func_00710D60(0x4A, t, 0x92, 0x26, speed);
        func_00710D60(0x54, t, 0x92, 0x22, speed);
        func_00710D60(0x54, t, 0xC2, 0xC, speed);
        break;
    case 0x69:
        Enemy_PlaySoundAtFrame(0x30, t, 2, 2, speed);
        Enemy_PlaySoundAtFrame(0x40, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x4A, t, 2, 2, speed);
        Enemy_PlaySoundAtFrame(0x54, t, 0, 0, speed);
        Actor_ShakeCameraAtFrame(0x40, t, 0, speed);
        Actor_ShakeCameraAtFrame(0x54, t, 0, speed);
        func_00710D60(0x30, t, 0x92, 0x26, speed);
        func_00710D60(0x40, t, 0x92, 0x26, speed);
        func_00710D60(0x4A, t, 0x92, 0x22, speed);
        func_00710D60(0x4A, t, 0xC2, 0xC, speed);
        func_00710D60(0x54, t, 0x92, 6, speed);
        break;
    case 0x6A:
    case 0x6B:
        Enemy_PlaySoundAtFrame(0x14, t, 0x12, 0, speed);
        Enemy_PlaySoundAtFrame(0x64, t, 0x12, 0, speed);
        func_00710D60(0x14, t, 0xC2, 0, speed);
        break;
    case 0x6C:
    case 0x6D:
        Enemy_PlaySoundAtFrame(0x34, t, 0x14, 0, speed);
        Enemy_PlaySoundAtFrame(0x72, t, 0x14, 0, speed);
        Enemy_PlaySoundAtFrame(0xC8, t, 0x35, 2, speed);
        func_00710D60(0x34, t, 0xC2, 0, speed);
        break;
    case 0x6E:
        Enemy_PlaySoundAtFrame(0x12, t, 0x35, 2, speed);
        Enemy_PlaySoundAtFrame(0x70, t, 0, 0, speed);
        Actor_ShakeCameraAtFrame(0x70, t, 0, speed);
        func_00710D60(0x70, t, 0x92, 6, speed);
        break;
    case 0x6F:
        Enemy_TriggerHelperAtFrame(0, t, 2, 0, speed);
        Enemy_TriggerHelperAtFrame(0, t, 2, 1, speed);
        Enemy_PlaySoundAtFrame(0x68, t, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0x7C, t, 4, 0, speed);
        Actor_ShakeCameraAtFrame(0x68, t, 1, speed);
        Enemy_PlaySoundAtFrame(0x92, t, 0x11, 0, speed);
        break;
    case 0x71:
        Enemy_PlaySoundAtFrame(0x24, t, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x64, t, 0x35, 2, speed);
        Actor_ShakeCameraAtFrame(0x24, t, 0, speed);
        func_00710D60(0x24, t, 0xC2, 0xC, speed);
        break;
    case 0x78:
    case 0x79:
        Enemy_PlaySoundAtFrame(2, t, 0x33, 2, speed);
        Enemy_PlaySoundAtFrame(0x6E, t, 9, 0, speed);
        Enemy_PlaySoundAtFrame(0xC8, t, 8, 0, speed);
        break;
    case 0x7A:
    case 0x7B:
        Enemy_PlaySoundAtFrame(2, t, 0x33, 2, speed);
        Enemy_PlaySoundAtFrame(0x9C, t, 0x17, 0, speed);
        Enemy_PlaySoundAtFrame(0xAE, t, 0xB, 0, speed);
        Actor_ShakeCameraAtFrame(0xAE, t, 1, speed);
        func_00710D60(0xAE, t, 0x81, 0x1E, speed);
        func_00710D60(0xAE, t, 0x81, 0x22, speed);
        break;
    case 0x7C:
    case 0x7D:
        Enemy_PlaySoundAtFrame(0x1E, t, 0x16, 0, speed);
        Enemy_PlaySoundAtFrame(0x6E, t, 0x35, 2, speed);
        break;
    case 0x7E:
    case 0x7F:
        Enemy_PlaySoundAtFrame(0xA, t, 0x12, 0, speed);
        break;
    case 0x80:
    case 0x81:
        Enemy_PlaySoundAtFrame(2, t, 0x37, 0, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, 0x11, 0, speed);
        Enemy_PlaySoundAtFrame(0x3C, t, 0x11, 0, speed);
        Enemy_PlaySoundAtFrame(0x5A, t, 0x11, 0, speed);
        Enemy_PlaySoundAtFrame(0x6E, t, 0x11, 0, speed);
        Enemy_PlaySoundAtFrame(0x82, t, 0x11, 0, speed);
        Enemy_PlaySoundAtFrame(0x92, t, 0x11, 0, speed);
        break;
    case 0x82:
    case 0x83:
        Enemy_PlaySoundAtFrame(0x5A, t, 0x35, 2, speed);
        break;
    }

    /* While it lives: the sounds of the animations on layers 3 to 5. */
    if (t->unk540 > 0) {
        if ((u16)t->layers[3].motion == 0x12D) {
            if (Motion_PassesFrame(t, 3, 34.0f, speed)) {
                request_spatial_actor_sound_bank12(t, 0x13, 0);
            }
        }
        if ((u16)t->layers[4].motion == 0x192) {
            if (Motion_PassesFrame(t, 4, 12.0f, speed)) {
                request_spatial_actor_sound_bank12(t, 0x17, 0);
            } else if (Motion_PassesFrame(t, 4, 26.0f, speed)) {
                request_spatial_actor_sound_bank12(t, 0x17, 0);
            }
        }
        if ((u16)t->layers[5].motion == 0x192) {
            if (Motion_PassesFrame(t, 5, 12.0f, speed)) {
                request_spatial_actor_sound_bank12(t, 0x17, 0);
            } else if (Motion_PassesFrame(t, 5, 26.0f, speed)) {
                request_spatial_actor_sound_bank12(t, 0x17, 0);
            }
        }
    }
}

/* Shakes the camera when the monster's animation passes animation frame `frame`, by one of two strengths (idx 0 or 1;
   the two strengths are the pair of numbers in D_0024A610, the camera shake's size, whose values are not given here).
   The animation events of enemy type 44 use it, so its heavy blows shake the screen.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Actor_ShakeCameraAtFrame(s32 frame, void *o, s32 idx, f32 speed) {
    Pair p;

    if (Motion_PassesFrame(o, 0, frame, speed)) {
        p = D_0024A610;
        func_00595390(0, 0, 6, 0, p.f[idx]);
    }
}

/* When the monster's animation passes animation frame `frame`, starts a move of one of its two helper parts (parts of
   the monster that act on their own, each with its own state: second 0 picks the first, phaseA, and 1 the second,
   phaseB). Kinds 0 and 1 start the part's state 2 (only from its resting state 1) for 2 seconds (120 divided by
   gFrameStep: 60 frames at 30 a second), keeping the kind as the way it moves; kind 2 starts its state 4. What each
   state looks like in the game is not known yet. The animation events of enemy type 44 use it.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_TriggerHelperAtFrame(s32 frame, CharActor *o, s32 kind, s32 second, f32 speed) {
    Phase *p;

    if (Motion_PassesFrame(o, 0, frame, speed)) {
        if (second == 0) {
            p = o->phaseA;
        } else {
            p = o->phaseB;
        }
        if (p != NULL) {
            /* Kinds 0 and 1: mode 2 for 2 seconds (only from mode 1). Kind 2: mode 4. */
            if (kind == 0 || kind == 1) {
                if (p->mode == 1) {
                    p->mode = 2;
                    p->step = 0;
                    p->sub = kind;
                    p->timer = 0x78 / gFrameStep;
                }
            } else if (kind == 2) {
                p->mode = 4;
                p->step = 0;
                p->sub = 0;
            }
        }
    }
}

/* When the monster's animation passes animation frame `frame`, starts an effect (a short-lived picture, such as dust or
   a spark; `effect` picks which from the game's effect list) under one of the monster's body parts (`bone`: a bone is
   one moving part of a model's skeleton), on the floor at the height of its feet, at full size and tinted by the
   colour in D_00750AE0. The animation events of enemy type 44 use it.

   Games: File 2 only.
   Versions: Japanese. */
void func_00710D60(s32 frame, void *o, s32 effect, s32 bone, f32 speed) {
    Thing *t = o;
    Vec3 at;

    if (Motion_PassesFrame(t, 0, frame, speed)) {
        ThingVec4 tint = D_00750AE0;
        at = *(Vec3 *)((Mat44 **)t->model->blockTable)[bone]->m[3]; /* the bone's place */
        at.y = t->pos[1]; /* at the height of its feet */
        Effect_StartScaledAndTinted(effect, NULL, &at.x, 0, 1.0f, tint.v);
    }
}
