/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/ime/imeo.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */

#define kouho_rest D_005E8248
#define kouho_head D_0023B7A8
#define top_kh D_0023C178
#define cur_pos D_0023C124
#define gun_nkh D_0023C170
#define func_mode D_0023C1B0
#define cur_len D_0023C120
#define gun_num D_0023C174
#define kwin_len D_0023C17C
#define lit_485_0036E088 D_005F81A8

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
void fl_check();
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
BS *ins_bsmem();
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
void free_mem();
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
int api_funcent();
int get_kouhostr();
int syn_2to3();
void wd_learn();
u8 *select_tostr();
u8 *select_subtostr();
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
void bs_prefix();
void unify_bsmem();
void first_kouho();
int concat_bslen();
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

int not_bhead(int c);


// src: MH1 0x00245C20
int is_kuten(int c) {
    c = c & 0xFF;
    if (c >= 0xA0) {
        return 0;
    }
    switch (c) {
    case 0x20:
    case 0x21:
    case 0x2C:
    case 0x2E:
    case 0x3A:
    case 0x3B:
    case 0x3F:
    case 0x98:
    case 0x9B:
    case 0x9C:
        return 1;
    default:
        return 0;
    }
}


// src: MH1 0x00245CC0
void first_kouho(int pos, int len) {
    HCHAR *h;
    BS *b;
    BS *best;
    PW *pw;
    int pri;
    u16 p;
    KH *kh;
    KH *out;
    KH *tl;

    best = 0;
    pri = 0;
    h = &hchar[pos];
    if (h->kh == 0) {
        b = h->bs;
        if (b == (BS *)-1) {
none:
            h->kh = null_kouho(len);
        } else {
            while (b != 0) {
                if (b->len == len) {
                    if (b->pw == 0) {
                        p = 0;
                    } else {
                        p = kh_priority(b, ((CH *)b->pw)->x10) & 0xFFFF;
                    }
                    if (p > (pri & 0xFFFF) || best == 0) {
                        pri = p;
                        best = b;
                    }
                }
                b = b->next;
            }
            if (best == 0) {
                goto none;
            }
            pw = best->pw;
            if (pw == 0 || pw->x00 == 0) {
                goto none;
            }
            if (pw->id == -1) {
                if (pw->x02 != 0x1F || dic_get1num(kana_ustr + pos, pw->x00, (u8 *)wdsbuf) <= 0) {
                    goto none;
                }
            } else if (dic_get1wd(pw->id, pw->x02, pw->x03, (u8 *)wdsbuf) <= 0) {
                goto none;
            }
            kh = create_kouho(wdsbuf, pw, pw->x00, &out, &tl);
            h->kh = kh;
        }
    }
}

void init_kouho(int idx, int flag);

void all_kouho(void);

KH *get_kouholist(BS *b);


/* Puts the candidate list on the clause at cur_pos, starting at entry idx of its groups (the rest of an earlier
   group carries over to the next one); from the first group again when idx is past the last. With flag 1 it first
   makes all the candidates and, outside the function screens, draws them. */
// src: MH1 0x00245E70
void init_kouho(int idx, int flag) {
    KH *k;
    int n;

    if (flag == 1) {
        all_kouho();
    }
    k = hchar[cur_pos].kh;
    if (func_mode > 0) {
        kwin_len = 0x50;
    } else {
        kwin_len = kwin_length(cur_pos * 0x1C, cur_pos);
    }
    n = inc_gun(k);
    while (idx >= n) {
        idx -= n;
        while (n-- != 0) {
            k = kh_followed(k);
        }
        if ((n = inc_gun(k)) == 0) {
            init_kouho(0, 0);
            goto done;
        }
    }
    top_kh = k;
    gun_nkh = idx;
    gun_num = n;
done:
    if (flag == 1 && func_mode == 0) {
        disp_kouho();
    }
}

// src: MH1 0x00246280
void free_kouholists(KL *l) {
    while (l != 0) {
        free_mem(l->kh);
        l = l->next;
    }
}


// src: MH1 0x002462D0
KH *null_kouho(int len) {
    KH *k;

    k = alloc_khmem();
    if (k != 0) {
        k->flag = 0x80;
        k->str[0] = 0;
        k->x06 = len;
        k->x07 = 0;
        k->pw = 0;
        k->x0C = 0xFFFF;
        k->next = 0;
    }
    return k;
}


// src: MH1 0x00246320
KH *create_kouho(buf, pw, len, out, tail)
u8 *buf;
PW *pw;
int len;
KH **out;
KH **tail; {
    u8 *s;
    int n;
    int m;
    KH *k;
    KH *k2;

    s = buf + 5;
    n = strlen(s);
    if ((k = alloc_khmem()) == 0) {
        return 0;
    }
    k->flag = 0;
    m = kstrncpy(k->str, s, 4);
    k->x06 = len;
    n -= m;
    s += m;
    k->x07 = buf[4];
    k->pw = pw;
    k->x0C = *(u16 *)buf;
    k->x0E = *(u16 *)(buf + 2);
    k->next = 0;
    *out = k;
    while (n > 0) {
        if ((k2 = alloc_khmem()) == 0) {
            free_khmemlist(*out);
            return 0;
        }
        k->flag |= 1;
        k2->flag = 2;
        m = kstrncpy(k2->str, s, 0xE);
        k2->next = 0;
        n -= m;
        k->next = k2;
        s += m;
        k = k2;
    }
    *tail = k;
    return *out;
}


// src: MH1 0x00246460
int kstrncpy(u8 *dst, u8 *src, int n) {
    int total;
    int c;

    total = n;
    while ((c = *src) && n > 0) {
        if (is_kanji(c) != 0) {
            if (n <= 1) {
                break;
            }
            n--;
            *dst++ = *src++;
        }
        n--;
        *dst++ = *src++;
    }
    *dst = 0;
    return total - n;
}


// src: MH1 0x00246520
KH *raw_kouho(int pos, int len, int mode) {
    KH *out;
    int cnt;
    u8 *w;

    w = (u8 *)wdsbuf;
    *(u16 *)w = 0xFFFF;
    ((u16 *)w)[1] = 0;
    w[4] = 0;
    trans_roman(w + 5, pos, len, mode);
    return create_kouho(w, 0, len, &out, &cnt);
}

void khmem_raw();

void kh_mergesort(int pos, KL *list);


// src: MH1 0x002466C0
int kh_merge_getone(KL *list) {
    int best;
    KH *r;
    KL *sel;
    KL *l;

    best = 0;
    sel = 0;
    for (l = list; l != 0; l = l->next) {
        if (l->kh != 0 && (sel == 0 || (u16)l->pri > (u16)best)) {
            best = l->pri;
            sel = l;
        }
    }
    if (sel == 0) {
        return 0;
    }
    r = sel->kh;
    sel->kh = kh_skip(r, best);
    sel->pri = (sel->kh == 0) ? 0 : (kh_priority(sel->bs, sel->kh->x0E) & 0xFFFF);
    return (int)r;
}

void kh_append_init(int pos, KH *k);

void kh_append();

int exist_kouho(u8 *s, int n);


// src: MH1 0x00246A10
KH *kh_skip(KH *k) {
    KH *r;

    while (k->flag & 1) {
        k = k->next;
    }
    r = k->next;
    k->next = 0;
    return r;
}


// src: MH1 0x00246A50
KH *kh_followed(KH *k) {
    while (k->flag & 1) {
        k = k->next;
    }
    return k->next;
}


// src: MH1 0x00246A90
KH *kh_endof(KH *k) {
    KH *n;

    if (k == 0) {
        return 0;
    }
    for (;;) {
        n = k->next;
        if (n == 0) {
            break;
        }
        k = n;
    }
    return k;
}


// src: MH1 0x00246AD0
int kh_count(KH *k) {
    int n;

    n = 0;
    while (k != 0) {
        k = kh_followed(k);
        n++;
    }
    return n;
}

int kh_length(KH *k);


// src: MH1 0x00246BB0
KH *take_kouho(KH *k, int n) {
    while (n-- != 0) {
        k = kh_followed(k);
    }
    return k;
}

/* Draws the candidate window: the count of those left, then each candidate of the group with its number, the chosen
   one (gun_nkh) in the selected style; the rest of the window up to kwin_len is blanked. */
// src: MH1 0x00246C10
void disp_kouho() {
    int i;
    KH *k;
    int pos;
    int len;
    u16 *q;

    kouho_set_num(kh_count(top_kh) - gun_nkh - 1, kouho_rest + 5);
    sstrtom(meanbuf, kouho_rest, 0);
    pos = 0xA;
    k = top_kh;
    i = 0;
    while (i < gun_num) {
        kouho_head[2] = i + 0x31;
        pos += sstrtom(meanbuf + pos, kouho_head, 0);
        q = meanbuf + pos;
        len = kouho_makedisp(cur_pos, cur_len, k, q);
        if (i == gun_nkh) {
            change_kind(q, len, 7);
        } else {
            change_kind(q, len, 0);
        }
        pos += len;
        if ((k = kh_followed(k)) == 0) {
            break;
        }
        i++;
    }
    while (pos < kwin_len) {
        sstrtom(meanbuf + pos, lit_485_0036E088, 0);
        pos++;
    }
}
