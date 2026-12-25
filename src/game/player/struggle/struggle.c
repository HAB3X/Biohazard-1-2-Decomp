/* BOTH GAMES | game > player > struggle > struggle.c */
/* Breaking free of a grab by mashing buttons, File 1's side: Player_StepStruggle runs the control check of each held
   step (action 5), and each check loads, lowers and tests the character's mash count. The held steps themselves are
   in the held_by_ files. One function (Char_TransformHeldItem) is used by both games.
   Frames: 30 a second.
   Words used here: the count (the character's struggle byte) is how many button presses are still needed to break
   free; each hold's table gives one count for each of the eight characters. A count from a table may carry the mark
   0x80 (added to the number): such a count sends the break-free to another piece. Mark 0x200 in a character's flags
   notes that it had only 1 health left when the hold began: such a character cannot break free. The animation's two
   end marks are motionPassed 0x80 and 0x40 (both set once it has passed the frame where it may be cut short). Which
   enemy holds in each step: step 0 the Licker, 1 the zombie, 3 Neptune, 8 the dog, 11 the Leechman, 16 the bite
   pattern, 19 and 20 the Gamma Hunter; the others are grabs whose enemy is not worked out yet.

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
#include "savedtarget.h"
#include "options.h"
#include "job.h"
#include "camera.h"
#include "zone.h"
#include "batch_gameplay_step.h"
#include "enemy_update.h"
#include "actor_step.h"
#include "player_movement.h"
#include "game_player_decls.h"
#include "struggle_decls.h"

s32 actor_action_three_default_zero_stub(DrawObjFull *o);
s32 service_struggle_table_006E7840(DrawObjFull *o);
s32 service_struggle_table_006E7870(DrawObjFull *o);
s32 service_struggle_table_006E78C8(DrawObjFull *o);
s32 service_struggle_table_006E7868(DrawObjFull *o);
s32 init_action_five_metric_71b9c8(DrawObjFull *o);
s32 init_action_five_metric_71b9d0(DrawObjFull *o);
s32 service_struggle_table_006E78A0(DrawObjFull *o);
s32 service_struggle_table_006E78D8(DrawObjFull *o);
s32 init_action_five_metric_71b9f8(DrawObjFull *o);
s32 service_struggle_table_006E78B0(DrawObjFull *o);
s32 service_struggle_table_006E78B8(DrawObjFull *o);
s32 func_00564DC0(DrawObjFull *o);

/* ENTER_ACTION_ONE: puts the character back in action 1 (moving about normally) at step `kind`. */
#define ENTER_ACTION_ONE(o, kind) \
    (o)->act[0] = 1; \
    (o)->act[1] = (kind); \
    (o)->act[2] = 0; \
    (o)->act[3] = 0
void remap_item_content(DrawObjFull *o, s32 a, s32 b);

/* File 1's control check for action 5 (being held), from File 1's table of control checks (game_ptr_tables_f1.c):
   runs once a frame while the character is held. A pending change of animation ends it at once (mark 4 in its flags).
   Otherwise it switches the camera's override kind for this machine's player (Camera_ToggleOverride: kind 1 to 0,
   any other to 3), sets mark 0x800000 in the character's flags on the step's first frame (choose_actor_gauge_flag:
   always, or for an offline computer partner by its character's chance, in percent), and runs the check of the held
   step: each step has its own (step 1 the zombie's, 3
   Neptune's, 8 the dog's, 11 the Leechman's, 16 the bite pattern's, 19 and 20 the Gamma Hunter's; which enemy holds in
   the others is not worked out here). The checks are named by the addresses of their tables of counts
   (service_struggle_table_006E7840 is the check whose counts are at D_006E7840).
   What the player sees: the character struggles in the enemy's hold while the player mashes buttons to break free.
   Out: 1 when the check changed the step (the character broke free or was let go), else 0.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 Player_StepStruggle(DrawObjFull *o) {
    s32 r;

    if ((r = Char_TakeMotionChange(o)) != 0) {
        o->flags |= 4; /* mark 4 in its flags: the animation change waits for the step to take it */
        return r;
    }
    if (is_locally_controlled_actor(o) == 1) {
        Camera_ToggleOverride();
    }
    if (o->act[2] == 0) {
        choose_actor_gauge_flag(o);
    }
    switch (o->act[1]) {
    case 0:
        return service_struggle_table_006E7840(o);
    case 1:
        return Struggle_StepGrab1And2(o);
    case 2:
        return Struggle_StepGrab1And2(o);
    case 3:
        return service_struggle_table_006E7888(o);
    case 4:
        return service_struggle_table_006E7870(o);
    case 5:
        return service_struggle_table_006E78C8(o);
    case 6:
        return service_struggle_table_006E7868(o);
    case 7:
        return service_struggle_table_006E7860(o);
    case 8:
        return service_struggle_table_006E78D0(o);
    case 9:
        return service_struggle_table_006E7890(o);
    case 10:
        return service_struggle_table_006E7898(o);
    case 11:
        return service_struggle_table_006E7858(o);
    case 12:
        return service_struggle_table_006E78E0(o);
    case 13:
        return init_action_five_metric_71b9c8(o);
    case 14:
        return init_action_five_metric_71b9d0(o);
    case 15:
        return service_struggle_table_006E78A0(o);
    case 16:
        return service_struggle_table_006E78C0(o);
    case 17:
        return service_struggle_table_006E78D8(o);
    case 18:
        return init_action_five_metric_71b9f8(o);
    case 19:
        return service_struggle_table_006E78B0(o);
    case 20:
        return service_struggle_table_006E78B8(o);
    case 21:
        return func_00564DC0(o);
    default:
        return actor_action_three_default_zero_stub(o);
    }
}

/* The control check of action 3, step 0x46 (thrown forwards): on the first frame of the step, turns the special item
   in hand into what it becomes (remap_item_content: the item's contents change to another item's). Out: 0. Both games
   use it. Which items change is not worked out here; remap_item_content decides.
   What the player sees: the item the character holds changes as it is thrown forwards.
   When the game runs it: once a frame while the character is in action 3, step 0x46 (Char_RunAction3Step).
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
s32 Char_TransformHeldItem(DrawObjFull *o) {
    /* match: (kept this way to rebuild the original exactly) a choice with one case, as the original's code has; a
       plain "if" builds different code. */
    switch (o->act[2]) {
    case 0:
        remap_item_content(o, 0, o->handItem);
        break;
    }
    return 0;
}

/* Action 5, step 0's control check (Player_StepStruggle): the held step's piece 0 loads the button-mash count
   (struggle) for the character from D_006E7840, and mark 0x200 notes whether it had only 1 health left; pieces 2 and 3
   each lower the count as the player mashes (Player_ReduceMashCount); in piece 4, once the count is used up, a
   character with more than 1 health breaks free (piece 5, told to the other players' machines). In piece 7, once the
   animation passes its two end marks (motionPassed 0x80 and 0x40), the character cannot be hit for 1 second (30 frames
   at 30 a second) and is back to moving normally (action 1, step 0) at once.
   What the player sees: the character struggles in the enemy's hold while the player mashes buttons to break free.
   Name: worked out from what it does (first given by a fan's label list; the number is the address of its table of
   counts, D_006E7840).

   Games: File 1 only.
   Versions: Japanese. */
s32 service_struggle_table_006E7840(DrawObjFull *o) {
    u8 flags;

    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000; /* mark 0x800000 off (choose_actor_gauge_flag set it) */
        /* the presses needed to break free: this hold's count for this character */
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

/* Action 5, step 6's control check (Player_StepStruggle): the held step's piece 0 loads the button-mash count
   (struggle) for the character from D_006E7868, and mark 0x200 notes whether it had only 1 health left; pieces 2 and 3
   each lower the count as the player mashes (Player_ReduceMashCount); in piece 4, once the count is used up, a
   character with more than 1 health breaks free (piece 5, told to the other players' machines). In piece 8, once the
   animation passes its two end marks (motionPassed 0x80 and 0x40), the character cannot be hit for 1 second (30 frames
   at 30 a second) and is back to moving normally (action 1, step 0) at once.
   What the player sees: the character struggles in the enemy's hold while the player mashes buttons to break free.
   Name: worked out from what it does (first given by a fan's label list; the number is the address of its table of
   counts, D_006E7868).

   Games: File 1 only.
   Versions: Japanese. */
s32 service_struggle_table_006E7868(DrawObjFull *o) {
    u8 flags;

    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000; /* mark 0x800000 off (choose_actor_gauge_flag set it) */
        /* the presses needed to break free: this hold's count for this character */
        o->struggle = D_006E7868[o->character];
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

/* Action 5, step 4's control check (Player_StepStruggle): the held step's piece 0 loads the button-mash count
   (struggle) for the character from D_006E7870, and mark 0x200 notes whether it had only 1 health left; pieces 2 and 3
   each lower the count as the player mashes (Player_ReduceMashCount); in piece 4, once the count is used up, a
   character with more than 1 health breaks free (piece 5, told to the other players' machines). In piece 7, once the
   animation passes its two end marks (motionPassed 0x80 and 0x40), the character cannot be hit for 1 second (30 frames
   at 30 a second) and is back to moving normally (action 1, step 0) at once.
   What the player sees: the character struggles in the enemy's hold while the player mashes buttons to break free.
   Name: worked out from what it does (first given by a fan's label list; the number is the address of its table of
   counts, D_006E7870).

   Games: File 1 only.
   Versions: Japanese. */
s32 service_struggle_table_006E7870(DrawObjFull *o) {
    u8 flags;

    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000; /* mark 0x800000 off (choose_actor_gauge_flag set it) */
        /* the presses needed to break free: this hold's count for this character */
        o->struggle = D_006E7870[o->character];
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

/* Action 5, step 13's control check (Player_StepStruggle): only sets the hold up. On the held step's first frame it
   loads the button-mash count (struggle) for the character from D_006E7878, and mark 0x200 notes whether it had only 1
   health left. Mashing does not free the character here; the held step itself decides. Out: 0.
   What the player sees: the character struggles in the enemy's hold while the player mashes buttons to break free.
   Name: worked out from what it does (first given by a fan's label list; the number is part of its table's address;
   "metric" is the count it loads).

   Games: File 1 only.
   Versions: Japanese. */
s32 init_action_five_metric_71b9c8(DrawObjFull *o) {
    /* match: (kept this way to rebuild the original exactly) a choice with one case, as the original's code has; a
       plain "if" builds different code. */
    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000; /* mark 0x800000 off (choose_actor_gauge_flag set it) */
        /* the presses needed to break free: this hold's count for this character */
        o->struggle = D_006E7878[o->character];
        if (o->hp == 1) {
            o->flags |= 0x200;
        } else {
            o->flags &= ~0x200;
        }
        break;
    }
    return 0;
}

/* Action 5, step 14's control check (Player_StepStruggle): only sets the hold up. On the held step's first frame it
   loads the button-mash count (struggle) for the character from D_006E7880, and mark 0x200 notes whether it had only 1
   health left. Mashing does not free the character here; the held step itself decides. Out: 0.
   What the player sees: the character struggles in the enemy's hold while the player mashes buttons to break free.
   Name: worked out from what it does (first given by a fan's label list; the number is part of its table's address;
   "metric" is the count it loads).

   Games: File 1 only.
   Versions: Japanese. */
s32 init_action_five_metric_71b9d0(DrawObjFull *o) {
    /* match: (kept this way to rebuild the original exactly) a choice with one case, as the original's code has; a
       plain "if" builds different code. */
    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000; /* mark 0x800000 off (choose_actor_gauge_flag set it) */
        /* the presses needed to break free: this hold's count for this character */
        o->struggle = D_006E7880[o->character];
        if (o->hp == 1) {
            o->flags |= 0x200;
        } else {
            o->flags &= ~0x200;
        }
        break;
    }
    return 0;
}

/* Action 5, step 15's control check (Player_StepStruggle): the held step's piece 0 loads the button-mash count
   (struggle) for the character from D_006E78A0, and mark 0x200 notes whether it had only 1 health left; pieces 2 and 3
   each lower the count as the player mashes (Player_ReduceMashCount); in piece 4, once the count is used up, a
   character with more than 1 health breaks free (piece 5, told to the other players' machines).
   What the player sees: the character struggles in the enemy's hold while the player mashes buttons to break free.
   Name: worked out from what it does (first given by a fan's label list; the number is the address of its table of
   counts, D_006E78A0).

   Games: File 1 only.
   Versions: Japanese. */
s32 service_struggle_table_006E78A0(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000; /* mark 0x800000 off (choose_actor_gauge_flag set it) */
        /* the presses needed to break free: this hold's count for this character */
        o->struggle = D_006E78A0[o->character];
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

/* Action 5, step 18's control check (Player_StepStruggle): only sets the hold up. On the held step's first frame it
   loads the button-mash count (struggle) for the character from D_006E78A8, and mark 0x200 notes whether it had only 1
   health left. Mashing does not free the character here; the held step itself decides. Out: 0.
   What the player sees: the character struggles in the enemy's hold while the player mashes buttons to break free.
   Name: worked out from what it does (first given by a fan's label list; the number is part of its table's address;
   "metric" is the count it loads).

   Games: File 1 only.
   Versions: Japanese. */
s32 init_action_five_metric_71b9f8(DrawObjFull *o) {
    /* match: (kept this way to rebuild the original exactly) a choice with one case, as the original's code has; a
       plain "if" builds different code. */
    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000; /* mark 0x800000 off (choose_actor_gauge_flag set it) */
        /* the presses needed to break free: this hold's count for this character */
        o->struggle = D_006E78A8[o->character];
        if (o->hp == 1) {
            o->flags |= 0x200;
        } else {
            o->flags &= ~0x200;
        }
        break;
    }
    return 0;
}

/* Action 5, step 19's control check (the Gamma Hunter from the front, held_by_gamma_hunter.c) (Player_StepStruggle):
   the held step's piece 0 loads the button-mash count (struggle) for the character from D_006E78B0, and mark 0x200
   notes whether it had only 1 health left; pieces 2 and 3 each lower the count as the player mashes
   (Player_ReduceMashCount); in piece 4, once the count is used up, a character with more than 1 health breaks free
   (piece 5, told to the other players' machines).
   What the player sees: the character struggles in the enemy's hold while the player mashes buttons to break free.
   Name: worked out from what it does (first given by a fan's label list; the number is the address of its table of
   counts, D_006E78B0).

   Games: File 1 only.
   Versions: Japanese. */
s32 service_struggle_table_006E78B0(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000; /* mark 0x800000 off (choose_actor_gauge_flag set it) */
        /* the presses needed to break free: this hold's count for this character */
        o->struggle = D_006E78B0[o->character];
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

/* Action 5, step 20's control check (the Gamma Hunter after its leap) (Player_StepStruggle): the held step's piece 0
   loads the button-mash count (struggle) for the character from D_006E78B8, and mark 0x200 notes whether it had only 1
   health left; pieces 2 and 3 each lower the count as the player mashes (Player_ReduceMashCount); in piece 4, once the
   count is used up, a character with more than 1 health breaks free (piece 5, told to the other players' machines).
   What the player sees: the character struggles in the enemy's hold while the player mashes buttons to break free.
   Name: worked out from what it does (first given by a fan's label list; the number is the address of its table of
   counts, D_006E78B8).

   Games: File 1 only.
   Versions: Japanese. */
s32 service_struggle_table_006E78B8(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000; /* mark 0x800000 off (choose_actor_gauge_flag set it) */
        /* the presses needed to break free: this hold's count for this character */
        o->struggle = D_006E78B8[o->character];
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

/* Action 5, step 5's control check (Player_StepStruggle): the held step's piece 0 loads the button-mash count
   (struggle) for the character from D_006E78C8, and mark 0x200 notes whether it had only 1 health left; pieces 2 and 3
   each lower the count as the player mashes (Player_ReduceMashCount); in piece 4, once the count is used up, a
   character with more than 1 health breaks free (piece 5, told to the other players' machines). In piece 6, once the
   animation passes its two end marks (motionPassed 0x80 and 0x40), the character cannot be hit for 1 second (30 frames
   at 30 a second) and is back to moving normally (action 1, step 0) at once.
   What the player sees: the character struggles in the enemy's hold while the player mashes buttons to break free.
   Name: worked out from what it does (first given by a fan's label list; the number is the address of its table of
   counts, D_006E78C8).

   Games: File 1 only.
   Versions: Japanese. */
s32 service_struggle_table_006E78C8(DrawObjFull *o) {
    u8 flags;

    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000; /* mark 0x800000 off (choose_actor_gauge_flag set it) */
        /* the presses needed to break free: this hold's count for this character */
        o->struggle = D_006E78C8[o->character];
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

/* Action 5, step 17's control check (Player_StepStruggle): the held step's piece 0 loads the button-mash count
   (struggle) for the character from D_006E78D8, and mark 0x200 notes whether it had only 1 health left; pieces 2 and 3
   each lower the count as the player mashes (Player_ReduceMashCount); in piece 4, once the count is used up, a
   character with more than 1 health breaks free (piece 5, told to the other players' machines).
   What the player sees: the character struggles in the enemy's hold while the player mashes buttons to break free.
   Name: worked out from what it does (first given by a fan's label list; the number is the address of its table of
   counts, D_006E78D8).

   Games: File 1 only.
   Versions: Japanese. */
s32 service_struggle_table_006E78D8(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000; /* mark 0x800000 off (choose_actor_gauge_flag set it) */
        /* the presses needed to break free: this hold's count for this character */
        o->struggle = D_006E78D8[o->character];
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
