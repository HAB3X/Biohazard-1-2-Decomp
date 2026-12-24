// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libdbc > libdbc_26B960.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libdbc/libdbc_26B960.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define D_004FBB88 pad2_info

typedef struct { int f0; int f4; int f8; int fc; char pad[0x334 - 0x10]; } E26B960;

extern E26B960 D_004FBB88[];

typedef struct { char pad[0x7C]; int f7c; } R26B960;

extern R26B960* scePad2GetSide(int port);

/* Says whether a new reading has arrived from a controller since the last time this was asked. In: `port`, the
   connection. Out: 1 when there is a new one, 0 when not.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc_26B960.c scePad2CheckDma
int scePad2CheckDma(int port)  {
    /* Compare the newest reading's running count with the one remembered from last time. */
    R26B960* r = scePad2GetSide(port);
    int v = r->f7c;
    if (v == 0) return 0;
    if (v == D_004FBB88[port].f8) return 0;
    D_004FBB88[port].f8 = v;
    return 1;
}

typedef struct { int on; int w; int a; int b; } DbcBit;

/* Works out where each button's value sits in the data a controller sends. A controller reports which of 40 possible
   buttons it has. The ones it has are packed one after another: a whole byte each for pressure-sensitive buttons and
   sticks, one bit each for plain buttons.
   In: `bits`, one bit per button the controller has. Out through `o`: for each of the 40, whether it is there, and its
   byte and bit. Returns 1.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc_26B960.c scePad2SetButtonOrder
int scePad2SetButtonOrder(unsigned char *bits, DbcBit *o)  {
    int i, bit = 0, a = 0, b = 0;
    /* Go through the 40 possible buttons. */
    for (i = 0; i < 40; i++, o++) {
        /* The controller has this one: record where it sits. */
        if ((*bits >> bit) & 1) {
            o->on = 1;
            o->a = a;
            o->b = b;
            /* Buttons 16 to 31 and 35 to 38 are the kind that take a whole byte. The rest take one bit; after eight of
               those the next byte starts. */
            if ((unsigned int)(i - 16) < 16 || (unsigned int)(i - 35) < 4) {
                o->w = 8;
                a++;
            } else {
                b++;
                o->w = 1;
                if ((b & 7) == 0) {
                    a++;
                    b = 0;
                }
            }
        /* The controller lacks this one. */
        } else {
            o->on = 0;
            o->a = 0;
            o->b = 0;
        }
        /* Move to the next bit of the "which buttons" list. */
        bit++;
        if ((bit & 7) == 0) {
            bits++;
            bit = 0;
        }
    }
    return 1;
}

void Libc_Strcpy__as_strcpy(char* d, char* s) __asm__("strcpy");

extern void * const dat_0048B260[4];

extern char D_00223278[];

extern void Libc_Strcpy__as_strcpy(char* d, char* s);

/* Turns a controller state number (0 to 3) into its name as text, for debug messages. Any other number gives an empty
   text. In: `i`, the number; `dst`, where to write.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc_26B960.c scePad2StateIntToStr
void scePad2StateIntToStr(unsigned int i, char* dst)  {
    if (i < 4) {
        Libc_Strcpy__as_strcpy(dst, ((char**)dat_0048B260)[i]);
        return;
    }
    dst[0] = D_00223278[0];
}

typedef struct {
    unsigned long cmd : 14;
    unsigned long mode : 2;
    unsigned long len : 8;
    unsigned long dev : 8;
} DbcCmd_baa8;

extern int sceDbcReceiveData(int port, DbcCmd_baa8 cmd, int *len, unsigned char *out);

/* Asks a controller which rumble motors it has. In: `port`, the connection; `out`, where to put the answer. Out: the
   answer's size in bytes, or a negative error number.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc_26B960.c sceVibGetProfile
int sceVibGetProfile(int port, unsigned char *out)  {
    int buf;
    int r;
    DbcCmd_baa8 c;

    c.cmd = 2;
    c.mode = 2;
    c.len = 3;
    c.dev = 1;
    r = sceDbcReceiveData(port, c, &buf, out);
    if (r < 0) return r;
    return buf;
}
