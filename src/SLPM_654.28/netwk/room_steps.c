/* NETWK.BIN, File 1: steps of the room screens (File 2 has the same steps in its room_steps.c, with other data). */
#include "common.h"
#include "mh1/types.h"

extern s32 D_0062EB84[], D_0062EB88[], D_0062EB80[];
extern u8 D_0062EB7D[], D_0062EB7F[];
extern s8 D_0062E680[];
void func_005B3C00();
void func_005D3210();
void func_005D32A0();
void func_005D3320();
void func_005D3380();
void Lb_mix_init_member(void);
void func_00542840(u8 *);
extern s8 D_0062E230[], D_0062E23E[], D_0062E23F[], D_0062E240[], D_0062E241[];
extern u8 D_0062DCC0[];
void cnLBS_Read_RoomMemberList(u8, void (*)());
extern u16 D_0062E682[], D_0062E684[];
void func_005B3DB0();
void func_005B3D30();
void func_005B3E10();
void func_005B3F00();
void func_0055C6A0(u16, void (*)());
void LobbyReq_Level2Name(u16, void (*)());
void func_0055F0E0(u16, void (*)());
void func_0055AB90(u16, void (*)());

/* Enters the room list screen (screen 4) and asks the server for the chosen room's members, name and rules. */
void initialize_joined_room_frontend_and_request_member_status_data(void) {
    s32 id;

    D_0062E23E[0] = 0;
    D_0062E23F[0] = 0;
    D_0062E230[0] = 4;
    D_0062E240[0] = 0;
    D_0062E241[0] = 0;
    Lb_mix_init_member();
    func_00542840((u8 *)D_0062E230);
    D_0062E684[0] = 0;
    D_0062E682[0] = 0;
    D_0062EB7D[0] = 1;
    D_0062EB84[0] = 0x3C;
    D_0062EB88[0] = 0x14;
    D_0062E680[0] = 1;
    D_0062EB80[0] = 0;
    D_0062EB7F[0] = 0;
    id = D_0062DCC0[0];
    cnLBS_Read_RoomMemberList(id, func_005B3C00);
    LobbyReq_Level2Name(id, func_005B3D30);
    func_0055C6A0(id, func_005B3DB0);
    func_0055F0E0(id, func_005B3E10);
    func_0055AB90(id, func_005B3F00);
}

/* Moves to screen part 2 and asks for the room's lists: members, name and two more. */
void initialize_joined_room_live_counters_and_async_captures(void) {
    s32 id;

    D_0062E23F[0] = 0;
    D_0062E240[0] = 0;
    D_0062E23E[0] = 2;
    D_0062E241[0] = 0;
    func_00542840((u8 *)D_0062E230);
    D_0062E684[0] = 0;
    D_0062E682[0] = 0;
    D_0062EB7D[0] = 1;
    D_0062EB84[0] = 0x3C;
    D_0062EB88[0] = 0x14;
    D_0062E680[0] = 1;
    D_0062EB80[0] = 0;
    D_0062EB7F[0] = 0;
    id = D_0062DCC0[0];
    cnLBS_Read_RoomMemberList(id, func_005D3210);
    LobbyReq_Level2Name(id, func_005D32A0);
    func_0055C6A0(id, func_005D3320);
    func_0055F0E0(id, func_005D3380);
}
