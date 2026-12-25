// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 1 ONLY | game > player > push and scripted > push_together_f1.c */
/* File 1's push of a heavy object in the room (a box or a shelf), alone or with other characters pushing too.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "gamedecl.h"
#include "grabbed.h"
#include "push_together_f1.h"

/* How many other characters push the same object with this one (the same pushObject, the object's slot in
   gRoomObjects), in the same action and step (act[0], act[1]). Char_PushTogether asks it each frame of the push: each
   helper makes the push animation play one frame faster.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
static inline u8 count_helpers(DrawObjFull *o) {
    u8 i;
    u8 n = 0;

    for (i = 0; i < gCharacterCount; i++) {
        if (o->kind != i) {
            if (o->pushObject == gPlayers[i].pushObject && o->act[0] == gPlayers[i].act[0] &&
                o->act[1] == gPlayers[i].act[1]) {
                n++;
            }
        }
    }
    return n;
}

/* PUSH_LEADER: the mark 0x4000000 in a character's status that says it leads the push (it moves the object; the
   others follow it). */
#define PUSH_LEADER 0x4000000

/* MOVE_LOAD: moves the pushed object the way its pusher faces, by the pusher's step this frame. Pushes go only along
   the room's four main directions (headings 0, 0x4000, 0x8000, 0xC000: a quarter turn each, 0x10000 a full turn). */
#define MOVE_LOAD(object)                                                   \
    switch ((u16)o->rot[1]) {                                               \
    case 0:                                                                 \
        object.body->z += o->rootMove[2];                                 \
        break;                                                              \
    case 0x4000:                                                            \
        object.body->x += o->rootMove[2];                                 \
        break;                                                              \
    case 0x8000:                                                            \
        object.body->z -= o->rootMove[2];                                 \
        break;                                                              \
    case 0xC000:                                                            \
        object.body->x -= o->rootMove[2];                                 \
        break;                                                              \
    }

/* KEEP_LEVEL_WITH: keeps a helper level with the character who leads the push, along the push's direction. */
#define KEEP_LEVEL_WITH(lead)                                               \
    switch ((u16)o->rot[1]) {                                               \
    case 0:                                                                 \
        o->pos[2] = lead->pos[2];                                           \
        break;                                                              \
    case 0x4000:                                                            \
        o->pos[0] = lead->pos[0];                                           \
        break;                                                              \
    case 0x8000:                                                            \
        o->pos[2] = lead->pos[2];                                           \
        break;                                                              \
    case 0xC000:                                                            \
        o->pos[0] = lead->pos[0];                                           \
        break;                                                              \
    }

/* Step 178 (0xB2) of action 1: a character pushes a heavy object in the room, together with whoever pushes it too.

   What the player sees: the character leans into the object and shoves it one step (50 game units); with more
   hands the animation plays faster (one frame more a frame for each helper). The push sound (sound 0x1B of sound bank
   2, with the push-sound value of the object's kind) plays at the object.
   When the game runs it: once a frame while the character is in this push step (File 1's step table,
   game_extra_tables_f1.c).
   In: o, the character; o->pushObject, the object's slot in gRoomObjects. Out: nothing. A change of animation from
   outside, or the object gone, ends the push: the character stands again.

   Pieces (act[2]):
     0  start (runs on into 1)
     1  the leader adds one push stroke to the object's count (Grid_CountPush), starts the push animation (D_006DC380,
        this step's list), tells the other players' machines about the object (update kind 9), plays the push sound
        and moves the object; a helper starts the same animation at the leader's frame and keeps level with it
     2  play on: the leader moves the object until 50 game units are covered, then tells the others; a helper follows
        until the leader's step changes
     3  done: wait for the next step
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Char_PushTogether(DrawObjFull *o) {
    u8 slot;
    u8 i;
    u8 helpers;
    DrawObjFull *p;

    /* For this frame: walls do not stop it, nothing can hit it, it moves as far as its animation does. */
    o->moveFlags |= 0xD;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Char_TakeMotionChange(o)) {
        o->status &= ~PUSH_LEADER;
        stand_again(o, 10.0f);
        return;
    }
    slot = o->pushObject;
    if (gRoomObjects[slot].active == 0 || !(gRoomObjects[slot].flags & 1) || gRoomObjects[slot].body == NULL) {
        o->status &= ~PUSH_LEADER;
        stand_again(o, 0.0f);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 8; /* what others see it doing: number 8, pushing */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_ClearStart(o); /* forget the place it started from: the push moves it */
        o->act[2]++; /* on to the next piece */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
        if (o->status & PUSH_LEADER) {
            Grid_CountPush(o->pushObject, o->rot[1]); /* one more push stroke on the object, this way */
            /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
            or_primary_motion_track_flags_82(o);
            Char_StartMotionRef(o, 0.0f, 10.0f, (MotRef *)D_006DC380);
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            o->moveSum[2] = o->rootMove[2];
            Char_SendUpdate(o, 9); /* (online) update kind 9: the room object it pushes */
            /* the push sound at the object: sound 0x1B of bank 2, with its kind's push-sound value */
            request_bank2_sound_unremapped(gRoomObjects[o->pushObject].pos, 0x1B, Grid_GetPushSound(o->pushObject));
            MOVE_LOAD(gRoomObjects[o->pushObject]); /* move the object by this frame's step */
        } else {
            for (i = 0; i < gCharacterCount; i++) {
                p = &gPlayers[i];
                if (p->status & PUSH_LEADER) {
                    if (o->pushObject == p->pushObject) {
                        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
                        or_primary_motion_track_flags_82(o);
                        Char_StartMotionRef(o, *(f32 *)p->motionTracks, 10.0f, (MotRef *)D_006DC380);
                        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
                        o->moveSum[2] = p->moveSum[2];
                        KEEP_LEVEL_WITH(p); /* stand level with the leader along the push */
                    }
                }
            }
            /* The animation must not move it this frame. */
            o->rootMove[0] = 0.0f;
            o->rootMove[1] = 0.0f;
            o->rootMove[2] = 0.0f;
        }
        break;
    case 2:
        helpers = count_helpers(o);
        Actor_AdvanceMotionTracks(o, 1.0f + helpers); /* move the animation on by one frame */
        if (o->status & PUSH_LEADER) {
            o->moveSum[2] += o->rootMove[2];
            if (o->moveSum[2] >= 50.0f) {
                o->rootMove[2] -= o->moveSum[2] - 50.0f;
                o->act[2]++; /* on to the next piece */
                Char_SendUpdate(o, 9); /* (online) update kind 9: the room object it pushes */
                return;
            }
            MOVE_LOAD(gRoomObjects[o->pushObject]); /* move the object by this frame's step */
        } else {
            for (i = 0; i < gCharacterCount; i++) {
                p = &gPlayers[i];
                if ((p->status & PUSH_LEADER) && o->pushObject == p->pushObject) {
                    KEEP_LEVEL_WITH(p);
                    if (o->act[1] != p->act[1] || o->act[2] != p->act[2]) {
                        o->act[2]++; /* on to the next piece */
                        /* The animation must not move it this frame. */
                        o->rootMove[0] = 0.0f;
                        o->rootMove[1] = 0.0f;
                        o->rootMove[2] = 0.0f;
                        break;
                    }
                }
            }
            /* The animation must not move it this frame. */
            o->rootMove[0] = 0.0f;
            o->rootMove[1] = 0.0f;
            o->rootMove[2] = 0.0f;
        }
        break;
    case 3:
        break;
    }
}
