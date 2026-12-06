// cc: mwcps2-3.0b38-030307 -O3 -str readonly
#include "common.h"
#include "options.h"
#include "task.h"
#include "game.h"
#include "object.h"
#include "message.h"
#include "gamedecl.h"

void initialize_seven_hundred_model_pointer_cache_slots_to_minus_one(void);
void initialize_sixty_four_motion_token_cache_slots_to_minus_one(void);
void func_001B0230(void);
void func_001B02B0(void);
void zero_global_motion_resource_stores_and_reset_id_map_candidate(void);
void func_001B1360(void);
void func_001B13D0(void);
void set_rgb_palette_entry_and_publish_opaque_color(s32 i);
void initialize_cached_render_mode_and_default_parameters(s32 i);
void clear_room_owned_entity_registry_and_pending_message_buffers(void);
void func_005BA390(void);

void func_005BA2B0(void) {
    initialize_seven_hundred_model_pointer_cache_slots_to_minus_one();
    initialize_sixty_four_motion_token_cache_slots_to_minus_one();
    zero_global_motion_resource_stores_and_reset_id_map_candidate();
    func_001B0230();
    func_001B02B0();
    func_001B1360();
    func_001B13D0();
    D_00306590.unk18 = 0;
    D_00306590.unk19 = 0;
    D_00306590.unk1A = 0;
    D_00306590.unk1C = 0;
    D_00306590.unk1E = 0;
    D_00306590.unk20 = 0;
    D_00306590.unk22 = 0;
    D_00306590.unk24 = 0;
    D_00306590.unk26 = 0;
    D_00306590.unk28 = 0;
    D_00306590.unk29 = 0;
    memset(&D_0048BF60, 0, 0xD4);
    func_005BA390();
    set_rgb_palette_entry_and_publish_opaque_color(0);
    initialize_cached_render_mode_and_default_parameters(0);
    flCompact();
    clear_room_owned_entity_registry_and_pending_message_buffers();
}
