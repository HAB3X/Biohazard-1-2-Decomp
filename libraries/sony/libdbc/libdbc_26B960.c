// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libdbc > libdbc_26B960.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libdbc/libdbc_26B960.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */


#include "sdk/libpad2_port.h"


/* Says whether a new reading has arrived from a controller since the last time this was asked. The controller library
   asks it each time the game reads a controller (scePad2GetState). Sony's name speaks of DMA, the hardware copy that
   brings each reading over from the second processor. In: `port`, the connection. Out: 1 when there is a new one, 0
   when not.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc_26B960.c scePad2CheckDma
int scePad2CheckDma(int port)  {
    /* Compare the newest reading's running count with the one remembered from last time. A count of 0 is a cleared
       reading: nothing has arrived yet. */
    Pad2Reading* r = scePad2GetSide(port);
    int v = r->count;
    if (v == 0) return 0;
    if (v == pad2_info[port].lastCount) return 0;
    pad2_info[port].lastCount = v;
    return 1;
}


/* Works out where each button's value sits in the data a controller sends. The controller library runs it when it
   reads a controller's list of buttons (scePad2GetButtonProfile, scePad2Read). A controller reports which of 40
   possible buttons it has. The ones it has are packed one after another: a whole byte each (a number from 0 to 255)
   for pressure-sensitive buttons and sticks, one bit each (a single on-off value; 8 make a byte) for plain buttons.
   In: `bits`, one bit per button the controller has. Out through `o`: for each of the 40, whether it is there, and its
   byte and bit. Returns 1.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc_26B960.c scePad2SetButtonOrder
int scePad2SetButtonOrder(unsigned char *bits, Pad2Button *o)  {
    /* `bit` steps through the controller's list; `a` and `b` are the byte and bit where the next button's value
       sits in the data. */
    int i, bit = 0, a = 0, b = 0;
    /* Go through the 40 possible buttons. */
    for (i = 0; i < PAD2_BUTTONS; i++, o++) {
        /* The controller has this one: record where it sits. */
        if ((*bits >> bit) & 1) {
            o->present = 1;
            o->byte = a;
            o->bit = b;
            /* Buttons 16 to 31 and 35 to 38 are the kind that take a whole byte. The rest take one bit; after eight of
               those the next byte starts. */
            if ((unsigned int)(i - 16) < 16 || (unsigned int)(i - 35) < 4) {
                o->size = 8;
                a++;
            } else {
                b++;
                o->size = 1;
                if ((b & 7) == 0) {
                    a++;
                    b = 0;
                }
            }
        /* The controller lacks this one. */
        } else {
            o->present = 0;
            o->byte = 0;
            o->bit = 0;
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

/* Turns a controller state number (0 to 3) into its name as text, for messages on a developer's screen. The four
   names are in the table dat_0048B260, in the game's data. Any other number gives an empty text. No code in the game
   calls it; it comes with the library. In: `i`, the number; `dst`, where to write.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc_26B960.c scePad2StateIntToStr
void scePad2StateIntToStr(unsigned int i, char* dst)  {
    /* A known state: copy its name from the table. Otherwise write an empty text. */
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

/* Asks a controller which rumble motors it has. The game's controller reading (read_pad_socket) asks it when a
   controller is plugged in. In: `port`, the connection; `out`, where to put the answer. Out: the answer's size in
   bytes, or a negative error number.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc_26B960.c sceVibGetProfile
int sceVibGetProfile(int port, unsigned char *out)  {
    int buf;
    int r;
    DbcCmd_baa8 c;

    /* Build the question in the driver's own numbering: command 2, mode 2, an answer of up to 3 bytes, device kind 1.
       Sony's library always asks this question with these numbers; what each stands for inside the driver is not
       known yet. */
    c.cmd = 2;
    c.mode = 2;
    c.len = 3;
    c.dev = 1;
    r = sceDbcReceiveData(port, c, &buf, out);
    if (r < 0) return r;
    return buf;
}
