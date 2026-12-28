/* FILE 2 ONLY | include > append_item_icon_sprite_f2.h */
#ifndef APPEND_ITEM_ICON_SPRITE_F2_H
#define APPEND_ITEM_ICON_SPRITE_F2_H

#include "common.h"
#include "capcom/render_state.h"
#include "ver.h"
#include "thing.h"
#include "effect.h"
#include "uiscreen.h"
#include "object.h"
#include "actor_step.h"
#include "inventory_screens_f2.h"
#include "batch_gameplay_step.h"
#include "caterpillar_init_f1.h"
#include "gamedecl.h"
#include "engine_sound_decls.h"
#include "engine_text_decls.h"
#include "menus_inventory_map_and_files_decls.h"
#include "map_state.h"
#include "shared_decls.h"

typedef struct {
    u8 unk0[4];
    s32 texW;           /* 0x04 */
    u8 unk8[0x30];
    u32 tbp;            /* 0x38 */
    u32 cbp;            /* 0x3C */
    u8 unk40[0x10];
    s32 sprW;           /* 0x50 */
    u8 unk54[4];
    s32 sprX;           /* 0x58 */
    s32 sprY;           /* 0x5C */
    u32 depth;          /* 0x60 */
    s32 clutIndex;      /* 0x64 */
    u32 color;          /* 0x68 */
} ItemIconPicture;



u32 *append_gs_image_upload_dma_packet();

u32 *append_item_icon_sprite(ItemIconPicture *icon, u32 *p, u32 src, s32 shift);

#endif
