// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > game flow > game setup > message_set_moves.c */
/* Getting one character of a message (cutscene) ready while the message loads: listing the face animations it needs
   in its set and, in File 1, filling in the character itself. On its own because it is built with other compiler
   settings (-O4,s) than the files around it. */

#include "common.h"
#include "game.h"
#include "object.h"
#include "options.h"
#include "gamedecl.h"
#include "ver.h"
#include "zonerec.h"
#include "item.h"
#include "effect.h"
#include "job.h"
#include "relation.h"
#include "thing.h"
#include "vu0.h"
#include "room.h"
#include "message.h"
#include "message_set_moves_decls.h"
#include "message_cue.h"
#include "message_load_decls.h"
#include "room_change_decls.h"
#include "sce.h"
#include "game_setup.h"
#include "world_state.h"
#include "game_game_flow_decls.h"
#include "event_message_scene_end_decls.h"

/* One entry (0x24 bytes) of a set's fourth move list: one line of speech that needs a face animation. */
typedef struct {
    u8 unk0[2];
    u16 time;           /* 0x02: 0xFFFF ends the list */
    u8 unk4[2];
    s16 cut;            /* 0x06: which cut of the scene (Char_LoadFaceMotion's `cut`) */
    s32 kind;           /* 0x08: which face set (Char_LoadFaceMotion's `kind`) */
    u8 unkC[0x24 - 0xC];
} MsgSetFaceMove;

/* The message work area as this function reaches a set: from the area's start plus the set's number times a set's
   size (0x8C), so the set's members sit 0x138 further on. */
typedef struct {
    u8 unk0[0x140];
    s32 n;              /* 0x140: MsgSet.n */
    s32 a[16];          /* 0x144: MsgSet.a */
    s32 b[16];          /* 0x184: MsgSet.b */
} MsgSetFromWorkStart;

/* Lists the face animations one character of a message (cutscene) needs, so the loader can read their files: copies
   up to 15 entries (cut number and face set) from the character's fourth move list into its set and counts them.
   The list ends early at an entry whose time is 0xFFFF.
   When it runs: while a message loads; the loader's staging step (at 0x005BF950, not named yet) calls it for each
   character, then Msg_LoadResources hands every entry to Char_LoadFaceMotion. The player sees nothing yet.
   In: slot, the character's set (0 to 15).
   Code note (match): the set is reached from the start of the work area (MsgSetFromWorkStart); through
   gMsgWork.sets[slot] the code comes out one instruction longer.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void MsgSet_LoadMoves(s32 slot) {
    MsgSetFaceMove *e;
    s32 i;
    s32 *count;
    MsgSetFromWorkStart *set;

    /* Start with none listed. */
    e = (MsgSetFaceMove *)D_00360E80[slot][3];
    gMsgWork.sets[slot].n = 0;
    if (e->time != 0xFFFF) {
        set = (MsgSetFromWorkStart *)((u8 *)&gMsgWork + slot * 0x8C);
        count = &set->n;
        for (i = 0; i < 15; i++, e++) {
            if (e->time == 0xFFFF) {
                break; /* the list's end */
            }
            /* One more: keep its cut number and face set. */
            (*count)++;
            set->a[i] = e->cut;
            set->b[i] = e->kind;
        }
    }
}

#ifdef VERSION_F1
/* Gets a character ready to act in a message (cutscene). When one of the players is that character, the player is
   copied whole, so the scene shows them as they are now; if not, the set is marked as needing its model loaded. The
   character then waits, hidden, in the room on screen until a move places it. A copy in form 1 (the detailed model)
   loads its own model instead: the player's model slot is freed and the player leaves the message's list.
   When it runs: while a message loads; Msg_ReserveCharacters calls it for each character the message lists.
   In: o, the character to fill (its character number is already set); set, its record; form, which model it uses.
   Name: worked out from what it does.
   How the games differ: File 2 has its own copy, which does the same (configure_scene_actor_f2.c).
   Games: File 1 only.
   Versions: Japanese. */
void configure_scene_actor(Character *o, MsgSet *set, s8 form) {
    s32 i;
    s32 character;
    s8 player;
    u8 savedKind;

    player = -1;
    character = o->character;
    for (i = 0; i < 8; i++) {
        if (gMsgWork.chr[i] == o->character) {
            set->loaded = 0;
            savedKind = o->kind;
            memcpy(o, &gPlayers[i], CHARACTER_SIZE);
            o->kind = savedKind;
            player = i;
            /* match: jumps past the "not found" line, as the original does. */
            goto placed;
        }
    }
    set->loaded = 1;
placed:
    o->active = 1;
    o->visible = 0;
    o->act[0] = 6; /* motions given by a message or script (Char_StepAction6) */
    o->act[3] = 0;
    o->act[2] = 0;
    o->act[1] = 0;
    o->cueState = 0;
    o->npcModel = 0;
    o->character = character;
    o->room = gOptions.room;
    memset(o->cueKinds, 0, 80); /* what the message's commands kept about it */
    set->type = 0;
    set->id = (s32)o;
    set->form = form;
    o->form = form;
    set->player = player;
    if (player != -1 && set->form == 1) {
        set->loaded = 1;
        CharModel_ClearSlot(player, &gPlayers[player]);
        gMsgWork.chr[player] = 0xFF;
    }
}
#endif
