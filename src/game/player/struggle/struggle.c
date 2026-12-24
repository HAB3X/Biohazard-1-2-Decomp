/* BOTH GAMES | game > player > struggle > struggle.c */
/* Breaking free of a grab (button mashing). */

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

#define ENTER_ACTION_ONE(o, kind) \
    (o)->act[0] = 1; \
    (o)->act[1] = (kind); \
    (o)->act[2] = 0; \
    (o)->act[3] = 0
void remap_item_content(DrawObjFull *o, s32 a, s32 b);

/* Runs a character's action 5 by its step, unless a motion change is pending.
   File 1 only. */
s32 Player_StepStruggle(DrawObjFull *o) {
    s32 r;

    if ((r = Char_TakeMotionChange(o)) != 0) {
        o->flags |= 4;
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

/* In sub-step 0, turns the special item in hand into what it becomes; returns 0.
   Both games. */
s32 Char_TransformHeldItem(DrawObjFull *o) {
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: a one-case switch gives
       the original's beq-over-jump layout; an if gives a short branch. */
    switch (o->act[2]) {
    case 0:
        remap_item_content(o, 0, o->handItem);
        break;
    }
    return 0;
}

/* Action 5 control: step 0 loads the button-mash count (0xCDD) from D_006E7840 and marks whether only 1 health was
   left; steps 2 to 4 lower it. Unless marked, once it is used up in step 4, step 5 follows. In step 7 a held button
   past the motion's cancel frame ends the action. Returns 1 on either change.
   File 1 only. */
s32 service_struggle_table_006E7840(DrawObjFull *o) {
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

/* The same with the counts in D_006E7868, ending from step 8.
   File 1 only. */
s32 service_struggle_table_006E7868(DrawObjFull *o) {
    u8 flags;

    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000;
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

/* The same with the counts in D_006E7870, ending from step 7.
   File 1 only. */
s32 service_struggle_table_006E7870(DrawObjFull *o) {
    u8 flags;

    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000;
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

/* Action 5 control: step 0 loads the button-mash count (0xCDD) from D_006E7878 and marks (0xBA4 & 0x200) whether
   only 1 health was left; returns 0.
   File 1 only. */
s32 init_action_five_metric_71b9c8(DrawObjFull *o) {
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: a one-case switch gives
       the original's beq-over-jump layout; an if gives a short branch. */
    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000;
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

/* The same with the counts in D_006E7880.
   File 1 only. */
s32 init_action_five_metric_71b9d0(DrawObjFull *o) {
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: a one-case switch gives
       the original's beq-over-jump layout; an if gives a short branch. */
    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000;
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

/* The same with the counts in D_006E78A0, without a step that ends the action here.
   File 1 only. */
s32 service_struggle_table_006E78A0(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000;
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

/* The same with the counts in D_006E78A8.
   File 1 only. */
s32 init_action_five_metric_71b9f8(DrawObjFull *o) {
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: a one-case switch gives
       the original's beq-over-jump layout; an if gives a short branch. */
    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000;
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

/* The same with the counts in D_006E78B0.
   File 1 only. */
s32 service_struggle_table_006E78B0(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000;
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

/* The same with the counts in D_006E78B8.
   File 1 only. */
s32 service_struggle_table_006E78B8(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000;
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

/* The same with the counts in D_006E78C8, ending from step 6.
   File 1 only. */
s32 service_struggle_table_006E78C8(DrawObjFull *o) {
    u8 flags;

    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000;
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

/* The same with the counts in D_006E78D8.
   File 1 only. */
s32 service_struggle_table_006E78D8(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000;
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
