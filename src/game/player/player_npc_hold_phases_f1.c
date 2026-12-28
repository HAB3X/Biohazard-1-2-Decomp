/* FILE 1 ONLY | game > player > player_npc_hold_phases_f1.c */
/* Two scripted jobs of a computer-run person (an NPC: a survivor the game runs, not a player), File 1: making a move
   towards someone it has found.

   Words used here: an NPC's "way" is a number for how it is moving at the moment. Way 0xC (12) is a move towards a
   remembered place, and comes in numbered variants; way 9 is used here for waiting. What each looks like on screen is
   not known yet. The NPC's script is the list of jobs the room gives it; a job runs once a frame.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "crow_actions.h"
#include "game_player_f1_decls.h"

/* The NPC's fields these two jobs use, under the same names the NPC's own type gives them (include/npc.h). It stays a
   separate list because the last field, the variant, has no name there yet. */
typedef struct {
    u8 pad[CHR(0xFB7)];
    u8 way; /* how it is moving */
    s8 wayStep; /* how far through that way of moving it is */
    u8 padFB9[0xFCC - 0xFB9];
    s8 scriptKind; /* 1 while the move is under way, 0 once it is over */
    s8 findKind;        /* 0xFCD */
    u8 padFCE[0xFD2 - 0xFCE];
    u8 scriptPiece;  /* 0xFD2: scriptStep[2] */
    u8 padFD3[0xFDC - 0xFD3];
    Vec3 walkGoal;   /* 0xFDC */
    u8 padFE8[0x1024 - 0xFE8];
    Thing *found;    /* 0x1024 */ /* who the NPC found */
    u8 pad1028[0x113C - 0x1028];
    s8 variant;         /* 0x113C */
} RandomView;

void Npc_SendActionToOthers(void *o, u8 kind);
void Npc_NextPhase(Thing *t);

/* A computer-run person finds whoever it is looking for and makes one of four moves towards them, picked at random.

   What the player sees: the person turns its attention to someone and makes a move at them; which of four is chance.
   When the game runs it: once a frame while this is the person's scripted job.
   In: t, the person. Out: nothing; the person itself is changed. When the move is over its script goes on to its next
   job.

   The pieces, by the number in scriptPiece:
        0  find the target, remember where it is, pick the variant, start the move
        1  start the move again without a new search (runs straight on into piece 2)
        2  wait for the move to end, then tell the other players and move the script on
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void start_random_motion_c_variant(Thing *t) {
    RandomView *v = (RandomView *)t; /* the same person, seen through the list of fields above */
    u8 phase = v->scriptPiece;
    switch (phase) {
    case 0:
        Npc_FindWantedTarget(t); /* look for whoever the script says it wants; the answer goes in "found" */
        /* Found someone: remember where they stand now. The move goes to that spot, not to wherever they walk next. */
        if (v->found != NULL) {
            v->walkGoal = *(Vec3 *)v->found->pos;
        }
        v->variant = (random_number(1) & 3) + 1; /* a random variant from 1 to 4 */
        /* Change to way 0xC. If that is a new way of moving, the person's action numbers start afresh (action 2). */
        if (v->way != 0xC) {
            t->act[0] = 2;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            v->wayStep = 0;
        }
        t->visible = 1; /* make sure it is drawn */
        v->way = 0xC;
        v->scriptPiece = 2; /* piece 2 next frame */
        v->scriptKind = 1; /* the move is under way */
        break;
    case 1:
        /* Piece 1: the same start, keeping the place and variant already chosen. */
        if (v->way != 0xC) {
            t->act[0] = 2;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            v->wayStep = 0;
        }
        t->visible = 1;
        v->way = 0xC;
        v->scriptPiece++;
        v->scriptKind = 1;
    /* No "break" above: the game goes straight on into piece 2. Piece 2: once the move is over (scriptKind is 0), tell
       the other players' machines and let the script go on to its next job. */
    case 2:
        if (v->scriptKind == 0) {
            Npc_SendActionToOthers(t, 1);
            Npc_NextPhase(t);
        }
        break;
    }
}

f32 Char_GetDistance(Thing *o, f32 *pos);

/* A computer-run person waits until someone it is looking for comes within 300 units, moves at them, then waits again.

   What the player sees: the person stays put until you (or whoever it watches for) come close; then it makes its move
   towards where you stood, and afterwards goes back to waiting.
   When the game runs it: once a frame while this is the person's scripted job. It never ends by itself.
   In: t, the person. Out: nothing; the person itself is changed.

   How it differs from start_random_motion_c_variant above: it waits for the target to come near, always uses variant 1,
   and starts over when the move ends.

   The pieces, by the number in scriptPiece:
        0  wait (way 9); when the target is within 300 units, start the move
        1  start the move again (runs straight on into piece 2)
        2  wait for the move to end, tell the other players, back to piece 0
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void Npc_WaitForCharacterWithin300(Thing *t) {
    RandomView *v = (RandomView *)t; /* the same person, seen through the list of fields above */
    Thing *other; /* who it found */
    u8 phase = v->scriptPiece;
    switch (phase) {
    case 0:
        /* Piece 0: wait in way 9. If that is a new way of moving, the action numbers start afresh. */
        if (v->way != 9) {
            t->act[0] = 2;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            v->wayStep = 0;
        }
        t->visible = 1;
        v->way = 9;
        v->findKind = 8; /* which sort of target to look for: sort 8 (the sorts are not all listed yet) */
        Npc_FindWantedTarget(t);
        other = v->found;
        /* Someone found, and nearer than 300 units: remember where they stand, take variant 1 and change to way 0xC. */
        if (other != NULL && 300.0f > Char_GetDistance(t, other->pos)) {
            v->walkGoal = *(Vec3 *)other->pos;
            v->variant = 1;
            if (v->way != 0xC) {
                t->act[0] = 2;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                v->wayStep = 0;
            }
            t->visible = 1;
            v->way = 0xC;
            v->scriptPiece = 2;
            v->scriptKind = 1;
        }
        break;
    case 1:
        /* Piece 1: start the move again, keeping the place and variant. */
        if (v->way != 0xC) {
            t->act[0] = 2;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            v->wayStep = 0;
        }
        t->visible = 1;
        v->way = 0xC;
        v->scriptPiece++;
        v->scriptKind = 1;
    /* No "break" above: straight on into piece 2. Piece 2: once the move is over, tell the other players' machines and
       go back to waiting. */
    case 2:
        if (v->scriptKind == 0) {
            Npc_SendActionToOthers(t, 1);
            v->scriptPiece = 0;
        }
        break;
    }
}
