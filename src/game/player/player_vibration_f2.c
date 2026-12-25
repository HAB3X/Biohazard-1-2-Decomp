// cc: mwcps2-3.0.3-020716 -O3 -str readonly
/* FILE 2 ONLY | game > player > player_vibration_f2.c */
/* Shaking this player's controller when something happens to the character. The file builds with the older compiler
   mwcps2-3.0.3-020716, whose switch tables use `addi` (an add that stops the program on overflow), as the original
   does.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "game_player_f2_decls.h"

s32 is_locally_controlled_actor(ActorD *a);
s32 Char_GetHeldWeaponKind(ActorD *a);

/* Shakes the controller (pad 0) when the character is this machine's own player, by what happened (selector):
     3     a hit: shake 1 for damage under 201, 2 under 700, else 3
     4     shake 4
          5     the held weapon's shake, from its row of the weapon table D_00726F98 (0: none)
     6-8   shakes 1, 2 and 3
   A shake number is one of the game's nine vibration patterns (gVibrationPatterns, started by
   start_pad0_vibration); how strong and how long each one is lives in that table, so the numbers here only pick one.
   Runs when the character is hurt (Char_TakeHitByKind, Char_TakePendingHit), bleeds or is poisoned
   (Char_UpdateBleedPoison), mashes or breaks free in a hold, takes a health item's effect, is hit by a door, and in
   Char_StepStyleShotF2; you feel the controller shake. In: a, the character; selector, as above. Out: nothing.
   Name: worked out from what it does.
      Code note: match: (kept this way to rebuild the original exactly) the three-way choice for a hit is written as one
   expression that feeds one call, as the original does.

   Games: File 2 only.
   Versions: Japanese. */
void Player_StartVibration(ActorD *a, s32 selector) {
    u8 pattern;
    s32 weapon;
    s32 value;
    s32 power;

    if (is_locally_controlled_actor(a) != 0) {
        switch ((u8)selector) {
        case 3:
            value = a->damage;
            power = value < 0xC9 ? 1 : value < 0x2BC ? 2 : 3;
            start_pad0_vibration(power);
            break;
        case 4:
            start_pad0_vibration(4);
            break;
        case 5:
            weapon = Char_GetHeldWeaponKind(a) & 0xFFFF;
            pattern = D_00726F98[weapon][0];
            if (pattern != 0) {
                start_pad0_vibration(pattern);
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
