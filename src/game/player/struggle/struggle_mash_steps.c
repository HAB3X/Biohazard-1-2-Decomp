/* BOTH GAMES | game > player > struggle > struggle_mash_steps.c */
/* Breaking free of a grab by mashing buttons: the control checks of more held steps (action 5), beside struggle.c's.
   Each loads the character's mash count from its table, lowers it as the player presses, and moves the held step on
   (a "piece", o->act[2]) when the count is used up. Three of them (steps 7, 8 and 11) are File 2's as well, through
   Struggle_RunStepF2. Frames: 30 a second.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "object.h"
#include "game.h"
#include "zonerec.h"
#include "item.h"
#include "effect.h"
#include "job.h"
#include "relation.h"
#include "thing.h"
#include "batch_gameplay_step.h"
#include "enemy_update.h"
#include "player_movement.h"
#include "game_player_struggle_decls.h"

/* The empty control check of action 3 (being hurt), step 0x14: does nothing and answers 0. Char_RunAction3Step runs it
   every frame of that step. Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 actor_action_three_step20_zero_stub(void) {
    return 0;
}

/* Action 5, step 11's control check (the Leechman's hold; Player_StepStruggle in File 1, Struggle_RunStepF2 in File 2):
   runs once a frame while the Leechman holds the character. Piece 0 loads the button-mash count (struggle) for the
   character from D_006E7858; pieces 2 and 3 each lower the count as the player mashes (Player_ReduceMashCount). Once
   the count is used up in piece 3, a character with more than 1 health breaks free (piece 10, told to the other
   players' machines). Unlike the others, this check never ends the hold itself.
   Out: 0.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 service_struggle_table_006E7858(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000;
        o->struggle = D_006E7858[o->character];
        break;
    case 2:
        Player_ReduceMashCount(o);
        break;
    case 3:
        if (Player_ReduceMashCount(o) <= 0) {
            /* Written this way so it rebuilds the original exactly; the game plays the same. match: a one-case
               switch gives the original's beq / b exit layout for this test */
            switch (o->act[2]) {
            case 3:
                if (o->hp > 1) {
                    o->act[2] = 10;
                    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                }
                break;
            }
        }
        break;
    case 11:
        break;
    }
    return 0;
}

/* Action 5, step 7's control check (Player_StepStruggle in File 1, Struggle_RunStepF2 in File 2): runs once a frame
   while the character is held in step 7. Piece 0 loads the button-mash count (struggle) for the character from
   D_006E7860, and flag 0x200 notes whether it had only 1 health left; pieces 2 to 4 each lower the count as the player
   mashes. Unless flag 0x200 is on, once the count is used up in piece 4 the character breaks free: to piece 10 when the
   count's top bit (0x80, from the table; it also makes each press count double) is on, else to piece 5 with more than 1
   health (either told to the other players' machines). In pieces 6 and 10, once the animation passes its two end marks
   (motionPassed 0x80 and 0x40), the character cannot be hit for 1 second (30 frames at 30 a second) and is back to
   moving normally (action 1, step 0) at once.
   Out: 1 when it changed the piece or ended the hold, else 0.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 service_struggle_table_006E7860(DrawObjFull *o) {
    u8 flags;

    switch (o->act[2]) {
    case 0:
        o->struggle = D_006E7860[o->character];
        if (o->hp == 1) {
            o->flags |= 0x200;
        } else {
            o->flags &= ~0x200;
        }
        break;
    case 2:
    case 3:
        Player_ReduceMashCount(o);
        break;
    case 4:
        if (!(o->flags & 0x200)) {
            if (Player_ReduceMashCount(o) <= 0) {
                if ((s8)o->struggle & 0x80) {
                    o->act[2] = 10;
                    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                    return 1;
                }
                if (o->hp > 1) {
                    o->act[2] = 5;
                    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                    return 1;
                }
            }
        }
        break;
    case 6:
    case 10:
        flags = o->motionPassed;
        if ((flags & 0x80) && (flags & 0x40)) {
            /* One second in which it cannot be hit: 30 frames at 30 a second, 60 at 60 a second. */
            o->noHitTimer = gOptionsHalfRate[0] ? 30 : 60;
            o->motionPassed |= 0x20;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}

/* Action 5, step 3's control check (Neptune's hold; Player_StepStruggle): runs once a frame while Neptune holds the
   character. Piece 0 loads the button-mash count (struggle) for the character from D_006E7888, and flag 0x200 notes
   whether it had only 1 health left; pieces 3 and 4 each lower the count. Unless flag 0x200 is on, once the count is
   used up in piece 4 the character breaks free: to piece 7 when the count's top bit (0x80) is on, else to piece 5 with
   more than 1 health. In pieces 6 and 8, once the animation passes its two end marks, the character cannot be hit for 1
   second (30 frames at 30 a second) and moves normally again. Piece 9 takes its last health (health 0).
   Out: 1 when it ended the hold, else 0.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 service_struggle_table_006E7888(DrawObjFull *o) {
    u8 flags;

    switch (o->act[2]) {
    case 0:
        o->struggle = D_006E7888[o->character];
        if (o->hp == 1) {
            o->flags |= 0x200;
        } else {
            o->flags &= ~0x200;
        }
        break;
    case 3:
        Player_ReduceMashCount(o);
        break;
    case 4:
        if (!(o->flags & 0x200)) {
            if (Player_ReduceMashCount(o) <= 0) {
                if ((s8)o->struggle & 0x80) {
                    o->act[2] = 7;
                    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                } else if (o->hp > 1) {
                    o->act[2] = 5;
                    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                }
            }
        }
        break;
    case 6:
    case 8:
        flags = o->motionPassed;
        if ((flags & 0x80) && (flags & 0x40)) {
            /* One second in which it cannot be hit: 30 frames at 30 a second, 60 at 60 a second. */
            o->noHitTimer = gOptionsHalfRate[0] ? 30 : 60;
            o->motionPassed |= 0x20;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            Char_RunAction(o);
            return 1;
        }
        break;
    case 9:
        o->hp = 0; /* no health left */
        break;
    }
    return 0;
}

/* Action 5, step 9's control check (Player_StepStruggle): runs once a frame while the character is held in step 9.
   Piece 0 loads the button-mash count for the character from D_006E7890, and flag 0x200 notes whether it had only 1
   health left; pieces 2 and 3 each lower the count. Unless flag 0x200 is on, once the count is used up in piece 3 the
   character breaks free: to piece 6 when the count's top bit (0x80) is on, else to piece 4 with more than 1 health. In
   pieces 5 and 7, once the animation passes its two end marks, the character cannot be hit for 1 second (30 frames at
   30 a second) and moves normally again. Piece 8 takes its last health (health 0).
   Out: 1 when it ended the hold, else 0.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 service_struggle_table_006E7890(DrawObjFull *o) {
    u8 flags;

    switch (o->act[2]) {
    case 0:
        o->struggle = D_006E7890[o->character];
        if (o->hp == 1) {
            o->flags |= 0x200;
        } else {
            o->flags &= ~0x200;
        }
        break;
    case 2:
        Player_ReduceMashCount(o);
        break;
    case 3:
        if (!(o->flags & 0x200)) {
            if (Player_ReduceMashCount(o) <= 0) {
                if ((s8)o->struggle & 0x80) {
                    o->act[2] = 6;
                    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                } else if (o->hp > 1) {
                    o->act[2] = 4;
                    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                }
            }
        }
        break;
    case 5:
    case 7:
        flags = o->motionPassed;
        if ((flags & 0x80) && (flags & 0x40)) {
            /* One second in which it cannot be hit: 30 frames at 30 a second, 60 at 60 a second. */
            o->noHitTimer = gOptionsHalfRate[0] ? 30 : 60;
            o->motionPassed |= 0x20;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            Char_RunAction(o);
            return 1;
        }
        break;
    case 8:
        o->hp = 0; /* no health left */
        break;
    }
    return 0;
}

/* Action 5, step 10's control check (Player_StepStruggle): runs once a frame while the character is held in step 10.
   Piece 0 loads the button-mash count for the character from D_006E7898, and flag 0x200 notes whether it had only 1
   health left. Unless flag 0x200 is on, once the count is used up in piece 2 the character breaks free: to piece 5 when
   the count's top bit (0x80) is on, else to piece 3 with more than 1 health. In pieces 4 and 6, once the animation
   passes its two end marks, the character cannot be hit for 1 second (30 frames at 30 a second) and moves normally
   again. Piece 7 takes its last health (health 0).
   Out: 1 when it ended the hold, else 0.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 service_struggle_table_006E7898(DrawObjFull *o) {
    u8 flags;

    switch (o->act[2]) {
    case 0:
        o->struggle = D_006E7898[o->character];
        if (o->hp == 1) {
            o->flags |= 0x200;
        } else {
            o->flags &= ~0x200;
        }
        break;
    case 2:
        if (!(o->flags & 0x200)) {
            if (Player_ReduceMashCount(o) <= 0) {
                if ((s8)o->struggle & 0x80) {
                    o->act[2] = 5;
                    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                } else if (o->hp > 1) {
                    o->act[2] = 3;
                    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                }
            }
        }
        break;
    case 4:
    case 6:
        flags = o->motionPassed;
        if ((flags & 0x80) && (flags & 0x40)) {
            /* One second in which it cannot be hit: 30 frames at 30 a second, 60 at 60 a second. */
            o->noHitTimer = gOptionsHalfRate[0] ? 30 : 60;
            o->motionPassed |= 0x20;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            Char_RunAction(o);
            return 1;
        }
        break;
    case 7:
        o->hp = 0; /* no health left */
        break;
    }
    return 0;
}

/* The empty control check of action 5, step 21 (Player_StepStruggle): does nothing and answers 0.

   Games: File 1 only.
   Versions: Japanese. */
s32 func_00564DC0(void) {
    return 0;
}

/* Action 5, step 16's control check (the bite pattern's hold; Player_StepStruggle): runs once a frame while the
   character is held in step 16. Piece 0 loads the button-mash count for the character from D_006E78C0, and flag 0x200
   notes whether it had only 1 health left; pieces 2 to 6 each lower the count. Once the count is used up in piece 5 or
   6, a character with more than 1 health goes on to piece 10. In piece 10, a character that started the hold with 1
   health and still has 1 loses it (health 0). In piece 11, once the animation passes its two end marks, the character
   cannot be hit for 1 second (30 frames at 30 a second) and moves normally again.
   Out: 1 when it ended the hold, else 0.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 service_struggle_table_006E78C0(DrawObjFull *o) {
    u8 flags;

    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000;
        o->struggle = D_006E78C0[o->character];
        if (o->hp == 1) {
            o->flags |= 0x200;
        } else {
            o->flags &= ~0x200;
        }
        break;
    case 2:
        Player_ReduceMashCount(o);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        if (Player_ReduceMashCount(o) <= 0) {
            /* Written this way so it rebuilds the original exactly; the game plays the same. match: a two-case
               switch gives the original's beq / beq / b exit layout */
            switch (o->act[2]) {
            case 5:
            case 6:
                if (o->hp > 1) {
                    o->act[2] = 10;
                    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                }
                break;
            }
        }
        break;
    case 10:
        if (o->hp == 1) {
            if (o->flags & 0x200) {
                o->hp = 0; /* no health left */
            }
        }
        break;
    case 11:
        flags = o->motionPassed;
        if ((flags & 0x80) && (flags & 0x40)) {
            /* One second in which it cannot be hit: 30 frames at 30 a second, 60 at 60 a second. */
            o->noHitTimer = gOptionsHalfRate[0] ? 30 : 60;
            o->motionPassed |= 0x20;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}

/* Action 5, step 8's control check (the dog's hold; Player_StepStruggle in File 1, Struggle_RunStepF2 in File 2): runs
   once a frame while a dog holds the character. Piece 0 loads the button-mash count for the character from D_006E78D0,
   and flag 0x200 notes whether it had only 1 health left; pieces 2 to 4 each lower the count. Unless flag 0x200 is on,
   once the count is used up in piece 4 the character breaks free: to piece 7 when the count's top bit (0x80) is on,
   else to piece 5 with more than 1 health. In piece 6, once the animation passes its two end marks, the character
   cannot be hit for 1 second (30 frames at 30 a second) and moves normally again.
   Out: 1 when it ended the hold, else 0.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 service_struggle_table_006E78D0(DrawObjFull *o) {
    u8 flags;

    switch (o->act[2]) {
    case 0:
        o->struggle = D_006E78D0[o->character];
        if (o->hp == 1) {
            o->flags |= 0x200;
        } else {
            o->flags &= ~0x200;
        }
        break;
    case 2:
    case 3:
        Player_ReduceMashCount(o);
        break;
    case 4:
        if (!(o->flags & 0x200)) {
            if (Player_ReduceMashCount(o) <= 0) {
                if ((s8)o->struggle & 0x80) {
                    o->act[2] = 7;
                    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                } else if (o->hp > 1) {
                    o->act[2] = 5;
                    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                }
            }
        }
        break;
    case 6:
        flags = o->motionPassed;
        if ((flags & 0x80) && (flags & 0x40)) {
            /* One second in which it cannot be hit: 30 frames at 30 a second, 60 at 60 a second. */
            o->noHitTimer = gOptionsHalfRate[0] ? 30 : 60;
            o->motionPassed |= 0x20;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}

/* Action 5, step 12's control check (Player_StepStruggle): runs once a frame while the character is held in step 12.
   Piece 0 loads the button-mash count for the character from D_006E78E0. Once the count is used up in piece 2, the
   character goes on to piece 10, whatever its health. In piece 11, once the animation passes its two end marks, the
   character cannot be hit for 1 second (30 frames at 30 a second) and moves normally again.
   Out: 1 when it ended the hold, else 0.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 service_struggle_table_006E78E0(DrawObjFull *o) {
    u8 flags;

    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000;
        o->struggle = D_006E78E0[o->character];
        break;
    case 2:
        if (Player_ReduceMashCount(o) <= 0) {
            o->act[2] = 10;
            Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
        }
        break;
    case 11:
        flags = o->motionPassed;
        if ((flags & 0x80) && (flags & 0x40)) {
            /* One second in which it cannot be hit: 30 frames at 30 a second, 60 at 60 a second. */
            o->noHitTimer = gOptionsHalfRate[0] ? 30 : 60;
            o->motionPassed |= 0x20;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}
