/* GAME.BIN (File 1 only): the per-player status bytes the inventory screen shows. */

#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    u8 pad0[0xBA0];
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
void refresh_player_ui_status_bytes_from_actor_flags_candidate(s32 player) {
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
