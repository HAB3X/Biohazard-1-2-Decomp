/* BOTH GAMES | include > config_name_entry_decls.h */
#ifndef CONFIG_NAME_ENTRY_DECLS_H
#define CONFIG_NAME_ENTRY_DECLS_H

#include "common.h"
#include "netwk_config_list.h"

void spawn_menu_widgets_from_table(s32, s32, void *, s32);
void request_modal_close_by_id_or_all_marker(s8);
extern s32 gNetPad[], gNetPadPressed[], gNetPadRepeat[];

#endif
