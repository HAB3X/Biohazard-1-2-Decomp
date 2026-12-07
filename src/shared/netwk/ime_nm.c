/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/ime/ime_nm.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */

#define srch_pword match_raw_prefix_against_owned_reverse_pattern_table
#define null_chmem D_005E8230
#include "mh1/types.h"

typedef long long s64;
typedef unsigned long long u64;
typedef struct NODE NODE;
typedef struct BS BS;
typedef struct KH KH;

typedef struct PW {
    s16 x00;
    u8 x02;
    u8 x03;
    s32 x04;
    u64 id;         /* 0x08 dictionary word id */
} PW;

extern struct KH {
    u8 flag;         
    u8 str[5];       
    u8 x06;
    u8 x07;
    PW *pw;          
    u16 x0C;
    u16 x0E;
    KH *next;        
};

typedef struct CH CH;
extern struct CH {
    s16 len;         
    u8 x02;
    u8 x03;
    s32 x04;
    u64 id;          
    u16 x10;
    u16 x12;
    CH *next;        
};

typedef struct PWM PWM;
extern struct PWM {
    s16 len;         
    u8 x02;
    u8 x03;
    u8 x04;
    u8 x05;
    PWM *next;       
};

typedef struct KL KL;
extern struct KL {
    BS *bs;          
    u16 pri;         
    KH *kh;          
    KL *next;        
};

typedef struct WD {
    u8 *yomi;       /* 0x00 */
    s16 len;        /* 0x04 */
    s8 x06;
    u8 x07;
    u8 x08;
    u8 *tango;      /* 0x0C */
} WD;

extern struct BS {
    s16 len;         
    u8 x02;
    u8 x03;
    PW *pw;          
    u16 x08;
    s16 x0A;
    BS *next;        
};

typedef struct HCHAR {
    s32 x00;
    void *ch;       /* 0x04 chmem list */
    BS *bs;         /* 0x08 bsmem list */
    KH *kh;         /* 0x0C candidate list */
    s32 x10;
    s8 x14;
    s8 x15;         /* bunsetu length */
    s8 x16;
    s8 x17;
    s8 x18;
    s8 x19;
    s8 x1A;
    s8 x1B;
} HCHAR;

extern HCHAR hchar[80];
extern u8 overlay_no[2];
extern u8 Arrangement[4];
extern int D_00386B00[];
extern s16 *name_tbl[3];
extern int cur_len, cur_pos, func_mode, gun_nkh, sel_job, im_state, learn_on;
extern KH *top_kh;
extern u16 meanbuf[152];
extern u8 outbuf[152];
extern u64 wdsbuf[128];
extern u8 prev_yomi[80];
extern u8 prev_tango[80];
extern u8 yomi_buf[80];
extern u8 tango_buf[80];
extern u8 kana_ustr[39];
extern WD newwd_219;

typedef struct KANA {
    u16 ch;         /* 0x00 */
    u16 pad;
    s32 n;          /* 0x04 number of input chars */
} KANA;

typedef struct CNTAB {
    s16 a;
    s16 b;
} CNTAB;

typedef struct ASKROM {
    s64 rest;       /* 0x00 bytes left */
    u8 *cur;        /* 0x08 */
} ASKROM;

extern KANA kana_buf[39];
extern u16 inpc_buf[100];
extern u16 *einpc_buf, *cinpc_buf, *qinpc_buf, *pinpc_buf;
extern KANA *ekana_buf, *pkana_buf;
extern u8 *e_ustr, *p_ustr;
extern int kana_len, kana_buf_size;
extern u16 asc2jis[256];
extern u8 spec_key_19[];
extern u16 spec_tran_20[];
extern u8 rmtype[256];
extern u8 btoudata[180];
extern u8 bitpool[992];
extern u8 power[8];
extern CNTAB cntab[114];
extern u8 offsetmap[256];
extern ASKROM gAskRom;
extern u8 *ask_load_adrs;
extern int dic_rw, dic_fd;

int PatchExecCS();
int afs_file_length();
int load_bin();
int mwOverlayInit();
int bunsetu_len();
void change_kind();
int current_makedisp();
int first_makedisp();
int kouho_makedisp();
void free_khmemlist();
void free_mem();
KH *kh_followed();
KH *kh_skip();
int meantosjis();
int dic_learn();
int dic_newlearn();
struct WD *raw_newwd();
int dic_tmptouroku();
int strlen();
void strncpy();
void clear_prevwd();
void kh_learn();
void prev_learn();
void add_prevwd();
int api_funcent();
void free_hchar();
int ask_jis2sjis();
int ask_sjis2jis();
u16 to_zenkaku();
int to_hankaku();
int can_daku();
int can_handaku();
int to_ucode();
int setmean();
int dic_getgaku();
void init_univmem();
void init_hchar();
void init_edit0();
int g2jodo();
int getbit(s16);
int is_shift();
void *memcpy();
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
u8 *next_wd();
int get_entid_tab();
u8 *load_page();
u8 *load_temp();
void get1wd();
void getallwd();
void set_wds();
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
extern int gaku_mode, suji_mode, henkan_mode, ikkatsu_mode;
int strcpy();
int d_open();
int d_close();
int d_read();
int d_write();
int d_seek();
int FAskRom_Open();
int FAskRom_Close();
int FAskRom_Read();
int FAskRom_Write();
int FAskRom_Seek();
int seek_dic();
u8 *set_num();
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
int is_kata();
int is_jisknj();
int is_jiskig();
int is_kanji();
void add_dummy_chmem();
CH *make_chmem();
void hchar_addchmem();
int dic_freeentid();
int muhenkan();
void *srch_pword();
PWM *pword_list();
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
KH *create_kouho();
KH *get_kouholist();
void free_kouholists();
void all_kouho();
void disp_kouho();
int inc_gun();
int kstrncpy();
void kh_mergesort();
int kwin_length();
extern int kwin_len, gun_num;
extern u8 *e_khstr;
extern u8 kouho_head[5];
extern u8 kouho_rest[11];
extern u8 lit_485_0036E088[];
extern u8 mem[72000];
extern void *free_univ;
extern int first_init_5;
KH *raw_kouho();
KH *kh_endof();
void khmem_raw();
void kh_append_init();
void kh_append();
int kh_merge_getone();
int exist_kouho();
int kh_length();
int kh_count();
KH *take_kouho();
void kouho_set_num();
int jiritu_makedisp();
int next_gun();
int back_gun();
int is_jis();
int shiftlen();
int sstrtom();
void *alloc_mem();
int bs_point();
void bs_ctd();
int calc_point();
int ignore_syn();
int setu_point();
void bs_prefix();
int ktu_match();
int syn_match();
int josi_match();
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
extern u8 rmspec[39];
extern u8 rmtab[528];
extern u8 prmtab[108];
extern u8 tab_2to3[30];
extern int roman_japan, lock_mode;
extern u8 dic_name[128];
extern int (*D_0034ABEC[])();
extern CH null_chmem;
extern s16 pwordmap[96];
extern u8 pword[1532];
extern u8 pluswd[243];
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

typedef struct PAGE PAGE;
extern struct PAGE {
    s32 id;          
    s32 dirty;       
    PAGE *next;      
    u8 data[0x400];  
};

typedef struct ENTID {
    u8 cnt;         /* 0x00 */
    u8 rtime;       /* 0x01 */
    u16 a;          /* 0x02 */
    s16 b;          /* 0x04 */
    s16 c;          /* 0x06 */
} ENTID;

extern struct NODE {
    u8 *rec;         
    NODE *next;      
};

extern PAGE page_tab[10];
extern PAGE *page_top;
extern ENTID entid_tab[128];
extern NODE node_tab[512];
extern NODE *hash_tab[80];
extern NODE *freelist;
extern u8 temp_pages[8][0x400];
extern u8 *temp_top, *temp_end;
extern int temp_page, old_temp, old_suji, entry2upd, mainlower, mainupper;
extern u8 temp_updated;
extern u8 header[0x400];
extern u8 title[];
extern u8 mainindex[0x1000];
extern u8 mydicname[];
extern u8 *entry2code;
extern u8 *num_chars[3];

#define ELEN(p) (((p)[0] + ((p)[1] << 8)) & 0xFFFF)

typedef struct SYN {
    u8 x00;
    u8 x01;
    u8 x02;
    u8 x03;
    u16 x04;
} SYN;

typedef struct SYNR {
    s16 x00;
    s16 x02;
    s16 x04;
    s16 x06;
    s64 id;         /* 0x08 */
    s16 x10;
    s16 x12;
    s16 x14;
    SYN syn[32];    /* 0x16 */
} SYNR;

typedef struct SRCH {
    s16 page;       /* 0x00 */
    s16 off;        /* 0x02 */
    s16 x04;
    s16 x06;
    s32 x08;
    u8 *ent;        /* 0x0C */
} SRCH;

extern SYNR entbuf;

void Overlay_reset(void);

int Load_overlay(int arg0, int arg1);

int disp_select(void);

void unify_khmem(int pos, int flag);

u8 *select_tostr(void);

u8 *select_subtostr(int arg0, int n);

void kh_learn(int pos, int len, KH *kh, BS *list);

void prev_learn(KH *kh);

void wd_learn(int pos, int end);

void clear_prevwd(void);

void add_prevwd(int pos, int len, KH *kh, int cont);

WD *raw_newwd(int pos, int len, KH *kh);

void apiask_19_Henkan(int a, int b, int c);

void apiask_20_PrevKouho(int a, int b);

void apiask_21_NextKouho(int a, int b);

void apiask_24_AllKakutei(int a);

void apiask_25_FirstKakutei(int a, int b, int c, int d, int e);

void apiask_28_OpenDic(void);

void apiask_33_LongerKouho(int a, int b);

void apiask_34_ShorterKouho(int a, int b);

void apiask_35_PrevBunsetu(int a, int b);

void apiask_36_NextBunsetu(int a, int b);

void apiask_37_FirstHenkanToKata(int a, int b);

void apiask_38_FirstHenkanToHira(int a, int b);

int nwin_length();

void init_roman(void);

void init_edit0(void);

void trans_roman(u8 *out, int start, int cnt, int mode);

void into_editing(int mode);

int roman_makedisp(int pos, int n, u16 *buf, int flag);

int FAskRom_Open(void);

int FAskRom_Close(void);

u16 to_zenkaku_spec(int c);

int ext_jis(int c, u16 hi);

int can_daku(int c);

int can_handaku(int c);

int srch_ucode(int code);

int getbit(s16 n);

int g2jodo(int c);

int goku_connect(int a, int b, int c);

int setu_end(int a0, int flag);

int dic_open(char *name);

int dic_close(void);

int dic_snssyn(u8 *key, int len, SYNR *r);

int main_snssyn(u8 *key, int len0, SRCH *r);

int set_synref(u8 *ent, SYN *out, int n, int *maxv);

int exist_synref(SYN *p, SYN *e);

int dic_getsyn(u8 *key, int len, SYNR *r);

int main_getsyn(u8 *key, int len0, SRCH *r);

int dic_get1wd(s64 id, int a, int b, u8 *out);

void get1wd(u8 *ent, int a, int b, int *best, int out, int tag);

int dic_getallwd(s64 id, int a, int b, int buf, int *out);

void getallwd(u8 *ent, int a, int b, int *cnt, int *pos, int buf, int tag);

u8 *ins_wds(u8 *p, u8 *rt, int len, int total);

int dic_learn(u64 id, int code, u64 *list, int n);

void clear_rtime(u8 *ent);

void clear_allrtime(u64 *list, int n);

int max_rtime(u8 *ent);

int dic_touroku(WD *w);

u8 *end_page(u8 *p);

void shiftpage(u8 *from, u8 *end, int d);

int dic_delete(WD *w);

int delwd(u8 *ent, WD *w);

int dic_tmptouroku(WD *w);

int dic_newlearn(WD *w, u64 *list, int n);

int isnum(u8 *p);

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

int tmp_touroku(u8 *key, WD *w, int rt);

int tmp_snssyn();

// src: MH1 0x00243E80
int tmp_getsyn(u8 *key, int len, SRCH *r) {
    NODE *n;
    u8 *e;
    s16 klen;
    int c;

    e = 0;
    n = hash_tab[hashfunc(key)];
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

void add_dummy_chmem(int pos, int len, int kind);

int bs_check(int pos, int end);

BS *make_bsmem(int pos, int end, CH *ch);

void hchar_addbsmem(int pos, BS *list);

void unify_bsmem(int pos, int len);

void save_fst_bslen(int pos);

void *srch_pword(u8 *key, int n, int *hit);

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

int is_shift(int c);

void change_kind(u16 *p, int n, int kind);

int shiftlen(int x);

int sstrtom(u16 *out, u8 *s, int kind);

int to_ucode(int x);

int is_jisknj(int c);

int is_jiskig(int x);

int meantosjis(u16 *src, u8 *dst, int n);

int ask_sjis2jis(int c);

int ask_jis2sjis(int c);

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

int api_Rstrconv(int *a);

int api_henkan(int *a);

int get_kouhostr(u8 *a, u8 *b);

int api_movekh(int *a);

int api_moveblk(int *a);

int api_allfix(int *a);

int api_select(int *a);

int api_dicopen(void);

int api_dicclose(void);

int api_touroku(int *a);

int syn_2to3(int n);

int apis_dicname(int *a);

int api_khlong(int *a);

int api_khshort(int *a);

int api_backbunsetu(int *a);

int api_nextbunsetu(int *a);

int api_khhenkan(int *a);

int api_none(void);

static BS *insert_extended_candidate_into_descending_length_list(BS *list, BS *n)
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

int func_0059FBE0(int pos, int end)
{
    int n;
    HCHAR *h;
    int c;

    c = 0;
    h = &hchar[pos];
    n = 0;
    while (pos < end) {
        c = h->x15;
        if (c == 0) {
            return -1;
        }
        if (h->bs != 0 && h->bs != (BS *)-1 && h->bs->x02 != 0x28) {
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

void func_0059FD00(int pos, int end)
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
        if (h->x00 == -1) {
            found = srch_pword(p, n, &hit);
            if (found == (void *)-1) {
                return;
            }
            h->x18 = hit;
            h->x00 = (int)found;
        }
        p++;
        n--;
        h++;
    }
}

typedef struct { BS *head; u8 unk_0x4[0x18]; } BSBUCKET;
extern BSBUCKET D_00694668[];

/* Inserts every node of list n into bucket i's list, longest first (insert_extended_candidate_into_descending_length_list). */
void merge_extended_candidate_chain_into_slot_sorted_list(s32 i, BS *n) {
    BS *head = D_00694668[i].head;

    while (n != 0) {
        BS *next = n->next;

        head = insert_extended_candidate_into_descending_length_list(head, n);
        n = next;
    }
    D_00694668[i].head = head;
}

int func_0059FC90(int pos, int end);

/* Builds the segment list for a position from each of its readings, then from the unconverted text. */
// src: MH1 main/ime/ime_nm.c bs_check
int bs_check(int pos, int end)
{
    HCHAR *h;
    CH *c;
    BS *r;
    BS *r2;
    BS *b;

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
                merge_extended_candidate_chain_into_slot_sorted_list(pos, r);
            }
            c = c->next;
        }
    }
    r2 = make_bsmem(pos, end, &null_chmem);
    if (r2 == (BS *)-1) {
        if (h->bs != 0) {
            free_bsmemlist(h->bs);
            h->bs = 0;
        }
        return 0;
    }
    if (r2 != 0) {
        merge_extended_candidate_chain_into_slot_sorted_list(pos, r2);
    }
    if (h->bs == 0) {
        if ((b = alloc_bsmem()) == 0) {
            return -1;
        }
        b->len = func_0059FC90(pos, end);
        b->x02 = 0x28;
        b->x03 = 0;
        b->pw = 0;
        b->x08 = 0;
        b->x0A = 0;
        b->next = 0;
        h->bs = b;
        return 1;
    }
    return 1;
}


/* MH1's setu_match: a rank bonus (0, 0xF or 0x14) chosen by the value a (nine cases) and the byte b, added to base and extra. */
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
    if (r == 0) {
        return base;
    }
    return extra + (base + r);
}

/* Adds a word to the main dictionary, or updates its entry when the reading is already there. */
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
    if (dic_fd == -1) {
        return -3;
    }
    if (dic_rw == 0x8000) {
        return -6;
    }
    strncpy(buf, w->yomi, w->len);
    buf[w->len] = 0;
    base = load_page(srch_page(buf));
    end = end_page(base);
    e = base;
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
    if (isnew != 0) {
        need = newwdlen(w);
    } else {
        need = updwdlen(w);
    }
    if ((u32)(base + 0x3FE - need) < (u32)end) {
        return -5;
    }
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
    init_entid_tab();
    update_nowpage();
    return 3;
}

#ifdef NON_MATCHING   /* 3 instructions: the original loads 0x2574, 0x2575 and 0x2576 into c with daddiu, here addiu */
/* Packs the character c and its kind (the high four bits) into one or two 16-bit words at out; returns how many. */
int setmean(u16 *out, int c, int kind) {
    u16 k;

    k = (kind & 0xFFFF) << 12;
    if (is_shift(c) != 0) {
        if (shiftlen(c) == 1) {
            k |= 0x300;
        } else {
            k |= 0x700;
        }
        goto two;
    }
    if (is_jis(c) != 0) {
        k |= 0x500;
        if ((c & 0xFFFF) == 0x2474) {
            c = 0x2574;
        }
        if ((c & 0xFFFF) == 0x2475) {
            c = 0x2575;
        }
        if ((c & 0xFFFF) == 0x2476) {
            c = 0x2576;
        }
    } else {
        out[0] = k | (c & 0xFF);
        return 1;
    }
two:
    out[0] = k | ((c & 0xFFFF) >> 8);
    out[1] = (k + 0x100) | (c & 0xFF);
    return 2;
}
#endif

#ifdef NON_MATCHING   /* about 20 words off: the original sign-extends off >> 12 before the comparison and keeps off in s4, the record pointer in s5 */
/* Moves a record out of the temporary page that is being replaced into the new page's free space. */
// src: MH1 main/ime/ime_nm.c shift_temp
void shift_temp(s32 off)
{
    u8 *dst;
    s16 pg;
    u8 *src;
    NODE *nd;
    s32 len;
    u8 *old;
    u8 key[0x50];

    pg = off >> 12;
    if (temp_page != pg) {
        old = load_temp(temp_page);
        src = old;
        len = ELEN(old);
        dst = alloc_record(len);
        if (pg != temp_page) {
            pg = src[2];
            strncpy(key, src + 3, pg);
            key[pg] = 0;
            srch_node(key, pg, &nd);
            if (nd->rec == src) {
                nd->rec = dst;
                len--;
                while (len-- != 0) {
                    *dst++ = *src++;
                }
                old[2] = 0;
                clear_entid_tmp(off);
            }
        }
    }
}
#endif

#ifdef NON_MATCHING   /* about 40 words off: the original keeps the page and the byte in three registers (a1, v1, a0) and masks at each use */
/* Row and cell of a JIS X 0208 code (0x2121 to 0x7E7E) turned into the Shift-JIS code, 0 when out of range. */
int convert_row_cell_coordinates_to_external_two_byte_code(int c)
{
    int w;
    int lo;
    int hi;
    u8 a;
    u8 b;

    w = c & 0xFFFF;
    lo = c & 0xFF;
    hi = (w >> 8) & 0xFF;
    if (w < 0x2121 || w >= 0x7E7F) {
        return 0;
    }
    a = lo;
    if (a < 0x21 || a >= 0x7F) {
        return 0;
    }
    a = a + 0x1F;
    if (hi & 1) {
        b = hi >> 1;
    } else {
        a = a + 0x5E;
        b = (hi >> 1) - 1;
    }
    if (a >= 0x7F) {
        a = a + 1;
    }
    if (b < 0x2F) {
        b = b + 0x71;
    } else {
        b = b + 0xB1;
    }
    return ((b << 8) | a) & 0xFFFF;
}
#endif

#ifdef NON_MATCHING   /* 18 words off: register numbers (pw and first swap t0/t1) */
// src: MH1 main/ime/ime_nm.c kh_learn
void collect_distinct_candidate_keys_then_route_composition_commit(int pos, int len, KH *kh, BS *list)
{
    u64 *out;
    PW *pw;
    u64 last;
    u64 first;
    int n;

    pw = 0;
    if (kh->x0C != -1) {
        pw = kh->pw;
        if (pw == 0) {
            return;
        }
    }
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
    if (pw == 0) {
        dic_newlearn(raw_newwd(pos, len, kh), wdsbuf, out - wdsbuf);
        return;
    }
    dic_learn(pw->id, kh->x0C, wdsbuf, out - wdsbuf);
}
#endif

/* Looks a reading up in the words learned this session. */
// src: MH1 main/ime/ime_nm.c tmp_snssyn
/* match: len is an s16 parameter of a K&R definition, so the original does not sign-extend it at entry. */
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
    r->x06 = 0;
    r->x04 = 0;
    n = hash_tab[hashfunc(key)];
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
    if (best == 0) {
        r->off = -1;
        return 0;
    }
    r->page = 0;
    r->off = tmpoffset(hit);
    r->x04 = best;
    r->x06 = maxp;
    r->ent = hit;
    return 1;
}

#ifdef NON_MATCHING   /* 19 words off: register numbers (first sits in a1 in the original) */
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

    p = kana_buf + pos;
    end = kana_buf + (pos + n);
    o = buf;
    first = 0;
    while (p < end) {
        if (p == pkana_buf) {
            for (ip = qinpc_buf; ip < pinpc_buf; ip++) {
                c = *ip;
                d = c & 0xFF;
                if (c & 0x4000) {
                    d = to_zenkaku(c);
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
    if (flag != 0) {
        o += setmean(o, 0x20, 8);
    }
    return o - buf;
}
#endif

#ifdef NON_MATCHING   /* 38 text-diff lines: the original loads the first key with lhu and keeps the sub-kind in a u16 */
// src: MH1 main/ime/ime_nm.c to_roman
int func_005A3A40(u16 *src, int n, u16 *out, int *cnt)
{
    u16 *p;
    u8 t;
    int step;
    int kind;
    u8 *r;
    u16 v;
    int c;
    int sub;
    u8 *e;

    step = 1;
    kind = rmtype[src[0] & 0xFF] & 0xF;
    *cnt = 1;
    if (kind < 0xA) {
        if (kind < 6) {
            p = src;
            e = rmtab + 1;
            goto got;
        }
        if (kind <= 8 || roman_japan == 0) {
            out[0] = to_zenkaku(src[0] & 0xFF);
        } else {
            out[0] = to_zenkaku_spec(src[0] & 0xFF);
        }
        return 1;
    }
    v = 0;
    if (kind < 0xD) {
        if (kind == 0xC) {
            out[0] = ext_jis(0x73, src[0] & 0xFF);
            v = 1;
        } else {
            out[0] = to_zenkaku(src[0] & 0xFF);
            v = 2;
            if (kind != 0xA) {
                v = 3;
            }
        }
    }
    if (n == 1) {
        return -((v & 0xFFFF) != 0);
    }
    t = src[1];
    c = t & 0xFF;
    p = src + 1;
    if (src[0] == c) {
        if (kind == 0xC) {
            return 2;
        }
        if (kind >= 0xD) {
            out[0] = ext_jis(0x43, t);
            return 1;
        }
    }
    sub = v & 0xFFFF;
    if (sub == 1 && c == 0x27) {
        return 2;
    }
    kind = rmtype[c & 0xFF] & 0xF;
    if (kind == 7 && sub == 3) {
        out[0] = out[0] + 2;
        return 2;
    }
    if (kind == 6 && sub >= 2) {
        out[0] = out[0] + 1;
        if (src[0] == 0xB3) {
            out[0] = ext_jis(0x74, src[1]);
        }
        return 2;
    }
    if (sub >= 2 || (kind > 5 && kind < 0xF && sub == 1)) {
        return 1;
    }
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
            out[0] = ext_jis(e[0], *p);
            if (e[1] != 0) {
                out[1] = ext_jis(e[1], *p);
                *cnt = 2;
            }
            return step;
        }
        step++;
        if (step >= n) {
            return 0;
        }
        p++;
        kind = rmtype[*p] & 0xF;
        if (kind >= 6 && kind < 0xD) {
            return -2;
        }
        if (step >= 5) {
            return -2;
        }
    }
}
#endif

#ifdef NON_MATCHING   /* 5 words off: the original keeps page unextended; len is a K&R s16 parameter as in tmp_snssyn */
// src: MH1 main/ime/ime_nm.c main_snssyn
int search_dictionary_prefix_with_shortening_retry_and_three_statuses(key, len, r)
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
    r->x06 = 0;
    r->x04 = 0;
    hit = 0;
    page = srch_page(key);
    if (page_fix(page, key) == 0) {
        return 2;
    }
    maxp = 0;
    for (;;) {
        base = load_page(page);
        e = base;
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
        if (best > 0) {
            r->page = page;
            r->off = hit - base;
            r->x04 = best;
            r->x06 = maxp;
            r->ent = hit;
            return 1;
        }
        if (plen < 2) {
            r->off = -1;
            return 0;
        }
        len = plen - 1;
        key[len] = 0;
        page = srch_page(key);
        more = 0;
    }
}
#endif
