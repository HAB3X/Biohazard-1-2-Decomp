/* File 2's own functions in this overlay (no File 1 twin). A function whose role is unknown keeps its address name. */
#include "common.h"
#include "netwk_f2.h"
#include "netwk_widget.h"

/* Bytes per room in the lobby tables (PlazaInfo and the tables of its size), and per room in CnetSys_w. */
#define PLAZA_RECORD_SIZE 0x15C
#define CNET_ROOM_SIZE 0x164

extern u8 CnetSys_w[];
extern u8 D_0024AEF8;
extern s32 D_0024B320;
extern s32 D_005EC1E8[];
extern s32 D_005FE640[];
extern s32 D_006294A2[];
extern u8 D_0062B670[];
extern u8 D_0062CAE0[];
extern s32 D_0062DCE8[];
extern s8 D_0062E231[];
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
extern u8 D_0062EE36[];
extern s32 D_006357F0[];
extern s32 D_00635844[];
extern s32 D_0064C69E[];
extern s32 D_0064F16C[];
extern s32 D_0063C54C[];
extern u16 D_0064FF3E[];
extern u8 D_006500CE[];
extern u8 D_0064C4E8[];
extern s8 D_0064C69C[];
extern s32 D_0064FF40[];
extern u8 D_00654904[];
extern u8 D_00654905[];
extern s32 D_0067DDA7[];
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
s32 func_00556C90();
s32 flSetRenderState(s32, s32);
s32 tail_alias_texture_palette_residency_list_admission_candidate(s32, s32 *);
s32 release_scene_model_motion_caches_and_mode3_service_candidate();
s32 set_active_font_cursor_xy_second_entry_candidate(s32, s32);
s32 format_variadic_text_into_stack_buffer_then_draw_default_font_candidate(s32);
s32 func_00542840(void *);
s32 func_00542BF0(s32, s32, s32, s32 *);
s32 func_00542E70();
s32 clear_overlay_callback_pool();
void *allocate_first_free_overlay_callback_slot();
s32 draw_overlay_definition_chain_as_textured_or_solid_rectangles(s32 *);
s32 func_005499C0(s32 *);
extern s32 func_0054F0E0[];
extern s32 func_0054E2C0[];
s32 request_modal_close_by_id_or_all_marker(s32);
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
s32 reset_to_frontend_mode_11();
s32 net_action_if_link_ready(s32);
extern s32 recv_work[];
s32 rescache_lookup_current(s32);
s32 sceNetcnfifInit();
s32 sce_call_rpc(s32 *, s32 *, s32);
extern s32 send_work[];
s32 snap_submodule_init_0x337d40();
s32 spawn_menu_widgets_from_table(s32, s32, void *, s8);
char *strcpy(char *, const void *);
s32 ui_alloc_render_record(void *, s32);
s32 ui_draw_set_color(s32);
s32 ui_draw_set_size(s32);
s32 ui_menu_list_build_charsel(void *, s32);
s32 ui_sound_play_a(s32, s32);

void alloc_and_register_4100_buffer(void);
s32 charsel_task_init(void *arg0, void *arg1);
void charsel_task_reset(NetF2Work *work);
void em_erase(s32 arg0);
s32 enter_request_init(s32 arg0, void *arg1);
void enter_screen2(void);
void func_005431C0(void);
void func_00544CF0(NetF2Work *work);
void func_00545680(NetF2Work *work);
void func_005459E0(NetF2Work *work);
s32 func_00546100(void);
void func_00542DD0(void);
void func_005476F0(NetWidget *widget);
void func_00549970(void);
void func_00549B20(void);
void func_0054CD20(void);
void func_0054CD60(void);
void func_0054CDA0(void);
void func_0054CDE0(void);
void func_0054CE20(void);
void func_0054CEB0(void);
void func_0054DA10(void);
void func_0054F080(s8 arg0, s8 arg1, s32 arg2);
void func_0054E230(s8 arg0, s8 arg1, s32 arg2);
s8 func_005523B0(void);
void func_00555DA0(void);
void func_005565A0(void);
void func_005565F0(void);
void func_00557750(s32 *out);
void func_00557760(s32 *out);
void func_00558240(void);
void func_005587F0(void *arg0, s8 arg1);
void func_00559300(void);
s32 func_005593B0(s32 room, char *dst);
s32 func_00559810(s32 room, char *dst);
s32 func_00559AC0(u16 *out);
s32 func_00559B90(s32 room, char *dst);
s32 func_00559E60(s32 room, u8 *out);
s32 func_00559FA0(s32 room, char *dst);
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
void func_005A4160(NetF2Work *work);
void func_005B1A30(NetF2Work *work);
void func_005BE050(s32 *arg0);
void func_005B65C0(void);
s32 func_005BF880(s32 arg0, void *arg1);
void func_005B8F30(NetF2Work *work);
void func_005BC6E0(void);
void Yn_Print(s32 arg0, s32 arg1, s32 arg2);
void func_005C6300(void);
s32 LobbyPkt_DlData(s32 arg0, s32 arg1, s32 arg2);
void func_005C8EA0(void);
s32 func_005CC8A0(s32 arg0, void *arg1);
s32 func_005CD4A0(s32 arg0, void *arg1);
void func_005CDC50(NetWidget *widget);
void func_005CFAD0(NetF2Work *work, s32 how);
void func_005D1840(NetF2Work *work, s32 how);
void goto_dialog_screen(NetF2Work *work, s32 how);
void gs_free_texture_handle(s32 arg0);
void menu_state4_enter(void);
void msg_task_init_state2(NetF2Work *work);
void msg_task_init_state9(NetF2Work *work);

/* Registers the 0x4100 texture with the renderer as texture 4, when it is loaded. */
void alloc_and_register_4100_buffer(void) {
    s32 tex;

    tex = rescache_lookup_current(0x4100);
    if (tex != 0) {
        tail_alias_texture_palette_residency_list_admission_candidate(1, &tex);
        flSetRenderState(4, tex);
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

/* Back to the first step of the screen's first part. */
void charsel_task_reset(NetF2Work *work) {
    work->unk1 = 0;
    work->unkE = 0;
    work->unkF = 0;
    work->unk10 = 0;
    work->unk11 = 0;
}

/* Frees the objects and stage objects that were not kept, then runs func_005C97B0. */
void em_erase(s32 arg0) {
    Obj_FreeUnkept();
    StageObj_FreeUnkept();
    func_005C97B0(arg0);
}

s32 enter_request_init(s32 arg0, void *arg1) {
    clear_overlay_callback_pool();
    func_005CC920(arg1, 1);
    *(u8 *)((u8 *)arg1 + 1) = (u8) (*(u8 *)((u8 *)arg1 + 1) + 1);
    *(s16 *)((u8 *)arg1 + 0xA) = 0;
    *(s16 *)((u8 *)arg1 + 0xC) = 0;
    spawn_menu_widgets_from_table(0x23, 0, arg1, *(s8 *)((u8 *)arg1 + 8));
    func_005CBC50();
    return 0;
}

/* Enters screen 2: clears its choice and cursor bytes, takes the row chosen from D_0062EE36 and plays sound 0xA. */
void enter_screen2(void) {
    D_0062E231[0] = 0;
    D_0062E23E[0] = 0;
    D_0062E230[0] = 2;
    D_0062E23F[0] = 0;
    D_0062E240[0] = 0;
    D_0062E241[0] = 0;
    D_0062EB00.m.unk7 = D_0062EE36[0];
    ui_sound_play_a(0, 0xA);
    net_action_if_link_ready(3);
}

/* Clears D_0062E64A and D_0062E64B. */
void func_005431C0(void) {
    D_0062E64A[0] = 0;
    D_0062E64B[0] = 0;
}

/* Goes to screen 7, at its first step. */
void func_00544CF0(NetF2Work *work) {
    work->unk0 = 7;
    work->unk1 = 0;
    work->unkE = 0;
    work->unkF = 0;
    work->unk10 = 0;
    work->unk11 = 0;
}

/* Clears the two parts' steps. */
void func_00545680(NetF2Work *work) {
    work->unk76BC = 0;
    work->unk79CE = 0;
    work->unk79CF = 0;
    work->unk79D6 = 0;
    work->unk79D0[2] = 0;
}

/* Clears the step counters, the second part's too when unk76BC is set, then goes back to the front end's mode 11. */
void func_005459E0(NetF2Work *work) {
    work->unk76B0 = 0;
    work->unk76B1 = 0;
    work->unk76B2 = 0;
    if (work->unk76BC != 0) {
        work->unk79CE = 0;
        work->unk79CF = 0;
        work->unk79D6 = 0;
        work->unk79D0[2] = 0;
    }
    reset_to_frontend_mode_11();
}

/* Returns the low byte of func_0058D5B0's result. */
s32 func_00546100(void) {
    return func_0058D5B0() & 0xFF;
}

/* Draws a line of text with its widget (colour 0, size 0x1C) and sets the widget's flag 0x80 and its colour to black. */
void func_005476F0(NetWidget *widget) {
    ui_draw_set_color(0);
    ui_draw_set_size(0x1C);
    func_00542BF0(0x30, 0x14, 0, D_005EC1E8);
    widget->unk24 |= 0x80;
    widget->unk2C = 0xFF000000;
}

/* Prepares and then draws the two overlay chains D_006357F0 and D_00635844. */
void func_00549970(void) {
    func_005499C0(D_006357F0);
    func_005499C0(D_00635844);
    draw_overlay_definition_chain_as_textured_or_solid_rectangles(D_006357F0);
    draw_overlay_definition_chain_as_textured_or_solid_rectangles(D_00635844);
}

/* Runs func_005A50F0 on D_0062DCE8. */
void func_00549B20(void) {
    func_005A50F0(D_0062DCE8);
}

/* Reads the data (func_005599A0) of the room the last reply was about into its record in D_0062CAE0. */
void func_0054CD20(void) {
    u16 room;

    cnetGet_Room_LastRecvNumber(&room);
    func_005599A0(room, D_0062CAE0 + ((room - 1) * PLAZA_RECORD_SIZE) + 2);
}

/* Reads the data (func_0055A090) of the room the last reply was about into its record in D_0062B670. */
void func_0054CD60(void) {
    u16 room;

    cnetGet_Room_LastRecvNumber(&room);
    func_0055A090(room, D_0062B670 + ((room - 1) * PLAZA_RECORD_SIZE) + 2);
}

/* Reads the data (func_0055A980) of the room the last reply was about into its PlazaInfo record. */
void func_0054CDA0(void) {
    u16 room;

    cnetGet_Room_LastRecvNumber(&room);
    func_0055A980(room, PlazaInfo + ((room - 1) * PLAZA_RECORD_SIZE) + 0x18);
}

/* Reads the plaza name of the room the last reply was about into its PlazaInfo record. */
void func_0054CDE0(void) {
    u16 room;

    cnetGet_Room_LastRecvNumber(&room);
    cnLBS_Read_PlazaName(room, PlazaInfo + ((room - 1) * PLAZA_RECORD_SIZE) + 0xE);
}

/* Reads the data (func_0055A700) of the room the last reply was about into its PlazaInfo record. */
void func_0054CE20(void) {
    u16 room;

    cnetGet_Room_LastRecvNumber(&room);
    func_0055A700(room, PlazaInfo + ((room - 1) * PLAZA_RECORD_SIZE) + 2);
}

/* Reads the lobby status of the room the last reply was about into its PlazaInfo record. */
void func_0054CEB0(void) {
    u16 room;

    cnetGet_Room_LastRecvNumber(&room);
    cnLBS_Get_LobbyStatus(room, PlazaInfo + ((room - 1) * PLAZA_RECORD_SIZE) + 0xF);
}

/* Runs func_0055EC90 on D_006294A2. */
void func_0054DA10(void) {
    func_0055EC90(D_006294A2);
}

/* Starts a func_0054E2C0 widget with its two bytes (unk3, unk38) and its value (unk10). */
void func_0054E230(s8 unk3, s8 unk38, s32 unk10) {
    NetWidget *widget;

    widget = allocate_first_free_overlay_callback_slot();
    if (widget != NULL) {
        widget->unk1 = 0;
        widget->unkC = func_0054E2C0;
        widget->unk3 = unk3;
        widget->unk38 = unk38;
        widget->unk10 = (void *)unk10;
    }
}

/* Returns the byte at offset 0x25B of the record table. */
s8 func_005523B0(void) {
    return *(s8 *)((u8 *)(get_record_table_base(0)) + 0x25B);
}

/* Reads the connection pair out of the reply, sends the connection pair (cnet) and runs func_00557670. */
void func_00555DA0(void) {
    GetRecvData16(D_0064C69E, recv_work);
    __cnet_SendSet_ConnectionPair();
    func_00557670();
}

/* Sends the telephone number (cnet). */
void func_005565A0(void) {
    __cnet_SendSet_TelephoneNumber();
}

/* Runs func_00556C90 when D_0064C4E8 is set. */
void func_005565F0(void) {
    if (D_0064C4E8[0] != 0) {
        func_00556C90();
    }
}

/* Returns D_00671A20. */
void func_00557750(s32 *out) {
    *out = D_00671A20[0];
}

/* Returns D_00671A24. */
void func_00557760(s32 *out) {
    *out = D_00671A24[0];
}

/* Receives the server's message and signals event 2. */
void func_00558240(void) {
    __cnet_Recv_ServerMessage();
    _cnetEvent_JumpCallBack(2, 0);
}

void func_005587F0(void *arg0, s8 arg1) {
    *(s8 *)((u8 *)arg0 + 0xC) = arg1;
}

/* Reads the number of pieces into D_0063C54C when the reply has no error, then returns to the callback. */
void func_00559300(void) {
    if (D_0064C69C[0] == 0) {
        __cnet_Recv_NumOfPiece(D_0063C54C);
    }
    _cnet_Return_CallBack(0);
}

/* Copies the text at offset 0x48BE of room's CnetSys_w record into dst; 0. */
s32 func_005593B0(s32 room, char *dst) {
    strcpy(dst, CnetSys_w + (((room & 0xFFFF) - 1) * CNET_ROOM_SIZE) + 0x48BE);
    return 0;
}

/* Copies the text at offset 0x4902 of room's CnetSys_w record into dst; 0. */
s32 func_00559810(s32 room, char *dst) {
    strcpy(dst, CnetSys_w + (((room & 0xFFFF) - 1) * CNET_ROOM_SIZE) + 0x4902);
    return 0;
}

s32 func_00559AC0(u16 *out) {
    *out = D_0064FF3E[0];
    return 0;
}

/* Copies the text at offset 0x56A6 of room's CnetSys_w record into dst; 0. */
s32 func_00559B90(s32 room, char *dst) {
    strcpy(dst, CnetSys_w + (((room & 0xFFFF) - 1) * CNET_ROOM_SIZE) + 0x56A6);
    return 0;
}

s32 func_00559E60(s32 room, u8 *out) {
    *out = *(D_006500CE + ((room & 0xFFFF) * CNET_ROOM_SIZE));
    return 0;
}

/* Copies the text at offset 0x56EA of room's CnetSys_w record into dst; 0. */
s32 func_00559FA0(s32 room, char *dst) {
    strcpy(dst, CnetSys_w + (((room & 0xFFFF) - 1) * CNET_ROOM_SIZE) + 0x56EA);
    return 0;
}

/* Reads the number of pieces into D_0064FF40 when the reply has no error, then returns to the callback. */
void func_0055A2E0(void) {
    if (D_0064C69C[0] == 0) {
        __cnet_Recv_NumOfPiece(D_0064FF40);
    }
    _cnet_Return_CallBack(0);
}

/* Reads a byte of the reply into D_00654904 when it has no error, then returns to the callback. */
void func_0055B2B0(void) {
    u8 value;

    if (D_0064C69C[0] == 0) {
        __cnet_Recv_Byte(&value);
        D_00654904[0] = value;
    }
    _cnet_Return_CallBack(0);
}

/* Reads a byte of the reply into D_00654905 when it has no error, then returns to the callback. */
void func_0055B3E0(void) {
    u8 value;

    if (D_0064C69C[0] == 0) {
        __cnet_Recv_Byte(&value);
        D_00654905[0] = value;
    }
    _cnet_Return_CallBack(0);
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

/* Receives the patch data when D_0064C4E8 is set. */
void func_00560660(void) {
    if (D_0064C4E8[0] != 0) {
        __cnet_Recv_PatchData();
    }
}

/* Runs func_703A40. */
void func_00560980(void) {
    func_703A40();
}

/* Sends a chat message (cnet). */
void func_005609A0(void) {
    __cnet_SendSet_ChatMessage();
}

/* Reads the 8-byte and the 0x300-byte parts of a reply and signals event 0xC. */
void func_00560B80(void) {
    GetRecvDataOption3(D_0066BE14, 0x300, GetRecvDataOption3(D_006850D0, 8, recv_work));
    _cnetEvent_JumpCallBack(0xC, 0);
}

/* Reads the 8-byte and the 0x300-byte parts of a reply and signals event 0xC. */
void func_00560DE0(void) {
    GetRecvDataOption3(D_0066BE14, 0x300, GetRecvDataOption3(D_006850D0, 8, recv_work));
    _cnetEvent_JumpCallBack(0xC, 0);
}

/* Runs func_0056CAD0(1) and, in mode 3 (D_0024AEF8), sets D_0024B320 to -0x64. */
void func_00561890(void) {
    func_0056CAD0(1);
    if (D_0024AEF8 == 3) {
        D_0024B320 = -0x64;
    }
}

/* Sets flag 0x2000 in D_0068C61C. */
void func_0058DC60(void) {
    D_0068C61C[0] |= 0x2000;
}

/* Sets flag 0x10000 in D_0068C61C. */
void func_0058DD20(void) {
    D_0068C61C[0] |= 0x10000;
}

/* Clears the effect work. */
void func_00594390(void) {
    clr_eft_work();
}

/* Goes to step 10 and clears the 0x18 bytes at D_005FE640. */
void func_005A4160(NetF2Work *work) {
    work->unk1 = 0xA;
    memset(D_005FE640, 0, 0x18);
}

/* Goes to step 1 of the screen's first part. */
void func_005B1A30(NetF2Work *work) {
    work->unk1 = 1;
    work->unkE = 0;
    work->unkF = 0;
    work->unk10 = 0;
    work->unk11 = 0;
}

/* match: the tries are reread as (u8); with a u8 array mwcc keeps the first load */
void func_005B65C0(void) {
    if (D_0062E6D4[0] != 0) {
        if ((u8)D_003131A0[0] != (D_0062E6D4[0] & 0xFF)) {
            D_003131A0[0] = D_0062E6D4[0];
            D_003131A0[1] = D_0062E6D5[0];
        }
        D_003131A0[1] = (u8)D_003131A0[1] - 1;
    }
}

s32 func_005BF880(s32 arg0, void *arg1) {
    *(s8 *)((u8 *)arg1 + 0) = (s8) (*(s8 *)((u8 *)arg1 + 0) + 1);
    *(s8 *)((u8 *)arg1 + 4) = 0;
    func_005B7F90();
    func_005B82D0(arg0, 0);
    return 1;
}

/* Goes to screen 10, at its first step. */
void func_005B8F30(NetF2Work *work) {
    work->unk0 = 0xA;
    work->unk1 = 0;
    work->unk11 = 0;
    work->unk10 = 0;
    work->unkF = 0;
    work->unkE = 0;
}

/* Initializes the image heap. */
void func_005BC6E0(void) {
    Img_InitHeap();
}

/* Initializes the network configuration interface and starts its RPC (0x64). */
void func_005C6300(void) {
    sceNetcnfifInit();
    sce_call_rpc(D_006B9780, buf, 0x64);
}

/* Receives the server's message and returns to callback 0x2B. */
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

/* Puts the widget's unk30 at 0 and its unk34 at -0x1A. */
void func_005CDC50(NetWidget *widget) {
    widget->unk30 = 0;
    widget->unk34 = -0x1A;
}

/* Restarts the screen at step 0: how 2 opens part 3 with the menu cursor cleared (unk8FF 0, unk901 0, unk900 from
   unk44C), how 1 opens part 0 at its step 6, any other value part 0 at its first step. */
void func_005CFAD0(NetF2Work *work, s32 how) {
    work->unk1 = 0;
    if (how != 2) {
        if (how != 1) {
            work->unkE = 0;
            work->unkF = 0;
            work->unk10 = 0;
            work->unk11 = 0;
            return;
        }
        work->unkE = 0;
        work->unkF = 6;
        work->unk10 = 0;
        work->unk11 = 0;
        return;
    }
    work->unkE = 3;
    work->unkF = 0;
    work->unk10 = 0;
    work->unk11 = 0;
    work->unk8FF = 0;
    work->unk900 = work->unk44C;
    work->unk901 = 0;
}

/* Opens part 3 of the screen at step 3 (how 0) or step 2 (otherwise, with the question up and unk4AF set), then
   asks func_00542840 to redraw and clears unk13F7. */
void func_005D1840(NetF2Work *work, s32 how) {
    if (how == 0) {
        work->unk1 = 0;
        work->unkE = 3;
        work->unkF = 3;
        work->unk10 = 0;
        work->unk11 = 0;
    } else {
        work->unk1 = 0;
        work->unkE = 3;
        work->unkF = 2;
        work->unk10 = 0;
        work->unk11 = 0;
        work->unk443 = 1;
        work->unk4AF = 1;
    }
    func_00542840(work);
    work->unk45D = 2;
    work->unk13F7 = 0;
}

/* Goes to the dialog screen (part 3): step 2 of its sub-part when how is 0, step 0 otherwise; closes the modal 0x4C. */
void goto_dialog_screen(NetF2Work *work, s32 how) {
    work->unk1 = 0;
    work->unkE = 3;
    if (how == 0) {
        work->unkF = 0;
        work->unk10 = 2;
    } else {
        work->unkF = 0;
        work->unk10 = 0;
    }
    func_00542840(work);
    request_modal_close_by_id_or_all_marker(0x4C);
    work->unk45B = 2;
}

void gs_free_texture_handle(s32 arg0) {
    u32 temp_a0;

    func_19D230(arg0 & 0xFFFF);
    temp_a0 = (u32) (arg0 & 0xFFFF0000) >> 0x10;
    if (temp_a0 != 0) {
        func_19D390(temp_a0);
    }
}

/* Enters the menu state 4: stops the scene effects, clears the overlay callbacks and the effect work, and sets D_0062E64A to 5. */
void menu_state4_enter(void) {
    func_1B4710();
    release_scene_model_motion_caches_and_mode3_service_candidate();
    clear_overlay_callback_pool();
    clr_eft_work();
    func_005BBB80();
    D_0062E64B[0] = 0;
    D_0062E64A[0] = 5;
    *(s32 *)0x86BD9C = 0;
}

/* Goes to step 2 of the message screen's first part. */
void msg_task_init_state2(NetF2Work *work) {
    func_005CFAB0();
    work->unk1 = 2;
    work->unkE = 0;
    work->unkF = 0;
    work->unk10 = 0;
    work->unk11 = 0;
}

/* Goes to step 9 of the message screen's first part. */
void msg_task_init_state9(NetF2Work *work) {
    work->unk1 = 9;
    work->unkE = 0;
    work->unkF = 0;
    work->unk10 = 0;
    work->unk11 = 0;
}
