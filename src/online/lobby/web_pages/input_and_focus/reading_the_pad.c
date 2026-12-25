/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > input and focus > reading_the_pad.c */
/* Reads the controller once a frame for the lobby's web browser. Part of NETWK.BIN, the program for the online
   lobby.
   One function, Browser_ReadPad: it copies the buttons from the game's controller and turns each stick into a tilt
   of 0 to 3 and a direction in 16 steps. Monster Hunter 2's browser has the same step (src/lobby/browser_util.c in
   its decomp), written as a loop over the two sticks with other tilt limits.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. File 1's European disc has no online play. */
#include "common.h"
#include "pad.h"
#include "netwk_browser.h"
#include "reading_the_pad_decls.h"

/* Browser_ReadPad: reads the controller for the lobby's web browser (the pages from Capcom's server that the online
   lobby shows) (Pad: controller).

   When the game runs it. Once every frame while the browser is open, before the browser acts on the buttons.

   What it leaves in the browser's notes (gBrowserWork), from the first controller:
     padHeld, padPrevHeld  the buttons down now, and those down the frame before
     padPressed, padReleased  the buttons that went down, or came up, this frame
     stickTilt, stickDir    the left stick, which moves the pointer (Page_Navigate)
     stick2Tilt, stick2Dir  the right stick, which scrolls the page (Page_ScrollInput)
     A tilt is how far the stick is pushed: 0 not at all (under 40 of 127), 1 a little (40 to 89), 2 more (90 to
     125), 3 all the way (126 or 127). A direction is one of 16 round the circle, clockwise: 0 up, 4 right, 8 down,
     12 left (the stick's own angle runs the other way round and starts a quarter turn away, so the code turns it).
   The left stick is read from the controller record's entry named `right` (Input.right in pad.h): that entry holds
   the stick the player walks with in the game (the partner AI walks by writing it, partner_ai/walking.c), so despite
   its name it is the left stick, and `left` is the right one.
   Nothing goes in and nothing comes out.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. File 1's European disc has no online play. */
void Browser_ReadPad(void) {
    s16 tilt;
    s16 angle;

    /* Keep last frame's buttons, then take this frame's from the first controller. */
    gBrowserWork->padPrevHeld = gBrowserWork->padHeld;
    gBrowserWork->padHeld = gPadInputPorts->cur;
    gBrowserWork->padPressed = gPadInputPorts->pressed;
    gBrowserWork->padReleased = gPadInputPorts->released;
    /* Both sticks start as "pushed all the way"; the tests below bring the number down. */
    gBrowserWork->stickTilt = 3;
    gBrowserWork->stick2Tilt = 3;
    /* The left stick (the record's `right` entry): how far it is pushed, without its sign, sorted into the four
       steps. */
    tilt = gPadInputPorts->right.mag;
    if (tilt < 0) {
        tilt = -tilt;
    }
    if (tilt < 126) {
        gBrowserWork->stickTilt = 2;
        if (tilt < 90) {
            gBrowserWork->stickTilt = 1;
            if (tilt < 40) {
                gBrowserWork->stickTilt = 0;
            }
        }
    }
    /* Its direction. The stick's angle is in radians (a full turn is about 6.28 of them); make it a number from 0
       to 65,535 for a full turn, rounded, and divide by 4,096 to get one of 16 directions (that is what ">> 12"
       does), then count back from 4 so the directions run clockwise from straight up. */
    angle = 0.5f + 65536.0f * gPadInputPorts->right.rad / kTwoPi;
    gBrowserWork->stickDir = (u8)(4 - ((u32)(u16)angle >> 12)) & 0xF;
    /* The right stick (the record's `left` entry), the same way. */
    tilt = gPadInputPorts->left.mag;
    if (tilt < 0) {
        tilt = -tilt;
    }
    if (tilt < 126) {
        gBrowserWork->stick2Tilt = 2;
        if (tilt < 90) {
            gBrowserWork->stick2Tilt = 1;
            if (tilt < 40) {
                gBrowserWork->stick2Tilt = 0;
            }
        }
    }
    angle = 0.5f + 65536.0f * gPadInputPorts->left.rad / kTwoPi;
    gBrowserWork->stick2Dir = (u8)(4 - ((u32)(u16)angle >> 12)) & 0xF;
}
