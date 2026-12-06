/* GAME.BIN (File 1 only): category six room transition start */

#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    s32 id;
    s32 flag;
} CategorySixWork;

extern u8 D_00476DD0[];

void func_006AE930(void);
void request_scenario_remapped_bank_two_sound_with_optional_position_candidate(f32 *pos, s32 a);
u8 *find_linked_interaction_proxy_kind_one_by_id_candidate(u8 id);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
void dispatch_linked_collision_proxy_callback_from_type_high_bit_candidate(u8 *proxy);

void start_actor_category_six_selected_player_room_transition_candidate(Thing *t) {
    u8 *proxy;
    CategorySixWork *w;

    w = (CategorySixWork *)((u8 *)t + 0x60);
    func_006AE930();
    request_scenario_remapped_bank_two_sound_with_optional_position_candidate(NULL, 0xB8);
    proxy = find_linked_interaction_proxy_kind_one_by_id_candidate(0);
    *(s32 *)(proxy + 0x44) = w->id;
    *(s32 *)(proxy + 0x48) = *(u8 *)0x48BF7D + 1;
    *(u8 **)(proxy + 0x34) = D_00476DD0 + *(u8 *)0x48BF7D * 0x10E0;
    proxy[0x3E] = proxy[0x31];
    PlayerFlag_Put(w->flag, 1, FIELD(t, u8, 0x100));
    dispatch_linked_collision_proxy_callback_from_type_high_bit_candidate(proxy);
}
