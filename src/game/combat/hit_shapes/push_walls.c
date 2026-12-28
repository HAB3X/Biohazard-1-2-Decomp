/* BOTH GAMES | game > combat > hit shapes > push_walls.c */
/* The wall that keeps the players behind the Queen Leech.

   The game has room for one such wall (gPushWalls) and uses it for one kind only, kind 0. The Queen Leech turns it on
   when it starts (set_push_wall) and off when it dies or leaves (clear_push_wall). While it is on, run_push_wall (once
   a frame, from the frame's update in actor_pushing.c) calls push_players_behind_wall, which moves players with y below
   -870 whose z is past the point 200 units before the leech's z back to that point: offline the players in the room on
   screen, online only our own. clear_push_walls empties the table when a room is set up. */

#include "common.h"
#include "options.h"
#include "object.h"
#include "game.h"
#include "gamedecl.h"
#include "enemy_ai.h"
#include "hit_shapes.h"
#include "libc/string_3.h"
#include "game_setup.h"

/* A wall the players cannot pass while it is on. */
typedef struct {
    u8 on;              /* 0x0: 1 while the wall is up */
    u8 kind;            /* 0x1: 0 is the only kind there is */
    u8 unk2[2];
    DrawObjFull *obj;   /* 0x4: the enemy it stands at (the Queen Leech) */
} PushWall;

void push_players_behind_wall(PushWall *wall);

/* Written this way so it rebuilds the original exactly; the game plays the same. match: declared as bytes; as an
   array of PushWall the store of `on` takes one more instruction */
extern u8 gPushWalls[0x40];

/* Turns on a wall of the given kind where actor *obj stands.
   Both games. */
void set_push_wall(s8 kind, DrawObjFull **obj) {
    PushWall *wall;

    switch (kind) {
    case 0:
        wall = (PushWall *)gPushWalls;
        wall->on = 1;
        wall->kind = kind;
        wall->obj = *obj;
        break;
    }
}

/* Turns the wall off when it is of the given kind.
   Both games. */
void clear_push_wall(s8 kind) {
    PushWall *wall;

    if ((wall = (PushWall *)gPushWalls)->on == 1 && wall->kind == kind) {
        wall->on = 0;
    }
}

/* Empties the table of walls (turns every wall off); run when a room is set up.
   Both games. */
void clear_push_walls(void) {
    memset(gPushWalls, 0, sizeof(gPushWalls));
}

/* The wall holds back players whose height (y) is under this, */
#define PUSH_WALL_Y -870.0f
/* and keeps them this far before it, along z. Game units. */
#define PUSH_WALL_GAP 200.0f

/* match: this one function is built at level 4; at the file's level 13 instructions differ. */
#pragma push
#pragma optimization_level 4

/* Keeps the players from walking through a moving wall: a player whose height (y) is under -870 game units and who
   has got past the line 200 game units before the wall along z is put back on that line.
   When it runs: every frame the wall is active, from run_push_wall; the player feels the wall push them along.
   In: wall, whose obj is the actor that is the wall. Offline it holds back every player in the room on screen;
   online only our own player, whatever room they are in (each console moves its own). Each one it moves is marked
   pushedBack, which makes a computer partner give up its way (walking.c).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void push_players_behind_wall(PushWall *wall) {
    DrawObjFull *o = wall->obj;
    u32 i;
    f32 z;

    /* match: z is worked out inside both tests; on a line of its own before them 8 instructions differ in File 1 and
       File 2 gets one too many. */
    /* Offline: every player in the room on screen. */
    if (is_session_offline() == 1) {
        for (i = 0; i < gCharacterCount; i++) {
            if ((z = o->pos[2] - PUSH_WALL_GAP) < gPlayers[i].pos[2] && gPlayers[i].pos[1] < PUSH_WALL_Y &&
                gOptions.room == gPlayers[i].room) {
                gPlayers[i].pos[2] = z;
                gPlayers[i].pushedBack = 1;
            }
        }
    } else {
        /* Online: only our own player. */
        if ((z = o->pos[2] - PUSH_WALL_GAP) < gPlayers[gGame.playerNo].pos[2] &&
            gPlayers[gGame.playerNo].pos[1] < PUSH_WALL_Y) {
            gPlayers[gGame.playerNo].pos[2] = z;
            gPlayers[gGame.playerNo].pushedBack = 1;
        }
    }
}
#pragma pop

/* Runs the wall once a frame: keeps the players behind it while it is on.
   Both games. */
void run_push_wall(void) {
    PushWall *wall;

    if ((wall = (PushWall *)gPushWalls)->on != 0) {
        switch (wall->kind) {
        case 0:
            push_players_behind_wall(wall);
            break;
        }
    }
}
