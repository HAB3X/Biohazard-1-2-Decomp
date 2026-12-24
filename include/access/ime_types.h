/* The records of ACCESS's ASK kana-kanji engine (the game's Japanese typing), one copy for every file in
   libraries/access/ask_kana_kanji. The engine turns typed kana into kanji words: it cuts the typed text into clauses
   (a clause is one unit of a sentence, such as a word and the particles after it), looks each one up in the
   dictionary and offers the player a list of words to pick from. The struct and member names are Monster Hunter's
   (MH1, which has the same library); members MH1 left as raw offsets are named here where the code shows their use.
   A member still called xNN is one no function in the tree reads.
   The words these comments use are explained in libraries/README.md.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
#ifndef ACCESS_IME_TYPES_H
#define ACCESS_IME_TYPES_H

/* The grammar classes the engine gives by itself: to text that is not a dictionary word, and to the sentence's end.
   Dictionary words carry the dictionary's own class numbers (parts of speech). */
enum {
    CLS_PLAIN = 0x19,  /* a run of letters, a bracket, katakana, or converted text that is not kanji or a symbol */
    CLS_NUMBER = 0x1F, /* a run of digits */
    CLS_KANJI = 0x28,  /* converted text ending in a kanji; also the stand-in class of a clause no word fits */
    CLS_SYMBOL = 0x29, /* a half-width symbol, or converted text ending in a full-width symbol */
    CLS_END = 0xFF     /* a punctuation mark that ends the sentence: no clause follows it */
};

/* Dictionary classes from this one up always store a form byte in the dictionary (see newwdlen). */
#define CLS_FIRST_WITH_FORM 0x2D

/* Added to a word's place in its entry (KH.place) when the entry is in the short-term list, the words the player
   picked lately, rather than in the main dictionary. */
#define PLACE_SHORT_TERM 0x8000

/* How henkan converts (kept in henkan_mode while it runs). The game uses only the first two. */
enum {
    HENKAN_ALL = 0,       /* convert the whole text, choosing every clause by score */
    HENKAN_FIRST_LEN = 1, /* the first clause's length is given (the player made it longer or shorter) */
    HENKAN_FIRST_SET = 2, /* the same, and the clause after it is scored as following a prefix */
    HENKAN_AS_TYPED = 3   /* 3 and up: the text may still grow, so a choice that needs its end waits (answer 0) */
};

/* What the engine is doing (kept in func_mode). The code also tests ">= 2", so 2 may have been a fourth state; nothing
   in the game sets it. */
enum {
    FUNC_CLOSED = 0,    /* no dictionary open */
    FUNC_OPEN = 1,      /* dictionary open, nothing being converted */
    FUNC_CONVERTING = 3 /* a line has been converted and the player is choosing words */
};

typedef struct PW PW;
typedef struct KH KH;
typedef struct CH CH;
typedef struct PWM PWM;
typedef struct KL KL;
typedef struct BS BS;
typedef struct NODE NODE;
typedef struct PAGE PAGE;

/* A dictionary word behind a clause or a candidate (its first 16 bytes are laid out as a CH). */
struct PW {
    s16 len;                /* 0x00: how many typed kana the word covers; 0 for a prefix */
    u8 cls;                 /* 0x02: grammar class (CLS_ above, or the dictionary's) */
    u8 form;                /* 0x03: grammar form (which ending a verb takes) */
    s32 x04;
    unsigned long long id;  /* 0x08: the word's number in the dictionary; -1 for none */
};

/* A candidate: one word the player can pick for a clause. Long words run on into more KH records (see flag). */
struct KH {
    u8 flag;      /* 0x00: bit 0 set: the text runs on into the next record; 0x80: no dictionary word */
    u8 str[5];    /* 0x01: the first bytes of the word's text */
    u8 len;       /* 0x06: how many typed kana it covers */
    u8 x07;       /* 0x07: a byte copied from the fetched word's header */
    PW *pw;       /* 0x08: the dictionary word it came from */
    u16 place;    /* 0x0C: the word's place in its dictionary entry, + PLACE_SHORT_TERM from the short-term list;
                     for a number, its way of writing (0 to 3); 0xFFFF for typed text with no word */
    u16 recent;   /* 0x0E: the word's "recently used" value, which raises its rank */
    KH *next;     /* 0x10 */
};

/* A word found in the dictionary that starts at one typed kana (kept per kana in HCHAR.ch). */
struct CH {
    s16 len;                /* 0x00: how many typed kana it covers */
    u8 cls;                 /* 0x02: grammar class */
    u8 form;                /* 0x03: grammar form */
    s32 x04;
    unsigned long long id;  /* 0x08: the word's number in the dictionary; -1 for a ready-made word */
    u16 recent;             /* 0x10: its "recently used" value */
    u16 x12;
    CH *next;               /* 0x14 */
};

/* A chain of endings (particles and verb endings) that can follow a word (see pword_list). */
struct PWM {
    s16 len;        /* 0x00: how many typed kana the whole chain covers */
    u8 cls;         /* 0x02: the first ending's grammar class */
    u8 form;        /* 0x03: and its form */
    u8 last_cls;    /* 0x04: the last ending's grammar class: the class of the clause it closes */
    u8 last_form;   /* 0x05: and its form */
    PWM *next;      /* 0x08 */
};

/* One entry of a list of candidates offered for a clause, with its rank. */
struct KL {
    BS *bs;     /* 0x00: the clause */
    u16 pri;    /* 0x04: rank: higher is offered first */
    KH *kh;     /* 0x08: the candidate */
    KL *next;   /* 0x0C */
};

/* A word to add to the dictionary, or one read from it. */
typedef struct WD {
    u8 *yomi;   /* 0x00: its reading, in kana codes */
    s16 len;    /* 0x04: the reading's length */
    s8 x06;
    u8 cls;     /* 0x07: grammar class (part of speech) */
    u8 form;    /* 0x08: grammar form */
    u8 *tango;  /* 0x0C: the word itself */
} WD;

/* A clause that can start at one typed kana: its length, its class and its score (kept per kana in HCHAR.bs). */
struct BS {
    s16 len;        /* 0x00: how many typed kana the clause covers */
    u8 cls;         /* 0x02: the grammar class of its end (CLS_END: it ends the sentence) */
    u8 form;        /* 0x03: grammar form */
    PW *pw;         /* 0x04: its dictionary word; 0 for none */
    u16 score;      /* 0x08: its score: the best it reaches with any clause after it (bs_point) */
    s16 carried;    /* 0x0A: points carried over from the clause chosen before it (bs_ctd, bs_prefix) */
    BS *next;       /* 0x0C */
};

/* Everything the engine knows about one typed kana: the endings, words, clauses and candidates that start there. One
   per kana, in hchar[80]. A list pointer of -1 marks "looked up: nothing found". */
typedef struct HCHAR {
    s32 endings;    /* 0x00: the entry of the ending table (pword) that starts here; -1 not looked up yet */
    void *ch;       /* 0x04: the words found here (CH list) */
    BS *bs;         /* 0x08: the clauses that can start here */
    KH *kh;         /* 0x0C: the candidates for the clause chosen here */
    s32 x10;
    s8 settled;     /* 0x14: 1 when the clause here is final (henkan) */
    s8 clause_len;  /* 0x15: the length of the clause chosen here; 0 when none starts here */
    s8 first_len;   /* 0x16: the clause's length when it was first settled */
    s8 partial;     /* 0x17: the longest length a dictionary word still matched part-way; -1 none yet */
    s8 ending_reach; /* 0x18: how many kana the ending search compared (srch_pword) */
    s8 x19;
    s8 x1A;
    s8 x1B;
} HCHAR;

/* One kana formed from the typed letters. */
typedef struct KANA {
    u16 ch;     /* 0x00: the kana's code */
    u16 pad;
    s32 n;      /* 0x04: how many typed letters made it */
} KANA;

typedef struct CNTAB {
    s16 a;
    s16 b;
} CNTAB;

/* What the engine still has to read of the dictionary. */
typedef struct ASKROM {
    long long rest; /* 0x00: bytes left */
    u8 *cur;        /* 0x08: the next byte to read */
} ASKROM;

/* One page of the dictionary held in memory. */
struct PAGE {
    s32 id;         /* 0x000: the page's number */
    s32 dirty;      /* 0x004: 1 when it changed and must be written back */
    PAGE *next;     /* 0x008 */
    u8 data[0x400]; /* 0x00C: the page's 1,024 bytes */
};

typedef struct ENTID {
    u8 cnt;     /* 0x00 */
    u8 rtime;   /* 0x01 */
    u16 a;      /* 0x02 */
    s16 b;      /* 0x04 */
    s16 c;      /* 0x06 */
} ENTID;

/* One link of a list of dictionary records. */
struct NODE {
    u8 *rec;    /* 0x00: the record */
    NODE *next; /* 0x04 */
};

/* One grammar class a dictionary entry's words have (see set_synref). */
typedef struct SYN {
    u8 cls;     /* 0x00: grammar class */
    u8 form;    /* 0x01: grammar form; 0 for none */
    u8 x02;
    u8 x03;
    u16 recent; /* 0x04: the "recently used" value */
} SYN;

/* The result of a dictionary look-up: the word found and the grammar classes its entry has. */
typedef struct SYNR {
    s16 len;                /* 0x00: how many typed kana the word covers */
    s16 x02;
    s16 x04;
    s16 x06;
    long long id;           /* 0x08: the entry's number in the dictionary */
    s16 partial;            /* 0x10: the longest length a word still matched part-way */
    s16 x12;
    s16 count;              /* 0x14: how many classes syn holds */
    SYN syn[32];            /* 0x16 */
} SYNR;

/* Where a search of the dictionary's pages ended. */
typedef struct SRCH {
    s16 page;   /* 0x00: the page */
    s16 off;    /* 0x02: the entry's place in the page */
    s16 len;    /* 0x04: how many typed kana the word found covers */
    s16 partial; /* 0x06: the longest length a word still matched part-way */
    s32 x08;
    u8 *ent;    /* 0x0C: the entry */
} SRCH;

#endif
