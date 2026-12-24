/* FILE 2 ONLY | online > lobby > rooms and floors > room_entry_f2.c */
/* NETWK.BIN, File 2: making and entering an online room: the room screen's steps, its answers and its widgets. */
#include "common.h"
#include "netwk_f2.h"
#include "netwk_widget.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_browser.h"
#include "capcom/lbnet_proto.h"
#include "netwk_f2_screens.h"
#include "online_lobby_decls.h"
#include "online_lobby_menus_decls.h"
#include "online_lobby_rooms_and_floors_decls.h"
#include "room_entry_f2_decls.h"

/* Closes the user search and restarts the page it was opened from: from its first step (how 0) or at its step 6
   (how 1). No call passes how 2, which sets unkE 3 and clears the row cursor (unk8FF).
   File 2 only. */
void UserSearch_Close(NetF2Work *work, s32 how) {
    work->unk1 = 0;
    if (how != 2) {
        if (how != 1) {
            work->step = 0;
            work->step2 = 0;
            work->step3 = 0;
            work->step4 = 0;
            return;
        }
        work->step = 0;
        work->step2 = 6;
        work->step3 = 0;
        work->step4 = 0;
        return;
    }
    work->step = 3;
    work->step2 = 0;
    work->step3 = 0;
    work->step4 = 0;
    work->menuCursor = 0;
    work->unk900 = work->unk44C;
    work->unk901 = 0;
}

/* Goes back into the room screen at its third step, or at its fourth when how is 0.
   File 2 only. */
void RoomEntry_Restart(NetF2Work *work, s32 how) {
    if (how == 0) {
        work->unk1 = 0;
        work->step = 3;
        work->step2 = 3;
        work->step3 = 0;
        work->step4 = 0;
    } else {
        work->unk1 = 0;
        work->step = 3;
        work->step2 = 2;
        work->step3 = 0;
        work->step4 = 0;
        work->unk443 = 1;
        work->unk4AF = 1;
    }
    NetFront_ResetBackground(work);
    work->unk45D = 2;
    work->unk13F7 = 0;
}


/* Runs the step of the wait in a room: reading the members, the start choice, going back to the plaza, leaving.
   File 2 only. */
void Room_RunWaiting(NetF2Work *w, s32 busy) {
    switch (w->step2) {
    case 0:
        Room_StepReadMembers(w, busy);
        break;
    case 1:
        if (busy == 0) {
            Room_StepStartChoice(w);
        }
        break;
    case 2:
        Room_StepReturnToPlaza(w);
        break;
    case 3:
        Room_StepLeave(w);
        break;
    }
}

/* Does nothing: an empty function the game keeps.
   File 2 only. */
void func_005D2B80(void) {
}

/* Does nothing: an empty function the game keeps.
   File 2 only. */
void func_005D2B90(void) {
}

/* Takes the server's answer to a room request: moves on and records whether it worked.
   File 2 only. */
void Room_TakeEnterLevelsAnswer(NetResult res) {
    NetF2Work *w = (NetF2Work *)gNetFront;

    if (gNetFront[0] != 6 && w->request == 0x23) {
        w->request = 0;
        w->step3++;
        if (res.val == 0) {
            w->unk98F = 1;
        } else {
            w->unk98F = 2;
        }
    }
}

/* Makes the room screen's widgets for owner: one, then two numbered ones.
   File 2 only. */
void Room_UiBuildTasks(void *owner) {
    NetWidget *w;
    s32 i;

    w = allocate_first_free_overlay_callback();
    if (w != 0) {
        w->inUse = 1;
        w->drawn = 1;
        w->task = RoomSlots_DrawMember;
        w->pic = 0x121;
        w->unk10 = owner;
        w->unk34 = -0x1F;
        for (i = 0; i < 2; i++) {
            w = allocate_first_free_overlay_callback();
            w->inUse = 1;
            w->drawn = 1;
            w->channel = i;
            w->index = 0;
            w->pic = i + 0xD9;
            w->task = RoomSlots_DrawBlinkMark;
            w->unk10 = owner;
            w->unk34 = -0x1F;
        }
    }
}
