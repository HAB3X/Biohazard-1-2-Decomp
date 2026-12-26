/* FILE 2 ONLY | online > lobby > friends and mail > mailbox_f2.c */
/* NETWK.BIN, File 2: the received mail screen, opened from the floor menu. It lists up to 8 received mails with a
   write mail row and a user search row below them. A picked mail can have its sender blocked, be answered, or have its
   sender added to the friend list.

   Games: File 2 only.
   Versions: Japanese. */
#include "capcom/lbnet_proto.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_browser.h"
#include "netwk_f2.h"
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_f2_screens.h"
#include "online_lobby_decls.h"
#include "lobby_rooms_and_floors_f2_decls.h"
#include "online_lobby_friends_and_mail_decls.h"
#include "mailbox_f2_decls.h"

s32 Mailbox_StepBuildList(NetF2Work *work, NetF2Dialog *d);
s32 Mailbox_StepBuildMessageMenu(NetF2Work *w, NetF2Dialog *d);
s32 Mailbox_StepWriteMail(u8 *w, NetF2Dialog *d);
s32 Mailbox_StepUserSearch(NetF2Work *work, NetF2Dialog *d);
s32 ui_alloc_render_record(void *, s32);
void Mailbox_BuildWidgets(u8 *owner, s8 kind);

/* Opens the received mail screen (screen 3 of the floor's second screens) at its first step. Runs when the player picks
   mail from the floor menu, the room list menu or a member's pop-up menu.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Mailbox_Open(NetF2Work *w) {
    w->unk1 = 3;
    memset(D_005FE658, 0, 0x18);
}

#pragma push
#pragma opt_propagation off /* match: keeps the step pointer in a register */
/* Runs one frame of the received mail screen, every frame while it is up (called by the room list, the joined room
   and the front end's second screen): the step it is on, the first byte of the mail screen's dialog record
   (D_005FE658, 0x18 bytes cleared by Mailbox_Open). Answers what the step answers: -1 while the screen stays open;
   1 or -2 make the caller close it (Mailbox_Close).

   Step map: 0 build the list; 1 the list; 2 build the picked mail's menu; 3 that menu; 4 write a mail; 5 search for a
   user; 6 answer a mail; 7 block the sender; 8 add the sender to the friend list.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Mailbox_Run(u8 *w) {
    u8 *step = D_005FE658;
    s32 r = 0;

    switch (step[0]) {
    case 0:
        r = Mailbox_StepBuildList((NetF2Work *)w, (NetF2Dialog *)step);
        break;
    case 1:
        r = Mailbox_StepList(w, step);
        break;
    case 2:
        r = Mailbox_StepBuildMessageMenu((NetF2Work *)w, (NetF2Dialog *)step);
        break;
    case 3:
        r = Mailbox_StepMessageMenu(w, step);
        break;
    case 4:
        r = Mailbox_StepWriteMail(w, (NetF2Dialog *)step);
        break;
    case 5:
        r = Mailbox_StepUserSearch((NetF2Work *)w, (NetF2Dialog *)step);
        break;
    case 6:
        r = WriteMail_RunInDialog(w, step);
        break;
    case 7:
        r = Mailbox_StepBlockSender(w, step);
        break;
    case 8:
        r = Mailbox_StepAddSenderToFriends(w, step);
        break;
    }
    return r;
}

#pragma pop

/* Closes the received mail screen and goes back to the floor menu at its first step.
   Runs when the player leaves the received mail screen.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Mailbox_Close(NetF2Work *work) {
    work->unk1 = 0;
    work->step = 0;
    work->step2 = 0;
    work->step3 = 0;
    work->step4 = 0;
}

/* Step 0: builds the mail list (a copy of the friend data, the rows and their widgets) and moves to step 1. The cursor
   starts on the first mail, or on the write mail row (row 8) when there is no mail. Answers -1 (the screen stays open).
   Runs for one frame when the received mail screen opens.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Mailbox_StepBuildList(NetF2Work *work, NetF2Dialog *d) {
    d->state++;
    if (work->mailCount != 0) {
        d->sel = 0;
    } else {
        d->sel = 8;
    }
    d->top = 0;
    FIELD(d, s16, 0xE) = 0;
    FriendData_CopyToTemp();
    Mailbox_BuildWidgets((u8 *)d, 0);
    ui_alloc_render_record(d, 0);
    return -1;
}

/* Step 2, every frame after the player picks a mail: after its wait (d->timer, in frames) runs out, builds the picked
   mail's menu of three choices and moves to step 3. It clears the dialog's unk14 and sets the menu's cursor (d->top)
   to 1, so the second choice starts chosen. Answers -1 (the screen stays open).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Mailbox_StepBuildMessageMenu(NetF2Work *w, NetF2Dialog *d) {
    d->timer--;
    if (d->timer >= 0) {
        return -1;
    }
    d->state++;
    d->unk14 = 0;
    Mailbox_BuildWidgets((u8 *)d, 1);
    ui_alloc_render_record(d, 1);
    d->top = 1;
    spawn_menu_widgets_from_table(9, 1, &d->top, 3);
    return -1;
}

/* Keeps the list's cursor on a real row as it moves from row cur to row idx (rows 0 to 7 are mails, 8 write mail, 9
   user search). Moving up past the mails' end puts it on the last mail (on row 8 when there are none); moving down past
   the last mail puts it on row 8. Answers the row to use. The list step (Mailbox_StepList) asks it each time the
   player moves the cursor.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Mailbox_ClampCursor(u8 idx, u8 cur) {
    if (idx < 8) {
        if (idx < cur) {
            s32 n = D_0062EBB0[0];

            if (n != 0) {
                if ((u8)n - 1 < idx) {
                    return (u8)n - 1;
                }
            } else {
                return 8;
            }
        } else if (cur < idx) {
            s32 n = D_0062EBB0[0];

            if (n != 0 && (u8)n - 1 < idx) {
                return 8;
            }
        }
    }
    return idx;
}

/* Step 4: runs the write mail screen, every frame after the player chooses to write a mail; when it ends, goes back
   to step 2, the picked mail's menu. Answers -1.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Mailbox_StepWriteMail(u8 *w, NetF2Dialog *d) {
    if (WriteMail_Step(w, 0) != 0) {
        d->state = 2;
        d->step = 0;
    }
    return -1;
}

/* Step 5: runs the user search screen, every frame after the player chooses to search for a user from the mail
   list; when it ends, goes back to step 0, the mail list. Answers -1.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Mailbox_StepUserSearch(NetF2Work *work, NetF2Dialog *d) {
    if (UserSearch_Step(work) != 0) {
        d->state = 0;
        d->step = 0;
    }
    return -1;
}

/* Makes the received mail screen's widgets (the pictures and texts on screen, each with its own small task) from one of
   its two tables (kind 0 the list, 1 the mail's menu), with the screen's title bar and the dark backing. Stops early
   when no widget is free.
   Called when the mail list or a mail's menu opens.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Mailbox_BuildWidgets(u8 *owner, s8 kind) {
    WidgetDef *d;
    NetWidget *o;

    clear_overlay_callback_pool();
    /* One widget per table entry, until the entry with kind below 0; each gets its picture, task and place. */
    for (d = D_005EBDA0[kind]; d->kind >= 0; d++) {
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == 0) {
            return;
        }
        o->inUse = 1;
        o->drawn = 1;
        o->pic = d->kind;
        o->task = d->fn;
        o->index = d->chan;
        o->unk10 = owner;
        o->x = D_005EBD40[d->pos].x;
        o->y = D_005EBD40[d->pos].y;
    }
    /* The title bar and the dark backing behind the screen. */
    spawn_room_header_widget(0xD);
    enable_special_black_overlay_pass();
}

/* Each frame: draws the cursor beside the chosen row: an arrow on the left of a mail, a wider bar for the write mail
   and user search rows (8 and 9). Its second widget (index not 0) draws the orange shine over it, which sweeps round
   once every 64 frames (2 seconds at 30 a second). Runs from the screen's widget tables.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Mailbox_DrawCursor(NetWidget *w) {
    NetF2Dialog *d = w->unk10;

    /* The first frame: the shine copy gets its orange colour and its speed. */
    if (w->step == 0) {
        w->step++;
        if (w->index != 0) {
            w->flags |= 0x400;
            w->colour = 0xFF804000;
            w->fadeSpeed = 1;
        }
    }
    w->drawn = 1;
    /* The rows below the list get the bar picture, the mails the arrow. */
    if (d->sel == 8 || d->sel == 9) {
        w->pic = 0x7D;
        w->x = 0xD0;
    } else {
        w->pic = 0x6D;
        w->x = 0x28;
    }
    w->y = D_005EBDB0[d->sel];
    /* The shine: the next picture, moving one step a frame, back to 0 after 63. */
    if (w->index != 0) {
        *(u16 *)&w->pic += 1;
        w->unk42 = 0;
        w->unk44 = 0x40;
        w->unk46 = 0x40;
        w->fade = w->fade - w->fadeSpeed;
        w->fade &= 0x3F;
    }
}

