/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > imej_2.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the dictionary file: numbers, learning, page cache,
   entry handles and temporary pages.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imej.c; MH1's names stay, in the symbol lists too.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.".
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "capcom/types_4.h"

typedef long long s64;
typedef unsigned long long u64;
#include "access/ime_types.h"

#define ELEN(p) (((p)[0] + ((p)[1] << 8)) & 0xFFFF)

extern int dic_rw, dic_fd;
extern int gaku_mode, suji_mode;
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
/* The words every dictionary starts with. */
u8 title[34] = "ASK Copyright (C) ACCESS CO.,LTD.";
extern u8 mainindex[0x1000];
extern u8 mydicname[];
extern u8 *entry2code;
extern u8 *num_chars[3];

int strlen();
void strncpy();
void clear_allrtime();
int get_maxtime();
int update_entid_rtime();
int newwdlen();
void set_record();
void init_entid_tab(void);
int ask_strncmp();
int strcpy();
int FAskRom_Open(u8 *name, s32 mode);
int FAskRom_Close();
int FAskRom_Read();
int FAskRom_Write();
int FAskRom_Seek();
int seek_dic();
u8 *set_num();
void init_page_tab(void);
int write_temp(void);
int read_temp();
void reset_temp(void);
void init_node_tab(void);
void init_hash_tab(void);
void page_gc(void);
NODE **srch_node();
void clear_entid_tmp();
void clear_entid_tmpall();
int tmpoffset();
s32 isnum(u8 *s);
int tmp_touroku(u8 *key, WD *w, int rt);

/* Stores a word in the short-term word list (the words the player picked lately, which the engine learns so they come
   first next time) with a "recently used" value of 1. Words of the engine's own kinds CLS_KANJI (converted text
   ending in a kanji) and CLS_SYMBOL (a symbol) are stored as kind 0x27, the dictionary's kind for them. prev_learn
   runs it when the player confirms a line. In: `w`, the word. Out: 3 (done, also when
   learning is off), or -3 when no dictionary is open.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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
    if (w->cls == CLS_KANJI || w->cls == CLS_SYMBOL) {
        w->cls = 0x27;
    }
    buf[w->len] = 0;
    tmp_touroku(buf, w, 1);
    return 3;
}

/* Stores a word the dictionary did not know in the short-term word list, as the most recent choice among the entries
   that were on offer. A reading made only of digits is stored as a number (CLS_NUMBER, the engine's kind for a run of
   digits). kh_learn runs it when the player confirms such a word. In: `w`, the word and its reading; `list`, `n`, the
   dictionary numbers of the words that were on offer and how many. Out: 3 (done), or -3 when no dictionary is open.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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
        w->cls = CLS_NUMBER;
    }
    /* Take the next "recently used" value above the highest on offer, starting again at 1 when the values reach 255. */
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

/* Says whether a text holds only the digits 0 to 9. Out: 1 when it does. dic_newlearn asks it before it stores a new
   word.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 isnum(u8 *s) {
    u8 c;

    for (; (c = *s) != 0; s++) {
        if (c < 0x30 || c > 0x39) {
            return 0;
        }
    }
    return 1;
}

/* Says whether the typing engine's learning (remembering the player's choices so they come first next time) is
   switched on. Out: 1 on, 0 off. into_editing asks it when the engine gets ready for a new text.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00242000
int dic_getgaku(void) {
    return gaku_mode;
}

/* Writes a typed number in the way of writing last chosen by the player, or digit by digit when that way cannot write
   it. In: `s`, `len`, the digits typed and how many; `out`, where to put the candidate (one word offered to the
   player). Out: 1 (done), or -3 when no dictionary is open.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Writes a typed number as a candidate in one of four ways. Ways 0 and 1 write it digit by digit in two sets of
   full-width digits. Ways 2 and 3 write it the Japanese way in kanji, with the words for ten, hundred, thousand, and a
   larger unit every four digits; they handle up to 13 digits. In: `s`, `n`, the digits; `out`, where to write; `kind`,
   the way. Out: the place just after the candidate, or 0 when the number cannot be written this way.
   dic_get1num and dic_getallnum run it when the player converts a typed number.
   Code note: it is written in C's oldest style only so the code rebuilds the game's exact bytes; the game works the
   same.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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
    /* Step 1. The candidate's first five bytes describe it (the way used, then zeros); its text follows. */
    *(s16 *)out = kind;
    *(s16 *)(out + 2) = 0;
    out[4] = 0;
    p = out + 5;
    q = p;
    /* Step 2. For each digit: in ways 0 and 1, write its full-width form. */
    for (i = 0; i < n; i++) {
        d = s[i] - 0x30;
        if (kind < 2) {
            p[0] = num_chars[kind][d * 2]; /* num_chars: the rows of number characters, two bytes each */
            p[1] = num_chars[kind][d * 2 + 1];
            p += 2;
        } else {
            /* In ways 2 and 3: write the digit's kanji unless it is 0, or a 1 in front of ten or hundred where way 2
               leaves it out. Then write the unit for its position, leaving out the unit of a group that is all
               zeros. */
            /* Two counts for this digit: r, how many digits come after it; g, which place it holds in its group of four
               (0 ones, 1 tens, 2 hundreds, 3 thousands). */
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
                /* Pick the unit's kanji from the third row of num_chars: 0 or 4, ten (two forms); 5, hundred; 6,
                   thousand; 7 and up, the unit of each further group of four (ten thousand, a hundred million,
                   ...). */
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
    /* Step 3. Nothing written: this way cannot write the number. */
    if (p == out + 5) {
        return 0;
    }
    *p = 0;
    return p + 1;
}

/* Writes a typed number in every way it can be written, the way last chosen first: the choices the player steps
   through. In: `s`, `len`, the digits typed and how many; `out`, where to put the candidates; `cnt`, where to put how
   many. Out: 1 (done), or -3 when no dictionary is open.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* The dictionary's "open" step. The engine was written for a dictionary file on a disk, so it reaches the dictionary
   through five small steps (open, read, write, close, move); in the game each one hands over to the dictionary already
   loaded in memory (the FAskRom_ functions).
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00242420
int d_open(u8 *name, int mode) {
    return FAskRom_Open(name, mode);
}

/* The dictionary's "read" step: copies `size` bytes from the dictionary in memory into `buf` (see d_open for why the
   step exists).
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00242430
int d_read(int fd, void *buf, int size) {
    return FAskRom_Read(fd, buf, size);
}

/* The dictionary's "write" step: copies `size` bytes from `buf` into the dictionary in memory (see d_open).
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00242440
int d_write(int fd, void *buf, int size) {
    return FAskRom_Write(fd, buf, size);
}

/* The dictionary's "close" step. The dictionary stays in memory, so nothing is closed (see d_open and FAskRom_Close).
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00242450
int d_close(int fd) {
    return FAskRom_Close(fd);
}

/* The dictionary's "move" step: sets the place in the dictionary in memory where the next read or write starts (see
   d_open).
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00242460
int d_seek(int fd, int pos, int whence) {
    return FAskRom_Seek(fd, pos, whence);
}

/* Remembers the name of the dictionary to open later (open_dic, the next function). dic_open runs it when the lobby's
   keyboard opens the dictionary.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00242470
void set_dicname(u8 *name) {
    strcpy(mydicname, name);
}

/* Opens the dictionary and keeps its file number (the number every later read and write names it by). Out: 0, or -1
   when it cannot be opened. dic_open runs it when the lobby's keyboard opens the dictionary, and seek_dic when a move
   fails.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Closes the dictionary and forgets its file number (see open_dic). Out: 0, or -1 when closing fails.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x002424D0
int close_dic(void) {
    if (d_close(dic_fd) == -1) {
        dic_fd = -1;
        return -1;
    }
    dic_fd = -1;
    return 0;
}

/* Moves to a place in the dictionary, counted in bytes from its start, for the next read or write. If that fails it
   opens the dictionary again and tries once more. Out: 0, or -1 when it still fails.
   Every read and write of the dictionary runs it first.
   Code note: it is written in C's oldest style only so the code rebuilds the game's exact bytes; the game works the
   same.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00242510
int seek_dic(pos)
int pos;
{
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

/* Empties the store of dictionary pages held in memory and the table of remembered entries (set_entid_tab), when the
   dictionary is opened.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x002425A0
void init_page(void) {
    init_page_tab();
    init_entid_tab();
}

/* Reads the dictionary's header (the first 1,024 bytes of the file, which describe it) and takes its settings from
   it: the number of pages, which page of the short-term list is being filled, and the way of writing numbers. Out: 0,
   or -1 when the header cannot be read or does not start with the dictionary's title (a fixed text every dictionary
   file starts with).
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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
    /* Each setting is two bytes, low byte first: at 0x2E the page count, at 0x30 the short-term page, at 0x34 the
       way of writing numbers. */
    mainlower = 0;
    mainupper = h[0x2E] + (h[0x2F] << 8);
    old_temp = temp_page = h[0x30] + (h[0x31] << 8);
    old_suji = suji_mode = h[0x34] + (h[0x35] << 8);
    entry2upd = 0;
    return 0;
}

/* Writes the dictionary's header back when a setting kept in it has changed: the short-term page being filled, the way
   of writing numbers, or the quick index of short readings (see chk_entry2). The learning on/off setting is written
   with them. Out: 0, or -1 when it cannot be written. dic_close runs it when the engine closes the dictionary.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 (mh1-xbox src/main/ime/ime_nm.c)
int flush_head(void) {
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

/* Reads the dictionary's index: for each page, the first four letters of its first reading (4,096 bytes, just after
   the header). srch_page uses it to find the page a reading belongs on. Out: 0, or -1 when it cannot be read.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Says whether a reading of one or two kana is certainly not in the dictionary, from a quick index: a table of on-off
   marks (bits), one for each possible reading of one or two kana. It saves loading a page for nothing. In: `key`,
   `len`, the reading. Out: 1 when certainly absent, 0 when it may be there.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00242850
int chk_entry2(u8 *key, int len) {
    int b;
    int row;
    u8 *q;

    if (key[0] < 0xA1) {
        return 0;
    }
    /* The first kana picks a row of 11 bytes (88 marks); the second kana, or 0 for a one-kana reading, picks the
       mark. Kana codes start at 0xA1. */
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

/* Marks a reading of one or two kana as present in the quick index of short readings (see chk_entry2: the first kana
   picks a row of 11 bytes, the second the mark), and notes that the index must be saved. In: `key`, `len`, the
   reading and how many kana.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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
        *q |= 1 << (b & 7);
        entry2upd = 1;
    }
}

/* Finds the dictionary page a reading belongs on. It looks in the index of each page's first reading, which is in
   order: it checks the middle page, keeps the half the reading must be in, and repeats until one page is left. In:
   `key`, the reading. Out: the page number.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 (mh1-xbox src/main/ime/ime_nm.c)
int srch_page(u8 *key) {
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

/* Empties the store of ten dictionary pages held in memory, and links the ten places that hold them into one chain
   (each place points to the next), kept in order of use by load_page.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Writes one page held in memory back to its place in the dictionary. Pages are 1,024 bytes each and start 0x3400
   bytes into the file. Out: 0, or -1 when it cannot be written.
   Code note: the place in the file is worked out with very large numbers only so the code rebuilds the game's exact
   bytes; the game works the same.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Reads one page from its place in the dictionary into one of the ten places in memory that hold pages (`p`). Out: 0,
   or -1 when the place cannot be reached. A failed read is not reported.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00242D00
int read_page(PAGE *p) {
    if (seek_dic(((s64)p->id << 10) + 0x3400) == -1) {
        return -1;
    }
    d_read(dic_fd, p->data, 0x400);
    return 0;
}

/* Gives the contents of a dictionary page, from the ten pages held in memory when it is among them. The chain of held
   pages is kept in order of use, so the page used longest ago is the one replaced. In: `id`, the page number. Out: the
   page's data. The chain is the ten places that hold pages, each pointing to the next.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00242D60
u8 *load_page(int id) {
    PAGE *p;
    PAGE *prev;

    prev = 0;
    p = page_top;
    /* Step 1. Look along the chain. Found: move it to the front and return it. */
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
    /* Step 2. Not held: take the last slot in the chain, write its old page back if it was changed, read the wanted
       page into it, and move it to the front. */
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

/* Marks the dictionary page used last as changed, so it is written back later.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00242E20
void update_nowpage(void) {
    page_top->dirty = 1;
}

/* Writes every changed page held in memory back to the dictionary. The pages keep their "changed" mark, so a later
   flush writes them again; the code never clears it here.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00242E30
void flush_pages(void) {
    PAGE *p;

    for (p = page_top; p != 0; p = p->next) {
        if (p->dirty == 1) {
            write_page(p);
        }
    }
}

/* Frees all 128 entry numbers: the numbers the engine hands out to remember where it found a dictionary entry, so it
   can fetch the entry again (see set_entid_tab). It runs when the dictionary's pages are reset and after a word is
   added or removed (init_page, dic_touroku, dic_delete).
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void init_entid_tab(void) {
    s32 i;

    for (i = 127; i >= 0; i--) {
        entid_tab[i].cnt = 0;
    }
}

/* Remembers where an entry was found, and gives a number to fetch it by later. An entry already remembered keeps its
   number, and the count of users of that number goes up by one (freed when it reaches 0). In: `a`, `b`, the page and
   place in the main dictionary; `c`, the place in the short-term list; `rt`, its "recently used" value. Out: the
   number (0 to 127), or -1 when all are in use.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Loads the short-term word list from the dictionary file, or starts with an empty one when it cannot be read.
   dic_open runs it when the lobby's keyboard opens the dictionary.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x002431D0
void init_temp(void) {
    init_node_tab();
    init_hash_tab();
    if (read_temp() == -1) {
        reset_temp();
    }
    temp_updated = 0;
}

/* Writes the short-term word list back to the dictionary file when it has changed.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00243220
void flush_temp(void) {
    if (temp_updated != 0) {
        write_temp();
    }
}

/* Gets the short-term word list's index ready: all 512 links (small records that each hold one entry and point to the
   next link) go on the free chain, the chain of unused links waiting to be handed out.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00243250
void init_node_tab(void) {
    NODE *n;

    for (n = node_tab; n < node_tab + 511; n++) {
        n->next = n + 1;
    }
    n->next = 0;
    freelist = node_tab;
}

/* Empties the short-term word list's index: 80 short lists (slots); a small number worked out from a reading picks
   the slot it is kept in.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void init_hash_tab(void) {
    s32 i;

    for (i = 79; i >= 0; i--) {
        hash_tab[i] = 0;
    }
}

/* Empties the eight pages of the short-term word list (the words the player picked lately) and starts filling the
   first. It runs when the list cannot be read from the dictionary file.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Takes a link (a small record that holds one entry and points to the next) off the chain of unused links. When none
   is left, the oldest page of the short-term list is emptied first, which frees its links. Out: the link.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Puts a link of the short-term list's index back on the chain of unused links, for alloc_node to hand out again.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00243470
void free_node(NODE *n) {
    n->next = freelist;
    freelist = n;
}

/* Takes room for an entry in the page of the short-term list that is being filled. When it does not fit, the next page
   (the oldest) is emptied and used. In: `len`, the entry's size. Out: where to write it. Two zero bytes after it mark
   where the page's entries end.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00243480
u8 *alloc_record(int len) {
    u8 *r;

    if (temp_top > temp_end - len - 2) {
        page_gc();
    }
    r = temp_top;
    temp_top += len;
    temp_top[0] = 0;
    temp_top[1] = 0;
    return r;
}

/* Moves the short-term word list on to its next page. The eight pages are used in a ring, so the next page holds the
   oldest learned words; these are forgotten to make room.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x002435F0
void page_gc(void) {
    NODE *nd;
    NODE **link;
    u8 *p;
    s16 klen;
    u8 key[0x50];

    /* Step 1. Mark the end of the page that was being filled. */
    *temp_top = 0;
    temp_top++;
    *temp_top = 0;
    /* Step 2. Step to the next page of the ring. */
    temp_page = (temp_page + 1) % 8;
    temp_top = temp_pages[temp_page];
    p = temp_top;
    temp_end = p + 0x400;
    /* Step 3. For each entry in it, take its link out of the list's index and free the link. */
    while (ELEN(p) != 0) {
        klen = p[2];
        if (klen != 0) {
            /* Code note: klen is converted each time only to rebuild the game's exact bytes. */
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
    /* Step 4. Make remembered entries forget their places in this page. */
    clear_entid_tmpall(temp_page);
}

/* Writes the eight pages of the short-term word list to the dictionary file, 0x1400 bytes from its start (after the
   header, the index and the quick index). Out: 0, or -1 when it cannot be written.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Stores a word in the short-term word list, replacing the entry its reading had before. In: `key`, the reading; `w`,
   the word; `rt`, its "recently used" value. Out: 0.
   @bug: when the reading belongs at the end of its list, srch_node gives no link, and the code reads the entry
   through an empty link (one that points at memory place 0, nowhere) anyway. dic_tmptouroku and dic_newlearn run
   it when the engine learns a word.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00243BB0
int tmp_touroku(u8 *key, WD *w, int rt) {
    NODE *nd;
    NODE **link;
    NODE *n;
    u8 *rec;
    int need;
    int len;

    /* Step 1. The list has changed and must be saved. */
    temp_updated = 1;
    /* Step 2. If the reading is already there: blank the old entry, take its link out of the index and free it. */
    link = srch_node(key, w->len, &nd);
    len = w->len;
    rec = nd->rec;
    if (rec[2] == len && ask_strncmp(key, rec + 3, len) == 0) {
        rec[2] = 0;
        *link = nd->next;
        clear_entid_tmp(tmpoffset(nd->rec));
        free_node(nd);
    }
    /* Step 3. Get a link and room for the new entry, and write the entry. */
    n = alloc_node();
    rec = alloc_record(need = newwdlen(w));   /* Code note: one step only to rebuild the game's exact bytes */
    set_record(rec, need, w, rt);
    /* Step 4. Put the link into the index at its sorted place. */
    link = srch_node(key, w->len, &nd);
    n->rec = rec;
    n->next = nd;
    *link = n;
    return 0;
}
