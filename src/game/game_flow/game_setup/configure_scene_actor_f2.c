// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > game flow > game setup > configure_scene_actor_f2.c */
/* How File 2 gets one of a message's (cutscene's) characters ready before the scene. File 1's copy is in
   message_set_moves.c. */

#include "common.h"
#include "options.h"
#include "configure_scene_actor_f2.h"

/* Gets a character ready to act in a message (cutscene). When one of the players is that character, the player is
   copied whole, so the scene shows them as they are now; if not, the set is marked as needing its model loaded. The
   character then waits, hidden, in the room on screen until a move places it. A copy in form 1 (the detailed model)
   loads its own model instead: the player's model slot is freed and the player leaves the message's list.
   When it runs: while a message loads; Msg_ReserveCharacters calls it for each character the message lists.
   In: o, the character to fill (its character number is already set); set, its record; form, which model it uses.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void configure_scene_actor(Character *o, MsgSet *set, s8 form) {
    s32 i;
    s32 character;
    s8 player = -1;
    u8 savedKind;

    character = o->character;
    for (i = 0; i < 8; i++) {
        if (gMsgWork.chr[i] == o->character) {
            set->loaded = 0;
            savedKind = o->kind;
            memcpy(o, &gPlayers[i], sizeof(Character));
            o->kind = savedKind;
            player = i;
            /* match: jumps past the "not found" line. A break and a test of the result is two instructions longer. */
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
