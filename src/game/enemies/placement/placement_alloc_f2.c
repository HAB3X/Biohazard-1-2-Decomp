// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 2 ONLY | game > enemies > placement > placement_alloc_f2.c */
/* Taking a free enemy from the pool, File 2 (File 1's copy is in placement.c).

   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
#include "game_enemies_placement_decls.h"
#include "keeping_players_in_step_decls.h"

/* An enemy as this file sees it: its number in the pool, its update function, and its links in the list of enemies in
   use. */
typedef struct Task {
    s8 active;          /* 0x00 */
    u8 unk1;
    u8 kind;            /* 0x02 */
    u8 unk3[3];
    u8 index;           /* 0x06: in gEnemyPool */
    u8 unk7[0x14 - 7];
    void (*update)(struct Task *t); /* 0x14 */
    s32 unk18;          /* 0x18 */
    struct Task *next;  /* 0x1C */
    struct Task *prev;  /* 0x20 */
    u8 unk24[4];
    void *owner;        /* 0x28 */
    u8 unk2C[0xDB0 - 0x2C];
} Task;

typedef Task ObjC0;

extern ObjC0 *D_388250[0x20];
extern Task *D_24AFA8;
extern Task *gEnemyList;

/* Takes a free enemy from the pool, cleared, and adds it to the list of enemies in use.

   The game calls it as it creates a room's enemies (Placement_CreateRoomEnemies) and for scripted-scene enemies
   (Enemy_AllocModelNode). The list: each enemy in use points to the one before and the one after it, so the game can
   run them in turn.
   In: last, 0 to put it first in the list, anything else to put it last. Out: the enemy; NULL when none is free.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
Task *Enemy_Alloc(s32 last) {
    Task *t;

    /* D_24AFA4 counts the free enemies; D_388250 lists them (this file declares only its first 0x20 places). */
    if (D_24AFA4 == 0) {
        return NULL;
    }
    D_24AFA4--;
    t = D_388250[D_24AFA4];
    memset(t, 0, sizeof(Task));
    t->index = (u32)((u8 *)t - (u8 *)gEnemyPool) / sizeof(Task);
    /* D_24AFA8 is the last enemy of the list. */
    if (gEnemyList == NULL) {
        D_24AFA8 = t;
        gEnemyList = t;
        t->prev = NULL;
        t->next = NULL;
    } else if (last == 0) {
        t->next = gEnemyList;
        t->prev = NULL;
        gEnemyList->prev = t;
        gEnemyList = t;
    } else {
        t->next = NULL;
        t->prev = D_24AFA8;
        D_24AFA8->next = t;
        D_24AFA8 = t;
    }
    return t;
}
