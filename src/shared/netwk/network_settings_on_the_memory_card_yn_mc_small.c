/* NETWK.BIN: short functions of the network settings on the memory card. */
#include "common.h"
#include "mh1/types.h"
#include "mh1/lbnet_proto.h"

int request_bank_zero_sound_event_two_candidate();
int request_bank_zero_sound_event_zero_candidate();
int request_bank_zero_sound_event_three_candidate();
int request_bank_zero_sound_event_one_candidate();

void request_network_menu_sound_event_two_first_entry(void) {
    request_bank_zero_sound_event_two_candidate();
}

void request_network_menu_sound_event_two_second_entry(void) {
    request_bank_zero_sound_event_two_candidate();
}

void request_network_menu_sound_event_zero_first_entry(void) {
    request_bank_zero_sound_event_zero_candidate();
}

void request_network_menu_sound_event_three(void) {
    request_bank_zero_sound_event_three_candidate();
}

void request_network_menu_sound_event_one(void) {
    request_bank_zero_sound_event_one_candidate();
}

void eft26_e(void) {
    request_bank_zero_sound_event_zero_candidate();
}

void return_without_network_frontend_audio_initialization(void) {
}

int func_005D10B0(void);

extern u8 D_0064C674[], D_0064C675[], D_00687714[], D_00687718[];
extern s32 D_0068770C[], D_0064C658[];
extern void (*D_0064C654[])(void);
void service_six_phase_legacy_blob_chunk_controller(void);

s32 async_request_begin(s32 a, s32 b) {
    if (D_0064C674[0] == 0) {
        D_0068770C[0] = a;
        D_00687714[0] = 0;
        memset(D_00687718, 0, 0x180);
        D_0064C658[0] = b;
        D_0064C674[0] = 1;
        D_0064C654[0] = service_six_phase_legacy_blob_chunk_controller;
        D_0064C675[0] = 0;
        return 0;
    }
    return -1;
}

extern u8 D_00687714[], D_00687718[];

s32 cnLBS_Get_FileDownloadInfo(u8 *count, u8 **list) {
    *count = D_00687714[0];
    *list = D_00687718;
    return 0;
}

// src: MH1 0x005AD7E0 (the same code as cnLBS_LogoutLobbyServer, other symbols)
int func_005D0F80(int arg0) {
    int slot = __cnetSub_Set_BgProcess(1, 0, arg0);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = func_005D10B0();
        return slot;
    }
    return -1;
}

int GetRecvData8();
int GetRecvData32();
void _cnet_Return_CallBack();
extern s8 D_0064C69C[];
extern u8 recv_work[];
extern s32 D_0068770C[];
typedef struct { u32 size; u32 unk4; u32 base; } NetPiece;

void func_005D0FF0(void) {
    s32 i;
    NetPiece *e = (NetPiece *)D_00687718;
    u8 n;

    if (D_0064C69C[0] == 0) {
        s32 p;
        u32 base;
        u32 size;

        p = GetRecvData8(&n, recv_work);
        D_00687714[0] = n;
        for (i = 0; i < n; e++, i++) {
            p = GetRecvData32(e, p);
        }
        base = D_0068770C[0];
        e = (NetPiece *)D_00687718;
        size = 0;
        for (i = 0; i < n; i++, e++) {
            e->base = base + size;
            base = e->base;
            size = e->size;
        }
    }
    _cnet_Return_CallBack(0);
}
