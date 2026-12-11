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
void init_joined_room_frontend(void) {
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
void init_joined_room_live_counters(void) {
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

typedef struct RoomSlot {
    u16 id;
    u16 count;
    u8 pad4[10];
    u8 state;
    u8 padf[5];
    u32 flags;
    u8 pad18[0x15C - 0x18];
} RoomSlot;

typedef struct RoomStepWork {
    u8 pad0[0xC];
    s16 wanted;
    u8 padE;
    s8 step;
    s8 sub;
    s8 sub2;
    u8 pad12[0x456 - 0x12];
    s8 searching;
    u8 pad457[0x970 - 0x457];
    s32 retries;
} RoomStepWork;

extern RoomSlot PlazaInfo[];
extern u16 D_0062DCC2[];
extern s32 D_0062EAFC[];
extern u8 D_00306645[];
extern u8 D_003065A1[];

/* Picks the first open room that suits the player and moves to the next step; with none, counts down the retries. */
void select_first_eligible_open_room_or_fallback_empty_slot(RoomStepWork *w);
#ifdef NON_MATCHING   /* same instructions and control flow; 15 of 112 words differ, only registers (the loop pointer, flags, bit mask and counters sit in other registers) */
void select_first_eligible_open_room_or_fallback_empty_slot(RoomStepWork *w) {
    s32 i;
    s32 j;
    s32 found;
    u32 bits;
    RoomSlot *r;

    D_0062EAFC[0] = 0;
    w->searching = 1;
    for (i = 0; i < D_0062DCC2[0]; i++) {
        r = &PlazaInfo[i];
        if (r->state != 3) continue;
        if (D_00306645[0] != ((r->flags & 0xF00000) >> 20)) continue;
        if (r->flags & 0x20000) {
            if (D_003065A1[0] != 2) continue;
        } else if ((r->flags & 0x10000) && D_003065A1[0] == 2) {
            continue;
        }
        bits = r->flags & 0xFFF;
        found = 0;
        for (j = 0; j < r->count; j++) {
            if ((bits & 0xF) == w->wanted) {
                found = 1;
                break;
            }
            bits >>= 4;
        }
        if (found) continue;
        D_0062DCC0[0] = r->id;
        w->step = 2;
        w->sub = 0;
        w->searching = 0;
        return;
    }
    for (i = 0; i < D_0062DCC2[0]; i++) {
        r = &PlazaInfo[i];
        if (r->state == 1) {
            D_0062DCC0[0] = r->id;
            w->step = 3;
            w->sub = 0;
            w->searching = 0;
            return;
        }
    }
    if (--w->retries < 0) {
        w->step = 4;
        w->sub = 0;
        w->sub2 = 0;
        w->searching = 0;
    }
}
#endif
