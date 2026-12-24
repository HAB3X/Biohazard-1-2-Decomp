// cc: mwcps2-3.0.3-020716 -O3 -str readonly
/* FILE 2 ONLY | online > lobby > rooms and floors > room_make_and_enter_f2.c */
/* NETWK.BIN, File 2: the steps that make an online room and enter it. The function sits among room_entry_f2.c's,
   but only compiler build 3.0.3 gives the game's code for it (the rest of that file needs 3.0b52), so it has its
   own file. */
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

/* File 2's steps for making and entering a room: sends the room's settings, enters it, waits for the answer, then
   asks for the match entry and the room's place.
   match: compiler build 3.0.3 reads the picked index (D_0062E234) from memory again for the second member, as
   the original does; the file's usual build keeps the first read.
   File 2 only. */
void Room_StepMakeAndEnter(NetFrontWork *w) {
    NetMiniData *room;
    s32 n;

    switch (w->step3) {
    case 0:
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
        wait_request_or_leave();
        break;
    case 2:
        start_request_timeout();
        w->awaitedRequest = 0x11;
        w->unk979 = -1;
        cnLBS_RoomEntry((u16)cnLbc_CheckInFloorOrder(2), D_005FFF42, on_room_entry_answer);
        w->step3++;
        w->unk974 = 0x708;
        break;
    case 4:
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
        w->awaitedRequest = 9;
        cnLBS_Read_RoomAllocation(0, 0xB7, PlazaListShort_OnResult);
        break;
    }
}
