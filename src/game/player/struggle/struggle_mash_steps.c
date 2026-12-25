/* BOTH GAMES | game > player > struggle > struggle_mash_steps.c */
/* Breaking free of a grab (button mashing). */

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

/* Returns 0.
   File 1 only. */
s32 actor_action_three_step20_zero_stub(void) {
    return 0;
}

/* Action 5 control: step 0 loads the button-mash count at 0xCDD for the character, steps 2 and 3 lower it. Once it
   is used up in step 3 with more than 1 health left, step 10 follows and the others are told.
   Both games. */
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
            /* match: a one-case switch gives the original's beq / b exit layout for this test */
            switch (o->act[2]) {
            case 3:
                if (o->hp > 1) {
                    o->act[2] = 10;
                    Char_SendUpdate(o, 1);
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

/* Action 5 control: step 0 loads the button-mash count at 0xCDD and marks (0xBA4 & 0x200) whether only 1 health was
   left; steps 2 to 4 lower it. Unless marked, once it is used up in step 4, step 10 follows when its bit 0x80 is
   set, else step 5 with more than 1 health left. In steps 6 and 10 a held button past the motion's cancel frame ends
   the action.
   Both games. */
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
                    Char_SendUpdate(o, 1);
                    return 1;
                }
                if (o->hp > 1) {
                    o->act[2] = 5;
                    Char_SendUpdate(o, 1);
                    return 1;
                }
            }
        }
        break;
    case 6:
    case 10:
        flags = o->motionPassed;
        if ((flags & 0x80) && (flags & 0x40)) {
            o->noHitTimer = gOptionsHalfRate[0] ? 0x1E : 0x3C;
            o->motionPassed |= 0x20;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}

/* The same with steps 3 and 4, going on to step 7 or 5, and the action ending from steps 6 and 8. Step 9 takes the
   last health.
   File 1 only. */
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
                    Char_SendUpdate(o, 1);
                } else if (o->hp > 1) {
                    o->act[2] = 5;
                    Char_SendUpdate(o, 1);
                }
            }
        }
        break;
    case 6:
    case 8:
        flags = o->motionPassed;
        if ((flags & 0x80) && (flags & 0x40)) {
            o->noHitTimer = gOptionsHalfRate[0] ? 0x1E : 0x3C;
            o->motionPassed |= 0x20;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_RunAction(o);
            return 1;
        }
        break;
    case 9:
        o->hp = 0;
        break;
    }
    return 0;
}

/* The same with steps 2 and 3, going on to step 6 or 4, and the action ending from steps 5 and 7. Step 8 takes the
   last health.
   File 1 only. */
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
                    Char_SendUpdate(o, 1);
                } else if (o->hp > 1) {
                    o->act[2] = 4;
                    Char_SendUpdate(o, 1);
                }
            }
        }
        break;
    case 5:
    case 7:
        flags = o->motionPassed;
        if ((flags & 0x80) && (flags & 0x40)) {
            o->noHitTimer = gOptionsHalfRate[0] ? 0x1E : 0x3C;
            o->motionPassed |= 0x20;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_RunAction(o);
            return 1;
        }
        break;
    case 8:
        o->hp = 0;
        break;
    }
    return 0;
}

/* The same with step 2, going on to step 5 or 3, and the action ending from steps 4 and 6. Step 7 takes the last
   health.
   File 1 only. */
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
                    Char_SendUpdate(o, 1);
                } else if (o->hp > 1) {
                    o->act[2] = 3;
                    Char_SendUpdate(o, 1);
                }
            }
        }
        break;
    case 4:
    case 6:
        flags = o->motionPassed;
        if ((flags & 0x80) && (flags & 0x40)) {
            o->noHitTimer = gOptionsHalfRate[0] ? 0x1E : 0x3C;
            o->motionPassed |= 0x20;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_RunAction(o);
            return 1;
        }
        break;
    case 7:
        o->hp = 0;
        break;
    }
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_00564DC0(void) {
    return 0;
}

/* The same with steps 2 to 6; used up in step 5 or 6 with more than 1 health left, step 10 follows, which takes the
   last health of a character marked at the start. The action ends from step 11.
   File 1 only. */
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
            /* match: a two-case switch gives the original's beq / beq / b exit layout */
            switch (o->act[2]) {
            case 5:
            case 6:
                if (o->hp > 1) {
                    o->act[2] = 10;
                    Char_SendUpdate(o, 1);
                }
                break;
            }
        }
        break;
    case 10:
        if (o->hp == 1) {
            if (o->flags & 0x200) {
                o->hp = 0;
            }
        }
        break;
    case 11:
        flags = o->motionPassed;
        if ((flags & 0x80) && (flags & 0x40)) {
            o->noHitTimer = gOptionsHalfRate[0] ? 0x1E : 0x3C;
            o->motionPassed |= 0x20;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}

/* The same with steps 2 to 4, going on to step 7 or 5, and the action ending from step 6.
   Both games. */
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
                    Char_SendUpdate(o, 1);
                } else if (o->hp > 1) {
                    o->act[2] = 5;
                    Char_SendUpdate(o, 1);
                }
            }
        }
        break;
    case 6:
        flags = o->motionPassed;
        if ((flags & 0x80) && (flags & 0x40)) {
            o->noHitTimer = gOptionsHalfRate[0] ? 0x1E : 0x3C;
            o->motionPassed |= 0x20;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}

/* The same with only step 2: once the button-mash count at 0xCDD is used up, step 10 follows whatever the health.
   The action ends from step 11.
   File 1 only. */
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
            Char_SendUpdate(o, 1);
        }
        break;
    case 11:
        flags = o->motionPassed;
        if ((flags & 0x80) && (flags & 0x40)) {
            o->noHitTimer = gOptionsHalfRate[0] ? 0x1E : 0x3C;
            o->motionPassed |= 0x20;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}

/* Breaking free while held from the front or from behind (steps 1 and 2 of action 5): counts the mashing down and goes
   on to getting free, or to dying when the count row has bit 0x80. Steps 30 to 38 are the same for one who is held on
   the floor. Returns 1 when the action has ended.
   Both games. */
s32 service_action_five_secondary_one_two_metric_and_extended_recovery_states(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->struggle = ((s8 (*)[8])D_006E7840)[(u8)(o->act[1] == 1 ? 1 : 2)][o->character];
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
        if (o->hitFlags & 1) {
            o->act[2] = 10;
            Char_SendUpdate(o, 1);
            break;
        }
    case 4:
    case 5:
    case 6:
        if (Player_ReduceMashCount(o) <= 0) {
            switch (o->act[1]) {
            case 1:
                if ((s8)o->struggle & 0x80) {
                    o->act[2] = 20;
                    Char_SendUpdate(o, 1);
                    break;
                }
                switch (o->act[2]) {
                case 5:
                case 6:
                    if (o->hp > 1) {
                        o->act[2] = 10;
                        Char_SendUpdate(o, 1);
                    }
                    break;
                }
                break;
            case 2:
                if (o->act[2] == 5) {
                    o->act[2] = 10;
                    Char_SendUpdate(o, 1);
                }
                break;
            }
        }
        break;
    case 30:
        o->struggle = ((s8 (*)[8])D_006E7840)[(u8)(o->act[1] == 1 ? 1 : 2)][o->character];
        break;
    case 31:
    case 32:
        Player_ReduceMashCount(o);
        break;
    case 33:
    case 34:
        if (!(o->flags & 0x200)) {
            if (Player_ReduceMashCount(o) <= 0 && o->act[2] >= 0x20) {
                if ((s8)o->struggle & 0x80) {
                    o->act[2] = 0x25;
                    Char_SendUpdate(o, 1);
                } else if (o->hp > 0) {
                    o->act[2] = 0x23;
                    Char_SendUpdate(o, 1);
                }
            }
        }
        break;
    case 0x34:
        o->hp = 0;
        break;
    case 11:
    case 21:
    case 36:
    case 38:
        if ((o->motionPassed & 0x80) && (o->motionPassed & 0x40)) {
            o->noHitTimer = gOptionsHalfRate[0] ? 0x1E : 0x3C;
            o->motionPassed |= 0x20;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}
