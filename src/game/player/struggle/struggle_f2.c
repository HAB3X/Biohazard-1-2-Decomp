/* FILE 2 ONLY | game > player > struggle > struggle_f2.c */
/* Breaking free of a grab by mashing buttons, File 2's side: the control checks of the held steps (action 5) that
   Struggle_RunStepF2 (struggle_first_two_grabs.c) runs. Each loads the character's mash count from its own table,
   lowers it as the player presses, and moves the held step on (a "piece", o->act[2]) when the count is used up. Most
   are copies of File 1's checks in struggle.c with File 2's own tables. Frames: 30 a second.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "actor_f2.h"
#include "effect.h"
#include "job.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "model.h"
#include "batch_gameplay_step.h"
#include "enemy_update.h"
#include "game_player_struggle_decls.h"
#include "player_movement.h"
#include "game_player_struggle_f2_decls.h"

#define ENTER_ACTION_ONE(o, kind) \
    (o)->act[0] = 1; \
    (o)->act[1] = (kind); \
    (o)->act[2] = 0; \
    (o)->act[3] = 0

/* File 2's empty control check: does nothing and answers 0. Struggle_RunStepF2 runs it for held steps 3, 9, 10, 12 and
   any step it does not list, and File 2's hurt-step runner (func_00567840) for most hurt steps.
   How the games differ: File 1 has actor_action_three_default_zero_stub for the hurt steps.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00567830(void) {
    return 0;
}

/* File 2's empty control check of hurt step 0x14 (action 3; func_00567840 runs it every frame of that step): does
   nothing and answers 0.
   How the games differ: File 1's is actor_action_three_step20_zero_stub.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00568030(void) {
    return 0;
}

/* Action 5, step 0's control check (Struggle_RunStepF2): runs once a frame while the character is held in step 0. Piece
   0 loads the button-mash count (struggle) for the character from D_006E7840 (the table File 1 uses too), and flag
   0x200 notes whether it had only 1 health left; pieces 2 to 4 each lower the count as the player mashes
   (Player_ReduceMashCount). Unless flag 0x200 is on, once the count is used up in piece 4, a character with more than 1
   health breaks free (piece 5, told to the other players' machines).
   In piece 7, once the animation passes its two end marks (motionPassed 0x80 and 0x40), the character cannot be hit for
   1 second (30 frames at 30 a second) and is back to moving normally (action 1, step 0) at once.
   Out: 1 when it changed the piece or ended the hold, else 0.
   How the games differ: File 1's step 0 check is service_struggle_table_006E7840.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00568080(DrawObjFull *o) {
    u8 flags;

    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000;
        o->struggle = D_006E7840[o->character];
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
                if (o->hp > 1) {
                    o->act[2] = 5;
                    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                    return 1;
                }
            }
        }
        break;
    case 7:
        flags = o->motionPassed;
        if ((flags & 0x80) && (flags & 0x40)) {
            /* One second in which it cannot be hit: 30 frames at 30 a second, 60 at 60 a second. */
            o->noHitTimer = gOptionsHalfRate[0] ? 30 : 60;
            o->motionPassed |= 0x20;
            ENTER_ACTION_ONE(o, 0);
            Char_SaveStart(o); /* remember where it stands as this begins */
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}

/* Action 5, step 6's control check (Struggle_RunStepF2): runs once a frame while the character is held in step 6. Piece
   0 loads the button-mash count (struggle) for the character from D_00728FF8, and flag 0x200 notes whether it had only
   1 health left; pieces 2 to 4 each lower the count as the player mashes (Player_ReduceMashCount). Unless flag 0x200 is
   on, once the count is used up in piece 4, a character with more than 1 health breaks free (piece 5, told to the other
   players' machines).
   In piece 8, once the animation passes its two end marks (motionPassed 0x80 and 0x40), the character cannot be hit for
   1 second (30 frames at 30 a second) and is back to moving normally (action 1, step 0) at once.
   Out: 1 when it changed the piece or ended the hold, else 0.
   How the games differ: File 1's step 6 check is service_struggle_table_006E7868.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00568830(DrawObjFull *o) {
    u8 flags;

    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000;
        o->struggle = D_00728FF8[o->character];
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
                if (o->hp > 1) {
                    o->act[2] = 5;
                    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                    return 1;
                }
            }
        }
        break;
    case 8:
        flags = o->motionPassed;
        if ((flags & 0x80) && (flags & 0x40)) {
            /* One second in which it cannot be hit: 30 frames at 30 a second, 60 at 60 a second. */
            o->noHitTimer = gOptionsHalfRate[0] ? 30 : 60;
            o->motionPassed |= 0x20;
            ENTER_ACTION_ONE(o, 0);
            Char_SaveStart(o); /* remember where it stands as this begins */
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}

/* Action 5, step 4's control check (Struggle_RunStepF2): runs once a frame while the character is held in step 4. Piece
   0 loads the button-mash count (struggle) for the character from D_00729000, and flag 0x200 notes whether it had only
   1 health left; pieces 2 to 4 each lower the count as the player mashes (Player_ReduceMashCount). Unless flag 0x200 is
   on, once the count is used up in piece 4, a character with more than 1 health breaks free (piece 5, told to the other
   players' machines).
   In piece 7, once the animation passes its two end marks (motionPassed 0x80 and 0x40), the character cannot be hit for
   1 second (30 frames at 30 a second) and is back to moving normally (action 1, step 0) at once.
   Out: 1 when it changed the piece or ended the hold, else 0.
   How the games differ: File 1's step 4 check is service_struggle_table_006E7870.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_005689B0(DrawObjFull *o) {
    u8 flags;

    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000;
        o->struggle = D_00729000[o->character];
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
                if (o->hp > 1) {
                    o->act[2] = 5;
                    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                    return 1;
                }
            }
        }
        break;
    case 7:
        flags = o->motionPassed;
        if ((flags & 0x80) && (flags & 0x40)) {
            /* One second in which it cannot be hit: 30 frames at 30 a second, 60 at 60 a second. */
            o->noHitTimer = gOptionsHalfRate[0] ? 30 : 60;
            o->motionPassed |= 0x20;
            ENTER_ACTION_ONE(o, 0);
            Char_SaveStart(o); /* remember where it stands as this begins */
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}

/* Action 5, step 13's control check (Struggle_RunStepF2): runs once a frame while the character is held in step 13.
   Piece 0 loads the button-mash count (struggle) for the character from D_00729008, and flag 0x200 notes whether it had
   only 1 health left; pieces 3 and 4 each lower the count. Unless flag 0x200 is on, once the count is used up in piece
   4, a character with more than 1 health breaks free (piece 5, told to the other players' machines). Out: 0.
   How the games differ: File 1's step 13 check (init_action_five_metric_71b9c8) only loads the count.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00568B30(DrawObjFull *t) {
    switch (t->act[2]) {
    case 0:
        t->flags &= 0xFF7FFFFF;
        t->struggle = D_00729008[t->character];
        if (t->hp == 1) {
            t->flags |= 0x200;
        } else {
            t->flags &= ~0x200;
        }
        break;
    case 3:
        Player_ReduceMashCount(t);
        break;
    case 4:
        if (!((u32)t->flags & 0x200)) {
            if (Player_ReduceMashCount(t) <= 0) {
                if (t->hp > 1) {
                    t->act[2] = 5;
                    Char_SendUpdate(t, 1); /* (online) send its new step to the other players' machines */
                }
            }
        }
        break;
    }
    return 0;
}

/* Action 5, step 14's control check (Struggle_RunStepF2): the same as step 13's (func_00568B30), with the count from
   D_00729010. Out: 0.
   How the games differ: File 1's step 14 check (init_action_five_metric_71b9d0) only loads the count.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00568C40(DrawObjFull *t) {
    switch (t->act[2]) {
    case 0:
        t->flags &= 0xFF7FFFFF;
        t->struggle = D_00729010[t->character];
        if (t->hp == 1) {
            t->flags |= 0x200;
        } else {
            t->flags &= ~0x200;
        }
        break;
    case 3:
        Player_ReduceMashCount(t);
        break;
    case 4:
        if (!((u32)t->flags & 0x200)) {
            if (Player_ReduceMashCount(t) <= 0) {
                if (t->hp > 1) {
                    t->act[2] = 5;
                    Char_SendUpdate(t, 1); /* (online) send its new step to the other players' machines */
                }
            }
        }
        break;
    }
    return 0;
}

/* Action 5, step 15's control check (Struggle_RunStepF2): runs once a frame while the character is held in step 15.
   Piece 0 loads the button-mash count (struggle) for the character from D_00729018, and flag 0x200 notes whether it had
   only 1 health left; pieces 2 to 4 each lower the count as the player mashes (Player_ReduceMashCount). Unless flag
   0x200 is on, once the count is used up in piece 4, a character with more than 1 health breaks free (piece 5, told to
   the other players' machines).
   Out: 1 when it changed the piece, else 0.
   How the games differ: File 1's step 15 check is service_struggle_table_006E78A0.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00568D50(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000;
        o->struggle = D_00729018[o->character];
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
                if (o->hp > 1) {
                    o->act[2] = 5;
                    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                    return 1;
                }
            }
        }
        break;
    }
    return 0;
}

/* Action 5, step 18's control check (Struggle_RunStepF2): on the held step's first piece it loads the button-mash count
   for the character from D_00729020 and notes (flag 0x200) whether it had only 1 health left. Nothing lowers the count
   here. Out: 0.
   How the games differ: File 1's step 18 check is init_action_five_metric_71b9f8.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00568E70(DrawObjFull *o) {
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: a one-case switch gives
       the original's beq-over-jump layout; an if gives a short branch. */
    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000;
        o->struggle = D_00729020[o->character];
        if (o->hp == 1) {
            o->flags |= 0x200;
        } else {
            o->flags &= ~0x200;
        }
        break;
    }
    return 0;
}

/* Action 5, step 19's control check (Struggle_RunStepF2): runs once a frame while the character is held in step 19.
   Piece 0 loads the button-mash count (struggle) for the character from D_00729028, and flag 0x200 notes whether it had
   only 1 health left; pieces 2 to 4 each lower the count as the player mashes (Player_ReduceMashCount). Unless flag
   0x200 is on, once the count is used up in piece 4, a character with more than 1 health breaks free (piece 5, told to
   the other players' machines).
   Out: 1 when it changed the piece, else 0.
   How the games differ: File 1's step 19 check is service_struggle_table_006E78B0.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00568EF0(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000;
        o->struggle = D_00729028[o->character];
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
                if (o->hp > 1) {
                    o->act[2] = 5;
                    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                    return 1;
                }
            }
        }
        break;
    }
    return 0;
}

/* Action 5, step 20's control check (Struggle_RunStepF2): runs once a frame while the character is held in step 20.
   Piece 0 loads the button-mash count (struggle) for the character from D_00729030, and flag 0x200 notes whether it had
   only 1 health left; pieces 2 to 4 each lower the count as the player mashes (Player_ReduceMashCount). Unless flag
   0x200 is on, once the count is used up in piece 4, a character with more than 1 health breaks free (piece 5, told to
   the other players' machines).
   Out: 1 when it changed the piece, else 0.
   How the games differ: File 1's step 20 check is service_struggle_table_006E78B8.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00569010(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000;
        o->struggle = D_00729030[o->character];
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
                if (o->hp > 1) {
                    o->act[2] = 5;
                    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                    return 1;
                }
            }
        }
        break;
    }
    return 0;
}

/* Action 5, step 5's control check (Struggle_RunStepF2): runs once a frame while the character is held in step 5. Piece
   0 loads the button-mash count (struggle) for the character from D_00729040, and flag 0x200 notes whether it had only
   1 health left; pieces 2 to 4 each lower the count as the player mashes (Player_ReduceMashCount). Unless flag 0x200 is
   on, once the count is used up in piece 4, a character with more than 1 health breaks free (piece 5, told to the other
   players' machines).
   In piece 6, once the animation passes its two end marks (motionPassed 0x80 and 0x40), the character cannot be hit for
   1 second (30 frames at 30 a second) and is back to moving normally (action 1, step 0) at once.
   Out: 1 when it changed the piece or ended the hold, else 0.
   How the games differ: File 1's step 5 check is service_struggle_table_006E78C8.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00569130(DrawObjFull *o) {
    u8 flags;

    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000;
        o->struggle = D_00729040[o->character];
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
                if (o->hp > 1) {
                    o->act[2] = 5;
                    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                    return 1;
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
            ENTER_ACTION_ONE(o, 0);
            Char_SaveStart(o); /* remember where it stands as this begins */
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}

/* Action 5, step 22's control check (Struggle_RunStepF2): runs once a frame while the character is held in step 22.
   Piece 0 loads the button-mash count for the character from D_00729050; pieces 2 and 3 each lower it. Once it is used
   up there, a character with more than 1 health goes on to piece 10 (told to the other players' machines). Out: 0.
   How the games differ: File 1 has no step 22 check.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00569450(DrawObjFull *t) {
    switch (t->act[2]) {
    case 0:
        t->flags &= 0xFF7FFFFF;
        t->struggle = D_00729050[t->character];
        break;
    case 2:
    case 3:
        if (Player_ReduceMashCount(t) <= 0) {
            switch (t->act[2]) {
            case 2:
            case 3:
                if (t->hp > 1) {
                    t->act[2] = 0xA;
                    Char_SendUpdate(t, 1); /* (online) send its new step to the other players' machines */
                }
                break;
            }
        }
        break;
    }
    return 0;
}

/* Action 5, step 17's control check (Struggle_RunStepF2): runs once a frame while the character is held in step 17.
   Piece 0 loads the button-mash count (struggle) for the character from D_00729058, and flag 0x200 notes whether it had
   only 1 health left; pieces 2 to 4 each lower the count as the player mashes (Player_ReduceMashCount). Unless flag
   0x200 is on, once the count is used up in piece 4, a character with more than 1 health breaks free (piece 5, told to
   the other players' machines).
   Out: 1 when it changed the piece, else 0.
   How the games differ: File 1's step 17 check is service_struggle_table_006E78D8.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00569530(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000;
        o->struggle = D_00729058[o->character];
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
                if (o->hp > 1) {
                    o->act[2] = 5;
                    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                    return 1;
                }
            }
        }
        break;
    }
    return 0;
}
