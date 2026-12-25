/* FILE 1 ONLY | game > enemies > leechman > leechman_find_target_f1.c */
/* Leechman (type 27), File 1: finding something to go for (a target, an item or a remembered player), gliding to the
 * pose another player sent (action 1, step 15) and hiding for a while (action 5, step 4). The list of its actions and
 * steps, and the words used, are at the top of leechman_steps_f1.c.
 *
 * Games: File 1 only.
 * Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "savedtarget.h"
#include "options.h"
#include "job.h"
#include "camera.h"
#include "zone.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "caterpillar_init_f1.h"
#include "player_movement.h"
#include "regis_licker.h"
#include "game_enemies_leechman_types.h"

extern s8 gRoomLeechmanPointCounts[];
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
s8 Actor_AdvanceMotionTracks(Thing *t, f32 speed);
void Leechman_PlayMotion(Thing *t, s32 id, f32 blend);
u8 ItemActor_FindNearestToPos(f32 *pos, f32 *out);
void Leechman_StartAction(Thing *t, s32 a, s32 b);
void Enemy_SendChangedMessage(Thing *t, s32 a);
u8 Leechman_ChooseItemOrPlayer(Thing *t);
u8 ItemSlot_FindUnownedFlagged(void *a, s32 content);
void ItemSlot_FreeType3200AndSendOp4(s32 id);
s8 Leechman_IsRoomClosed(u8 variant, u16 room);

/* Action 1, step 15: the Leech Man glides to the place another player's machine sent for it.

   What the player sees: online, a Leech Man that has drifted from where the other machine has it walks (or, from more
   than 200 units, runs) across in 20 frames (two thirds of a second) and carries on.
   When the game runs it: once a frame while the Leech Man is in action 1, step 15.
   In: t, the Leech Man, holding what was sent. Out: nothing; after 20 frames it is exactly as the other machine has it.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_GlideStep(Thing *t) {
    /* For this frame: walls do not stop it, nothing can hit it, and only this function moves it. */
    t->moveFlags = 5;
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        /* Piece 0: divide the way and the turn by 20, giving one frame's share of each. The run (motion 3) when the
           place is far (slideRun is 1: more than 200 units), the walk (motion 2) otherwise. */
        t->slideTime = 20;
        t->slideStep[0] /= t->slideTime;
        t->slideStep[1] /= t->slideTime;
        t->slideStep[2] /= t->slideTime;
        t->slideTurn /= t->slideTime;
        if (t->slideRun != 0) {
            Leechman_PlayMotion(t, 3, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        } else {
            Leechman_PlayMotion(t, 2, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        /* Piece 1: move and turn by one share a frame. After the last, take the exact place and heading that were sent,
           and the action, step and timers that go with them. */
        Vec3_Add(t->pos, t->slideStep, t->pos);
        t->rot[1] = t->rot[1] + t->slideTurn;
        if (--t->slideTime <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)t->slideEnd;
            t->rot[1] = t->slideHeading;
            t->act[0] = t->slideAct[0];
            t->act[1] = t->slideAct[1];
            t->act[2] = t->slideAct[2];
            t->act[3] = t->slideAct[3];
            t->timer0 = t->slideTimer0;
            t->timer1 = t->slideTimer1;
        }
        break;
    }
}

/* Action 5, step 4: the Leech Man stays out of sight for a minute.

   What the player sees: nothing; after a minute the Leech Man comes back into the room (step 1).
   When the game runs it: once a frame while the Leech Man is in action 5, step 4.
   In: t, the Leech Man. Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_HideForAWhileStep(Thing *t) {
    /* For this frame: walls do not stop it (1), it keeps its floor (2), nothing can hit it (4), it is not scaled to its
       size (8), and movement flag 0x10 (what it does is not known yet). */
    t->moveFlags |= 0x1F;
    t->visible = 0; /* not drawn */
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    switch (t->act[2]) {
    case 0:
        /* Piece 0: the room has points for a Leech Man: wait one minute (3600 ticks). A room with none sets the piece
           to 0xFF, which no piece handles: the Leech Man stays hidden. */
        if (gRoomLeechmanPointCounts[t->room] > 0) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = 3600 / gFrameStep;
            gEnemySets[t->set].unk23[1] = 0; /* a byte of its record cleared (what it holds is not known yet) */
        } else {
            t->act[2] = 0xFF;
        }
        break;
    case 1:
        /* Piece 1: after the minute, note that it is in hidden step 1 (the note, unkC2B, is the step plus 1, so 2) in
           the Leech Man and in its record, (online) tell the others (message 0x32 carries the note), and go to step
           1, coming in. */
        if (--t->timer1 < 0) {
            t->unkC2B = 2;
            gEnemySets[t->set].hiddenStep = 2;
            Enemy_SendChangedMessage(t, 0x32);
            Leechman_StartAction(t, 5, 1);
        }
        break;
    }
}

/* Does the Leech Man have anything to go for?

   In: t, the Leech Man.
   Out: 1 when it picked a target (someone it is interested in enough: 250 or more) or chose an item or a remembered
   player to go for; 0 when neither. Both are always tried.

   Games: File 1 only.
   Versions: Japanese. */
u8 Leechman_FindTargetOrItem(Thing *t) {
    u8 target = Enemy_PickTarget(t, 250);
    u8 resource = Leechman_ChooseItemOrPlayer(t);

    return target || resource;
}

/* The Leech Man looks for an item to go for, and failing that for the player it remembers.

   What the player sees: a Leech Man breaks off to go for an item lying on the floor; with no item about, it goes for
   the last player who started bleeding, if that player is in the room.
   When the game runs it: from Leechman_FindTargetOrItem, whenever the Leech Man looks about.
   In: t, the Leech Man. Out: 1 when it chose one, 0 when not. In steps 8 and up (already going for an item, leaving
   the room, and the door steps) it never looks.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
u8 Leechman_ChooseItemOrPlayer(Thing *t) {
    u8 nearest; /* the nearest item, or 0 */
    u8 r = 0; /* the answer */
    s8 k; /* the player it remembers */
    DrawObjFull *p; /* that player */

    if (t->act[1] >= 8) {
        return 0;
    }
    /* An item lies about: go for it (action 1, step 8), and note which. */
    nearest = ItemActor_FindNearestToPos(t->pos, &((Leechman *)t)->itemPos.x);
    if (nearest != 0) {
        Leechman_StartAction(t, 1, 8);
        t->pickup = nearest;
        r = 1;
        t->act[3] = nearest; /* the item, kept for the step too */
    } else {
        /* No item: the last player who started bleeding (Leechman_TrackFlaggedPlayers keeps it). */
        k = ((Leechman *)t)->rememberedSlot;
        /* @bug (in the original game): this test should catch "remembers nobody" (-1), but k is a small signed number
           (-128 to 127) and never equals 0xFF, so the test always passes. With nobody remembered the next line reads
           player -1, which is not a player at all. */
        if (k != 0xFF) {
            /* That player is in the game, visible and in this room: they become the target, with interest as high as it
               goes. */
            if (gPlayers[k].active != 0 && gPlayers[k].visible != 0 && t->room == gPlayers[k].room) {
                p = &gPlayers[k];
                t->target = p;
                t->targetIsNpc = 0;
                t->targetIndex = k;
                t->interest[0][k] = 0x1FFF;
                r = 1;
            }
        }
    }
    return r;
}

/* Is the last player who started bleeding in another room the Leech Man can follow them to?

   When the game runs it: when the Leech Man decides whether to leave its room, and whether to give up on a target.
   In: t, the Leech Man.
   Out: the player's number plus 1; or 0 when it remembers nobody, or the player is in its own room, or in a room with
   no Leech Man points, or in a room closed to it.

   The tests are laid out as in the original; the game plays the same either way. The first test (slot == 0xFF) can
   never be true, and p can never be NULL; both stay so the code rebuilds the same (so do the two ends of the range,
   tested apart, and the one "return 0" the three failures share).

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s8 Leechman_GetRememberedPlayer(Thing *t) {
    s8 slot = ((Leechman *)t)->rememberedSlot; /* the player it remembers (-1: nobody) */
    DrawObjFull *p; /* that player */

    if (slot == 0xFF || slot < 0 || slot >= 4) {
        return 0;
    }
    p = &gPlayers[slot];
    if (p == NULL) {
        return 0;
    }
    if (p->active != 0 && p->room != t->room && gRoomLeechmanPointCounts[p->room] > 0 &&
        Leechman_IsRoomClosed(t->group, p->room) == 0) {
        return slot + 1;
    }
    return 0;
}

/* Removes one item of the kind the Leech Man goes for (item type 0x3200; which item that is in the game is not known
   yet) from a room.

   When the game runs it: from func_0069C4C0, a helper not yet turned into C that dispatch_relocation_query
   (player_25_f1.c) runs when a room's items are moved about; you see the item gone from that room.
   In: room, the room. Out: 1 when there was such an item that nobody carries (it is removed and the other players'
   machines are told), 0 when there was none.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Room_RemoveLeechmanItem(void *room) {
    u8 id = ItemSlot_FindUnownedFlagged(room, 0x3200); /* the item found, or 0 */

    if (id != 0) {
        ItemSlot_FreeType3200AndSendOp4(id);
        return 1;
    }
    return 0;
}
