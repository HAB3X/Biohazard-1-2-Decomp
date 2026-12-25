// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > ime_nm.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the functions of MH1's ime_nm.c that Outbreak has,
   from typing romaji to registering words.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/ime_nm.c; MH1's names stay, in the symbol lists too.
   Build: every finished function here compiles to the game's bytes; the draft under NON_MATCHING do not yet.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.".
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "capcom/types_4.h"

typedef long long s64;
typedef unsigned long long u64;
#include "access/ime_types.h"

extern HCHAR hchar[80];
extern u64 wdsbuf[128];
extern u8 kana_ustr[39];

extern KANA kana_buf[39];
extern u16 inpc_buf[100];
extern u16 *cinpc_buf, *qinpc_buf, *pinpc_buf;
extern KANA *ekana_buf, *pkana_buf;
extern u8 rmtype[256];
extern int dic_rw, dic_fd;

void change_kind();
int kouho_makedisp();
void free_khmemlist();
void free_mem();
KH *kh_followed();
KH *kh_skip();
int meantosjis();
int dic_newlearn();
struct WD *raw_newwd();
int dic_tmptouroku();
void strncpy();
void clear_prevwd();
void kh_learn();
void prev_learn();
void add_prevwd();
int api_funcent();
void free_hchar();
int ask_sjis2jis();
u16 to_zenkaku(u16 code);
int to_hankaku(u8 *out, u16 code);
int can_daku();
int can_handaku();
int to_ucode();
int setmean(u16 *, u16, int);
int dic_getgaku();
void init_univmem();
void init_hchar();
void init_edit0();
int g2jodo();
int getbit(s16);
int is_shift(u16 c);
int close_dic();
void init_page();
void init_temp();
int open_dic();
int read_head();
int read_index();
void set_dicname();
int flush_head();
void flush_temp();
void flush_pages();
int main_snssyn();
int tmp_snssyn();
int main_getsyn();
int tmp_getsyn();
int set_entid_tab();
int set_synref();
int exist_synref();
int get_entid_tab();
u8 *load_page();
u8 *load_temp();
void get1wd();
void getallwd();
u8 *ins_wds();
int getkbuflen();
void getkbuf();
void clear_allrtime();
void clear_rtime();
int get_maxtime();
void shift_temp();
void update_nowtmp();
void update_nowpage();
int update_entid_rtime();
int max_rtime();
u8 *end_page();
void shiftpage();
int newwdlen();
int updwdlen();
void set_record();
void upd_record();
void set_entry2();
void init_entid_tab();
int srch_page();
int ask_strncmp();
int calc_pulen();
int page_fix();
int prefix();
int free_entid_tab();
int chk_entry2();
int delwd();
extern int henkan_mode, ikkatsu_mode;
int FAskRom_Open(u8 *name, s32 mode);
int FAskRom_Close();
void init_page_tab();
int write_page();
int read_page();
int write_temp();
int read_temp();
void reset_temp();
void init_node_tab();
void init_hash_tab();
void page_gc();
int hashfunc();
void setkbuf();
int setkbuflen();
int iskanji();
void clear_hchar();
void free_hchar_one();
void free_chmemlist();
void free_bsmemlist();
BS *alloc_bsmem();
int bs_check();
int ch_check();
int is_num();
int is_alpha();
int is_alphanum();
int is_paren();
int is_jisknj();
int is_jiskig();
int is_kanji();
CH *make_chmem();
void hchar_addchmem();
int dic_snssyn();
int dic_getsyn();
int dic_freeentid();
int is_kata();
int muhenkan();
void *srch_pword();
PWM *pword_list(int pos, int end, int cls, int form);
int not_bhead();
int is_kuten();
PWM *alloc_pwmem();
void free_pwmemlist();
CH *alloc_chmem();
KH *alloc_khmem();
KL *alloc_klmem();
void free_klmemlist();
BS *make_bsmem();
void hchar_addbsmem();
int dic_get1num();
int dic_getallnum();
int dic_get1wd();
int dic_getallwd();
u16 kh_priority();
KH *null_kouho();
KH *get_kouholist();
void free_kouholists();
void all_kouho();
int inc_gun();
int kstrncpy();
void kh_mergesort();
KH *raw_kouho();
KH *kh_endof();
void kh_append_init();
int kh_merge_getone();
int exist_kouho();
int kh_length();
int kh_count();
KH *take_kouho();
void kouho_set_num();
int jiritu_makedisp();
int next_gun();
int back_gun();
int is_jis(u16 c);
int shiftlen(u16 x);
int sstrtom();
void *alloc_mem();
int bs_point();
void bs_ctd();
int calc_point();
int ignore_syn();
int setu_point();
void bs_prefix();
int setu_match();
int to_roman();
int ToUpper();
u8 *getrda1();
u8 *getrda2();
int add_kana_buf();
int bytesin_kana_buf();
int count_byte_kana_buf();
int get_kouhostr();
int syn_2to3();
void wd_learn();
u8 *select_tostr();
u8 *select_subtostr();
void init_kouho();
extern int roman_japan;
extern CH null_chmem;
u8 pluswd[243] = {
    0x00, 0x01, 0x02, 0xC3, 0x02, 0xE9, 0x02, 0xEA, 0x02, 0xEB, 0x02, 0xEC, 0x02, 0xED, 0x02, 0xAB,
    0x02, 0xAD, 0x02, 0xAF, 0x02, 0xB1, 0x02, 0xB3, 0x02, 0xC3, 0x02, 0xE8, 0x02, 0xA4, 0x03, 0xB7,
    0xE9, 0x02, 0xC3, 0x02, 0xC3, 0x03, 0xE9, 0xA4, 0x02, 0xC9, 0x03, 0xEC, 0xC9, 0x04, 0xEC, 0xC9,
    0xE2, 0x02, 0xBD, 0x02, 0xC8, 0x02, 0xA8, 0x02, 0xB5, 0x02, 0xB7, 0x02, 0xB9, 0x02, 0xBB, 0x03,
    0xBB, 0xE8, 0x03, 0xBB, 0xEB, 0x03, 0xBB, 0xEC, 0x03, 0xBB, 0xED, 0x02, 0xAE, 0x03, 0xAE, 0xE8,
    0x03, 0xAE, 0xEB, 0x03, 0xAE, 0xEC, 0x03, 0xAE, 0xED, 0x02, 0xA6, 0x03, 0xA6, 0xC0, 0x04, 0xA6,
    0xC0, 0xC3, 0x04, 0xA6, 0xC0, 0xED, 0x03, 0xA6, 0xC7, 0x04, 0xA6, 0xC7, 0xB7, 0x05, 0xA6, 0xC7,
    0xB7, 0xE7, 0x04, 0xA6, 0xC7, 0xB9, 0x03, 0xA6, 0xCA, 0x04, 0xA6, 0xCA, 0xE9, 0x03, 0xA6, 0xCB,
    0x03, 0xAB, 0xC3, 0x03, 0xAB, 0xED, 0x03, 0xB1, 0xEC, 0x02, 0xE1, 0x02, 0xC3, 0x02, 0xC3, 0x02,
    0xDD, 0x03, 0xDD, 0xA4, 0x04, 0xDD, 0xAB, 0xC3, 0x04, 0xDD, 0xAB, 0xED, 0x03, 0xDD, 0xAF, 0x04,
    0xDD, 0xB1, 0xEC, 0x02, 0xC4, 0x02, 0xE2, 0x03, 0xB7, 0xE7, 0x03, 0xB3, 0xED, 0x02, 0xA2, 0x03,
    0xAC, 0xE9, 0x03, 0xB5, 0xA4, 0x03, 0xB5, 0xC3, 0x03, 0xB5, 0xE9, 0x03, 0xB5, 0xEA, 0x03, 0xB5,
    0xEB, 0x03, 0xB5, 0xEC, 0x02, 0xC3, 0x02, 0xC7, 0x02, 0xCB, 0x02, 0xDF, 0x03, 0xAB, 0xEA, 0x03,
    0xAB, 0xE9, 0x03, 0xB9, 0xEC, 0x03, 0xB7, 0xA4, 0x04, 0xB7, 0xAB, 0xC3, 0x04, 0xB7, 0xAB, 0xED,
    0x03, 0xB7, 0xAF, 0x04, 0xB7, 0xB1, 0xEC, 0x03, 0xEC, 0xE8, 0x03, 0xEC, 0xEB, 0x03, 0xEC, 0xEC,
    0x03, 0xEC, 0xED,
};
int bs_prefer();
void unify_bsmem();
void first_kouho();
NODE **srch_node();
NODE *alloc_node();
void free_node();
u8 *alloc_record();
void clear_entid_tmp();
void clear_entid_tmpall();
int tmpoffset();

extern NODE *hash_tab[80];
extern int temp_page;

#define ELEN(p) (((p)[0] + ((p)[1] << 8)) & 0xFFFF)

extern SYNR entbuf;     /* the entry the dictionary lookups fill */

u8 *select_tostr(void);

u8 *select_subtostr(int arg0, int n);

void kh_learn(int pos, int len, KH *kh, BS *list);

void prev_learn(KH *kh);

void wd_learn(int pos, int end);

void clear_prevwd(void);

void add_prevwd(int pos, int len, KH *kh, int cont);

WD *raw_newwd(int pos, int len, KH *kh);

void init_edit0(void);

void trans_roman(u8 *out, int start, int cnt, int mode);

int roman_makedisp(int pos, int n, u16 *buf, int flag);

int FAskRom_Open(u8 *name, s32 mode);

int FAskRom_Close(void);

u16 to_zenkaku_spec(int c);

int ext_jis(int c, u16 hi);

int can_daku(int c);

int can_handaku(int c);

int getbit(s16 n);

int g2jodo(int c);

int goku_connect(int a, int b, int c);

int setu_end(int a0, int flag);

int main_snssyn(u8 *key, int len0, SRCH *r);

int set_synref(u8 *ent, SYN *out, int n, int *maxv);

int exist_synref(SYN *p, SYN *e);

int main_getsyn(u8 *key, int len0, SRCH *r);

int dic_get1wd(s64 id, int a, int b, u8 *out);

void get1wd(u8 *ent, int a, int b, int *best, int out, int tag);

int dic_getallwd(s64 id, int a, int b, int buf, int *out);

void getallwd(u8 *ent, int a, int b, int *cnt, int *pos, int buf, int tag);

u8 *ins_wds(u8 *p, u8 *rt, int len, int total);

int dic_learn(u64 id, u16 code, u64 *list, int n);

void clear_rtime(u8 *ent);

void clear_allrtime(u64 *list, int n);

int max_rtime(u8 *ent);

int dic_touroku(WD *w);

u8 *end_page(u8 *p);

void shiftpage(u8 *from, u8 *end, int d);

int delwd(u8 *ent, WD *w);

int dic_tmptouroku(WD *w);

int dic_newlearn(WD *w, u64 *list, int n);

int dic_getgaku(void);

int dic_get1num(u8 *s, int len, u8 *out);

int dic_getallnum(u8 *s, int len, u8 *out, int *cnt);

int ask_strncmp(u8 *a, u8 *b, int n);

void set_dicname(u8 *name);

int open_dic(void);

int close_dic(void);

void init_page(void);

int read_head(void);

int flush_head(void);

int read_index(void);

int chk_entry2(u8 *key, int len);

void set_entry2(u8 *key, int len);

int srch_page(u8 *key);

int page_fix(int page, u8 *key);

int calc_pulen(int page, u8 *key);

int prefix(u8 *a, u8 *b, int n);

void init_page_tab(void);

int write_page(PAGE *p);

int read_page(PAGE *p);

u8 *load_page(int id);

void update_nowpage(void);

void flush_pages(void);

void init_entid_tab(void);

int set_entid_tab(int a, int b, int c, int rt);

int get_entid_tab(unsigned long id, int *b, int *c, int *rt);

int get_maxtime(int *ids, int n);

int update_entid_rtime(int *ids, int n, int rt);

int free_entid_tab(unsigned int id);

void clear_entid_tmpall(int pg);

void clear_entid_tmp(int v);

void init_temp(void);

void flush_temp(void);

void init_node_tab(void);

void init_hash_tab(void);

void reset_temp(void);

int hashfunc(u8 *key);

NODE *alloc_node(void);

void free_node(NODE *n);

u8 *alloc_record(int len);

void page_gc(void);

int tmpoffset(u8 *p);

u8 *load_temp(int off);

int read_temp(void);

int write_temp(void);

int newwdlen(WD *w);

int updwdlen(WD *w);

void set_record(u8 *r, int len, WD *w, int rt);

void upd_record(u8 *r, int add, WD *w, int rt);

int tmp_snssyn();

/* Looks a reading (the kana typed for a word) up in the short-term word list: the words the player picked lately,
   which the engine learns and saves in the dictionary file. The list is indexed by a hash table: 80 short lists
   (slots), and a small number worked out from the reading picks the slot to search. Each slot's entries are kept in
   order. The engine runs it during a conversion. In: `key`, `len`, the reading; `r`, where to put what was found.
   Out: 1 when found, 0 when not.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00243E80
int tmp_getsyn(u8 *key, int len, SRCH *r) {
    NODE *n;
    u8 *e;
    s16 klen;
    int c;

    e = 0;
    /* Step 1. Start at the hash table slot for this reading. */
    n = hash_tab[hashfunc(key)];
    /* Step 2. Walk the slot's entries. Same letters and same length: found. An entry that sorts after the reading: it
       is not there. */
    while (n != 0) {
        e = n->rec;
        klen = e[2];
        c = ask_strncmp(e + 3, key, klen);
        if (c == 0) {
            if (klen == (s16)len) {
                break;
            }
        } else if (c > 0) {
            r->off = -1;
            return 0;
        }
        n = n->next;
    }
    /* Step 3. Report the entry and its place, or "not found". */
    if (n == 0) {
        r->off = -1;
        return 0;
    }
    r->page = 0;
    r->off = tmpoffset(e);
    r->ent = e;
    return 1;
}

void shift_temp(int off);

void update_nowtmp(void);

int setkbuflen(u8 *p);

void setkbuf(u8 *src, u8 *dst);

int getkbuflen(u8 *p, u8 *end);

void getkbuf(u8 *dst, u8 *src, u8 *end);

int iskanji(int c);

void init_hchar(void);

void clear_hchar(HCHAR *h);

void free_hchar(int from, int to, int keep);

void free_hchar_one(HCHAR *h, int keep);

void henkan(int start, int end, int mode, int pref);

int muhenkan(int pos, int end);

int ch_check(int pos, int end);

CH *make_chmem(int pos, SYNR *r);

void add_dummy_chmem(int pos, int len, u8 kind);

int bs_check(int pos, int end);

BS *make_bsmem(int pos, int end, CH *ch);

void hchar_addbsmem(int pos, BS *list);

void unify_bsmem(int pos, int len);

u8 pword[1536] = {
    0xA6, 0x05, 0x02, 0x00, 0xA6, 0x01, 0x04, 0x00, 0xA6, 0x04, 0x06, 0x00, 0xA6, 0x07, 0x08, 0x00,
    0xA6, 0x08, 0x08, 0x01, 0xA6, 0x09, 0x0A, 0x00, 0xA6, 0x0A, 0x0A, 0x01, 0xA6, 0x02, 0x0C, 0x00,
    0x80, 0x05, 0x01, 0x00, 0x81, 0x06, 0x01, 0x01, 0x88, 0x04, 0x01, 0x01, 0x8D, 0x07, 0x01, 0x01,
    0x8D, 0x08, 0x01, 0x01, 0xA7, 0x01, 0x01, 0x01, 0xA7, 0x04, 0x01, 0x01, 0xAA, 0x01, 0x0E, 0x01,
    0xAA, 0x04, 0x10, 0x02, 0xAA, 0x07, 0x12, 0x03, 0xAA, 0x08, 0x12, 0x01, 0xAA, 0x09, 0x14, 0x05,
    0xAA, 0x0A, 0x14, 0x01, 0xAA, 0x02, 0x16, 0x07, 0xAA, 0x05, 0x18, 0x08, 0xA7, 0x0B, 0x1A, 0x09,
    0xA7, 0x07, 0x08, 0x0A, 0xA7, 0x08, 0x08, 0x01, 0xA7, 0x09, 0x0A, 0x0C, 0xA7, 0x0A, 0x0C, 0x0D,
    0x88, 0x07, 0x01, 0x00, 0x88, 0x08, 0x01, 0x01, 0x8F, 0x07, 0x01, 0x01, 0x8F, 0x08, 0x01, 0x01,
    0x88, 0x09, 0x01, 0x00, 0x88, 0x0A, 0x01, 0x01, 0x88, 0x02, 0x01, 0x00, 0xA9, 0x05, 0x1C, 0x01,
    0xA9, 0x01, 0x0E, 0x02, 0xA9, 0x04, 0x10, 0x03, 0xA9, 0x07, 0x12, 0x04, 0xA9, 0x08, 0x12, 0x01,
    0xA9, 0x09, 0x14, 0x06, 0xA9, 0x0A, 0x14, 0x01, 0xA9, 0x02, 0x16, 0x08, 0x80, 0x01, 0x01, 0x00,
    0xE9, 0x00, 0x01, 0x01, 0xEA, 0x00, 0x1E, 0x01, 0x8D, 0x04, 0x21, 0x02, 0xC0, 0x00, 0x04, 0x03,
    0x8D, 0x01, 0x0C, 0x04, 0x81, 0x01, 0x01, 0x00, 0xC1, 0x00, 0x01, 0x01, 0xAC, 0x05, 0x23, 0x01,
    0xAC, 0x01, 0x04, 0x02, 0xAC, 0x04, 0x06, 0x03, 0xAC, 0x07, 0x08, 0x04, 0xAC, 0x08, 0x08, 0x01,
    0xAC, 0x09, 0x0A, 0x06, 0xAC, 0x0A, 0x0A, 0x01, 0xAC, 0x02, 0x0C, 0x08, 0x80, 0x04, 0x01, 0x00,
    0x8B, 0x04, 0x01, 0x01, 0xFA, 0x00, 0x01, 0x01, 0x81, 0x04, 0x01, 0x00, 0x80, 0x07, 0x01, 0x00,
    0x80, 0x08, 0x01, 0x01, 0x8D, 0x05, 0x01, 0x01, 0x8B, 0x07, 0x08, 0x01, 0x8B, 0x08, 0x08, 0x01,
    0x8B, 0x09, 0x0A, 0x03, 0x81, 0x07, 0x01, 0x00, 0x81, 0x08, 0x01, 0x01, 0xDA, 0x00, 0x25, 0x01,
    0x80, 0x09, 0x01, 0x00, 0x80, 0x0A, 0x01, 0x01, 0xCC, 0x00, 0x28, 0x01, 0x8D, 0x09, 0x0A, 0x02,
    0xCA, 0x00, 0x2A, 0x01, 0xCB, 0x00, 0x2D, 0x01, 0x81, 0x09, 0x01, 0x00, 0x81, 0x0A, 0x01, 0x01,
    0xF7, 0x00, 0x01, 0x01, 0x80, 0x02, 0x01, 0x00, 0x8B, 0x01, 0x01, 0x01, 0x8B, 0x0A, 0x1C, 0x01,
    0xDB, 0x00, 0x31, 0x02, 0xF5, 0x00, 0x33, 0x03, 0x81, 0x02, 0x01, 0x00, 0x82, 0x01, 0x01, 0x00,
    0x89, 0x03, 0x01, 0x01, 0xEB, 0x00, 0x01, 0x01, 0xFB, 0x00, 0x01, 0x01, 0xDC, 0x00, 0x35, 0x01,
    0xB2, 0x01, 0x37, 0x02, 0xB2, 0x04, 0x39, 0x03, 0xB2, 0x05, 0x39, 0x01, 0xB2, 0x07, 0x3B, 0x05,
    0xB2, 0x08, 0x3B, 0x01, 0x90, 0x01, 0x3D, 0x07, 0x90, 0x04, 0x3D, 0x01, 0xB2, 0x09, 0x3D, 0x01,
    0xB2, 0x0A, 0x3D, 0x01, 0x90, 0x0B, 0x3F, 0x01, 0x90, 0x07, 0x42, 0x02, 0x90, 0x08, 0x42, 0x01,
    0x90, 0x09, 0x45, 0x04, 0x90, 0x0A, 0x48, 0x05, 0xB2, 0x02, 0x31, 0x10, 0x8A, 0x03, 0x01, 0x00,
    0x82, 0x04, 0x01, 0x00, 0x82, 0x05, 0x01, 0x01, 0x89, 0x01, 0x01, 0x01, 0x89, 0x04, 0x01, 0x01,
    0xCD, 0x00, 0x01, 0x01, 0xDD, 0x00, 0x0E, 0x01, 0x89, 0x0A, 0x0C, 0x02, 0x8A, 0x01, 0x01, 0x00,
    0x8A, 0x04, 0x01, 0x01, 0x8A, 0x0A, 0x0C, 0x01, 0x82, 0x07, 0x01, 0x00, 0x82, 0x08, 0x01, 0x01,
    0x89, 0x06, 0x01, 0x01, 0xAB, 0x01, 0x4B, 0x01, 0xAB, 0x04, 0x4B, 0x01, 0xAB, 0x0A, 0x4D, 0x01,
    0xAB, 0x07, 0x50, 0x02, 0xAB, 0x08, 0x50, 0x01, 0xAB, 0x09, 0x53, 0x04, 0xAB, 0x0B, 0x56, 0x05,
    0xE7, 0x00, 0x04, 0x08, 0x89, 0x07, 0x08, 0x09, 0x89, 0x08, 0x08, 0x01, 0x89, 0x09, 0x0A, 0x0B,
    0x8A, 0x06, 0x01, 0x00, 0x9C, 0x04, 0x01, 0x01, 0x8A, 0x07, 0x08, 0x01, 0x8A, 0x08, 0x08, 0x01,
    0x8A, 0x09, 0x0A, 0x03, 0x82, 0x09, 0x01, 0x00, 0x82, 0x0A, 0x01, 0x01, 0x89, 0x02, 0x01, 0x01,
    0x91, 0x01, 0x01, 0x01, 0x91, 0x04, 0x01, 0x01, 0x89, 0x0B, 0x1A, 0x01, 0x91, 0x0B, 0x1A, 0x01,
    0x91, 0x07, 0x08, 0x03, 0x91, 0x08, 0x08, 0x01, 0x91, 0x09, 0x0A, 0x05, 0x91, 0x0A, 0x0C, 0x06,
    0x8A, 0x02, 0x01, 0x00, 0xEC, 0x00, 0x01, 0x01, 0x8A, 0x0B, 0x1A, 0x01, 0x82, 0x02, 0x01, 0x00,
    0x92, 0x0A, 0x59, 0x01, 0x92, 0x07, 0x5B, 0x01, 0x92, 0x04, 0x5E, 0x01, 0x92, 0x01, 0x62, 0x02,
    0x92, 0x05, 0x66, 0x04, 0x93, 0x04, 0x69, 0x01, 0x93, 0x01, 0x6D, 0x01, 0x93, 0x07, 0x72, 0x03,
    0x93, 0x08, 0x72, 0x01, 0x92, 0x08, 0x76, 0x09, 0x92, 0x09, 0x79, 0x01, 0x92, 0x06, 0x7D, 0x0B,
    0xED, 0x00, 0x01, 0x00, 0x83, 0x01, 0x01, 0x00, 0x94, 0x07, 0x01, 0x01, 0x94, 0x08, 0x01, 0x01,
    0x96, 0x03, 0x01, 0x01, 0x96, 0x07, 0x1C, 0x01, 0x96, 0x08, 0x1C, 0x01, 0x96, 0x04, 0x80, 0x03,
    0x96, 0x01, 0x83, 0x04, 0x96, 0x05, 0x12, 0x05, 0x96, 0x09, 0x86, 0x06, 0xF6, 0x00, 0x89, 0x07,
    0x94, 0x09, 0x04, 0x08, 0xCE, 0x00, 0x06, 0x09, 0xAF, 0x08, 0x08, 0x0A, 0xAF, 0x09, 0x0A, 0x0B,
    0xAF, 0x0A, 0x0A, 0x01, 0x94, 0x01, 0x0C, 0x0D, 0x8E, 0x07, 0x01, 0x00, 0x95, 0x07, 0x01, 0x01,
    0x95, 0x08, 0x01, 0x01, 0x97, 0x07, 0x01, 0x01, 0xDE, 0x00, 0x14, 0x01, 0x8E, 0x04, 0x8B, 0x02,
    0x97, 0x04, 0x8D, 0x01, 0x95, 0x09, 0x04, 0x04, 0xCF, 0x00, 0x06, 0x05, 0x8E, 0x01, 0x0C, 0x06,
    0x95, 0x01, 0x0C, 0x01, 0x98, 0x01, 0x0C, 0x01, 0x83, 0x04, 0x01, 0x00, 0x83, 0x05, 0x01, 0x00,
    0x87, 0x05, 0x01, 0x01, 0x88, 0x05, 0x01, 0x01, 0xB1, 0x03, 0x8F, 0x01, 0xB1, 0x07, 0x91, 0x01,
    0xB1, 0x08, 0x91, 0x01, 0xB1, 0x04, 0x94, 0x03, 0xB1, 0x01, 0x98, 0x04, 0xB1, 0x05, 0x9C, 0x05,
    0xB1, 0x09, 0x9F, 0x06, 0x83, 0x07, 0x01, 0x00, 0x83, 0x08, 0x01, 0x01, 0xD5, 0x00, 0xA3, 0x01,
    0x83, 0x09, 0x01, 0x00, 0x83, 0x0A, 0x01, 0x01, 0xD0, 0x00, 0x01, 0x01, 0xD2, 0x00, 0xA5, 0x01,
    0x8E, 0x05, 0x01, 0x00, 0x97, 0x05, 0x01, 0x01, 0xC3, 0x00, 0x01, 0x01, 0xD1, 0x00, 0x01, 0x01,
    0x99, 0x04, 0x39, 0x01, 0x9A, 0x01, 0xA7, 0x01, 0x99, 0x07, 0x3B, 0x03, 0x99, 0x08, 0x3B, 0x01,
    0xD3, 0x00, 0xA5, 0x05, 0x83, 0x02, 0x01, 0x00, 0xAF, 0x04, 0x01, 0x01, 0xC2, 0x00, 0x01, 0x01,
    0xFC, 0x00, 0x01, 0x01, 0xD9, 0x00, 0xAA, 0x01, 0xEE, 0x00, 0xA5, 0x02, 0x84, 0x01, 0x01, 0x00,
    0x8E, 0x08, 0x01, 0x01, 0x97, 0x08, 0x01, 0x01, 0x9B, 0x03, 0x01, 0x01, 0xEF, 0x00, 0x01, 0x01,
    0xF0, 0x00, 0xAD, 0x01, 0x9B, 0x07, 0x1C, 0x02, 0x9B, 0x08, 0x1C, 0x01, 0x9B, 0x04, 0x80, 0x04,
    0x9B, 0x01, 0x83, 0x05, 0xD4, 0x00, 0xAF, 0x06, 0x9B, 0x05, 0x12, 0x07, 0x9B, 0x09, 0x86, 0x08,
    0x9B, 0x06, 0x37, 0x09, 0xAD, 0x0B, 0xB2, 0x01, 0xAD, 0x05, 0xB5, 0x02, 0xAD, 0x01, 0xB8, 0x03,
    0xAD, 0x04, 0xBB, 0x04, 0xAD, 0x07, 0xBE, 0x05, 0xAD, 0x08, 0xBE, 0x01, 0xAD, 0x09, 0xC1, 0x07,
    0xAD, 0x0A, 0xC1, 0x01, 0xB0, 0x05, 0xC4, 0x12, 0xDF, 0x00, 0x28, 0x13, 0x8E, 0x09, 0x04, 0x14,
    0x98, 0x09, 0x04, 0x01, 0xB0, 0x01, 0x04, 0x01, 0xB0, 0x04, 0x06, 0x17, 0xE0, 0x00, 0x06, 0x01,
    0xB0, 0x07, 0x08, 0x19, 0xB0, 0x08, 0x08, 0x01, 0xB0, 0x09, 0x0A, 0x1B, 0xB0, 0x0A, 0x0A, 0x01,
    0xB0, 0x02, 0x0C, 0x1D, 0x84, 0x04, 0x01, 0x00, 0x8E, 0x06, 0x01, 0x01, 0xC4, 0x00, 0x01, 0x01,
    0xFD, 0x00, 0x01, 0x01, 0x84, 0x07, 0x01, 0x00, 0x84, 0x08, 0x01, 0x01, 0x9C, 0x07, 0x01, 0x01,
    0x9C, 0x08, 0x01, 0x01, 0x84, 0x09, 0x01, 0x00, 0x84, 0x0A, 0x01, 0x01, 0x9C, 0x09, 0x01, 0x01,
    0xF1, 0x00, 0x01, 0x01, 0xF2, 0x00, 0x35, 0x01, 0x84, 0x02, 0x01, 0x00, 0xC8, 0x00, 0x01, 0x01,
    0xFE, 0x00, 0x01, 0x01, 0xD6, 0x00, 0xC6, 0x01, 0xD7, 0x00, 0xC8, 0x02, 0xE8, 0x00, 0xCA, 0x03,
    0xE1, 0x00, 0x01, 0x00, 0x85, 0x01, 0x01, 0x00, 0xD8, 0x00, 0x01, 0x01, 0xE2, 0x00, 0xCC, 0x01,
    0x85, 0x04, 0x01, 0x00, 0x85, 0x07, 0x01, 0x00, 0x85, 0x08, 0x01, 0x01, 0xC5, 0x00, 0x01, 0x00,
    0x85, 0x09, 0x01, 0x00, 0x85, 0x0A, 0x01, 0x01, 0xAE, 0x01, 0xCF, 0x01, 0xAE, 0x08, 0x10, 0x02,
    0xAE, 0x04, 0x12, 0x03, 0xAE, 0x09, 0x86, 0x04, 0xAE, 0x07, 0x39, 0x05, 0xE3, 0x00, 0x28, 0x00,
    0x85, 0x02, 0x01, 0x00, 0x86, 0x01, 0x01, 0x00, 0x9D, 0x07, 0x1C, 0x01, 0x9D, 0x08, 0x1C, 0x01,
    0x9E, 0x04, 0x39, 0x03, 0x9E, 0x0B, 0x39, 0x01, 0x9E, 0x02, 0xA7, 0x01, 0x9E, 0x07, 0x3B, 0x06,
    0x9E, 0x08, 0x3B, 0x01, 0x9E, 0x09, 0xD2, 0x01, 0x9E, 0x01, 0x3D, 0x09, 0x9E, 0x0A, 0x3D, 0x01,
    0xE4, 0x00, 0xC6, 0x0B, 0x86, 0x04, 0x01, 0x00, 0xA8, 0x01, 0x01, 0x01, 0xA8, 0x04, 0x01, 0x01,
    0xF8, 0x00, 0x01, 0x01, 0xA8, 0x0B, 0x1A, 0x01, 0xA8, 0x07, 0x08, 0x02, 0xA8, 0x08, 0x08, 0x01,
    0xA8, 0x09, 0x0A, 0x04, 0xA8, 0x0A, 0x0C, 0x05, 0x86, 0x07, 0x01, 0x00, 0x86, 0x08, 0x01, 0x01,
    0x86, 0x09, 0x01, 0x00, 0x86, 0x0A, 0x01, 0x01, 0xF9, 0x00, 0x01, 0x01, 0x86, 0x02, 0x01, 0x00,
    0xE5, 0x00, 0x01, 0x01, 0xC9, 0x00, 0x01, 0x00, 0xE6, 0x00, 0x04, 0x01, 0x8C, 0x0B, 0x01, 0x00,
    0xF3, 0x00, 0x01, 0x01, 0x9F, 0x07, 0x59, 0x01, 0x9F, 0x08, 0x59, 0x01, 0xA0, 0x07, 0x5B, 0x01,
    0xA0, 0x04, 0x5E, 0x01, 0xA0, 0x01, 0x62, 0x02, 0xA0, 0x05, 0x66, 0x04, 0xA1, 0x04, 0x69, 0x01,
    0xA1, 0x01, 0x6D, 0x01, 0xA1, 0x07, 0x72, 0x03, 0xA1, 0x08, 0x72, 0x01, 0xA0, 0x08, 0x76, 0x09,
    0xA0, 0x09, 0x79, 0x01, 0xA0, 0x06, 0x7D, 0x0B, 0xC6, 0x00, 0x06, 0x0E, 0x87, 0x01, 0x01, 0x00,
    0xA2, 0x03, 0x39, 0x01, 0xA2, 0x07, 0xD5, 0x01, 0xA2, 0x08, 0xD5, 0x01, 0xA2, 0x04, 0xD8, 0x03,
    0xA2, 0x01, 0xDC, 0x04, 0xA2, 0x05, 0xE0, 0x05, 0xA2, 0x09, 0xE3, 0x06, 0xA3, 0x01, 0x0A, 0x08,
    0xA3, 0x04, 0x0A, 0x01, 0xA3, 0x0B, 0xE7, 0x01, 0xA3, 0x07, 0xEA, 0x02, 0xA3, 0x08, 0xEA, 0x01,
    0xA3, 0x09, 0xED, 0x04, 0xA3, 0x0A, 0xF0, 0x05, 0x87, 0x04, 0x01, 0x00, 0x87, 0x07, 0x01, 0x00,
    0x87, 0x08, 0x01, 0x01, 0x8C, 0x07, 0x01, 0x01, 0x8C, 0x08, 0x01, 0x01, 0x87, 0x09, 0x01, 0x00,
    0x87, 0x0A, 0x01, 0x01, 0x8C, 0x09, 0x01, 0x01, 0xA4, 0x01, 0x01, 0x01, 0xA4, 0x04, 0x01, 0x01,
    0xA4, 0x0B, 0x1A, 0x01, 0xA4, 0x07, 0x08, 0x02, 0xA4, 0x08, 0x08, 0x01, 0xA4, 0x09, 0x0A, 0x04,
    0xA4, 0x0A, 0x0C, 0x05, 0x87, 0x02, 0x01, 0x00, 0x8C, 0x0A, 0x01, 0x01, 0x88, 0x01, 0x01, 0x00,
    0xF4, 0x00, 0x01, 0x01, 0xC7, 0x00, 0x01, 0x00, 0x84, 0x06, 0x01, 0x00, 0x85, 0x06, 0x01, 0x01,
    0x86, 0x06, 0x01, 0x01, 0xA5, 0x07, 0x01, 0x01, 0xA5, 0x08, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00,
};
extern s16 pwordmap[];       /* per first kana: the number of its group's first entry in pword */
extern s16 pwordmap_next[];      /* the same list one place on: pwordmap_next[i] is the next group's first entry */
void *srch_pword(u8 *key, int n, int *hit);
/* Finds which ending the typed kana start with, in the engine's built-in table of endings (pword: small words like
   "wa" or "ni" and verb endings). Each entry is 4 bytes: its word kind (noun, verb and so on, as a number), which
   spelling of that kind it is (a verb's past or plain ending, say), where its kana are in the list of ending kana
   (pluswd), and a link to a longer ending that starts the same way.
   The table is grouped by first kana; each group is searched from its last entry to its first. It runs while the
   player turns typed kana into kanji: henkan (the conversion) calls it through fl_check. In: `key`, `n`, the typed
   kana and how many; `hit`, where to put how many kana were compared at most. Out: the entry; 0 when none fits; -1
   when the kana ran out part-way and the game converts as the player types (HENKAN_AS_TYPED: more kana may come).
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void *srch_pword(u8 *key, int n, int *hit) {
    int best = 1;
    u8 *p;
    u8 *pat;
    u8 *s;
    int m;
    int left;
    u8 *lo;
    int len;
    int c = *key;
    u8 idx;

    /* Step 1. Only kana have a group (kana codes start at 0xA0; lower codes are letters and signs). */
    if (c < 0xA0) {
        *hit = 1;
        return 0;
    }
    /* Step 2. Find the group for the first kana. */
    idx = (c & 0xFF) - 0xA0;
    p = pword + pwordmap_next[idx] * 4 - 4;
    lo = pword + pwordmap[idx] * 4;
    /* Step 3. For each entry, compare its remaining letters with the typed ones. All its letters matched: found. A
       letter differs: next entry. The typed kana ran out first: while the player types, give up with -1 (more kana may
       come); otherwise go on to the next entry. */
    for (; p >= lo; p -= 4) {
        s = key + 1;
        left = n - 1;
        pat = pluswd + p[2];
        len = 1;

        m = *pat++ - 1;

        for (;;) {
            if (m == 0) {
                if (best < len) {
                    best = len;
                }
                *hit = best;
                return p;
            }
            if (left == 0) {
                if (henkan_mode >= HENKAN_AS_TYPED) {
                    return (u8 *)-1;
                }
                break;
            }
            len++;
            if (*pat != *s) {
                if (best < len) {
                    best = len;
                }
                break;
            }
            s++;
            pat++;
            left--;
            m--;
        }
    }
    *hit = best;
    return 0;
}

PWM *pword_list(int pos, int end, int a2, int a3);

int not_bhead(int c);

int is_kuten(int c);

void first_kouho(int pos, int len);

void init_kouho(int idx, int flag);

void all_kouho(void);

KH *get_kouholist(BS *b);

void free_kouholists(KL *l);

KH *null_kouho(int len);

int kstrncpy(u8 *dst, u8 *src, int n);

KH *raw_kouho(int pos, int len, int mode);

void kh_mergesort(int pos, KL *list);

int kh_merge_getone(KL *list);

void kh_append_init(int pos, KH *k);

int exist_kouho(u8 *s, int n);

KH *kh_skip(KH *k);

KH *kh_followed(KH *k);

KH *kh_endof(KH *k);

int kh_count(KH *k);

int kh_length(KH *k);

KH *take_kouho(KH *k, int n);

void kouho_set_num(int n, u8 *out);

int kouho_makedisp(int pos, int len, KH *k, u16 *buf);

int jiritu_makedisp(KH *k, u16 *buf);

int inc_gun(KH *k);

int next_gun(int disp, int wrap);

int back_gun(int disp, int wrap);

int is_kanji(int c);

void change_kind(u16 *p, int n, int kind);

int sstrtom(u16 *out, u8 *s, int kind);

int to_ucode(int x);

int is_jisknj(int c);

int is_jiskig(int x);

int meantosjis(u16 *src, u8 *dst, int n);

int ask_sjis2jis(int c);

void init_univmem(void);

void *alloc_mem(void);

void free_mem(void *p);

CH *alloc_chmem(void);

BS *alloc_bsmem(void);

PWM *alloc_pwmem(void);

KH *alloc_khmem(void);

KL *alloc_klmem(void);

void free_pwmemlist(PWM *p);

void free_chmemlist(CH *c);

void free_bsmemlist(BS *b);

void free_khmemlist(KH *k);

void free_klmemlist(KL *l);

int bs_prefer(int pos, int end, int len);

int calc_point(int pos, BS *b, BS *next);

int bs_point(BS *b, int pos, int end);

void bs_prefix(int pos);

void bs_ctd(BS *b, int pos, int end);

int ignore_syn(BS *b);

int setu_point(BS *b, BS *n);

u16 kh_priority(BS *b, int v);

int is_alphanum(int c);

int is_num(int c);

int is_alpha(int c);

int is_paren(int c);

int to_roman(u16 *src, int n, u16 *out, int *cnt);

int ToUpper(int c);

u8 *getrda2(u16 *a, u16 *b);

u8 *getrda1(u16 *a, u16 *b);

int add_kana_buf(u8 *s);

int bytesin_kana_buf(KANA *a, KANA *b);

int count_byte_kana_buf(int a, int n);

int api_funcent(int *req);

int get_kouhostr(u8 *a, u8 *b);

int syn_2to3(int n);

/* Puts a clause into a list that is kept in order of length, longest first, so the engine tries long clauses first.
   hchar_addbsmem uses it each time the player converts.
   (A clause is one chunk of a sentence that is converted as a unit: a word with its endings.) MH1's name: "ins" is
   insert, "bsmem" a clause record. In: `list`, the list; `n`, the clause. Out: the list's first entry.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static BS *ins_bsmem(BS *list, BS *n)
{
    BS *cur;
    BS *prev;
    int len;

    len = n->len;
    if (list == 0 || list->len < len) {
        n->next = list;
        return n;
    }
    cur = list->next;
    prev = list;
    while (cur != 0) {
        if (cur->len < len) {
            break;
        }
        prev = cur;
        cur = cur->next;
    }
    prev->next = n;
    n->next = cur;
    return list;
}

/* Works out how far the clause at `pos` should stretch when it is joined with the clauses after it that found no word.
   The third step of henkan (the conversion of typed kana into kanji) uses it each time the player converts. It walks
   clause by clause from `pos` towards `end` while each clause has no list of choices of its own or only the stand-in
   kind CLS_KANJI (the kind given to a clause no dictionary word fits). MH1's name: "concat" is join, "bslen" a clause
   length. Out: 0 when the first clause is a real one (nothing to join); the joined length when the walk reached
   `end`; the joined length plus the next clause's length when the walk stopped at a real clause before `end` (that
   clause is swallowed too); -1 when a place has no clause length yet.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int concat_bslen(int pos, int end)
{
    int n;
    HCHAR *h;
    int c;

    c = 0;
    h = &hchar[pos];
    n = 0;
    while (pos < end) {
        c = h->clause_len;
        if (c == 0) {
            return -1;
        }
        if (h->bs != 0 && h->bs != (BS *)-1 && h->bs->cls != CLS_KANJI) {
            break;
        }
        n += c;
        pos += c;
        h += c;
    }
    if (n == 0 || pos >= end) {
        return n;
    }
    return n + c;
}

/* Finds the endings that can start at each typed kana from `pos` to `end` (srch_pword, the search of the table of
   endings) and keeps the answer with that kana, so pword_list (which lists the endings found) can use it later. Kana
   already looked up are skipped. It is the first step of henkan, the conversion of typed kana into kanji, so it runs
   each time the player converts. It stops early when the search says more kana must be typed first.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void fl_check(int pos, int end)
{
    void *found;
    int hit;
    HCHAR *h;
    int n;
    u8 *p;

    n = end - pos;
    h = &hchar[pos];
    p = kana_ustr + pos;
    while (n > 0) {
        if (h->endings == -1) {
            found = srch_pword(p, n, &hit);
            if (found == (void *)-1) {
                return;
            }
            h->ending_reach = hit;
            h->endings = (int)found;
        }
        p++;
        n--;
        h++;
    }
}

/* Finds the words that could start at one place in the typed text, and files them with that place (hchar[pos].ch),
   for henkan (the conversion of typed kana into kanji) to build clauses from. It runs each time the player converts.
   Runs of digits, letters, symbols and already-converted text each count as one ready-made word; kana are looked up
   in the dictionary at every possible length. Each ready-made word gets a word kind: CLS_NUMBER for digits,
   CLS_PLAIN for letters, brackets and katakana, CLS_SYMBOL for a symbol, CLS_KANJI for converted text ending in a
   kanji.
   In: `pos`, the place; `end`, where the typed text ends. Out: 1 when words were filed; 0 when nothing can be decided
   yet (in the conversion that runs as the player types, HENKAN_AS_TYPED, a run that reaches the end may still grow);
   -1 when the dictionary has nothing for these kana.
   Step map: 1 what kind of character starts here; 2 ready-made words; 3 the first dictionary look-up; 4 look-ups at
   every shorter length.
   Code note: the sizes of some working values and the order the dictionary's answers are listed in are chosen only so
   the code rebuilds the game's exact bytes; the game works the same.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 main/ime/ime_nm.c ch_check
int ch_check(int pos, int end) {
    HCHAR *h;
    u32 len;
    char *p;
    u8 kind;
    u32 n;
    u32 e;
    s32 i;
    char c;
    u8 cls;
    char *q;

    /* Step 1. Nothing left: nothing to do. */
    len = end - pos;
    if (len == 0) {
        return 0;
    }
    p = (char *)kana_ustr + pos;
    h = &hchar[pos];
    kind = 0;
    /* A digit: the word is the whole run of digits. */
    if (is_num((u8)*p)) {
        kind = CLS_NUMBER;
        for (n = 1; n < len; n++) {
            if (!is_num((u8)p[n])) {
                break;
            }
        }
        if (henkan_mode >= HENKAN_AS_TYPED && n >= len) {
            return 0;
        }
        goto dic;
    }
    /* A letter: the word is the whole run of letters and digits. */
    if (is_alpha((u8)*p)) {
        kind = CLS_PLAIN;
        for (n = 1; n < len; n++) {
            if (!is_alphanum((u8)p[n])) {
                break;
            }
        }
        if (henkan_mode >= HENKAN_AS_TYPED && n >= len) {
            return 0;
        }
        goto dic;
    }
    /* A bracket, or another half-width symbol: a word of one character. */
    if (is_paren((u8)*p)) {
        if (henkan_mode >= HENKAN_AS_TYPED && len < 2) {
            return 0;
        }
        e = 1;
        n = 1;
        kind = CLS_PLAIN;
        goto loop;
    }
    c = *p;
    if (c && *(u8 *)p < 0xA0) {
        if (henkan_mode >= HENKAN_AS_TYPED && len < 2) {
            return 0;
        }
        e = 1;
        n = 1;
        kind = CLS_SYMBOL;
        goto loop;
    }
    /* Step 2. Text that is not kana (a zero in the kana list): a run of plain characters, of katakana, or of
       already-converted characters is filed as one ready-made word. Plain and katakana runs get CLS_PLAIN. Only an
       already-converted run takes its class from its last character: CLS_KANJI for a kanji, CLS_SYMBOL for a symbol,
       CLS_PLAIN for anything else. */
    if (c == 0 && (kana_buf[pos].ch & 0xFF00) == 0) {
        for (i = pos + 1; i < end; i++) {
            if (kana_buf[i].ch & 0xFF00) {
                break;
            }
        }
        cls = CLS_PLAIN;
        goto dummy;
    }
    if (c == 0 && is_kata(kana_buf[pos].ch, 0)) {
        for (i = pos + 1; i < end; i++) {
            if (!is_kata(kana_buf[i].ch, 1)) {
                break;
            }
        }
        cls = CLS_PLAIN;
    dummy:
        if (henkan_mode >= HENKAN_AS_TYPED && i == end) {
            return 0;
        }
        add_dummy_chmem(pos, i - pos, cls);
        return 1;
    }
    if (*p == 0) {
        i = pos + 1;
        p++;
        for (; i < end; i++, p++) {
            if (*p != 0) {
                break;
            }
        }
        if (is_jisknj(kana_buf[i - 1].ch)) {
            cls = CLS_KANJI;
        } else if (is_jiskig(kana_buf[i - 1].ch)) {
            cls = CLS_SYMBOL;
        } else {
            cls = CLS_PLAIN;
        }
        goto dummy;
    }
    n = 1;
dic:
    /* Step 3. Measure the kana from here to the next non-kana, and ask the dictionary whether any word starts with
       them. */
    q = p;
    for (e = 0; e < len; e++) {
        if (*q++ == 0) {
            break;
        }
    }
    switch (dic_snssyn((u8 *)p, (s16)e, &entbuf)) {
    /* The dictionary needs more kana to decide. */
    case 2:
        if (henkan_mode < HENKAN_AS_TYPED) {
            goto loop;
        }
        return 0;
    /* A word was found. If the run of digits or letters found in step 1 is at least as long, drop the word
       (dic_freeentid) and keep the run. Otherwise file the word, and try every shorter length below it. */
    case 1:
        if (kind && entbuf.len <= (s32)n) {
            dic_freeentid(entbuf.id);
            e = n;
            h->partial = entbuf.partial;
            goto loop;
        }
        hchar_addchmem(pos, make_chmem(pos, &entbuf));
        h->partial = entbuf.partial;
        e = entbuf.len - 1;
        goto loop;
    /* Nothing found: a digit or letter run still stands as a word; otherwise mark this place as hopeless. */
    case 0:
    case -1:
    case -2:
    case -3:
    default:
        if (kind) {
            e = n;
            goto loop;
        }
        h->ch = (void *)-1;
        return -1;
    }
loop:
    /* Step 4. Try every length from the longest down to the run's own length, filing each word the dictionary knows.
       The run itself is filed as a ready-made word at its own length. */
    while (e >= n) {
        if (kind && e == n) {
            add_dummy_chmem(pos, n, kind);
        }
        if (dic_getsyn((u8 *)p, (s16)e, &entbuf) == 1) {
            if (h->partial == -1) {
                h->partial = entbuf.partial;
            }
            hchar_addchmem(pos, make_chmem(pos, &entbuf));
        }
        e--;
    }
    return 1;
}

/* Files every clause of a list with one place in the typed text (hchar[i].bs), keeping that place's list in order of
   length, longest first. bs_check runs it once for each word found at the place. In: `i`, the place; `n`, the
   clauses.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void hchar_addbsmem(s32 i, BS *n) {
    BS *head = hchar[i].bs;

    while (n != 0) {
        BS *next = n->next;

        head = ins_bsmem(head, n);
        n = next;
    }
    hchar[i].bs = head;
}

int muhenkan(int pos, int end);

/* Builds the list of clauses that could start at one place in the typed text (hchar[pos].bs), for henkan (the
   conversion of typed kana into kanji, which runs each time the player converts) to choose from: one set from each word
   found there, and one from the text left as it is. In: `pos`, the place; `end`, where the text ends. Out: 1 when the
   list is built; 0 when it had to be thrown away because the endings after a word are not known yet (more typing
   needed); -1 when memory ran out.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 main/ime/ime_nm.c bs_check
int bs_check(int pos, int end)
{
    HCHAR *h;
    CH *c;
    BS *r;
    BS *r2;
    BS *b;

    /* Step 1. For each word that starts here, build the clauses it can form with the endings that follow, and file
       them. */
    h = &hchar[pos];
    c = h->ch;
    if (c != (CH *)-1) {
        while (c != 0) {
            r = make_bsmem(pos, end, c);
            if (r == (BS *)-1) {
                if (h->bs != 0) {
                    free_bsmemlist(h->bs);
                    h->bs = 0;
                }
                return 0;
            }
            if (r != 0) {
                hchar_addbsmem(pos, r);
            }
            c = c->next;
        }
    }
    /* Step 2. The same for the text taken as it is, with no word. */
    r2 = make_bsmem(pos, end, &null_chmem);
    if (r2 == (BS *)-1) {
        if (h->bs != 0) {
            free_bsmemlist(h->bs);
            h->bs = 0;
        }
        return 0;
    }
    if (r2 != 0) {
        hchar_addbsmem(pos, r2);
    }
    /* Step 3. No clause at all: make one stand-in clause (kind CLS_KANJI, the kind for a clause no word fits) covering
       the characters up to the next place where a clause can start (muhenkan: "no conversion"). */
    if (h->bs == 0) {
        if ((b = alloc_bsmem()) == 0) {
            return -1;
        }
        b->len = muhenkan(pos, end);
        b->cls = CLS_KANJI;
        b->form = 0;
        b->pw = 0;
        b->score = 0;
        b->carried = 0;
        b->next = 0;
        h->bs = b;
        return 1;
    }
    return 1;
}

/* Scores how well two neighbouring clauses go together when one of them is a joining word, for choosing between
   possible conversions. setu_point (the scoring of a clause pair) runs it for each pair of clauses the conversion
   weighs, each time the player converts. A bonus of 15 or 20 (0xF and 0x14
   below) is given when the other clause's grammar class suits the joining word's form. In: `a`, the joining word's
   form (0 to 8); `b`, the other clause's grammar class; `c`, its form, or 0xFF for none; `base`, the score so far;
   `extra`, an amount added only with a bonus. Out: `base` with no bonus, otherwise base + bonus + extra.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 main/ime/ime_nm.c setu_match
int setu_match(a, b, c, base, extra)
int a;
u8 b;
u8 c;
int base;
int extra;
{
    int r;

    r = 0;
    /* One case for each form of joining word; each lists the grammar classes that suit it. The numbers are the
       dictionary's own classes; nothing in the game or in MH1 names them. */
    switch (a & 0xFF) {
    case 0:
        if ((b >= 0x14 && b <= 0x19) || b == 0x32) {
            r = 0xF;
        }
        break;
    case 1:
        if (b == 0x1A) {
            r = 0xF;
        }
        break;
    case 2:
        if (b == 0x1B || b == 0x1C) {
            r = 0x14;
        }
        break;
    case 3:
        if (b == 0x1F || b == 0x38) {
            r = 0x14;
        }
        break;
    case 4:
        if (b == 0x16) {
            r = 0x14;
        }
        break;
    case 5:
        if (c == 0xFF) {
            if (b > 0 && b < 0xE) {
                r = 0xF;
            }
        } else if ((b >= 0x80 && b < 0x8C && c == 4) || (b == 0xD && c == 0)) {
            r = 0xF;
        }
        break;
    case 6:
        if (b >= 0x14 && b < 0x1A) {
            r = 0xF;
        } else if (b == 0x1F || b == 0x38) {
            r = 0x14;
        }
        break;
    case 7:
        if (b == 0x1D) {
            r = 0xF;
        }
        break;
    case 8:
        if ((b >= 0x14 && b <= 0x19) || (b > 0 && b < 0xE)) {
            r = 0x14;
        }
        break;
    }
    /* No bonus leaves the score as it was. */
    if (r == 0) {
        return base;
    }
    return extra + (base + r);
}

/* Adds a word to the typing engine's user dictionary, or updates the entry when its reading is already there. It runs
   when the typing engine is asked to add a word (api_touroku, requests 30 and 31,
   which the game never sends). In: `w`,
   the word and its reading. Out: 3 when stored; -3 when no dictionary is open; -6 when it was opened read-only (open
   mode 0x8000: it can be read but not changed); -5 when the dictionary page has no room left.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 main/ime/ime_nm.c dic_touroku
int dic_touroku(WD *w)
{
    u8 *base;
    s16 klen;
    u8 *e;
    int c;
    u8 *end;
    u8 buf[0x50];
    int isnew;
    int need;

    isnew = 1;
    /* Step 1. A dictionary must be open and writable. */
    if (dic_fd == -1) {
        return -3;
    }
    if (dic_rw == 0x8000) {
        return -6;
    }
    /* Step 2. Load the page of the dictionary where this reading belongs (entries are kept in order). */
    strncpy(buf, w->yomi, w->len);
    buf[w->len] = 0;
    base = load_page(srch_page(buf));
    end = end_page(base);
    e = base;
    /* Step 3. Walk the page's entries to the reading's place, noting whether it is already there. */
    while (e < end) {
        klen = e[2];
        c = ask_strncmp(e + 3, buf, klen);
        if (c == 0) {
            if (klen == w->len) {
                isnew = 0;
                break;
            }
        } else if (c > 0) {
            break;
        }
        e += ELEN(e);
    }
    /* Step 4. Work out how much room is needed, and check the page has it: a page holds 1,024 bytes (0x400), of which
       0x3FE can hold entries; the last two hold the end mark. */
    if (isnew != 0) {
        need = newwdlen(w);
    } else {
        need = updwdlen(w);
    }
    if ((u32)(base + 0x3FE - need) < (u32)end) {
        return -5;
    }
    /* Step 5. A new reading: open a gap and write a new entry; a reading under 3 kana is also noted in a quick index. A
       known reading: make room after it and update the entry, marking it as the most recently used. */
    if (isnew != 0) {
        shiftpage(e, end + 2, need);
        set_record(e, need, w, 0);
        if (w->len < 3) {
            set_entry2(buf, w->len);
        }
    } else {
        shiftpage(e + ELEN(e), end + 2, need);
        upd_record(e, need, w, max_rtime(e) + 1);
    }
    /* Step 6. Forget what was remembered about entries' places, and write the page back. */
    init_entid_tab();
    update_nowpage();
    return 3;
}

/* Packs one character of the text shown while typing into one or two display codes (numbers from 0 to 0xFFFF that
   the typing screen draws from). It runs each time the typed line is redrawn (roman_makedisp, sstrtom). Each code holds
   the character, or half of it, with marks in its upper part: `kind` (how the character is drawn, such as plain or
   highlighted) and a width mark. In: `out`, where to write; `c`, the character; `kind`.
   Out: how many codes were written.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int setmean(u16 *out, u16 c, int kind) {
    u16 k;

    k = (kind & 0xFFFF) << 12;
    /* A character in the two-byte Shift-JIS code: two codes, marked 0x300 when it shows at half width and 0x700 at
       full width. */
    if (is_shift(c) != 0) {
        if (shiftlen(c) == 1) {
            k |= 0x300;
        } else {
            k |= 0x700;
        }
    /* A character in the JIS table: two codes, marked 0x500. Three rare hiragana (JIS 0x2474 to 0x2476: "vu" and the
       small "ka" and "ke") are swapped for their katakana forms. */
    } else if (is_jis(c) != 0) {
        k |= 0x500;
        if (c == 0x2474) {
            c = 0x2574;
        }
        if (c == 0x2475) {
            c = 0x2575;
        }
        if (c == 0x2476) {
            c = 0x2576;
        }
    /* A one-byte character (a Latin letter, a digit or a half-width kana): one code. */
    } else {
        out[0] = k | (c & 0xFF);
        return 1;
    }
    /* The first code holds the character's first byte; the second its second byte, with 0x100 added to the mark. */
    out[0] = k | (c >> 8);
    out[1] = (k + 0x100) | (c & 0xFF);
    return 2;
}

/* Moves an entry of the short-term word list (the words the player picked lately) out of a page that is about to be
   reused, into free space in the current page, and makes the list's index point at the new copy. The engine runs it
   while it makes room in the list. In: `off`, the entry's place (its page number times 4,096 plus its place in the
   page).
   It runs when the engine learns a confirmed word (dic_learn) and needs room.
   Code note: the order of the steps that work out the page number is chosen only so the code rebuilds the game's
   exact bytes; the game works the same.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 main/ime/ime_nm.c shift_temp
void shift_temp(s32 off)
{
    int pg;
    s32 len;
    u8 *src;
    u8 *dst;
    u8 *old;
    NODE *nd;
    u8 key[0x50];

    /* Only entries outside the current page need moving. */
    if (temp_page != (pg = (s16)(off >> 12))) {
        /* Load the entry and get room for a copy. */
        old = src = load_temp(off);
        len = ELEN(src);
        dst = alloc_record(len);
        if (pg != temp_page) {
            /* Find the entry in the list by its reading. If the list still points at it: point it at the copy, copy
               the bytes, blank the old one and forget its remembered place. */
            pg = (s16)src[2];
            strncpy(key, src + 3, pg);
            key[(s16)pg] = 0;
            srch_node(key, pg, &nd);
            if (nd->rec == src) {
                nd->rec = dst;
                while (len-- != 0) {
                    *dst++ = *src++;
                }
                old[2] = 0;
                clear_entid_tmp(off);
            }
        }
    }
}

int ask_jis2sjis(u16 c);

/* Turns a character's number in the Japanese standard table (JIS: a row and a cell, each 0x21 to 0x7E) into the
   two-byte code used in the game's text (Shift-JIS), for the typed text shown on screen. (A byte is one
   number from 0 to 0xFF; a JIS or Shift-JIS character takes two.) It runs as the typed kana are turned into text
   (trans_roman, api_Rstrconv, meantosjis). In: `c`, the JIS number.
   Out: the Shift-JIS code, or 0 when `c` is outside the table.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int ask_jis2sjis(u16 c)
{
    int w;
    int lo;
    u32 hi;
    u8 a;
    u8 b;

    w = (u16)c;
    lo = (u8)c;
    hi = (u8)(w >> 8);
    /* Step 1. Both the row and the cell must be between 0x21 and 0x7E. */
    if (w < 0x2121 || w > 0x7E7E) {
        return 0;
    }
    a = c;
    if (a < 0x21 || a >= 0x7F) {
        return 0;
    }
    /* Step 2. Shift-JIS packs two JIS rows into one first byte: odd rows use the lower half of the second byte's
       range, even rows the upper half. */
    a = lo + 0x1F;
    /* Code note: the row number is cut to one byte a second time only so the code rebuilds the game's exact bytes. */
    if ((u8)hi & 1) {
        b = hi >> 1;
    } else {
        b = hi >> 1;
        a += 0x5E;
        b--;
    }
    /* Step 3. The second byte skips the value 0x7F. */
    if (a >= 0x7F) {
        a++;
    }
    /* Step 4. The first byte goes in one of two ranges, which leaves room for one-byte characters between them. */
    if (b < 0x2F) {
        b += 0x71;
    } else {
        b += 0xB1;
    }
    return (u16)(b << 8 | a);
}

/* Teaches the dictionary from a clause the player has just confirmed, so that the same choice comes first next time.
   It runs when the player confirms a word (wd_learn). In: `pos`, `len`, where the clause is in the typed text; `kh`,
   the choice made; `list`, the other clauses that were on offer.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 main/ime/ime_nm.c kh_learn
void kh_learn(int pos, int len, KH *kh, BS *list)
{
    u64 first;
    PW *pw;
    u64 last;
    u64 *out;
    int n;

    /* Step 1. Find the dictionary word behind the choice. The test is for a choice of typed text with no word (place
       0xFFFF), which step 3 would learn as a new word.
       @bug: place is stored as a number from 0 to 0xFFFF (65,535), so it is never -1: the test always fails (the game's
       code compares the loaded value with -1 too). A choice with no word therefore returns here, and step 3's
       dic_newlearn is never reached: the engine never learns typed text as a new word. */
    if (kh->place == -1) {
        pw = 0;
    } else {
        pw = kh->pw;
        if (pw == 0) {
            return;
        }
    }
    /* Step 2. Collect the dictionary numbers (the number each word has in the dictionary, its id) of the words that
       were on offer, skipping a number that repeats the one just before it. */
    out = wdsbuf;
    if (list == 0 || list == (BS *)-1) {
        if (pw != 0) {
            *out++ = pw->id;
        }
    } else {
        first = -1;
        do {
            if (list->pw != 0) {
                last = list->pw->id;
                if (last != -1 && last != first) {
                    *out = last;
                    first = last;
                    out++;
                }
            }
            list = list->next;
        } while (list != 0);
    }
    /* Step 3. A choice that is not in the dictionary is learned as a new word; otherwise the word's ranking is
       updated. */
    if (pw == 0) {
        dic_newlearn(raw_newwd(pos, len, kh), wdsbuf, out - wdsbuf);
        return;
    }
    dic_learn(pw->id, kh->place, wdsbuf, out - wdsbuf);
}

/* Asks the short-term word list (the words the player picked lately) whether any learned word starts with the typed
   kana. dic_snssyn runs it beside the main dictionary's search during a conversion. In: `key`, `len`, the kana; `r`,
   where to put the longest word found. Out: 1 when a word was found (its length and the longest partial match go in
   `r`); 2 when a learned word is exactly the typed kana, or the typed kana are only the start of a longer one, so the
   caller waits for more typing; 0 when nothing fits.
   Code note: it is written in C's oldest style only so the code rebuilds the game's exact bytes; the game works the
   same.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 main/ime/ime_nm.c tmp_snssyn
int tmp_snssyn(key, len, r)
u8 *key;
s16 len;
SRCH *r;
{
    int c;
    NODE *n;
    u8 *e;
    u8 *hit;
    s16 pre;
    s16 best;
    s16 maxp;
    s16 klen;

    hit = 0;
    maxp = best = 0;
    r->partial = 0;
    r->len = 0;
    /* Step 1. Start at the slot for these kana: one of the 80 short lists of the list's index, picked by a number
       worked out from the kana (hashfunc, which turns the kana into a slot number). */
    n = hash_tab[hashfunc(key)];
    /* Step 2. Walk the slot's entries, keeping the longest partial match and the longest whole word that the kana
       begin with. */
    while (n != 0) {
        e = n->rec;
        klen = e[2];
        pre = prefix(e + 3, key, klen);
        if (pre >= maxp) {
            maxp = pre + 1;
        }
        c = ask_strncmp(e + 3, key, klen);
        if (c == 0) {
            best = klen;
            if (best == len) {
                return 2;
            }
            hit = e;
        } else if (c > 0) {
            if (ask_strncmp(e + 3, key, len) == 0) {
                return 2;
            }
            break;
        }
        n = n->next;
    }
    /* Step 3. Report what was found. */
    if (best == 0) {
        r->off = -1;
        return 0;
    }
    r->page = 0;
    r->off = tmpoffset(hit);
    r->len = best;
    r->partial = maxp;
    r->ent = hit;
    return 1;
}

/* Writes a stretch of what the player has typed as text in one chosen form: hiragana (mode 1), katakana (2),
   half-width (3: the narrow forms), full-width (4: the square forms), the keys as typed in full-width letters (5) or
   as plain letters (6). The typing screen uses it for the "show it another way" keys. In: `out`, where to write the
   text (in the game's Shift-JIS code, with a 0 byte at the end); `start`, `cnt`, which kana; `mode`.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 main/ime/ime_nm.c trans_roman
void trans_roman(u8 *out, int start, int cnt, int mode) {
    KANA *kana;
    int i;
    int from;
    int to;
    u16 *raw;
    u16 code;
    KANA *last;
    int prev;
    int sjis;

    /* Modes 5 and 6 work from the keys typed, not the kana. First find which keys made the kana wanted. */
    if (mode >= 5) {
        kana = kana_buf;
        from = 0;
        for (i = 0; i < start; i++) {
            from += kana->n;
            kana++;
        }
        to = from;
        for (i = 0; i < cnt; i++) {
            to += kana->n;
            kana++;
        }
        /* Then write each key: as a full-width letter, or as it is. */
        raw = inpc_buf + from;
        for (; from < to; from++) {
            if (mode == 5) {
                code = *raw | 0x100;
                raw++;
                sjis = ask_jis2sjis(to_zenkaku(code)) & 0xFFFF;
                out[0] = sjis >> 8;
                out[1] = sjis;
                out += 2;
            } else if (mode == 6) {
                out[0] = *raw;
                raw++;
                out++;
            }
        }
        *out = 0;
        return;
    }
    /* Modes 1 to 4 work from the kana. */
    kana = kana_buf + start;
    last = kana + cnt;
    prev = 0;
    for (; kana < last; kana++) {
        code = kana->ch;
        /* Mode 1, hiragana. A voicing mark typed after a kana that can take it (the two small marks that turn "ka" into
           "ga" and "ha" into "pa") is joined to that kana, and "u" with the mark becomes "vu". Half-width kana are
           widened, and katakana become hiragana. (The JIS table keeps hiragana in its row 0x24 and katakana in row
           0x25, in the same order, so changing the row number swaps one for the other; the mark adds 1 or 2 to the
           kana's number.) */
        if (mode == 1) {
            if ((code & 0xFF00) == 0) {
                if (code == 0xDE && can_daku(prev)) {
                    out -= 2;
                    if ((prev & 0xFFFF) == 0x2426) {
                        code = 0x2474;
                    } else {
                        code = (prev & 0xFFFF) + 1;
                    }
                } else if (code == 0xDF && can_handaku(prev)) {
                    out -= 2;
                    code = (prev & 0xFFFF) + 2;
                } else {
                    code = to_zenkaku(code);
                }
            }
            if ((code & 0xFF00) == 0x2500) {
                code &= 0x24FF;
            }
        /* Mode 2, katakana: the same, with katakana "u" and "vu", ending with hiragana turned into katakana. */
        } else if (mode == 2) {
            if ((code & 0xFF00) == 0) {
                if (code == 0xDE && can_daku(prev)) {
                    out -= 2;
                    if ((prev & 0xFFFF) == 0x2526) {
                        code = 0x2574;
                    } else {
                        code = (prev & 0xFFFF) + 1;
                    }
                } else if (code == 0xDF && can_handaku(prev)) {
                    out -= 2;
                    code = (prev & 0xFFFF) + 2;
                } else {
                    code = to_zenkaku(code | 0x100);
                }
            }
            if ((code & 0xFF00) == 0x2400) {
                code |= 0x2500;
            }
        /* Mode 3, half-width. */
        } else if (mode == 3) {
            out += to_hankaku(out, code);
            continue;
        /* Mode 4, full-width. */
        } else if (mode == 4) {
            if ((code & 0xFF00) == 0) {
                code = to_zenkaku(code | 0x100);
            }
        }
        /* Write the character: two bytes for a full-width one, turned from its JIS number into the game's Shift-JIS
           code (ask_jis2sjis). */
        prev = code;
        if (prev & 0xFF00) {
            code = ask_jis2sjis(code);
            *out = code >> 8;
            out++;
        }
        *out = code;
        out++;
    }
    *out = 0;
}

/* Builds the display codes for a stretch of the typed text, for drawing on the typing screen. Kana already formed come
   from the kana list; the letters still being typed (not yet a whole kana) are slotted in at the place where typing is
   going on. (A display code is a number from 0 to 0xFFFF that the typing screen draws from: see setmean.) It runs each
   time the typed line is redrawn (kouho_makedisp). In: `pos`, `n`, the
   stretch; `buf`, where to write; `flag`, 1 to highlight the character under the cursor, 0 not to. Out: how many codes
   were written. Drawing kinds handed to setmean: 4 for typed text, 8 for the highlighted character.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 main/ime/ime_nm.c roman_makedisp
int roman_makedisp(int pos, int n, u16 *buf, int flag)
{
    KANA *p;
    u16 *o;
    int k;
    KANA *end;
    u16 c;
    int first;
    u16 *ip;
    u16 d;

    first = 0;
    o = buf;
    p = kana_buf + pos;
    end = kana_buf + (pos + n);
    while (p < end) {
        /* At the place where typing is going on, first write the letters typed so far, the one under the cursor
           highlighted. */
        if (p == pkana_buf) {
            for (ip = qinpc_buf; ip < pinpc_buf; ip++) {
                c = *ip;
                /* A letter marked 0x4000 is shown in its full-width form. */
                if (c & 0x4000) {
                    d = to_zenkaku(c);
                } else {
                    d = c & 0xFF;
                }
                if (flag != 0 && ip == cinpc_buf) {
                    k = setmean(o, d, 8);
                    flag = 0;
                } else {
                    k = setmean(o, d, 4);
                }
                o += k;
            }
            first = 1;
        }
        /* Then each formed kana, the one under the cursor highlighted. */
        if (p >= ekana_buf) {
            break;
        }
        if (flag != 0 && first != 0) {
            k = setmean(o, p->ch, 8);
            flag = 0;
        } else {
            k = setmean(o, p->ch, 4);
        }
        o += k;
        first = 0;
        p++;
    }
    /* A cursor past the end is shown as a highlighted space. */
    if (flag != 0) {
        o += setmean(o, 0x20, 8);
    }
    return o - buf;
}

extern int roman_japan;     /* not 0: letters of kind 9 take their special full-width forms (to_zenkaku_spec) */
extern u8 D_005E6C91[];     /* MH1 writes it rmtab + 1: the vowels' kana, two bytes each, in MH1's table of kana */
u8 *getrda1(u16 *a, u16 *b);

/* Turns the Latin letters at the start of what the player typed into kana: "ka" becomes one kana, "kya" two. Japanese
   is typed on a Western keyboard this way. In: `src`, `n`, the letters typed and how many; `out`, where to put the
   kana; `cnt`, where to put how many kana (1 or 2). It runs as the player types, each time the typed letters are
   turned into kana (api_Rstrconv). Out: how many letters were used up; 0 when more letters are needed; -1 when only
   one letter was typed and it already makes a kana by itself: "n" (kind 0xC), or a letter of kind 0xA or 0xB, which
   may still take a voicing mark. That kana is already in `out`, with a count of 1. -2 when the letters cannot form a
   kana.
   Letter kinds come from rmtype, a table with one entry for each of the 256 one-byte characters; the last hex digit
   of an entry is the kind: 1 to 5, the five vowels a, i, u, e, o (kind - 1 picks the kana within a row); 6 to 9,
   signs and digits (6 and 7 are the two voicing marks), which become their full-width forms when typed first; 0xA
   and 0xB, letters that can take a voicing mark (0xB the round one too); 0xC, "n"; 0xD to 0xF, other consonants.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 main/ime/ime_nm.c to_roman
int to_roman(u16 *src, int n, u16 *out, int *cnt)
{
    u16 *p;
    u16 w;
    int step;
    int kind;
    u8 *r;
    int c;
    u16 v;
    u8 *e;

    /* Step 1. Sort the first letter by a table of letter kinds. */
    step = 1;
    kind = rmtype[src[0] & 0xFF] & 0xF;
    *cnt = 1;
    /* A vowel is a kana by itself. Digits and symbols become their full-width forms. */
    if (kind < 0xA) {
        if (kind < 6) {
            p = src;
            e = D_005E6C91; /* the vowels' row of the table of kana */
            goto got;
        }
        if (kind <= 8 || roman_japan == 0) {
            out[0] = to_zenkaku(src[0]);
        } else {
            out[0] = to_zenkaku_spec(src[0]);
        }
        return 1;
    }
    /* A letter of kind 0xA to 0xC already makes a kana: note which sort in v (1 "n", 2 takes the voicing mark, 3
       takes both marks). Kinds 0xD to 0xF make nothing yet (v stays 0). */
    v = 0;
    if (kind < 0xD) {
        if (kind == 0xC) {
            out[0] = ext_jis(0x73, src[0]);
            v = 1;
        } else {
            out[0] = to_zenkaku(src[0]);
            v = 3;
            if (kind == 0xA) {
                v = 2;
            }
        }
    }
    /* Only one letter typed so far. Kinds 0xD to 0xF answer 0: wait for more. Kinds 0xA to 0xC answer -1: the kana
       written above stands for now, and the caller writes it. */
    if (n == 1) {
        return -(v != 0);
    }
    w = src[1];
    c = w & 0xFF;
    p = src + 1;
    /* A doubled consonant makes the small "tsu" that doubles a sound (JIS 0x2443); "nn" makes "n" (0x2473, written in
       step 1). "n'" (0x27, an apostrophe) also makes "n". */
    if ((src[0] & 0xFF) == c) {
        if (kind == 0xC) {
            return 2;
        }
        if (kind >= 0xD) {
            out[0] = ext_jis(0x43, w);
            return 1;
        }
    }
    if (v == 1 && c == 0x27) {
        return 2;
    }
    /* Step 2. Sort the second letter. A voicing mark after a kana that can take it changes that kana. */
    kind = rmtype[c & 0xFF] & 0xF;
    if (kind == 7 && v == 3) {
        out[0] = out[0] + 2;
        return 2;
    }
    if (kind == 6 && v >= 2) {
        out[0] = out[0] + 1;
        /* A half-width "u" (0xB3) with the mark becomes "vu" (JIS 0x2474). */
        if ((src[0] & 0xFF) == 0xB3) {
            out[0] = ext_jis(0x74, *p);
        }
        return 2;
    }
    if (v >= 2 || (kind > 5 && kind < 0xF && v == 1)) {
        return 1;
    }
    /* Step 3. Read on to the vowel, at most four letters, and look the syllable up in the tables: first the table of
       special spellings, then the ordinary consonant rows. The vowel picks the kana within the row. Some syllables
       give two kana. */
    step = 2;
    for (;;) {
        if (kind < 6) {
            r = getrda2(src, p + 1);
            e = r;
            if (r == 0) {
                r = getrda1(src, p);
                e = r;
                if (r == 0) {
                    return -2;
                }
got:
                e = e + (kind - 1) * 2;
            }
            out[0] = ext_jis(*e++, *p);
            if (*e != 0) {
                out[1] = ext_jis(*e, *p);
                *cnt = 2;
            }
            return step;
        }
        if (step++ < n) {
            p++;
            kind = rmtype[*p & 0xFF] & 0xF;
            if ((kind >= 6 && kind <= 0xC) || step > 4) {
                return -2;
            }
        } else {
            return 0;
        }
    }
}

/* Asks the main dictionary whether any word starts with the typed kana. dic_snssyn runs it, beside the search of the
   words picked lately, each time the player converts. In: `key`, `len`, the kana (they may be
   shortened here); `r`, where to put the longest word found. Out: 1 when a word was found; 2 when the caller should
   wait for more typing (the dictionary page for the kana cannot be settled yet, a word is exactly the typed kana, or
   the kana are only the start of a longer word); 0 when nothing fits.
   Code note: it is written in C's oldest style, with the "found" step after the retry step, only so the code rebuilds
   the game's exact bytes; the game works the same.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 main/ime/ime_nm.c main_snssyn
int main_snssyn(key, len, r)
u8 *key;
s16 len;
SRCH *r;
{
    s16 plen;
    s16 pre;
    s16 klen;
    u8 *base;
    int page;
    int c;
    s16 best;
    s16 maxp;
    u8 *e;
    int more;
    u8 *hit;

    more = 1;
    r->partial = 0;
    r->len = 0;
    hit = 0;
    /* Step 1. Find the dictionary page where these kana belong. A page that cannot be settled yet needs more typing. */
    page = srch_page(key);
    if (page_fix(page, key) == 0) {
        return 2;
    }
    maxp = 0;
    /* Step 2. Walk the page's entries, keeping the longest whole word the kana begin with and the longest partial
       match. */
    for (;;) {
        e = base = load_page(page);
        plen = calc_pulen(page, key);
        best = 0;
        while (ELEN(e) != 0) {
            klen = e[2];
            pre = prefix(e + 3, key, klen);
            if (pre >= maxp) {
                maxp = pre + 1;
            }
            c = ask_strncmp(e + 3, key, klen);
            if (c == 0) {
                if (klen == len && more != 0) {
                    return 2;
                }
                best = klen;
                hit = e;
            } else if (c > 0) {
                if (ask_strncmp(e + 3, key, len) == 0 && more != 0) {
                    return 2;
                }
                break;
            }
            e += ELEN(e);
        }
        /* Step 3. Nothing on this page: shorten the kana to the part shared with the page's first entry and try the
           page for that. With nothing left to shorten, give up. */
        if (best <= 0) {
            if (plen < 2) {
                r->off = -1;
                return 0;
            }
            len = plen - 1;
            key[len] = 0;
            page = srch_page(key);
            more = 0;
            continue;
        }
        /* Step 4. Report the word found. */
        r->page = page;
        r->off = hit - base;
        r->len = best;
        r->partial = maxp;
        r->ent = hit;
        return 1;
    }
}

/* Lists the word endings (small words like "wa" or "ni", verb endings and the like) that can follow a word at one
   place in the typed text, for make_bsmem to build clauses from. It runs each time the player converts. An ending can
   itself be followed by more endings, so for each one it runs itself again at the place after it, which builds chains
   of endings. In: `pos`, the place; `end`, where the text ends; `cls`, `form`, the word kind and spelling of what comes
   before (0 for nothing). Out: a list of chains, each with its total length and word kind; 0 for none; -1 (a mark, not
   a real list) when more typing is needed to decide.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 main/ime/ime_nm.c pword_list
PWM *pword_list(int pos, int end, int cls, int form) {
    PWM *n;
    PWM *rest;
    PWM *t;
    u8 *e;
    PWM *list;
    u8 *src;
    HCHAR *h;
    int len;

    list = 0;
    /* Step 1. At the end of the text there is nothing to follow. */
    if (pos >= end) {
        if (henkan_mode < HENKAN_AS_TYPED) {
            return 0;
        }
        return (PWM *)-1;
    }
    /* Step 2. Take the endings found at this place earlier. Not looked up yet: cannot decide. */
    h = &hchar[pos];
    e = (u8 *)h->endings;
    if (e == (u8 *)-1) {
        return (PWM *)-1;
    }
    /* Step 3. A punctuation mark can close a clause by itself; its chain gets the kind CLS_END (the sentence ends). */
    if (e == 0 && is_kuten(kana_ustr[pos]) != 0) {
        if ((cls & 0xFF) == 0 || setu_end(cls, form) != 0) {
            n = alloc_pwmem();
            if (n != 0) {
                n->len = 1;
                n->last_cls = CLS_END;
                n->cls = CLS_END;
                n->last_form = 0;
                n->form = 0;
                n->next = 0;
            }
            return n;
        }
    }
    /* Step 4. Each ending that can close a clause, and can follow what came before, goes on the list, unless the next
       character is one that cannot start a clause. Each entry of the ending table holds four numbers: its word kind;
       its spelling; where its length is kept in the list of ending kana (pluswd); how many entries back the
       next one to try sits (0: the last). */
    while (e != 0) {
        if (setu_end(e[0], e[1]) != 0) {
            if ((cls & 0xFF) == 0 || goku_connect(cls, form, e[0]) != 0) {
                len = pluswd[e[2]];
                if (pos + len >= end || not_bhead(kana_ustr[pos + len]) == 0) {
                    n = alloc_pwmem();
                    if (n != 0) {
                        n->len = len;
                        n->cls = n->last_cls = e[0];
                        n->form = n->last_form = e[1];
                        n->next = list;
                        list = n;
                    }
                }
            }
        }
        if ((s8)e[3] == 0) {
            break;
        }
        e -= (s8)e[3] * 4;
    }
    /* Step 5. Each ending that can follow what came before is also tried as the first link of a longer chain: list
       what can follow it, and add its length to each of those. */
    e = (u8 *)h->endings;
    while (e != 0) {
        if ((cls & 0xFF) == 0 || goku_connect(cls, form, e[0]) != 0) {
            len = pluswd[e[2]];
            rest = pword_list(pos + len, end, e[0], e[1]);
            if (rest == (PWM *)-1) {
                free_pwmemlist(list);
                return (PWM *)-1;
            }
            if (rest != 0) {
                t = rest;
                for (;;) {
                    t->len = t->len + len;
                    t->cls = e[0];
                    t->form = e[1];
                    if (t->next == 0) {
                        break;
                    }
                    t = t->next;
                }
                t->next = list;
                list = rest;
            }
        }
        if ((s8)e[3] == 0) {
            break;
        }
        e -= (s8)e[3] * 4;
    }
    return list;
}

/* Converts typed kana to words: the heart of the typing engine ("henkan" is Japanese for conversion). It cuts the text
   into clauses, picks the likeliest reading of each, and then joins neighbouring clauses where they read better as
   one.
   The typing screen runs it when the player presses the convert key (HENKAN_ALL) and when the player makes the first
   clause at the cursor longer or shorter (HENKAN_FIRST_LEN).
   In: `start`, `end`, the stretch of typed text; `mode`, how to convert (the HENKAN_ values in ime_types.h); `pref`,
   the given length of the first clause (-1 for none).
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 main/ime/ime_nm.c henkan
void henkan(int start, int end, int mode, int pref) {
    int pos;
    int found;
    int own;
    int second;
    int p;
    HCHAR *first;
    BS *b;
    HCHAR *h;
    int len;
    s8 *mark;

    henkan_mode = mode;
    /* Step 1. Look up the endings that can start at each kana of this stretch not looked up yet (fl_check). */
    fl_check(start, end);
    /* When this is the conversion that runs as the player types (HENKAN_AS_TYPED) and the engine's "all at once"
       setting is on (ikkatsu_mode not 0; "ikkatsu" is Japanese for "all at once"), the clause-by-clause work below
       is skipped altogether. */
    if (henkan_mode != HENKAN_AS_TYPED || ikkatsu_mode == 0) {
        mark = &hchar[start].settled;
        pos = start;
        second = start + pref;
        /* Step 2. Go through the text clause by clause. Skip places already settled. */
        while (pos < end) {
            h = &hchar[pos];
            if (h->clause_len > 0) {
                pos += h->clause_len;
                continue;
            }
            /* Find the words and clauses that can start here, and at each place a clause from here could end. */
            if (h->ch == 0 && ch_check(pos, end) == 0) {
                break;
            }
            if (h->bs == 0 && bs_check(pos, end) == 0) {
                break;
            }
            for (b = h->bs; b != 0; b = b->next) {
                p = pos + b->len;
                if (p >= end) {
                    if (henkan_mode >= HENKAN_AS_TYPED) {
                        if (b->cls != CLS_END) {
                            break;
                        }
                        henkan_mode = HENKAN_ALL;
                    }
                    continue;
                }
                if (hchar[p].ch == 0 && ch_check(p, end) == 0) {
                    break;
                }
                if (hchar[p].bs == 0 && bs_check(p, end) == 0) {
                    break;
                }
            }
            /* Choose the clause: the length given by the caller for the first one, otherwise the best by the engine's
               scoring. No choice possible: stop. */
            if (pos == start) {
                if (henkan_mode == HENKAN_FIRST_LEN) {
                    bs_prefer(pos, end, pref);
                    len = pref;
                    *mark = 1;
                } else if (henkan_mode == HENKAN_FIRST_SET) {
                    *mark = 1;
                    len = pref;
                } else {
                    goto prefer;
                }
            } else {
                if (pos == second && henkan_mode == HENKAN_FIRST_SET) {
                    bs_prefix(pos);
                }
prefer:
                len = found = bs_prefer(pos, end, -1);
                if (found == -1) {
                    break;
                }
            }
            /* Settle it: keep only the clause choices of this length, pick the first candidate, note the length, and
               move past it. */
            unify_bsmem(pos, len);
            first_kouho(pos, len);
            h->clause_len = len;
            pos += len;
        }
        /* Step 3. Go through the clauses again and see whether each should be joined with the ones after it. */
        pos = start;
        while (pos < end) {
            first = &hchar[pos];
            h = first;
            own = first->clause_len;
            if (first->settled != 0) {
                len = own;
            } else {
                if ((found = concat_bslen(pos, end)) < 0) {
                    break;
                }
                len = found;
                if (len == 0) {
                    len = own;
                }
                /* No joining: mark the clause as final. */
                if (len == own) {
                    first->settled = 1;
                } else {
                    /* Joining: throw away the swallowed clauses' lists of clause choices and kanji candidates, and
                       make one plain clause of the joined length. */
                    while (own < len) {
                        if (h->bs != (BS *)-1) {
                            free_bsmemlist(h->bs);
                        }
                        h->bs = 0;
                        h->clause_len = 0;
                        free_khmemlist(h->kh);
                        h->kh = 0;
                        h = &hchar[pos + own];
                        own += h->clause_len;
                    }
                    if (h->bs != (BS *)-1) {
                        free_bsmemlist(h->bs);
                    }
                    h->bs = 0;
                    h->clause_len = 0;
                    free_khmemlist(h->kh);
                    h->kh = 0;
                    first->clause_len = len;
                    b = alloc_bsmem();
                    if (b != 0) {
                        b->len = len;
                        b->cls = CLS_KANJI;
                        b->form = 0;
                        b->pw = 0;
                        b->score = 0;
                        b->carried = 0;
                        b->next = 0;
                        first->bs = b;
                        first->settled = 1;
                        first_kouho(pos, len);
                    }
                }
            }
            pos += len;
        }
    }
}
