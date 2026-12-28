// cc: mwcps2-3.0.3-020716 -O3 -str readonly
/* FILE 1 ONLY | game > player > player_vibration_f1.c */
/* Shaking this player's controller (File 1), and which online state messages may change a pair's step. The file
   builds with the older compiler mwcps2-3.0.3-020716 (its switch tables use `addi`, an add that stops the program on
   overflow), as the original does.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "gamedecl.h"
#include "thing.h"
#include "batch_gameplay_step.h"
#include "game_player_f1_decls.h"
#include "player_vibration_f1_decls.h"

/* The shake for each weapon shake class (byte 0 of the weapon's row of D_006E5948), for selector 5. */
u8 D_006DEC68[] = { 6, 6, 6, 7, 6, 7, 8, 6, 8 };

/* Shakes the controller (pad 0) when the character is this machine's own player, by what happened (a):
     3     a hit: shake 1 for damage under 201, 2 under 700, else 3
     4     shake 4
          5     the held weapon's shake (by the weapon's shake class, byte 0 of its row of the weapon table D_006E5948,
           through the list D_006DEC68 above; class 0: none)
     6-8   shakes 1, 2 and 3
   A shake number is one of the game's nine vibration patterns (gVibrationPatterns, started by
   start_pad0_vibration); how strong and how long each one is lives in that table, so the numbers here only pick one.
   Runs when the character is hurt, bleeds or is poisoned, mashes or breaks free in a hold, takes a health item's
   effect, and the like; you feel the controller shake. In: o, the character; a, as above. Out: nothing.
   Name: worked out from what it does.
      Code note: match: (kept this way to rebuild the original exactly) the three-way choice for a hit is written as one
   expression that feeds one call, as the original does.

   How the games differ: File 2's is in player_vibration_f2.c (its weapon row gives the shake directly).

   Games: File 1 only.
   Versions: Japanese. */
void Player_StartVibration(DrawObjFull *o, s32 a) {
    s32 v;
    s32 p;
    u16 k;
    u8 t;

    if (is_locally_controlled_actor(o)) {
        switch ((u8)a) {
        case 3:
            v = o->damage;
            p = v < 0xC9 ? 1 : v < 0x2BC ? 2 : 3;
            start_pad0_vibration(p);
            break;
        case 4:
            start_pad0_vibration(4);
            break;
        case 5:
            k = Char_GetHeldWeaponKind(o);
            t = D_006E5948[k * 0x44];
            if (t != 0) {
                start_pad0_vibration(D_006DEC68[t]);
            }
            break;
        case 6:
            start_pad0_vibration(1);
            break;
        case 7:
            start_pad0_vibration(2);
            break;
        case 8:
            start_pad0_vibration(3);
            break;
        }
    }
}

/* Online: says how much of another machine's whole-state message to take for a character in a pair. req is the
   message's step (req[0] the action, req[1] the step). For action 1, step 0xA2 (the shouldered pair) or 0xAD (held up),
      answers 3 (keep its own place and step) when this copy is not in the matching move (motion kind 0x16, carrying a
   partner on the shoulder, or 0x3B, the kind Char_StepBeingRevived also sets) or is in that step already, else 1 (keep
   its place, take the step); any other message: 0 (take both).
   Runs when a whole-state or place message arrives (Char_ReceiveUpdate reads the answer as two yes-or-no parts: 1
   "keep our place", 2 "keep our step").
   In: t, the character; req. Out: 0, 1 or 3.
   Name: worked out from what it does.
      Code note: match: (kept this way to rebuild the original exactly) the step numbers that do nothing are listed
   anyway, so the compiler builds the same table of jumps as the original.
   The name is made of code words; it is listed for a rename.

   Games: File 1 only.
   Versions: Japanese. */
s32 classify_actor_action_A2(Thing *t, u8 *req) {
    s32 r = 1;

    switch (req[0]) {
    case 1:
        switch (req[1]) {
        case 0xA2:
            if (t->motionKind != 0x16 || t->act[1] == 0xA2) {
                return 3;
            }
            return r;
        case 0xAD:
            if (t->motionKind != 0x3B || t->act[1] == 0xAD) {
                return 3;
            }
            return r;
        /* Every other step: take both. match: these steps are listed so the compiler builds a table of jumps. */
        case 0x98: case 0x99: case 0x9A: case 0x9B: case 0x9C: case 0x9D: case 0x9E: case 0x9F:
        case 0xA0: case 0xA1: case 0xA3: case 0xA4: case 0xA5: case 0xA6: case 0xA7: case 0xA8:
        case 0xA9: case 0xAA: case 0xAB: case 0xAC:
            break;
        default:
            return 0;
        }
    }
    return 0;
}
