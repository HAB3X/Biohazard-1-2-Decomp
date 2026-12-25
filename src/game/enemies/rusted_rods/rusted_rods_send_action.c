// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > enemies > rusted rods > rusted_rods_send_action.c */
/* The rusted steel rods (enemy type 56): placing a cluster that is about to fall, and telling the other players.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "rusted_rods.h"
#include "actor_step.h"
#include "enemy_splash.h"

/* Action 3: a hidden cluster waits for the Queen Leech to call for rods, then takes its place ahead of it.

   What the player sees: a splash on the water ahead of the Queen Leech, with a sound: the warning that rods will fall
   there. (The fall itself is action 2.)
   When the game runs it: once a frame while the rods are in action 3.
   In: o, the rods. Out: nothing.

   How far ahead: 300 units plus ten times a number from the table gRustedRodsDropDistances. Each cluster walks
   through that table (4 rows of 8), so the clusters land at different distances each time. z, one of the two floor
   directions of the room, is kept at 3600 or more for the rods and 3550 or more for the splash (why is not known yet;
   probably the room's edge).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void RustedRods_StartDropAhead(RodsCluster *o) {
    f32 off[3];
    f32 rot[3];
    f32 fx[3];

    o->visible = 0; /* not drawn */
    /* The Queen Leech is calling new rods (its call phase is 2: the waiting rods take their places; 1 lets rods
       already falling carry on, 0 is no call): go to action 2, starting fresh (piece 0xFF). */
    if (((RodsCluster *)gRustedRodsOwner)->step3Phase == 2) {
        o->act[0] = 2;
        o->act[1] = 0;
        o->act[2] = 0xFF;
        o->act[3] = 0;
        off[0] = 0.0f;
        off[1] = 0.0f;
        off[2] = gRustedRodsDropDistances[o->variantA][o->variantB] * 10; /* this cluster's next distance */
        off[2] += 300.0f;
        /* On to the next number in the table for next time; after 8 numbers, the next of the 4 rows. */
        o->variantB++;
        if (o->variantB > 7) {
            o->variantA++;
            o->variantA &= 3;
            o->variantB = 0;
        }
        /* Put the rods that far ahead of the Queen Leech, at its height, and never below z = 3600. */
        Actor_RotateVector((Thing *)gRustedRodsOwner, off, rot);
        o->pos[0] = gRustedRodsOwner->pos[0] + rot[0];
        o->pos[1] = gRustedRodsOwner->pos[1];
        o->pos[2] = gRustedRodsOwner->pos[2] + rot[2];
        if (o->pos[2] < 3600.0f) {
            o->pos[2] = 3600.0f;
        }
        /* The splash goes 50 units further ahead, and never below z = 3550. (The 40 added to fx[1] is lost: fx is
           written again below.) */
        *(Vec3 *)fx = *(Vec3 *)o->pos;
        fx[1] += 40.0f;
        off[2] += 50.0f;
        Actor_RotateVector((Thing *)gRustedRodsOwner, off, rot);
        fx[0] = gRustedRodsOwner->pos[0] + rot[0];
        fx[1] = gRustedRodsOwner->pos[1];
        fx[2] = gRustedRodsOwner->pos[2] + rot[2];
        if (fx[2] < 3550) {
            fx[2] = 3550;
        }
        spawn_surface_effect89(fx); /* effect 0x89 (a splash) on the water below that point */
        /* the warning sound (number 15), heard from where the rods are */
        request_spatial_actor_sound_bank12((Thing *)o, 15, 0);
    }
}

/* (Online) tells the other players' machines what the rods are doing, when an action asked for that.

   When the game runs it: once a frame from RustedRods_Update. In: t, the rods. Out: nothing. It sends only in an
   online game (is_session_submode_1_or_2 answers 1 there).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void RustedRods_SendActionOnline(Thing *t) {
    if (is_session_submode_1_or_2() == 1) {
        Enemy_SendChangedMessage(t, t->tellOthers);
    }
}
