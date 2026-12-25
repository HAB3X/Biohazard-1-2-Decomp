// cc: mwcps2-3.0.3-020716 -O3 -str readonly
/* FILE 2 ONLY | online > lobby > rooms and floors > room_make_and_enter_f2.c */
/* NETWK.BIN, File 2: the steps that enter the room the player picked to make (step 2 of the room screen,
   RoomEntry_Run). The function sits among room_entry_f2.c's, but only compiler build 3.0.3 rebuilds the game's code for
   it (the rest of that file needs 3.0b52), so it has its own file.
   Games: File 2 only.
   Versions: Japanese. */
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

void PersonalData_RequestSendF2(NetMiniData *, s32, void *);
void Room_RequestLeave(void *);

/* The entries of the list the room is made from (NetListView's, whose kind and sub are read as s8 here). */
typedef struct {
    u8 unk0[2];
    s8 kind;                    /* 0x2 */
    s8 sub;                     /* 0x3 */
} F2Pick;

/* Enters the waiting room the automatic room choice picked (QuickEntry_PickRoom chose it and noted it as the chosen
   room), every frame while it runs (step 2 of the automatic room choice's room stage, RoomEntry_Run): sends our short
   record with the player's pick (the chosen character's id, the picked entry's kind and sub-kind, and the scenario),
   asks to enter the room, and waits up to 1,800 frames (1 minute at 30 a second) for the answer. When the server
   refuses, the room has closed or the time runs out, it asks to leave the room, marks the room as tried, and reads the
   lobby's room list again. Each request starts the request timer (start_request_timeout); the answer's function
   moves the step on. The name is older than this reading: nothing here makes a room.
   Name: worked out from what it does.

   Code note: this file is built with compiler build 3.0.3, which reads the picked entry's number from memory again
   for the second line, as the original does; the usual build keeps the first read.

   Games: File 2 only.
   Versions: Japanese. */
void Room_StepMakeAndEnter(NetFrontWork *w) {
    NetMiniData *room;
    s32 n;

    /* Step map (w->step3): 0 send our record; 1, 3, 6, 8 wait for the server; 2 ask to enter; 4 the answer; 5 ask to
       leave; 7 read the room list again. */
    switch (w->step3) {
    case 0:
        /* Step 0: our short record (play numbers, the chosen character's id, the picked entry's kind and sub-kind,
           the scenario), awaited request 0xD; and clear the first match entry count. */
        start_request_timeout();
        w->awaitedRequest = 0xD;
        room = (NetMiniData *)((NetF2Work *)w)->mini;
        memset(room, 0, sizeof(NetMiniData));
        build_play_statistics(room);
        room->id = D_0062E23C[0];
        room->kind = ((F2Pick *)w->unk18)[D_0062E234[0]].kind;
        room->sub = ((F2Pick *)w->unk18)[D_0062E234[0]].sub;
        room->scenario = D_00306645[0];
        PersonalData_RequestSendF2(room, sizeof(NetMiniData), on_user_mini_data_answer);
        w->step3++;
        w->unk456 = 0;
        break;
    case 1:
    case 3:
    case 6:
    case 8:
        /* Steps 1, 3, 6 and 8: wait for the server's answer, or leave when it takes too long. */
        wait_request_or_leave();
        break;
    case 2:
        /* Step 2: ask to enter the chosen room (its number, read with cnLbc_CheckInFloorOrder(2)), with the password
           text (awaited request 0x11); allow 1,800 frames (1 minute) for the answer. */
        start_request_timeout();
        w->awaitedRequest = 0x11;
        w->unk979 = -1;
        cnLBS_RoomEntry((u16)cnLbc_CheckInFloorOrder(2), D_005FFF42, on_room_entry_answer);
        w->step3++;
        w->unk974 = 0x708;
        break;
    case 4:
        /* Step 4: the room has closed: leave. Answer 0 (in): ask for the room's lists; 1 or 2 (refused), or no answer
           in time: leave. */
        if (guard_selected_room_status() != 0) {
            w->step3++;
        } else {
            w->unk974--;
            n = w->unk979;
            if (n == 0) {
                Room_RequestLists();
            } else if ((s8)n == 1 || (s8)n == 2) {
                w->step3++;
            } else if (w->unk974 <= 0) {
                w->step3++;
            }
        }
        break;
    case 5:
        /* Step 5: ask to leave the room (awaited request 0x14), and mark this room as tried (one byte per room in
           the front end's work; nothing in the C reads these marks back). */
        w->step3++;
        start_request_timeout();
        w->awaitedRequest = 0x14;
        n = cnLbc_CheckInFloorOrder(2);
        n--;
        w->unk97C[n] = 1;
        Room_RequestLeave(RoomLeave_OnResult);
        break;
    case 7:
        w->step3++;
        start_request_timeout();
        /* Step 7: read the lobby's room list again (awaited request 9). 0xB7 asks for six things about each room,
           one bit each: players, status, name, password, who joined and settings. */
        w->awaitedRequest = 9;
        cnLBS_Read_RoomAllocation(0, 0xB7, PlazaListShort_OnResult);
        break;
    }
}
