#include "common.h"
#include "game.h"
#include "object.h"
#include "options.h"
#include "gamedecl.h"

typedef struct {
    u8 type;
    u8 len;
    s8 idx;
    u8 unk3;
    u8 data[0x6C];
} NetMsg;
typedef struct {
    u8 type;
    u8 len;
    u8 unk2[2];
    s16 id;
    s8 on;
    u8 unk7[0x29];
} FlagMsg;
extern DrawObjFull D_00476DD0[8];
extern DrawObjFull D_00476DD0[];
s32 is_session_submode_1_or_2(void);
void func_001AF000(s32 to, NetMsg *m, s32 kind, s32 a3);
void send_or_apply_scenario_flag_owner_byte_update_candidate(s32 id, u8 on, s32 player);
void send_or_apply_scenario_flag_owner_byte_update_candidate(s32 id, u8 on, s32 player);

/* Records which player owns a scenario flag and, in a network game, tells the other players. */
void send_or_apply_scenario_flag_owner_byte_update_candidate(s32 id, u8 on, s32 player) {
    FlagMsg m;

    if (D_00476DD0[D_0048BF60.unk1D].unkBA0 & 0x1B0) {
        return;
    }
    if (is_session_submode_1_or_2() == 0) {
        D_0048BBE0[id] = player;
        return;
    }
    m.len = 8;
    m.on = on;
    m.type = 0;
    m.id = id;
    func_001AF000(5, (NetMsg *)&m, 0, 4);
    if (D_0048BBE0[id] != 0xFF) {
        D_0048BBE0[id] = player;
    }
}
