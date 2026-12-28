/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > kana_reset.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the kana-kanji engine's reset.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.".
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "common.h"

extern s32 dic_fd;
extern s32 lock_mode;
extern s32 dic_rw;
extern s32 entry2code;
extern s32 roman_japan;
extern s32 kana_buf_size;
extern s32 func_mode;
extern s32 D_0023C1B4;
extern s32 D_0023C1B8;
extern s32 im_state;
extern s32 D_0023C0F4;
extern s32 D_0023C0F8;
extern s32 D_0023C0FC;
extern s32 D_0023C100;
extern s32 D_0023C104;
extern s32 learn_on;
extern s32 gaku_mode;
extern s32 suji_mode;
extern s32 entry2upd;
extern s32 henkan_mode;
extern s32 ikkatsu_mode;
extern s32 cur_pos;
extern s32 cur_len;
extern s32 D_0023C11C;
extern s32 sel_job;
extern s32 mainupper;
extern s32 mainlower;
extern s32 page_top;
extern s32 freelist;
extern s32 temp_page;
extern s32 temp_top;
extern s32 temp_end;
extern s8 temp_updated;
extern s32 D_0023C168;
extern s32 kwin_len;
extern s32 top_kh;
extern s32 gun_num;
extern s32 gun_nkh;
extern s32 free_univ;
extern s32 pinpc_buf;
extern s32 qinpc_buf;
extern s32 cinpc_buf;
extern s32 einpc_buf;
extern s32 pkana_buf;
extern s32 ekana_buf;
extern s32 kana_len;
extern s32 p_ustr;
extern s32 e_ustr;
extern s32 D_0023C188;
extern s32 D_0023C184;
extern s32 old_temp;
extern s32 D_0023C138;
extern s32 old_suji;
extern u8 D_0023C108[2];
extern u8 D_00693CC0[];
extern u8 entbuf[];
extern u8 D_006A6C60[];
extern u8 D_006A6C90[];
extern u8 D_006A6DD0[];
extern u8 hchar[];
extern u8 header[];
extern u8 inpc_buf[];
extern u8 kana_buf[];
extern u8 kana_ustr[];
extern u8 mainindex[];
extern u8 meanbuf[];
extern u8 mem[];
extern u8 node_tab[];
extern u8 outbuf[];
extern u8 page_tab[];
extern u8 tango_buf[];
extern u8 temp_pages[];
extern u8 wdsbuf[];
extern u8 yomi_buf[];
extern u8 D_006907CE[];
extern void *hash_tab[80];

void *memset(void *, int, u32);
#ifdef VERSION_F1_US    /* in US File 1 the words after entry2code and roman_japan are variables of their own */
extern s32 D_us_006100F0;
extern s16 D_us_00610248;
#endif

/* Clears all of the typing engine's memory before it is set up: its settings, the dictionary's header, index and
   held pages, the short-term word list (the words the player picked lately), the typed text and every work area. The
   lobby runs it before the typing screens open (front-end set-up, the web browser's start, the preferences screen).
   No dictionary is open afterwards (func_mode FUNC_CLOSED).
   Code note: two values with no name of their own (the ones just after entry2code and roman_japan in memory) are set
   by reaching past the name before them; only that way are the values set in the game's order, so the code rebuilds
   the game's exact bytes. docs/KNOWN_FORMS.md has the forms that were tried.
   Name: worked out from what it does (MH1's symbol list has no function like it; the engine's own start-up is
   init_univmem and the like).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void reset_typing_engine(void) {
    s32 i;

#ifdef VERSION_F1_US    /* US File 1 sets the two the other way round */
    lock_mode = 1;
    dic_fd = -1;
#else

    /* The engine's settings and counters. Names are MH1's. Each D_ word is an engine value whose name and use are not
       known yet (MH1's list has no name for it either); each is set to 0. */
    dic_fd = -1;
    lock_mode = 1;
#endif
    dic_rw = 0x8002;
    entry2code = (s32)D_006907CE;
#ifndef VERSION_F1_US
    (&entry2code)[1] = 1;
#endif
#ifdef VERSION_F1_US
    D_us_00610248 = 0x4000;
#else
    *(s16 *)(&roman_japan + 1) = 0x4000;
#endif
#ifndef VERSION_F1_US
    roman_japan = 1;
#endif
    kana_buf_size = 0x24;
    func_mode = 0;
    D_0023C1B4 = 0;
    D_0023C1B8 = 0;
    im_state = 0;
    D_0023C0F4 = 0;
    D_0023C0F8 = 0;
    D_0023C0FC = 0;
    D_0023C100 = 0;
    D_0023C104 = 0;
    learn_on = 0;
    gaku_mode = 0;
    suji_mode = 0;
    entry2upd = 0;
    henkan_mode = 0;
#ifdef VERSION_F1_US    /* US File 1 sets these two after the zeroes */
    D_us_006100F0 = 1;
    roman_japan = 1;
#endif
    ikkatsu_mode = 0;
    /* The reading and word areas first, then the dictionary's areas: header, index, held pages, the links and index
       of the short-term list, and its pages. */
    memset(yomi_buf, 0, 80);
    memset(D_0023C108, 0, 2);
    memset(tango_buf, 0, 80);
    cur_pos = 0;
    cur_len = 0;
    D_0023C11C = 0;
    sel_job = 0;
    memset(header, 0, 0x400);
    mainupper = 0;
    mainlower = 0;
    memset(mainindex, 0, 0x1000);
    memset(page_tab, 0, 0x2878);
    page_top = 0;
    memset(node_tab, 0, 0x1000);
    freelist = 0;
    for (i = 79; i >= 0; i--) {
        hash_tab[i] = 0;
    }
    temp_page = 0;
    temp_top = 0;
    temp_end = 0;
    temp_updated = 0;
    memset(temp_pages, 0, 0x2000);
    /* The conversion's areas: the typed character places, the word work area and the engine's block memory. */
    memset(hchar, 0, 0x8C0);
    memset(entbuf, 0, 0xD8);
    memset(D_00693CC0, 0, 0x8C0);
    D_0023C168 = 0;
    memset(wdsbuf, 0, 0x400);
    kwin_len = 0;
    top_kh = 0;
    gun_num = 0;
    gun_nkh = 0;
    memset(mem, 0, 72000);
    free_univ = 0;
    /* The typing areas: letters typed, kana formed, reading codes, display codes and output text. */
    memset(inpc_buf, 0, 200);
    pinpc_buf = 0;
    qinpc_buf = 0;
    cinpc_buf = 0;
    einpc_buf = 0;
    memset(kana_buf, 0, 0x138);
    pkana_buf = 0;
    ekana_buf = 0;
    kana_len = 0;
    memset(kana_ustr, 0, 0x27);
    p_ustr = 0;
    e_ustr = 0;
    memset(meanbuf, 0, 0x130);
    memset(outbuf, 0, 0x98);
    memset(D_006A6DD0, 0, 0x64);
    D_0023C188 = 0;
    memset(D_006A6C90, 0, 0x138);
    memset(D_006A6C60, 0, 0x27);
    D_0023C184 = 0;
    old_temp = 0;
    D_0023C138 = 0;
    old_suji = 0;
}
