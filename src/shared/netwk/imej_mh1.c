/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/ime/imej.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define dic_fd D_0023B798
#define dic_rw D_0023B79C
#define entry2code D_0023B7A0
#define entry2upd D_0023C130
#define freelist D_0023C15C
#define gaku_mode D_0023C128
#define mainlower D_0023C144
#define mainupper D_0023C148
#define old_suji D_0023C134
#define old_temp D_0023C13C
#define page_top D_0023C140
#define suji_mode D_0023C12C
#define temp_end D_0023C150
#define temp_page D_0023C158
#define temp_top D_0023C154
#define temp_updated D_0023C14C

#define num_chars D_005E7A28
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

/* learn the chosen candidate (pos, len unused) */
// src: MH1 0x00241DF0
int dic_tmptouroku(WD *w) {
    u8 buf[0x50];

    if (gaku_mode == 0) {
        return 3;
    }
    if (dic_fd == -1) {
        return -3;
    }
    strncpy(buf, w->yomi, w->len);
    if (w->x07 == 0x28 || w->x07 == 0x29) {
        w->x07 = 0x27;
    }
    buf[w->len] = 0;
    tmp_touroku(buf, w, 1);
    return 3;
}

// src: MH1 0x00241E90
int dic_newlearn(WD *w, u64 *list, int n) {
    u8 buf[0x50];
    int rt;

    if (gaku_mode == 0) {
        return 3;
    }
    if (dic_fd == -1) {
        return -3;
    }
    strncpy(buf, w->yomi, w->len);
    buf[w->len] = 0;
    if (isnum(buf) != 0) {
        w->x07 = 0x1F;
    }
    rt = get_maxtime(list, n);
    rt++;
    if (rt == 0xFF) {
        clear_allrtime(list, n);
        rt = 1;
    }
    tmp_touroku(buf, w, rt);
    update_entid_rtime(list, n, rt);
    return 3;
}

int isnum(u8 *p);

s32 isnum(u8 *s) {
    u8 c;

    for (; (c = *s) != 0; s++) {
        if (c < 0x30 || c > 0x39) {
            return 0;
        }
    }
    return 1;
}

// src: MH1 0x00242000
int dic_getgaku(void) {
    return gaku_mode;
}

// src: MH1 0x00242010
int dic_get1num(u8 *s, int len, u8 *out) {
    if (dic_fd == -1) {
        return -3;
    }
    if (set_num(s, len, out, suji_mode) == 0) {
        set_num(s, len, out, 0);
    }
    return 1;
}

u8 *set_num(s, n, out, kind)
u8 *s;
s16 n;
u8 *out;
int kind;
{
    u8 *p;
    u8 *q;
    int i;
    int r;
    int d;
    int idx;
    int k;
    int g;
    u8 **cp;

    if (kind >= 2 && n > 13) {
        return 0;
    }
    *(s16 *)out = kind;
    *(s16 *)(out + 2) = 0;
    out[4] = 0;
    p = out + 5;
    q = p;
    for (i = 0; i < n; i++) {
        d = s[i] - 0x30;
        if (kind < 2) {
            p[0] = num_chars[kind][d * 2];
            p[1] = num_chars[kind][d * 2 + 1];
            p += 2;
        } else {
            r = n - i - 1;
            g = r % 4;
            if (d != 0 && (kind != 2 || d != 1 || (u32)(g - 1) > 1)) {
                k = (d > 0 && d <= 3) ? kind - 1 : 1;
                cp = &num_chars[k];
                p[0] = (*cp)[d * 2];
                p[1] = (*cp)[d * 2 + 1];
                p += 2;
            }
            if (r != 0 && (g != 0 || q != p) && (g == 0 || d != 0)) {
                if (g == 0) {
                    idx = r / 4 + 6;
                } else if (g == 1) {
                    idx = (kind == 2) ? 4 : 0;
                } else {
                    idx = g + 3;
                }
                p[0] = num_chars[2][idx * 2];
                p[1] = num_chars[2][idx * 2 + 1];
                p += 2;
                if (g == 0) {
                    q = p;
                }
            }
        }
    }
    if (p == out + 5) {
        return 0;
    }
    *p = 0;
    return p + 1;
}

// src: MH1 0x002422C0
int dic_getallnum(u8 *s, int len, u8 *out, int *cnt) {
    int k;
    u8 *r;

    if (dic_fd == -1) {
        return -3;
    }
    *cnt = 0;
    r = set_num(s, len, out, suji_mode);
    if (r != 0) {
        out = r;
        (*cnt)++;
    }
    for (k = 0; k < 4; k++) {
        if (k != suji_mode) {
            r = set_num(s, len, out, k);
            if (r != 0) {
                out = r;
                (*cnt)++;
            }
        }
    }
    return 1;
}

int ask_strncmp(u8 *a, u8 *b, int n);

// src: MH1 0x00242420
int d_open() {
    return FAskRom_Open();
}

// src: MH1 0x00242430
int d_read() {
    return FAskRom_Read();
}

// src: MH1 0x00242440
int d_write() {
    return FAskRom_Write();
}

// src: MH1 0x00242450
int d_close() {
    return FAskRom_Close();
}

// src: MH1 0x00242460
int d_seek() {
    return FAskRom_Seek();
}

// src: MH1 0x00242470
void set_dicname(u8 *name) {
    strcpy(mydicname, name);
}

// src: MH1 0x00242480
int open_dic(void) {
    int fd;

    fd = d_open(mydicname, dic_rw);
    if (fd == -1) {
        dic_fd = -1;
        return -1;
    }
    dic_fd = fd;
    return 0;
}

// src: MH1 0x002424D0
int close_dic(void) {
    if (d_close(dic_fd) == -1) {
        dic_fd = -1;
        return -1;
    }
    dic_fd = -1;
    return 0;
}

// src: MH1 0x00242510
int seek_dic(pos)
int pos; {
    if (d_seek(dic_fd, pos, 0) == -1) {
        if (open_dic() != 0) {
            return -1;
        }
        if (d_seek(dic_fd, pos, 0) == -1) {
            return -1;
        }
    }
    return 0;
}

// src: MH1 0x002425A0
void init_page(void) {
    init_page_tab();
    init_entid_tab();
}

// src: MH1 0x002425D0
int read_head(void) {
    u8 *h;

    if (seek_dic(0) == -1) {
        return -1;
    }
    if (d_read(dic_fd, header, 0x400) != 0x400) {
        return -1;
    }
    h = header;
    if (ask_strncmp(h, title, strlen(title)) != 0) {
        return -1;
    }
    mainlower = 0;
    mainupper = h[0x2E] + (h[0x2F] << 8);
    old_temp = temp_page = h[0x30] + (h[0x31] << 8);
    old_suji = suji_mode = h[0x34] + (h[0x35] << 8);
    entry2upd = 0;
    return 0;
}

int flush_head(void);

// src: MH1 (mh1-xbox src/main/ime/ime_nm.c)
int flush_head(void)
{
    u8 *p;

    p = header + 0x30;
    if (temp_page == old_temp && suji_mode == old_suji && entry2upd == 0) {
        return 0;
    }
    p[0] = temp_page % 256;
    p[1] = temp_page / 256;
    p[2] = gaku_mode % 256;
    p[3] = gaku_mode / 256;
    p[4] = suji_mode % 256;
    p[5] = suji_mode / 256;
    if (seek_dic(0) == -1) {
        return -1;
    }
    if (d_write(dic_fd, header, 0x400) != 0x400) {
        return -1;
    }
    return 0;
}

// src: MH1 0x002427F0
int read_index(void) {
    if (seek_dic(0x400) == -1) {
        return -1;
    }
    if (d_read(dic_fd, mainindex, 0x1000) != 0x1000) {
        return -1;
    }
    return 0;
}

// src: MH1 0x00242850
int chk_entry2(u8 *key, int len) {
    int b;
    int row;
    u8 *q;

    if (key[0] < 0xA1) {
        return 0;
    }
    row = key[0] - 0xA1;
    if ((s16)len == 1) {
        b = 0;
    } else {
        if (key[1] < 0xA1) {
            return 0;
        }
        b = key[1] - 0xA0;
    }
    q = &entry2code[(b >> 3) + row * 0xB];
    if ((1 << (b & 7)) & *q) {
        return 0;
    }
    return 1;
}

// src: MH1 0x00242900
void set_entry2(u8 *key, int len) {
    int b;
    int row;
    u8 *q;

    if (key[0] >= 0xA1) {
        row = key[0] - 0xA1;
        if ((s16)len == 1) {
            b = 0;
        } else {
            if (key[1] < 0xA1) {
                return;
            }
            b = key[1] - 0xA0;
        }
        q = &entry2code[(b >> 3) + row * 0xB];
        *q |= (1 << (b & 7)) & 0xFF;
        entry2upd = 1;
    }
}

int srch_page(u8 *key);

int page_fix(int page, u8 *key);

int calc_pulen(int page, u8 *key);

int prefix(u8 *a, u8 *b, int n);

// src: MH1 (mh1-xbox src/main/ime/ime_nm.c)
int srch_page(u8 *key)
{
    int hi;
    int lo;
    int mid;
    int c;

    hi = mainupper;
    lo = mainlower;
    while (lo + 1 < hi) {
        mid = (hi + lo) / 2;
        c = ask_strncmp(key, mainindex + mid * 4, 4);
        if (c == 0) {
            return mid;
        }
        if (c > 0) {
            lo = mid;
        } else {
            hi = mid;
        }
    }
    if (ask_strncmp(key, mainindex + lo * 4, 4) < 0) {
        lo--;
    }
    return lo;
}

// src: MH1 0x00242B90
void init_page_tab(void) {
    PAGE *p;

    page_top = page_tab;
    for (p = page_tab; p < page_tab + 9; p++) {
        p->id = -1;
        p->dirty = 0;
        p->next = p + 1;
    }
    p->id = -1;
    p->dirty = 0;
    p->next = 0;
}

// src: MH1 0x00242C90
int write_page(PAGE *p) {
    if (seek_dic(((s64)p->id << 10) + 0x3400) == -1) {
        return -1;
    }
    if (d_write(dic_fd, p->data, 0x400) != 0x400) {
        return -1;
    }
    return 0;
}

// src: MH1 0x00242D00
int read_page(PAGE *p) {
    if (seek_dic(((s64)p->id << 10) + 0x3400) == -1) {
        return -1;
    }
    d_read(dic_fd, p->data, 0x400);
    return 0;
}

// src: MH1 0x00242D60
u8 *load_page(int id) {
    PAGE *p;
    PAGE *prev;

    prev = 0;
    p = page_top;
    for (;;) {
        if (p->id == id) {
            if (prev != 0) {
                prev->next = p->next;
                p->next = page_top;
                page_top = p;
            }
            return p->data;
        }
        if (p->next == 0) {
            break;
        }
        prev = p;
        p = p->next;
    }
    prev->next = 0;
    p->next = page_top;
    page_top = p;
    if (p->dirty == 1) {
        write_page(p);
    }
    p->id = id;
    p->dirty = 0;
    read_page(p);
    return p->data;
}

// src: MH1 0x00242E20
void update_nowpage(void) {
    page_top->dirty = 1;
}

// src: MH1 0x00242E30
void flush_pages(void) {
    PAGE *p;

    for (p = page_top; p != 0; p = p->next) {
        if (p->dirty == 1) {
            write_page(p);
        }
    }
}

void init_entid_tab(void);

int set_entid_tab(int a, int b, int c, int rt);

int get_entid_tab(unsigned long id, int *b, int *c, int *rt);

int get_maxtime(int *ids, int n);

int update_entid_rtime(int *ids, int n, int rt);

int free_entid_tab(unsigned int id);

void clear_entid_tmpall(int pg);

void clear_entid_tmp(int v);

void init_entid_tab(void) {
    s32 i;

    for (i = 0x7F; i >= 0; i--) {
        entid_tab[i].cnt = 0;
    }
}

// src: MH1 0x00243400 (set_entid_tab)
int set_entid_tab(int a, int b, int c, int rt) {
    ENTID *e = entid_tab;
    int free = -1;
    int i;

    for (i = 0; i < 128; i++, e++) {
        if (e->cnt == 0) {
            if (free == -1) {
                free = i;
            }
        } else if (e->a == a && e->b == b && e->c == c) {
            e->cnt++;
            return i;
        }
    }
    if (free == -1) {
        return -1;
    }
    e = &entid_tab[free];
    e->cnt = 1;
    e->a = a;
    e->b = b;
    e->c = c;
    e->rtime = rt;
    return free;
}

// src: MH1 0x002431D0
void init_temp(void) {
    init_node_tab();
    init_hash_tab();
    if (read_temp() == -1) {
        reset_temp();
    }
    temp_updated = 0;
}

// src: MH1 0x00243220
void flush_temp(void) {
    if (temp_updated != 0) {
        write_temp();
    }
}

// src: MH1 0x00243250
void init_node_tab(void) {
    NODE *n;

    for (n = node_tab; n < node_tab + 511; n++) {
        n->next = n + 1;
    }
    n->next = 0;
    freelist = node_tab;
}

void init_hash_tab(void);

void init_hash_tab(void) {
    s32 i;

    for (i = 0x4F; i >= 0; i--) {
        hash_tab[i] = 0;
    }
}

// src: MH1 0x00243360
void reset_temp(void) {
    int i;
    u8 *p;

    for (i = 0; i < 8; i++) {
        p = temp_pages[i];
        p[1] = 0;
        p[0] = 0;
    }
    temp_top = temp_pages[0];
    temp_end = temp_pages[1];
    temp_page = 0;
}

int hashfunc(u8 *key);

// src: MH1 0x00243430
NODE *alloc_node(void) {
    NODE *n;

    if (freelist == 0) {
        page_gc();
    }
    n = freelist;
    freelist = n->next;
    return n;
}

// src: MH1 0x00243470
void free_node(NODE *n) {
    n->next = freelist;
    freelist = n;
}

// src: MH1 0x00243480
u8 *alloc_record(int len) {
    u8 *r;

    if ((u32)temp_top > (u32)(temp_end - len - 2)) {
        page_gc();
    }
    r = temp_top;
    temp_top += len;
    temp_top[0] = 0;
    temp_top[1] = 0;
    return r;
}

// src: MH1 0x002435F0
void page_gc(void) {
    NODE *nd;
    NODE **link;
    u8 *p;
    s16 klen;
    u8 key[0x50];

    *temp_top = 0;
    temp_top++;
    *temp_top = 0;
    temp_page = (temp_page + 1) % 8;
    temp_top = temp_pages[temp_page];
    p = temp_top;
    temp_end = p + 0x400;
    while (ELEN(p) != 0) {
        klen = p[2];
        if (klen != 0) {
            strncpy(key, p + 3, (int)klen);
            key[(s16)klen] = 0;
            link = srch_node(key, klen, &nd);
            if (nd->rec == p) {
                *link = nd->next;
                free_node(nd);
            }
        }
        p += ELEN(p);
    }
    clear_entid_tmpall(temp_page);
}

int tmpoffset(u8 *p);

u8 *load_temp(int off);

int read_temp(void);

// src: MH1 0x00243920
int write_temp(void) {
    if (seek_dic(0x1400) == -1) {
        return -1;
    }
    if (d_write(dic_fd, temp_pages, 0x2000) != 0x2000) {
        return -1;
    }
    return 0;
}

int newwdlen(WD *w);

int updwdlen(WD *w);

void set_record(u8 *r, int len, WD *w, int rt);

void upd_record(u8 *r, int add, WD *w, int rt);

// src: MH1 0x00243BB0
int tmp_touroku(u8 *key, WD *w, int rt) {
    NODE *nd;
    NODE **link;
    NODE *n;
    u8 *rec;
    int need;
    int len;

    temp_updated = 1;
    link = srch_node(key, w->len, &nd);
    len = w->len;
    rec = nd->rec;
    if (rec[2] == len && ask_strncmp(key, rec + 3, len) == 0) {
        rec[2] = 0;
        *link = nd->next;
        clear_entid_tmp(tmpoffset(nd->rec));
        free_node(nd);
    }
    n = alloc_node();
    rec = alloc_record(need = newwdlen(w));
    set_record(rec, need, w, rt);
    link = srch_node(key, w->len, &nd);
    n->rec = rec;
    n->next = nd;
    *link = n;
    return 0;
}
