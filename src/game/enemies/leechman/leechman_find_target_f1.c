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

/* What another player's machine sent for the Leech Man, as the fields sit in its record: the place and heading to end
   at, the way and the turn to get there, and the action and timers to take up. */
typedef struct {
    u8 pad0[VER(0xCA4, 0xCBC)];
    f32 savedPos[3];    /* 0xCA4 */ /* the place to end at */
    f32 delta[3];       /* 0xCB0 */ /* the way there; after piece 0, one frame's share of it */
    s16 count;          /* 0xCBC */ /* frames left */
    s16 savedYaw;       /* 0xCBE */ /* the heading to end at */
    s16 turn;           /* 0xCC0 */ /* the turn to make; after piece 0, one frame's share of it */
    u8 saved[4];        /* 0xCC2 */ /* the action, step and pieces to take up */
    s16 savedC;         /* 0xCC6 */ /* the first timer to take up */
    s16 savedE;         /* 0xCC8 */ /* the second timer to take up */
    u8 flag;            /* 0xCCA */ /* 1 when the place is more than 200 units away (it runs there) */
} ActorLerp;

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
   than 200 units, runs) across in 20 frames and carries on.
   When the game runs it: once a frame while the Leech Man is in action 1, step 15.
   In: t, the Leech Man, holding what was sent. Out: nothing; after 20 frames it is exactly as the other machine has it.

   Games: File 1 only.
   Versions: Japanese. */
void Leechman_GlideStep(Thing *t) {
    ActorLerp *l = (ActorLerp *)t; /* the same Leech Man, seen as the record of what was sent */

    /* For this frame: walls do not stop it, nothing can hit it, and only this function moves it. */
    t->moveFlags = 5;
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        /* Piece 0: divide the way and the turn by 20, giving one frame's share of each. The run (motion 3) for the far
           case, the walk (motion 2) otherwise. */
        l->count = 20;
        l->delta[0] /= l->count;
        l->delta[1] /= l->count;
        l->delta[2] /= l->count;
        l->turn /= l->count;
        if (l->flag != 0) {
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
        Vec3_Add(t->pos, l->delta, t->pos);
        t->rot[1] = t->rot[1] + l->turn;
        if (--l->count <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)l->savedPos;
            t->rot[1] = l->savedYaw;
            t->act[0] = l->saved[0];
            t->act[1] = l->saved[1];
            t->act[2] = l->saved[2];
            t->act[3] = l->saved[3];
            *(s16 *)t->unkC = l->savedC;
            t->timer1 = l->savedE;
        }
        break;
    }
}

/* Action 5, step 4: the Leech Man stays out of sight for a minute.

   What the player sees: nothing; after a minute the Leech Man comes back into the room (step 1).
   When the game runs it: once a frame while the Leech Man is in action 5, step 4.
   In: t, the Leech Man. Out: nothing.

   Games: File 1 only.
   Versions: Japanese. */
void Leechman_HideForAWhileStep(Thing *t) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    t->moveFlags |= 0x1F;
    t->visible = 0; /* not drawn */
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    switch (t->act[2]) {
    case 0:
        /* Piece 0: the room has points for a Leech Man: wait one minute (3600 ticks). A room with none stops the step.
           */
        if (gRoomLeechmanPointCounts[t->room] > 0) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = 3600 / gFrameStep;
            gEnemySets[t->set].unk23[1] = 0;
        } else {
            t->act[2] = 0xFF;
        }
        break;
    case 1:
        /* Piece 1: after the minute, note hidden step 2 (step 1 plus 1) in the Leech Man and in its record, (online)
           tell the others (message 0x32: its hidden step), and go to step 1, coming in. */
        if (--t->timer1 < 0) {
            FIELD(t, u8, VER(0xC2B, 0xC48)) = 2;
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

   What the player sees: a Leech Man breaks off to go for an item lying on the floor; with no item about, it goes for a
   player it has in mind, if that player is in the room.
   When the game runs it: from Leechman_FindTargetOrItem, whenever the Leech Man looks about.
   In: t, the Leech Man. Out: 1 when it chose one, 0 when not. In steps 8 and up it never looks.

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
    nearest = ItemActor_FindNearestToPos(t->pos, &FIELD(t, f32, 0xD00));
    if (nearest != 0) {
        Leechman_StartAction(t, 1, 8);
        t->pickup = nearest;
        r = 1;
        t->act[3] = nearest;
    } else {
        /* No item: the player it remembers (the number kept 0xD32 bytes into its record). */
        k = FIELD(t, s8, 0xD32);
        /* @bug (in the original game): k can hold -128 to 127, so it is never equal to 0xFF (255), and this test always
           passes. A remembered "nobody" (-1) would then look at player number -1, which is other memory. */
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

/* Which player does the Leech Man remember, if that player is somewhere it can follow?

   In: t, the Leech Man.
   Out: the player's number plus 1; or 0 when it remembers nobody, or the player is in its own room, or in a room with
   no Leech Man points, or in a room closed to it.

   Games: File 1 only.
   Versions: Japanese. */
/* Written this way so it rebuilds the original exactly; the game plays the same. match: the first test compares a
   signed byte with 0xFF, which is never true, and the range is tested as separate ends; the three failures share one
   "return 0". The original is laid out this way.
   Games: File 1 only.
   Versions: Japanese. */
s8 Leechman_GetRememberedPlayer(Thing *t) {
    s8 slot = FIELD(t, s8, 0xD32); /* the player it remembers (-1: nobody) */
    DrawObjFull *p; /* that player */

    if (slot == 0xFF || slot < 0 || slot >= 4) {
        return 0;
    }
    p = &gPlayers[slot];
    if (p == NULL) {
        return 0;
    }
    if (p->active != 0 && p->room != t->room && gRoomLeechmanPointCounts[p->room] > 0 &&
        Leechman_IsRoomClosed(t->sceneFlag, p->room) == 0) {
        return slot + 1;
    }
    return 0;
}

/* Removes one item of the kind the Leech Man goes for (item type 0x3200) from a room.

   In: room, the room. Out: 1 when there was such an item that nobody owns (it is removed and the other players'
   machines are told), 0 when there was none.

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
