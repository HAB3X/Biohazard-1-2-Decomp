/* GAME.BIN (File 1 only): script ops on the actor-model mapping table and the extended flag bits. */

#include "common.h"

extern u8 D_00470930[];
extern u32 D_0048BFA0[];

u8 resolve_resource_byte_id_table32(u8 model);
u8 resolve_resource_byte_id_table16_00551650(u8 id);

/* Script command: sets one bit of the extended flag array. */
s32 script_op_set_extended_flag_bit(u32 *args) {
    u32 n = args[0];

    D_0048BFA0[n >> 5] |= 1 << (n & 0x1F);
    return 0;
}

/* Script command: clears flag 0x80 of an actor's mapping entry. */
s32 script_op_clear_actor_mapping_flag80(u32 *args) {
    u8 k = resolve_resource_byte_id_table32(args[0]);

    D_00470930[k] &= 0x7F;
    return 0;
}

/* Script command: clears flag 0x80 of an actor's alternate mapping entry. */
s32 script_op_clear_alternate_actor_mapping(u32 *args) {
    u8 k = resolve_resource_byte_id_table16_00551650(args[0]);

    D_00470930[k] &= 0x7F;
    return 0;
}

/* Script command: sets flag 0x80 of an actor's alternate mapping entry. */
s32 script_op_set_alternate_actor_mapping(u32 *args) {
    u8 k = resolve_resource_byte_id_table16_00551650(args[0]);

    D_00470930[k] |= 0x80;
    return 0;
}
