/* BOTH GAMES | engine > controllers and keyboard > vibe.c */
/* The controller's vibration (rumble). A pattern is a list of steps, each a time and the two motors' settings (the
   small motor on or off, the large one's strength); a task (a job the game runs every frame, slot 14) plays the pattern
   that is running. The game starts patterns when the player is hurt, in event scenes and on the controller settings
   screen.
   Games: Both games.
   Versions: Japanese. */
#include "sce.h"
#include "pad.h"
#include "task.h"
#include "options.h"
#include "capcom/libvib.h"
#include "vibe_decls.h"

typedef struct {
    s16 frames;         /* 0: end */
    s16 pad2;
    u8 *motor;          /* 0x04: small on/off, large strength */
} VibStep;

typedef struct {
    u8 enabled;         /* 0x00: the pad can vibrate */
    u8 playing;         /* 0x01 */
    u8 pad2[0xC - 2];
    s16 timer;          /* 0x0C */
    s16 step;           /* 0x0E */
    VibStep *pattern;   /* 0x10 */
    u8 pad14[0x1C - 0x14];
} Vibration;

extern Vibration gVibration;

#define VIBRATION_PATTERN_COUNT 9
extern VibStep *gVibrationPatterns[VIBRATION_PATTERN_COUNT];  /* the patterns */

/* Clears the vibration's state (gVibration): no pattern, no controller noted. Runs when the vibration task starts.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void clear_vibration_state(void) {
    memset(&gVibration, 0, sizeof(Vibration));
}

/* Notes that the controller in this port can vibrate while it is connected (state 1); when it is not, it notes it
   cannot and forgets the running pattern. Runs every frame from the vibration task.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void refresh_vibration_connection(s32 port) {
    Vibration *v = &gVibration;

    if (ps2slot[port].state != 1) {
        v->enabled = 0;
        v->timer = 0;
        v->step = 0;
        v->pattern = NULL;
        v->playing = 0;
        return;
    }
    v->enabled = 1;
}

/* Sends the two motor settings to the controller, when it is connected and has motors: motor[0] the small motor (its
   first on-off digit: 1 on, 0 off), motor[1] the large motor's strength (0 to 255). Runs when each step of a shaking
   pattern starts (advance_vibration_pattern) and when a pattern stops (stop_vibration_pattern).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void submit_vibration_bytes(s32 port, u8 *motor) {
    PadPort *pp = &ps2slot[port];
    u8 mode;
    u16 d;

    if (pp->actuators != 0 && pp->state == 1) {
        mode = 3;
        d = (motor[1] << 1) | (motor[0] & 1);
        sceVibSetActParam(pp->socket, 1, &mode, 2, (u8 *)&d);
    }
}

/* Turns both motors off and ends the running pattern. Runs when a pattern ends and when play stops (leaving a game, a
   message scene).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void stop_vibration_pattern(s32 port) {
    u8 off[2];

    off[0] = 0;
    off[1] = 0;
    submit_vibration_bytes(port, off);
    gVibration.timer = 0;
    gVibration.step = 0;
    gVibration.pattern = NULL;
    gVibration.playing = 0;
}

/* Plays the running pattern on: counts the step's time down and, when it runs out, sends the next step's motor
   settings. A step with no time (0) ends the pattern. Runs every frame from the vibration task while a pattern plays.

   The times are in 60ths of a second: at 30 frames a second (gOptions.halfRate 1) each frame takes 2 off; in the
   COLLECTION's 60-a-second mode, 1.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void advance_vibration_pattern(s32 port) {
    Vibration *v = &gVibration;

    if (gVibration.enabled != 0 && v->pattern != NULL) {
        /* Take a frame's time off; when the step's time has run out, start the next step. */
        v->timer -= (s16)(1 << gOptions.halfRate);
        if (v->timer <= 0) {
            v->timer = v->pattern[v->step].frames;
            if (v->timer == 0) {
                goto stop; /* match: the original shares one call to stop_vibration_pattern */
            }
            submit_vibration_bytes(port, v->pattern[v->step].motor);
            v->step++;
        }
        return;
    }
stop:
    stop_vibration_pattern(port);
}

/* The vibration task, every frame: step 0 clears the state once and runs on into step 1, which checks the controller is
   still connected and plays the running pattern on.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void run_vibration_task(Task *t) {
    switch (t->step) {
    case 0:
        clear_vibration_state();
        /* Two words of the vibration code that no C code reads (use not known yet); cleared once here. */
        D_0023BB5C = 0;
        D_0023BB58 = 0;
        t->step++;
    case 1:
        refresh_vibration_connection(0);
        switch (gVibration.playing) {
        case 0:
            break;
        case 1:
            advance_vibration_pattern(0);
            break;
        }
        break;
    }
}

/* Starts vibration pattern n (0 to 8) from its first step, when the player's Vibration option is on and the controller
   can vibrate; port is not used. start_pad0_vibration runs it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void start_vibration_pattern(s32 port, s32 n) {
    Vibration *v = &gVibration;

    if (gOptions.vibration != 0 && v->enabled != 0 && n < VIBRATION_PATTERN_COUNT) {
        v->pattern = gVibrationPatterns[n];
        v->step = 0;
        v->timer = 1;
        v->playing = 1;
    }
}

/* Starts vibration pattern n (0 to 8) from its first step even when the player has turned vibration off, so the
   controller settings screen can show what it feels like; port is not used.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void start_vibration_pattern_ungated(s32 port, s32 n) {
    Vibration *v = &gVibration;

    if (gVibration.enabled != 0 && n < VIBRATION_PATTERN_COUNT) {
        v->pattern = gVibrationPatterns[n];
        v->step = 0;
        v->timer = 1;
        v->playing = 1;
    }
}

/* Starts vibration pattern n on the first controller, when the player's Vibration option is on. Runs from the player's
   code (player.c) and when an event scene asks for a rumble.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void start_pad0_vibration(s32 n) {
    start_vibration_pattern(0, n);
}

/* Stops the vibration on the first controller. Runs when play ends or a message scene starts.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void stop_pad0_vibration(void) {
    stop_vibration_pattern(0);
}
