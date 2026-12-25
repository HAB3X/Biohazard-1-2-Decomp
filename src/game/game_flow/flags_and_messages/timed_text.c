/* BOTH GAMES | game > game flow > flags and messages > timed_text.c */
/* A line of text from the game's text file, shown at the bottom of the screen (x 64, y 380) for a number of frames:
   the lock-pick messages, item messages and the like.
   TimedText_Request starts a task (Task_ShowTimedSpeechText, talk/speech/spk_text_and_history.c) that waits `delay`
   frames, shows the line and takes it down after `life` frames. Only one such line is up at a time: a new request
   takes down the line that is up, unless that line's priority number is lower than the new one's (the new request is
   then dropped). The other TimedText_ functions only fix some of the arguments (timed_text_shortcuts.c). What the
   two text kinds, mode 0 and mode 2, are is not known yet (it is the first argument of the text-bank drawing
   function).
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "job.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "game_talk_speech_decls.h"
#include "timed_text_decls.h"

/* The task Task_ShowTimedSpeechText runs (its other members are in spk_text_and_history.c). */
typedef struct {
    s8 active;          /* 0x00 */
    u8 unk1[4];
    u8 priority;        /* 0x05 */
    u8 unk6[2];
    u8 step;            /* 0x08 */
    u8 unk9[3];
    s16 life;           /* 0x0C: frames the line stays up */
    s16 mode;           /* 0x0E: the text kind, 0 or 2 */
    s16 delay;          /* 0x10: frames before it shows */
    s16 text;           /* 0x12: which line */
    void (*onKill)(void); /* 0x14 */
    u8 unk18[0x70 - 0x18];
    f32 x;              /* 0x70 */
    f32 y;              /* 0x74 */
} TimedTextTask;

extern TimedTextTask *D_00476DC0[];     /* the task of the line that is up */
void Task_ShowTimedSpeechText(void);

/* Shows line text at the bottom of the screen, after delay frames and for life frames (at 30 a second): the
   lock-pick messages, item messages and the like. Mode 0 shows an entry of a text bank (all its lines), mode 2 the
   one interaction prompt line (draw_text_bank_entries). A line already up (gGame.unk3A is 1 while one is) is taken
   down first; when its priority number is lower than prio, it stays and the new request is dropped. The line is shown
   by a small job (a task: code the game runs each frame).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void TimedText_Request(s16 text, u8 mode, s16 delay, s16 life, u8 prio) {
    TimedTextTask *t;

    /* a line is up: keep it when it matters more (a lower number), else take it down */
    if ((u8)gGame.unk3A != 0) {
        if (D_00476DC4[0] < prio) {
            return;
        }
        t = D_00476DC0[0];
        if (t->active != 0 && t->onKill == Task_ShowTimedSpeechText) {
            remove_text_bank_messages(t->mode, t->text);
            t->step = 2;
            gGame.unk3A = 0;
        }
    }
    /* start the new line's task at x 64, y 380 (screen pixels) */
    t = create_callback_task(NULL, Task_ShowTimedSpeechText);
    if (t == NULL) {
        return;
    }
    D_00476DC0[0] = t;
    gGame.unk3A = 1;
    t->priority = prio;
    D_00476DC4[0] = prio;
    t->life = life;
    t->mode = mode;
    t->delay = delay;
    t->text = text;
    t->x = 64.0f;
    t->y = 380.0f;
}
