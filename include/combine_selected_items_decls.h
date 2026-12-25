/* BOTH GAMES | include > combine_selected_items_decls.h */
#ifndef COMBINE_SELECTED_ITEMS_DECLS_H
#define COMBINE_SELECTED_ITEMS_DECLS_H

#include "common.h"
#include "map_view.h"
#include "object.h"
#include "ver.h"
#include "thing.h"
#include "options.h"
#include "uiscreen.h"
#include "sprite2d.h"
#include "actor_step.h"
#include "inventory_screens_f2.h"
#include "partner_ai.h"
#include "ui_page_cb.h"
#include "engine_sound_decls.h"
#include "game_flow_flags_and_messages_decls.h"
#include "menus_decls.h"
#include "shared_decls.h"
#include "menus_inventory_map_and_files_types.h"
#include "enemy_ai.h"
#include "game_player_decls.h"
#include "menus_collection_f1_decls.h"
#include "game_items_inventory_decls.h"
#include "enums/character.h"

extern volatile u8 D_00389742[];
void mark_own_items_changed(DrawObjFull *o);

#endif
