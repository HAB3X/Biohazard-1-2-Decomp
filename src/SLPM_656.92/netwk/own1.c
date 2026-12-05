/* File 2's own functions (no File 1 twin), first drafted with m2c, matching. Names and types are placeholders until
   someone works out what they do. */
#include "common.h"

extern u8 CnetSys_w[];
extern u8 D_0024AEF8;
extern s32 D_0024B320;
extern s32 D_005EC1E8[];
extern s32 D_005FE640[];
extern s32 D_006294A2[];
extern u8 D_0062B670[];
extern u8 D_0062CAE0[];
extern s32 D_0062DCE8[];
extern s8 D_0062DDF1[];
extern s8 D_0062E230[];
extern s8 D_0062E23E[];
extern s8 D_0062E23F[];
extern s8 D_0062E240[];
extern s8 D_0062E241[];
extern s32 D_0062E348[];
extern s8 D_0062E64A[];
extern s8 D_0062E64B[];
extern u8 D_0062E6D4[];
extern u8 D_0062E6D5[];
extern u8 D_0062EB06[];
extern u8 D_0062EE36[];
extern s32 D_006357F0[];
extern s32 D_00635844[];
extern s32 D_00638CAE[];
extern s32 D_0063B77C[];
extern s32 D_0063C54C[];
extern u16 D_0064FF3E[];
extern u8 D_006500CE[];
extern u8 D_0064C4E8[];
extern s8 D_0064C69C[];
extern s32 D_0064FF40[];
extern u8 D_00654904[];
extern u8 D_00654905[];
extern s32 D_0066A7E3[];
extern s32 D_006850D0[];
extern s32 D_0066BE14[];
extern s32 D_00671A20[];
extern s32 D_00671A24[];
extern u16 D_0067E498[];
extern u16 D_0067E49A[];
extern u16 D_0067E49C[];
extern u8 D_0067E49F[];
extern s32 D_0068C61C[];
extern s32 D_006B9780[];
s32 GetRecvData16(s32 *, s32 *);
s32 *GetRecvDataOption3(s32 *, s32, s32 *);
s32 Img_InitHeap();
s32 Obj_FreeUnkept();
extern u8 PlazaInfo[];
s32 SetSendCommand(s32 *, s32);
s32 SetSendCommandLen(s32 *);
s32 SetSendData16(s32 *, s32);
s32 SetSendData32(s32 *, s32);
s32 SetSendData8(s32 *, s32);
s32 StageObj_FreeUnkept();
s32 Write_Socket(s32 *);
s32 __cnet_Recv_Byte(u8 *);
s32 __cnet_Recv_PatchData();
s32 __cnet_Recv_ServerMessage();
s32 __cnet_SendSet_ChatMessage();
s32 __cnet_SendSet_ConnectionPair();
s32 __cnet_SendSet_TelephoneNumber();
s32 _cnetEvent_JumpCallBack(s32, s32);
s32 _cnet_Return_CallBack(s32);
extern s32 buf[];
s32 clr_eft_work();
s32 cnLBS_Get_LobbyStatus(u16, void *);
s32 cnLBS_Read_PlazaName(u16, void *);
s32 cnetGet_Room_LastRecvNumber(u16 *);
s32 f2_func_00556620();
s32 flSetRenderState(s32, s32);
s32 func_0019CD60(s32, s32 *);
s32 func_001AE5C0();
s32 func_001B5F60(s32, s32);
s32 func_001B6180(s32);
s32 func_00542840(void *);
s32 func_00542BF0(s32, s32, s32, s32 *);
s32 func_00542E70();
s32 func_00548020();
void *func_00548050();
s32 func_00548290(s32 *);
s32 func_005499C0(s32 *);
extern s32 func_0054E290[];
extern s32 func_0054E2C0[];
s32 func_00551170(s32);
s32 func_00557670();
s32 func_005599A0(u16, void *);
s32 func_0055A090(u16, void *);
s32 func_0055A700(u16, void *);
s32 func_0055A980(u16, void *);
s32 __cnet_Recv_NumOfPiece(s32 *);
s32 func_0055EC90(s32 *);
s32 func_0055EFB0(s32 *, s32 *);
s32 func_0056CAD0(s32);
s32 func_0058D5B0();
s32 func_005A50F0(s32 *);
s32 func_005BBB80();
s32 func_005B7F90();
s32 func_005B82D0(s32, s32);
s32 func_005C97B0(s32);
s32 func_005CBC50();
s32 func_005CC920(void *, s32);
s32 func_005CFAB0();
s32 func_005CFB40();
s32 func_19D230(s32);
s32 func_19D390(u32);
s32 func_1B4710();
s32 func_703A40();
void *get_record_table_base(s32);
s32 memset(s32 *, s32, s32);
s32 modeB_object_init();
s32 net_action_if_link_ready(s32);
extern s32 recv_work[];
s32 rescache_lookup_current(s32);
s32 sceNetcnfifInit();
s32 sce_call_rpc(s32 *, s32 *, s32);
extern s32 send_work[];
s32 snap_submodule_init_0x337d40();
s32 spawn_menu_widgets_from_table(s32, s32, void *, s8);
s32 strcpy(s32, void *);
s32 ui_alloc_render_record(void *, s32);
s32 ui_draw_set_color(s32);
s32 ui_draw_set_size(s32);
s32 ui_menu_list_build_charsel(void *, s32);
s32 ui_sound_play_a(s32, s32);

void alloc_and_register_4100_buffer(void);
s32 charsel_task_init(void *arg0, void *arg1);
void charsel_task_reset(void *arg0);
void em_erase(s32 arg0);
s32 enter_request_init(s32 arg0, void *arg1);
void enter_screen2(void);
void func_005431C0(void);
void func_00544CF0(void *arg0);
void func_00545680(void *arg0);
void func_005459E0(void *arg0);
s32 func_00546100(void);
void func_00546120(void);
void func_005476F0(void *arg0);
void func_00549970(void);
void func_00549B20(void);
void func_0054CD20(void);
void func_0054CD60(void);
void func_0054CDA0(void);
void func_0054CDE0(void);
void func_0054CE20(void);
void func_0054CEB0(void);
void func_0054DA10(void);
void func_0054E1D0(s8 arg0, s8 arg1, s32 arg2);
void func_0054E230(s8 arg0, s8 arg1, s32 arg2);
s8 func_005523B0(void);
void func_00555DA0(void);
void func_005565A0(void);
void func_005565F0(void);
void func_00557750(s32 *arg0);
void func_00557760(s32 *arg0);
void func_00558240(void);
void func_005587F0(void *arg0, s8 arg1);
void func_00559300(void);
s32 func_005593B0(s32 arg0, s32 arg1);
s32 func_00559810(s32 arg0, s32 arg1);
s32 func_00559AC0(u16 *arg0);
s32 func_00559B90(s32 arg0, s32 arg1);
s32 func_00559E60(s32 arg0, u8 *arg1);
s32 func_00559FA0(s32 arg0, s32 arg1);
void func_0055A2E0(void);
void func_0055B2B0(void);
void func_0055B3E0(void);
s32 func_0055E2C0(s32 arg0, s32 arg1);
s32 func_0055E350(s32 arg0, s32 arg1);
s32 func_0055E3E0(s32 arg0, s32 arg1);
s32 LobbyPkt_Level1SetGroupInfo(s32 arg0, s32 arg1);
s32 LobbyPkt_TownMsgTo(s32 arg0, s32 arg1, s32 arg2);
void func_0055EF70(void);
void func_0055F490(u16 *arg0, u16 *arg1, u16 *arg2, u8 *arg3);
void func_0055F690(u16 *arg0, u16 *arg1, u16 *arg2, u8 *arg3);
void func_00560660(void);
void func_00560980(void);
void func_005609A0(void);
void func_00560B80(void);
void func_00560DE0(void);
void func_00561890(void);
void func_0058DC60(void);
void func_0058DD20(void);
void func_00594390(void);
void func_005A4160(void *arg0);
void func_005B1A30(void *arg0);
void func_005B6400(s32 *arg0);
void func_005B65C0(void);
s32 func_005B7F40(s32 arg0, void *arg1);
void func_005B8F30(void *arg0);
void func_005BC6E0(void);
void Yn_Print(s32 arg0, s32 arg1, s32 arg2);
void func_005C6300(void);
s32 LobbyPkt_DlData(s32 arg0, s32 arg1, s32 arg2);
void func_005C8EA0(void);
s32 func_005CC8A0(s32 arg0, void *arg1);
s32 func_005CD4A0(s32 arg0, void *arg1);
void func_005CDC50(void *arg0);
void func_005CFAD0(void *arg0, s32 arg1);
void func_005D1840(void *arg0, s32 arg1);
void goto_dialog_screen(void *arg0, s32 arg1);
void gs_free_texture_handle(s32 arg0);
void menu_state4_enter(void);
void msg_task_init_state2(void *arg0);
void msg_task_init_state9(void *arg0);

void alloc_and_register_4100_buffer(void) {
    s32 sp1C;

    sp1C = rescache_lookup_current(0x4100);
    if (sp1C != 0) {
        func_0019CD60(1, &sp1C);
        flSetRenderState(4, sp1C);
    }
}

s32 charsel_task_init(void *arg0, void *arg1) {
    *(u8 *)((u8 *)arg1 + 0) = (u8) (*(u8 *)((u8 *)arg1 + 0) + 1);
    if (*(u8 *)((u8 *)arg0 + 0x9C6) != 0) {
        *(s16 *)((u8 *)arg1 + 0xA) = 0;
    } else {
        *(s16 *)((u8 *)arg1 + 0xA) = 8;
    }
    *(s16 *)((u8 *)arg1 + 0xC) = 0;
    *(s16 *)((u8 *)arg1 + 0xE) = 0;
    func_00542E70();
    ui_menu_list_build_charsel(arg1, 0);
    ui_alloc_render_record(arg1, 0);
    return -1;
}

void charsel_task_reset(void *arg0) {
    *(s8 *)((u8 *)arg0 + 1) = 0;
    *(s8 *)((u8 *)arg0 + 0xE) = 0;
    *(s8 *)((u8 *)arg0 + 0xF) = 0;
    *(s8 *)((u8 *)arg0 + 0x10) = 0;
    *(s8 *)((u8 *)arg0 + 0x11) = 0;
}

void em_erase(s32 arg0) {
    Obj_FreeUnkept();
    StageObj_FreeUnkept();
    func_005C97B0(arg0);
}

s32 enter_request_init(s32 arg0, void *arg1) {
    func_00548020();
    func_005CC920(arg1, 1);
    *(u8 *)((u8 *)arg1 + 1) = (u8) (*(u8 *)((u8 *)arg1 + 1) + 1);
    *(s16 *)((u8 *)arg1 + 0xA) = 0;
    *(s16 *)((u8 *)arg1 + 0xC) = 0;
    spawn_menu_widgets_from_table(0x23, 0, arg1, *(s8 *)((u8 *)arg1 + 8));
    func_005CBC50();
    return 0;
}

void enter_screen2(void) {
    D_0062DDF1[0] = 0;
    D_0062E23E[0] = 0;
    D_0062E230[0] = 2;
    D_0062E23F[0] = 0;
    D_0062E240[0] = 0;
    D_0062E241[0] = 0;
    D_0062EB06[0] = D_0062EE36[0];
    ui_sound_play_a(0, 0xA);
    net_action_if_link_ready(3);
}

void func_005431C0(void) {
    D_0062E64A[0] = 0;
    D_0062E64B[0] = 0;
}

void func_00544CF0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 0) = 7;
    *(s8 *)((u8 *)arg0 + 1) = 0;
    *(s8 *)((u8 *)arg0 + 0xE) = 0;
    *(s8 *)((u8 *)arg0 + 0xF) = 0;
    *(s8 *)((u8 *)arg0 + 0x10) = 0;
    *(s8 *)((u8 *)arg0 + 0x11) = 0;
}

void func_00545680(void *arg0) {
    *(s8 *)((u8 *)arg0 + 0x76BC) = 0;
    *(s8 *)((u8 *)arg0 + 0x79CE) = 0;
    *(s8 *)((u8 *)arg0 + 0x79CF) = 0;
    *(s8 *)((u8 *)arg0 + 0x79D6) = 0;
    *(s8 *)((u8 *)arg0 + 0x79D2) = 0;
}

void func_005459E0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 0x76B0) = 0;
    *(s8 *)((u8 *)arg0 + 0x76B1) = 0;
    *(s8 *)((u8 *)arg0 + 0x76B2) = 0;
    if (*(u8 *)((u8 *)arg0 + 0x76BC) != 0) {
        *(s8 *)((u8 *)arg0 + 0x79CE) = 0;
        *(s8 *)((u8 *)arg0 + 0x79CF) = 0;
        *(s8 *)((u8 *)arg0 + 0x79D6) = 0;
        *(s8 *)((u8 *)arg0 + 0x79D2) = 0;
    }
    modeB_object_init();
}

s32 func_00546100(void) {
    return func_0058D5B0() & 0xFF;
}

void func_00546120(void) {
    snap_submodule_init_0x337d40();
}

void func_005476F0(void *arg0) {
    ui_draw_set_color(0);
    ui_draw_set_size(0x1C);
    func_00542BF0(0x30, 0x14, 0, D_005EC1E8);
    *(u16 *)((u8 *)arg0 + 0x24) = (u16) (*(u16 *)((u8 *)arg0 + 0x24) | 0x80);
    *(s32 *)((u8 *)arg0 + 0x2C) = 0xFF000000;
}

void func_00549970(void) {
    func_005499C0(D_006357F0);
    func_005499C0(D_00635844);
    func_00548290(D_006357F0);
    func_00548290(D_00635844);
}

void func_00549B20(void) {
    func_005A50F0(D_0062DCE8);
}

void func_0054CD20(void) {
    u16 sp1E;

    cnetGet_Room_LastRecvNumber(&sp1E);
    func_005599A0(sp1E, D_0062CAE0 + ((sp1E - 1) * 0x15C) + 2);
}

void func_0054CD60(void) {
    u16 sp1E;

    cnetGet_Room_LastRecvNumber(&sp1E);
    func_0055A090(sp1E, D_0062B670 + ((sp1E - 1) * 0x15C) + 2);
}

void func_0054CDA0(void) {
    u16 sp1E;

    cnetGet_Room_LastRecvNumber(&sp1E);
    func_0055A980(sp1E, PlazaInfo + ((sp1E - 1) * 0x15C) + 0x18);
}

void func_0054CDE0(void) {
    u16 sp1E;

    cnetGet_Room_LastRecvNumber(&sp1E);
    cnLBS_Read_PlazaName(sp1E, PlazaInfo + ((sp1E - 1) * 0x15C) + 0xE);
}

void func_0054CE20(void) {
    u16 sp1E;

    cnetGet_Room_LastRecvNumber(&sp1E);
    func_0055A700(sp1E, PlazaInfo + ((sp1E - 1) * 0x15C) + 2);
}

void func_0054CEB0(void) {
    u16 sp1E;

    cnetGet_Room_LastRecvNumber(&sp1E);
    cnLBS_Get_LobbyStatus(sp1E, PlazaInfo + ((sp1E - 1) * 0x15C) + 0xF);
}

void func_0054DA10(void) {
    func_0055EC90(D_006294A2);
}

void func_0054E1D0(s8 arg0, s8 arg1, s32 arg2) {
    void *temp_v0;

    temp_v0 = func_00548050();
    if (temp_v0 != NULL) {
        *(s8 *)((u8 *)temp_v0 + 1) = 0;
        *(s32 **)((u8 *)temp_v0 + 0xC) = func_0054E290;
        *(s8 *)((u8 *)temp_v0 + 3) = arg0;
        *(s8 *)((u8 *)temp_v0 + 0x38) = arg1;
        *(s32 *)((u8 *)temp_v0 + 0x10) = arg2;
    }
}

void func_0054E230(s8 arg0, s8 arg1, s32 arg2) {
    void *temp_v0;

    temp_v0 = func_00548050();
    if (temp_v0 != NULL) {
        *(s8 *)((u8 *)temp_v0 + 1) = 0;
        *(s32 **)((u8 *)temp_v0 + 0xC) = func_0054E2C0;
        *(s8 *)((u8 *)temp_v0 + 3) = arg0;
        *(s8 *)((u8 *)temp_v0 + 0x38) = arg1;
        *(s32 *)((u8 *)temp_v0 + 0x10) = arg2;
    }
}

s8 func_005523B0(void) {
    return *(s8 *)((u8 *)(get_record_table_base(0)) + 0x25B);
}

void func_00555DA0(void) {
    GetRecvData16(D_00638CAE, recv_work);
    __cnet_SendSet_ConnectionPair();
    func_00557670();
}

void func_005565A0(void) {
    __cnet_SendSet_TelephoneNumber();
}

void func_005565F0(void) {
    if (D_0064C4E8[0] != 0) {
        f2_func_00556620();
    }
}

void func_00557750(s32 *arg0) {
    *arg0 = D_00671A20[0];
}

void func_00557760(s32 *arg0) {
    *arg0 = D_00671A24[0];
}

void func_00558240(void) {
    __cnet_Recv_ServerMessage();
    _cnetEvent_JumpCallBack(2, 0);
}

void func_005587F0(void *arg0, s8 arg1) {
    *(s8 *)((u8 *)arg0 + 0xC) = arg1;
}

void func_00559300(void) {
    if (D_0064C69C[0] == 0) {
        __cnet_Recv_NumOfPiece(D_0063C54C);
    }
    _cnet_Return_CallBack(0);
}

s32 func_005593B0(s32 arg0, s32 arg1) {
    strcpy(arg1, CnetSys_w + (((arg0 & 0xFFFF) - 1) * 0x164) + 0x48BE);
    return 0;
}

s32 func_00559810(s32 arg0, s32 arg1) {
    strcpy(arg1, CnetSys_w + (((arg0 & 0xFFFF) - 1) * 0x164) + 0x4902);
    return 0;
}

s32 func_00559AC0(u16 *arg0) {
    *arg0 = D_0064FF3E[0];
    return 0;
}

s32 func_00559B90(s32 arg0, s32 arg1) {
    strcpy(arg1, CnetSys_w + (((arg0 & 0xFFFF) - 1) * 0x164) + 0x56A6);
    return 0;
}

s32 func_00559E60(s32 arg0, u8 *arg1) {
    *arg1 = *(D_006500CE + ((arg0 & 0xFFFF) * 0x164));
    return 0;
}

s32 func_00559FA0(s32 arg0, s32 arg1) {
    strcpy(arg1, CnetSys_w + (((arg0 & 0xFFFF) - 1) * 0x164) + 0x56EA);
    return 0;
}

void func_0055A2E0(void) {
    if (D_0064C69C[0] == 0) {
        __cnet_Recv_NumOfPiece(D_0064FF40);
    }
    _cnet_Return_CallBack(0);
}

void func_0055B2B0(void) {
    u8 sp1F;

    if (D_0064C69C[0] == 0) {
        __cnet_Recv_Byte(&sp1F);
        D_00654904[0] = sp1F;
    }
    _cnet_Return_CallBack(0);
}

void func_0055B3E0(void) {
    u8 sp1F;

    if (D_0064C69C[0] == 0) {
        __cnet_Recv_Byte(&sp1F);
        D_00654905[0] = sp1F;
    }
    _cnet_Return_CallBack(0);
}

s32 func_0055E2C0(s32 arg0, s32 arg1) {
    s32 temp_s0;

    temp_s0 = SetSendCommand(send_work, 0x5E) & 0xFFFF;
    SetSendData16(send_work, arg0);
    SetSendData8(send_work, arg1);
    SetSendCommandLen(send_work);
    Write_Socket(send_work);
    return temp_s0;
}

s32 func_0055E350(s32 arg0, s32 arg1) {
    s32 temp_s0;

    temp_s0 = SetSendCommand(send_work, 0x64) & 0xFFFF;
    SetSendData16(send_work, arg0);
    SetSendData8(send_work, arg1);
    SetSendCommandLen(send_work);
    Write_Socket(send_work);
    return temp_s0;
}

s32 func_0055E3E0(s32 arg0, s32 arg1) {
    s32 temp_s0;

    temp_s0 = SetSendCommand(send_work, 0x62) & 0xFFFF;
    SetSendData16(send_work, arg0);
    SetSendData8(send_work, arg1);
    SetSendCommandLen(send_work);
    Write_Socket(send_work);
    return temp_s0;
}

s32 LobbyPkt_Level1SetGroupInfo(s32 arg0, s32 arg1) {
    s32 temp_s0;

    temp_s0 = SetSendCommand(send_work, 0x60) & 0xFFFF;
    SetSendData16(send_work, arg0);
    SetSendData8(send_work, arg1);
    SetSendCommandLen(send_work);
    Write_Socket(send_work);
    return temp_s0;
}

s32 LobbyPkt_TownMsgTo(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_s0;

    temp_s0 = SetSendCommand(send_work, 0x66) & 0xFFFF;
    SetSendData16(send_work, arg0);
    SetSendData8(send_work, arg1);
    SetSendData8(send_work, arg2);
    SetSendCommandLen(send_work);
    Write_Socket(send_work);
    return temp_s0;
}

void func_0055EF70(void) {
    memset(D_0063B77C, 0, 0x440);
    func_0055EFB0(D_0066A7E3, D_0063B77C);
}

void func_0055F490(u16 *arg0, u16 *arg1, u16 *arg2, u8 *arg3) {
    *arg0 = D_0067E498[0];
    *arg1 = D_0067E49A[0];
    *arg2 = D_0067E49C[0];
    *arg3 = D_0067E49F[0];
}

void func_0055F690(u16 *arg0, u16 *arg1, u16 *arg2, u8 *arg3) {
    *arg0 = D_0067E498[0];
    *arg1 = D_0067E49A[0];
    *arg2 = D_0067E49C[0];
    *arg3 = D_0067E49F[0];
}

void func_00560660(void) {
    if (D_0064C4E8[0] != 0) {
        __cnet_Recv_PatchData();
    }
}

void func_00560980(void) {
    func_703A40();
}

void func_005609A0(void) {
    __cnet_SendSet_ChatMessage();
}

void func_00560B80(void) {
    GetRecvDataOption3(D_0066BE14, 0x300, GetRecvDataOption3(D_006850D0, 8, recv_work));
    _cnetEvent_JumpCallBack(0xC, 0);
}

void func_00560DE0(void) {
    GetRecvDataOption3(D_0066BE14, 0x300, GetRecvDataOption3(D_006850D0, 8, recv_work));
    _cnetEvent_JumpCallBack(0xC, 0);
}

void func_00561890(void) {
    func_0056CAD0(1);
    if (D_0024AEF8 == 3) {
        D_0024B320 = -0x64;
    }
}

void func_0058DC60(void) {
    D_0068C61C[0] |= 0x2000;
}

void func_0058DD20(void) {
    D_0068C61C[0] |= 0x10000;
}

void func_00594390(void) {
    clr_eft_work();
}

void func_005A4160(void *arg0) {
    *(s8 *)((u8 *)arg0 + 1) = 0xA;
    memset(D_005FE640, 0, 0x18);
}

void func_005B1A30(void *arg0) {
    *(s8 *)((u8 *)arg0 + 1) = 1;
    *(s8 *)((u8 *)arg0 + 0xE) = 0;
    *(s8 *)((u8 *)arg0 + 0xF) = 0;
    *(s8 *)((u8 *)arg0 + 0x10) = 0;
    *(s8 *)((u8 *)arg0 + 0x11) = 0;
}

void func_005B6400(s32 *arg0) {
    *arg0 = D_0062E348[0];
}

void func_005B65C0(void) {
    if (D_0062E6D4[0] != 0) {
        if (*(u8 *)0x3131A0 != (D_0062E6D4[0] & 0xFF)) {
            *(u8 *)0x3131A0 = (u8) D_0062E6D4[0];
            *(u8 *)0x3131A1 = D_0062E6D5[0];
        }
        *(u8 *)0x3131A1 = (u8) (*(u8 *)0x3131A1 - 1);
    }
}

s32 func_005B7F40(s32 arg0, void *arg1) {
    *(s8 *)((u8 *)arg1 + 0) = (s8) (*(s8 *)((u8 *)arg1 + 0) + 1);
    *(s8 *)((u8 *)arg1 + 4) = 0;
    func_005B7F90();
    func_005B82D0(arg0, 0);
    return 1;
}

void func_005B8F30(void *arg0) {
    *(s8 *)((u8 *)arg0 + 0) = 0xA;
    *(s8 *)((u8 *)arg0 + 1) = 0;
    *(s8 *)((u8 *)arg0 + 0x11) = 0;
    *(s8 *)((u8 *)arg0 + 0x10) = 0;
    *(s8 *)((u8 *)arg0 + 0xF) = 0;
    *(s8 *)((u8 *)arg0 + 0xE) = 0;
}

void func_005BC6E0(void) {
    Img_InitHeap();
}

void Yn_Print(s32 arg0, s32 arg1, s32 arg2) {
    func_001B5F60((s16) (arg0), (s16) (arg1));
    func_001B6180(arg2);
}

void func_005C6300(void) {
    sceNetcnfifInit();
    sce_call_rpc(D_006B9780, buf, 0x64);
}

s32 LobbyPkt_DlData(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_s0;

    temp_s0 = SetSendCommand(send_work, 0xD0) & 0xFFFF;
    SetSendData8(send_work, arg0);
    SetSendData32(send_work, arg1);
    SetSendData32(send_work, arg2);
    SetSendCommandLen(send_work);
    Write_Socket(send_work);
    return temp_s0;
}

void func_005C8EA0(void) {
    __cnet_Recv_ServerMessage();
    _cnet_Return_CallBack(0x2B);
}

s32 func_005CC8A0(s32 arg0, void *arg1) {
    if (func_005CFB40() != 0) {
        *(s8 *)((u8 *)arg1 + 0) = 0;
        *(s8 *)((u8 *)arg1 + 1) = 0;
    }
    return -1;
}

s32 func_005CD4A0(s32 arg0, void *arg1) {
    if (func_005CFB40() != 0) {
        *(s8 *)((u8 *)arg1 + 0) = 0;
        *(s8 *)((u8 *)arg1 + 1) = 0;
    }
    return -1;
}

void func_005CDC50(void *arg0) {
    *(s32 *)((u8 *)arg0 + 0x30) = 0;
    *(s32 *)((u8 *)arg0 + 0x34) = -0x1A;
}

void func_005CFAD0(void *arg0, s32 arg1) {
    *(s8 *)((u8 *)arg0 + 1) = 0;
    if (arg1 != 2) {
        if (arg1 != 1) {
            *(s8 *)((u8 *)arg0 + 0xE) = 0;
            *(s8 *)((u8 *)arg0 + 0xF) = 0;
            *(s8 *)((u8 *)arg0 + 0x10) = 0;
            *(s8 *)((u8 *)arg0 + 0x11) = 0;
            return;
        }
        *(s8 *)((u8 *)arg0 + 0xE) = 0;
        *(s8 *)((u8 *)arg0 + 0xF) = 6;
        *(s8 *)((u8 *)arg0 + 0x10) = 0;
        *(s8 *)((u8 *)arg0 + 0x11) = 0;
        return;
    }
    *(s8 *)((u8 *)arg0 + 0xE) = 3;
    *(s8 *)((u8 *)arg0 + 0xF) = 0;
    *(s8 *)((u8 *)arg0 + 0x10) = 0;
    *(s8 *)((u8 *)arg0 + 0x11) = 0;
    *(s8 *)((u8 *)arg0 + 0x8FF) = 0;
    *(s8 *)((u8 *)arg0 + 0x900) = (s8) *(s8 *)((u8 *)arg0 + 0x44C);
    *(s8 *)((u8 *)arg0 + 0x901) = 0;
}

void func_005D1840(void *arg0, s32 arg1) {
    if (arg1 == 0) {
        *(s8 *)((u8 *)arg0 + 1) = 0;
        *(s8 *)((u8 *)arg0 + 0xE) = 3;
        *(s8 *)((u8 *)arg0 + 0xF) = 3;
        *(s8 *)((u8 *)arg0 + 0x10) = 0;
        *(s8 *)((u8 *)arg0 + 0x11) = 0;
    } else {
        *(s8 *)((u8 *)arg0 + 1) = 0;
        *(s8 *)((u8 *)arg0 + 0xE) = 3;
        *(s8 *)((u8 *)arg0 + 0xF) = 2;
        *(s8 *)((u8 *)arg0 + 0x10) = 0;
        *(s8 *)((u8 *)arg0 + 0x11) = 0;
        *(s8 *)((u8 *)arg0 + 0x443) = 1;
        *(s8 *)((u8 *)arg0 + 0x4AF) = 1;
    }
    func_00542840(arg0);
    *(s8 *)((u8 *)arg0 + 0x45D) = 2;
    *(s8 *)((u8 *)arg0 + 0x13F7) = 0;
}

void goto_dialog_screen(void *arg0, s32 arg1) {
    *(s8 *)((u8 *)arg0 + 1) = 0;
    *(s8 *)((u8 *)arg0 + 0xE) = 3;
    if (arg1 == 0) {
        *(s8 *)((u8 *)arg0 + 0xF) = 0;
        *(s8 *)((u8 *)arg0 + 0x10) = 2;
    } else {
        *(s8 *)((u8 *)arg0 + 0xF) = 0;
        *(s8 *)((u8 *)arg0 + 0x10) = 0;
    }
    func_00542840(arg0);
    func_00551170(0x4C);
    *(s8 *)((u8 *)arg0 + 0x45B) = 2;
}

void gs_free_texture_handle(s32 arg0) {
    u32 temp_a0;

    func_19D230(arg0 & 0xFFFF);
    temp_a0 = (u32) (arg0 & 0xFFFF0000) >> 0x10;
    if (temp_a0 != 0) {
        func_19D390(temp_a0);
    }
}

void menu_state4_enter(void) {
    func_1B4710();
    func_001AE5C0();
    func_00548020();
    clr_eft_work();
    func_005BBB80();
    D_0062E64B[0] = 0;
    D_0062E64A[0] = 5;
    *(s32 *)0x86BD9C = 0;
}

void msg_task_init_state2(void *arg0) {
    func_005CFAB0();
    *(s8 *)((u8 *)arg0 + 1) = 2;
    *(s8 *)((u8 *)arg0 + 0xE) = 0;
    *(s8 *)((u8 *)arg0 + 0xF) = 0;
    *(s8 *)((u8 *)arg0 + 0x10) = 0;
    *(s8 *)((u8 *)arg0 + 0x11) = 0;
}

void msg_task_init_state9(void *arg0) {
    *(s8 *)((u8 *)arg0 + 1) = 9;
    *(s8 *)((u8 *)arg0 + 0xE) = 0;
    *(s8 *)((u8 *)arg0 + 0xF) = 0;
    *(s8 *)((u8 *)arg0 + 0x10) = 0;
    *(s8 *)((u8 *)arg0 + 0x11) = 0;
}
