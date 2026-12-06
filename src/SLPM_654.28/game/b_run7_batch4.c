/* GAME.BIN (File 1 only) */

#include "common.h"
#include "ver.h"
#include "thing.h"

extern Vec3 D_00476DD0;
void request_scenario_remapped_bank_two_sound_with_optional_position_candidate(f32 *pos, s32 a);

s32 script_op_sound_with_optional_position_candidate(s32 *args) {
    Vec3 p;
    s32 who;
    s32 sound = args[0];

    switch (args[1]) {
    case 0:
        request_scenario_remapped_bank_two_sound_with_optional_position_candidate(NULL, sound);
        break;
    case 1:
        who = args[2];
        if (who == 4) {
            who = *(u8 *)0x48BF7D;
        }
        request_scenario_remapped_bank_two_sound_with_optional_position_candidate((f32 *)((u8 *)&D_00476DD0 + who * 0x10E0 + 0x38), sound);
        break;
    case 2:
        p.x = args[2];
        p.y = args[3];
        p.z = args[4];
        request_scenario_remapped_bank_two_sound_with_optional_position_candidate(&p.x, sound);
        break;
    }
    return 0;
}

extern u8 D_0048C026;

void *ItemSlot_FindOwned(s16 id, s16 *who);
typedef struct {
    u8 pad[8];
    s16 maxCount;
} ItemInfoView;
ItemInfoView *ItemSlot_GetInfo(u8 i);
s32 ItemSlot_TestFlags(u8 item, s32 flag);
s32 is_idle(void);
void Item_TakeFromHolder(s16 id);

typedef struct {
    s8 used;
    u8 pad1;
    u8 item;
    u8 pad3[0x24 - 3];
    s16 count;
} OwnedSlot;

extern u8 D_0023BF7C;
