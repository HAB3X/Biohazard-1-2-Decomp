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
void request_bank2_sound_remapped(f32 *pos, s32 a);
u8 *find_linked_interaction_proxy_kind_one_by_id_candidate(u8 id);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
void dispatch_linked_collision_proxy_callback_from_type_high_bit_candidate(u8 *proxy);

/* Starts the category-6 actor's link with the selected player: plays its sound and records the player in the
   linked proxy. */
void start_actor_category_six_selected_player(Thing *t) {
    u8 *proxy;
    CategorySixWork *w;

    w = (CategorySixWork *)((u8 *)t + 0x60);
    func_006AE930();
    request_bank2_sound_remapped(NULL, 0xB8);
    proxy = find_linked_interaction_proxy_kind_one_by_id_candidate(0);
    *(s32 *)(proxy + 0x44) = w->id;
    *(s32 *)(proxy + 0x48) = *(u8 *)0x48BF7D + 1;
    *(u8 **)(proxy + 0x34) = D_00476DD0 + *(u8 *)0x48BF7D * 0x10E0;
    proxy[0x3E] = proxy[0x31];
    PlayerFlag_Put(w->flag, 1, t->parts[12]);
    dispatch_linked_collision_proxy_callback_from_type_high_bit_candidate(proxy);
}
