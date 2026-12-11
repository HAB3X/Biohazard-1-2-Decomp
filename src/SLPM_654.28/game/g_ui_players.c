/* GAME.BIN (File 1 only): the per-player status bytes the inventory screen shows. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "uiscreen.h"

typedef struct {
    u8 pad0[0x1E2];
    u16 room;           /* 0x1E2: the room the player is in */
    u8 pad1E4[0xBA0 - 0x1E4];
    u32 status;         /* 0xBA0: the actor's status bits */
    u8 padBA4[0x10E0 - 0xBA4];
} PlayerRecord;

extern PlayerRecord D_00476DD0[];
extern u8 D_00720BC9[];     /* per player: the pose icon */
extern s8 D_00720BCD[];     /* per player: the health level */
extern s8 D_00720BD1[];     /* per player: the virus level */

s8 Player_GetHealthLevel(s32 player);
s8 Player_GetVirusLevel(s32 player);

/* Sets a player's pose icon, health level and virus level from the actor's status bits. */
void refresh_player_ui_status_bytes(s32 player) {
    PlayerRecord *rec;
    u32 flags;
    s32 pose;
    u8 health;

    rec = &D_00476DD0[player];
    flags = rec->status;
    if (flags & 0x4A0) {
        D_00720BCD[player] = 4;
        D_00720BC9[player] = 6;
    } else {
        if (flags & 2) {
            pose = 5;
            D_00720BC9[player] = pose;
        } else {
            pose = 0;
            if (flags & 1) {
                pose = 4;
                D_00720BC9[player] = pose;
            }
        }
        health = Player_GetHealthLevel(player);
        D_00720BCD[player] = health;
        if (pose == 0) {
            D_00720BC9[player] = health;
        }
    }
    D_00720BD1[player] = Player_GetVirusLevel(player);
}

extern u32 D_0023BE14;      /* how many players */
extern u8 D_0048BF7D[];     /* our player number */
extern u16 D_003065AC[];    /* the current room id */

s32 get_session_mode_byte(void);
s32 test_any_room_owner_by_session_mode(s32 player);

/* Rebuilds the menu's player list: our player first, then the others who are shown, 0xFF for the rest. */
void rebuild_visible_player_ui_list_with_local_player_first_candidate(void);
#ifdef NON_MATCHING   /* ours has 87 words against 89: the register order differs (the loop counter and record pointer are in other s registers), the second read of our player number is not repeated after the first store, and the first-slot count is folded */
void rebuild_visible_player_ui_list_with_local_player_first_candidate(void) {
    u32 i;
    s32 n;
    PlayerRecord *rec;

    n = 0;
    D_0023BFBC->players[n] = D_0048BF7D[0];
    refresh_player_ui_status_bytes(D_0048BF7D[0]);
    n++;
    for (i = 0; i < D_0023BE14; i++) {
        rec = &D_00476DD0[i];
        if (i == D_0048BF7D[0]) {
            continue;
        }
        if (get_session_mode_byte() == 1) {
            if (rec->status & 0x4A0) {
                if (rec->room == D_003065AC[0]) {
                    D_0023BFBC->players[n] = i;
                    refresh_player_ui_status_bytes(i);
                    n++;
                }
            } else if (test_any_room_owner_by_session_mode(i) == 1) {
                D_0023BFBC->players[n] = i;
                refresh_player_ui_status_bytes(i);
                n++;
            }
        } else if (rec->room == D_003065AC[0]) {
            D_0023BFBC->players[n] = i;
            refresh_player_ui_status_bytes(i);
            n++;
        }
    }
    while (n < 4) {
        D_0023BFBC->players[n] = 0xFF;
        n++;
    }
}
#endif
