/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_mix.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define lbShop D_0062E75C
#define XM_lbShop D_0062E75C
#include "mh1/lobby.h"
#include "mh1/pl.h"
#include "mh1/em.h"
#include "mh1/ud.h"
#include "mh1/lbsys_g.h"
void Lb_shop_tag_init();
void Lb_shop_talk();
s8 Lb_talk_check_default();
int Lb_shop_move();
void Lbc_set_prim();
void NPCZoomInCameraCancel();
void cnWrap_SoundRequest();
void flMemset();
extern s32 shop_default_tag_00610A68[];
extern u8 *npc_dialog_table[];
extern s32 shopTbl[];
short Ud_item_num_ck3();
short Ud_item_num_ck();
int Ud_item_search_space();

extern s32 shop_mix_help[];
void lb_shop_put_shopHelp();
extern u8 D_2E8892[];
extern char *item_str[];
void *Item_preparation_get();
int Item_preparation_check_list();
char *strcpy();
void Lb_draw_square();
void Lb_put_button();
void Lb_put_itemIcon();
void Lb_put_itemRare();
void Lb_put_materialBase();
void Lb_put_materialItem();
void Lb_put_msg_type2();
void flfntLocate();
void flfntSetSize();
void font_print_ex();
void font_print_sp();
void font_set_palette();
int Equip_moji_color_rare();
extern u8 lb_shop_msg[];
extern char lit_359_00654D68[];
extern char lit_360_00654D70[];
extern u8 **item_exp;
extern s32 mix_shop_tbl[];
void *memset();
int Ud_item_search_space_();
extern void *Lb_mix_item_checkMax_p;
void Gold_add();
int Item_preparation();
extern s32 *pit_help_str_tbl[];

void Lb_mix_init_member(EMW *pl);
void lb_mix_init();
void Lb_mix();
int Lb_mix_item_checkMax(s32 id, s8 qty);
int lb_mix_select();
void lb_mix_put_itemDetail();
int lb_mix_checkItemMake(LB_MIXDATA *m, int result);
int lb_mix_makeMixList(s8 mode);
void lb_mix_tag_decide();
int lb_mix_item_select();
void lb_mix_decide();
void lb_mix_listIcon(int x, int y, int z, s16 n);
int CheckItemPrice(int id, int qty);
void Lb_shop_init();
int Lb_mix_item_checkMax_k();
int Lb_mix_item_checkMax_u(u16 id, s8 qty);
int lb_mix_checkItemMake_k();
int lb_mix_makeMixList_k();


/* can `qty` of item `id` be bought / is it held (mode 2) */
// src: MH1 0x00535240
void Lb_mix_init_member(EMW *pl) {
    lbShop.x1B = 0;
    Lb_shop_tag_init();
}

void lb_mix_init();

void Lb_mix();

int Lb_mix_item_checkMax(s32 id, s8 qty);

int lb_mix_select();

void lb_mix_put_itemDetail();

int lb_mix_checkItemMake(LB_MIXDATA *m, int result);

int lb_mix_makeMixList(s8 mode);

void lb_mix_tag_decide();

int lb_mix_item_select();

void lb_mix_decide();

void lb_mix_listIcon(int x, int y, int z, s16 n);

int CheckItemPrice();

void Lb_shop_init();

