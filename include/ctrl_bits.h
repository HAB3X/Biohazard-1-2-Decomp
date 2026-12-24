/* BOTH GAMES | include > ctrl_bits.h */
#ifndef CTRL_BITS_H
#define CTRL_BITS_H

/* The control bits the checks test (ctrl.cur: held, ctrl.pressed: newly pressed). They are the game's own bits; which
   controller button each is depends on the button map.
   Left and right: 0x4 is LEFT and 0x8 is RIGHT. Proof: the table that turns the stick's angle into these bits
   (gStickDirectionBits, read by lever_analog_to_digital in padread.c) gives 8 for a stick pushed right (angle 0),
   1 for up, 4 for left and 2 for down, and the same four bits serve the direction buttons, the menus and the
   characters (ctrl.c copies them unchanged). File 2's keyboard fallback agrees: it pairs 0x4 with the Left Arrow
   key and 0x8 with the Right Arrow (test_requested_held_menu_input_mask).
   CTRL_RIGHT and CTRL_LEFT below are still the wrong way round: their uses are all in src/game files that other
   branches are changing (24 Dec 2026). To fix: swap the two values here and the two names at every use, in one
   commit, once those branches have landed (api-run/rewrite/reports/rp-B2.md has the command). */
#define CTRL_FORWARD 0x1
#define CTRL_BACK 0x2
#define CTRL_RIGHT 0x4
#define CTRL_LEFT 0x8
#define CTRL_TURN (CTRL_LEFT | CTRL_RIGHT)
#define CTRL_RUN 0x10
#define CTRL_CONFIRM 0x20           /* the action button: confirm at a door, zone or item */
#define CTRL_AIM_FREE 0x40          /* aim at nothing in particular */
#define CTRL_AIM 0x400              /* aim at the nearest target */
#define CTRL_AIM_ANY (CTRL_AIM | CTRL_AIM_FREE)
#define CTRL_USE_ITEM 0x800         /* use the item in hand (a reload, as a good guess) */

/* The same bits as the menus read them (gMenuPad): the two directions that move a cursor up and down a list, and the
   button that goes back. A menu chooses with CTRL_CONFIRM. Evidence: every list in the menus moves its cursor up on
   bit 0x1 and down on 0x2, and the questions leave on 0x10 without acting and act on 0x20 (run_settings_screens). */
#define CTRL_MENU_UP 0x1
#define CTRL_MENU_DOWN 0x2
#define CTRL_MENU_CANCEL 0x10
/* Left and right in the menus: the same two bits as above, with the right names. */
#define CTRL_MENU_LEFT 0x4
#define CTRL_MENU_RIGHT 0x8
/* In the in-game menu (gMenu.pressed): the two buttons that turn to the next and the previous page, and the button
   that shuts the menu. Evidence: every page sets gMenu.changePage to 1 on 0x400 and to 2 on 0x800, and calls
   close_status_menu on 0x8000. */
#define CTRL_MENU_NEXT_PAGE 0x400
#define CTRL_MENU_PREV_PAGE 0x800
#define CTRL_MENU_CLOSE 0x8000

#endif
