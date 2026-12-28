/* FILE 1 ONLY | game > enemies > leechman > leechman_change_room_f1.c */
/* How the leechman of The Hive moves from room to room while no player's machine runs it. */

#include "common.h"
#include "game.h"
#include "leechman_change_room_f1_decls.h"
#include "enums/enemy_type.h"

/* The item a leechman goes for, lying in a room. */
#define LEECHMAN_ITEM 0x3200
#define MAX_LEECHMEN_IN_ROOM 2
#define ROOM_COUNT 36

/* What a room has that draws a leechman. */
#define ROOM_HAS_ITEM 1
#define ROOM_HAS_PLAYER 2
#define ROOM_HAS_PLAYER_STATUS_2 4 /* a player with status bit 2 */

/* Counts down a leechman's two timers. When the item timer ends, the item that drew it is taken out of its room. When
   the wait ends, the leechman moves to another room that is open and has fewer than two other leechmen. It makes five
   tries, each asking less: a room with a player and its item, with the item, with a player who has status bit 2, with
   any player, then any room; and picks one at random from the first try that finds some. After a move that asked for no
   player the next wait is 30 seconds; otherwise it is a random 10, 20, 40 or 60. A move to its item starts the item
   timer, 40 seconds. Returns 1 when it moved. Nothing happens during a message, or before the leechman is released.
   Name: not found yet.
   Games: File 1 only.
   Versions: Japanese. */
s32 func_0069C4C0(void *set, Mark *m) {
    RelocMasks masks = gLeechmanRoomWants;
    f32 pos[3];
    u8 flags[32];
    u8 rooms[32];
    s8 count[ROOM_COUNT];
    s32 j;
    s32 n;
    s32 point;
    s32 f;
    s32 try;
    s8 mode;
    /* match: the set comes in untyped and is copied here; as a typed argument 45 registers differ. */
    EnemySet *e = (EnemySet *)set;
    EnemySet *s;
    DrawObjFull *p;
    s32 i;
    s32 roll;
    u8 room;

    if (gGame.msgPlaying != 0) {
        return 0;
    }
    if (e->released == 0) {
        return 0;
    }
    if (m->refreshTime > 0) {
        if (--m->refreshTime == 0) {
            if (Room_RemoveLeechmanItem((void *)e->room)) {
                m->refreshTime = gOptionsHalfRate[0] ? 1200 : 2400;
            }
        }
    }
    if (--m->waitTime > 0) {
        return 0;
    }
    s = gEnemySets;
    memset(count, 0, sizeof(count));
    for (i = 0; i < gGame.enemySetCount; i++, s++) {
        if (s != e && s->type == ENEMY_LEECHMAN &&
            (gWorldState.setFlags[(u32)s->flag >> 5] & (1 << (s->flag & 0x1F))) &&
            s->room < ROOM_COUNT) {
            count[s->room]++;
        }
    }
    memset(flags, 0, sizeof(flags));
    for (j = 0; D_006FD0A0[j] > 0; j++) {
        if ((s8)Leechman_IsRoomClosed(e->flag, D_006FD0A0[j])) {
            continue;
        }
        if (count[D_006FD0A0[j]] >= MAX_LEECHMEN_IN_ROOM) {
            continue;
        }
        f = 0;
        if (ItemSlot_FindUnownedFlagged(D_006FD0A0[j], LEECHMAN_ITEM) > 0) {
            f |= ROOM_HAS_ITEM;
        }
        p = gPlayers;
        for (i = 0; i < gCharacterCount; i++, p++) {
            if (p->active != 0 && Char_IsOutOfGame(p, 0) == 0 && p->room == D_006FD0A0[j]) {
                f |= ROOM_HAS_PLAYER;
                if (p->status & 2) {
                    f |= ROOM_HAS_PLAYER_STATUS_2;
                }
            }
        }
        flags[j] = f;
    }
    for (try = 0; try < 5; try++) {
        n = 0;
        for (j = 0; D_006FD0A0[j] > 0; j++) {
            if ((s8)Leechman_IsRoomClosed(e->flag, D_006FD0A0[j])) {
                continue;
            }
            if (count[D_006FD0A0[j]] >= MAX_LEECHMEN_IN_ROOM) {
                continue;
            }
            if ((masks.m[try] & flags[j]) == masks.m[try]) {
                rooms[n++] = D_006FD0A0[j];
            }
        }
        if (n > 0) {
            mode = try;
            /* match: a jump out of the loop. With break and a test after it, 6 or 7 instructions are added. */
            goto found;
        }
    }
    return 0;
found:
    roll = (s8)(random_number(1) % 100);
    for (i = 0; i < 4; i++) {
        roll = (s8)(roll - D_0023B0D0[i].weight);
        if (roll < 0) {
            m->waitTime = (s16)(gOptionsHalfRate[0] ? 30 : 60) * D_0023B0D0[i].mult;
            break;
        }
    }
    room = rooms[random_number(1) % n];
    if (e->room == room) {
        return 0;
    }
    if (Leechman_IsRoomClosed(e->flag, room)) {
        return 0;
    }
    if (count[room] >= MAX_LEECHMEN_IN_ROOM) {
        return 0;
    }
    point = Leechman_PickSpawnPoint(room, mode);
    if (point >= 0) {
        if (Leechman_GetSpawnPoint(pos, room, point) == 0) {
            return 0;
        }
        EnemySet_MoveToRoomAndTell(e, room, pos, point);
        if (masks.m[mode] & ROOM_HAS_ITEM) {
            m->refreshTime = gOptionsHalfRate[0] ? 1200 : 2400;
        }
        if (!(masks.m[mode] & ROOM_HAS_PLAYER)) {
            m->waitTime = gOptionsHalfRate[0] ? 900 : 1800;
        }
        return 1;
    }
    return 0;
}
