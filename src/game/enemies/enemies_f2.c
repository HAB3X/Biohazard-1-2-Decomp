/* FILE 2 ONLY | game > enemies > enemies_f2.c */
/* Jobs shared by several enemy types, File 2: tilting and moving by type, hiding by type, bringing an enemy into the
   room from the room's record, a grab step, and a list of types.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "options.h"
#include "actor_f2.h"
#include "model.h"
#include "effect.h"
#include "job.h"
#include "game_enemies_decls.h"
#include "enums/enemy_type.h"
#include "enemies_f2_decls.h"

void func_00630E60(Thing *t);

void Enemy_StartAction1ByOnline(Thing *t);


/* Runs the "tilt to the surface and move" function of an enemy that walks on walls: the licker, the giant bee, the
   giant spider or the scissortail. Other types: nothing.

   When the game runs it: once a frame for such an enemy, from File 2 code still in machine code; you see it lean to
   the wall or ceiling it crawls on.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_ApplyTiltAndMoveByType(Thing *t) {
    switch (t->kind) {
    case ENEMY_LICKER:
        Licker_ApplyTiltAndMove(t);
        break;
    case ENEMY_GIANT_BEE:
        GiantBee_ApplyTiltAndMove(t);
        break;
    case ENEMY_GIANT_SPIDER:
        GiantSpider_ApplyTiltAndMove(t);
        break;
    case ENEMY_SCISSORTAIL:
        func_00630E60(t);
        break;
    }
}

/* Hides an enemy and writes its type's hidden step (the step of its hiding action it waits in, plus one), so that its
   own code knows how to bring it back: zombie 17; alpha hunter, Leech Man and type 45 (a File 2 zombie kind) 1;
   type 32 7; type 41 (caprado's notes call it the Tyrant) 2; Thanatos 4. Other types are only hidden.

   When the game runs it: when the enemies of a room are made (Placement_CreateRoomEnemies), and when an enemy's
   record says it is in another room (EnemySet_ApplyToEnemy); the enemy is not drawn.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_HideByType(Thing *o) {
    if (o != NULL) {
        o->visible = 0; /* not drawn */
        switch (o->kind) {
        case ENEMY_ZOMBIE:
            FIELD(o, u8, 0xC48) = 0x11;
            break;
        case ENEMY_ALPHA_HUNTER:
            FIELD(o, u8, 0xC48) = 1;
            break;
        case ENEMY_LEECHMAN:
            FIELD(o, u8, 0xC48) = 1;
            break;
        case 0x20:
            FIELD(o, u8, 0xC48) = 7;
            break;
        case 0x29:
            FIELD(o, u8, 0xC48) = 2;
            break;
        case ENEMY_THANATOS:
            FIELD(o, u8, 0xC48) = 4;
            break;
        case 0x2D:
            FIELD(o, u8, 0xC48) = 1;
            break;
        }
    }
}

/* Brings an enemy up to date from the room's record of it, when a player comes into a room.

   In: t, the enemy; rec, the room's record of it. Out: nothing.
        the record is for the room we are in: the enemy gets the record's health and posture, is not drawn yet, and
        starts in the action its type uses for coming in. The zombie, the alpha hunter and type 45 (a File 2 zombie
        kind) start action 7 (for the zombie, coming through a door) at one of two steps, by the number of the place
        they come in at (16 or more, or under 16). The Leech Man, type 32, type 41 (caprado's notes call it the Tyrant)
        and Thanatos get a hidden step instead, so they come out of hiding.
        the record is for another room: the enemy is hidden (Enemy_HideByType)

   When the game runs it: online, when a message from another machine places an enemy in a room (messages 35, 51 and
   58, and the moves of enemy sets between rooms); you see the enemy come in.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void EnemySet_ApplyToEnemy(Thing *t, EnemySet *rec) {
    if (t != NULL) {
        if (rec->room == gOptionsRoom[0]) {
            t->visible = 0; /* not drawn */
            t->hp = rec->hp;
            t->posture = rec->posture;
            memset(&t->act[0], 0, 4);
            memset(&t->unkC[0], 0, 8);
            switch (t->kind) {
            case ENEMY_ZOMBIE:
                t->act[0] = 7;
                if (rec->unk23[1] >= 0x10) {
                    t->act[1] = 5;
                } else {
                    t->act[1] = 4;
                }
                break;
            case ENEMY_ALPHA_HUNTER:
                t->act[0] = 7;
                if (rec->unk23[1] >= 0x10) {
                    t->act[1] = 1;
                } else {
                    t->act[1] = 0;
                }
                break;
            case ENEMY_LEECHMAN:
                t->unkC2B = 2;
                break;
            case 32:
                t->unkC2B = VER(5, 6);
                break;
            case 41:
                t->unkC2B = 1;
                break;
            case ENEMY_THANATOS:
                t->unkC2B = 2;
                break;
            case 45:
                t->act[0] = 7;
                if (rec->unk23[1] >= 0x10) {
                    t->act[1] = 3;
                } else {
                    t->act[1] = 2;
                }
                break;
            }
        } else {
            Enemy_HideByType(t);
        }
    }
}

/* The zombie's first kind of grab in File 2 (action 2, step 0): runs the grab's piece it is in while the character it
   holds still shows it is held by an enemy.

   When the game runs it: once a frame while a zombie holds someone this way (from File 2's table of grab steps); you
   see it hold the character.
   In: t, the enemy. Out: nothing. If the character stops being held during pieces 2 to 5, the zombie gives up, goes
   back to moving about (action 1) and clears its "holding" mark (set while a grab lasts; Enemy_HasActionTwoFlag reads
   it).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_RunStepWhileTargetInMotionB0(Thing *t) {
    DrawObjFull *target = t->target;

    t->moveFlags = 0x2C; /* for this frame: nothing can hit it, and two more move marks (not known yet) */
    t->enemyFlags |= 0x2000;
    if (target->motionKind != 0xB0 && t->act[2] > 1 && t->act[2] < 6) {
        Enemy_StartAction1ByOnline(t);
        t->enemyFlags &= ~0x2000;
    } else {
        D_00726A60[t->act[2]](t);
    }
}

/* Returns 1 when the enemy in row idx of the room's record is one of eleven listed types, 0 when not. The types, by
   number: 4 the rat, 17 the crowd, 34, 37 the low-detail zombie, 46, 53, 54, 57, 58, 60 and 61 the typewriter. What
   the eleven have in common is not known yet.

   When the game runs it: no C code calls it; the game reaches it from code still in machine code.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Enemy_IsInListedTypes(u16 idx) {
    s32 r = 0;

    switch (gEnemySets[idx].type) {
    case 4:
    case 0x11:
    case 0x22:
    case 0x25:
    case 0x2E:
    case 0x35:
    case 0x36:
    case 0x39:
    case 0x3A:
    case 0x3C:
    case 0x3D:
        r = 1;
        break;
    }
    return r;
}
