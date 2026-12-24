/* Declarations for Sony's controller library (libpad2): the record it keeps for each controller connection, and the
   reading the driver writes for it. libpad2's files and libdbc_26B960.c share them.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef SDK_LIBPAD2_PORT_H
#define SDK_LIBPAD2_PORT_H

/* Where one button's value sits in a reading's data (scePad2SetButtonOrder works it out; scePad2GetButtonInfo reads
   it). */
typedef struct Pad2Button {
    int present; /* 0x0: 1 when the controller has this button */
    int size;    /* 0x4: 1 (one bit, 0 when pressed) or 8 (a whole byte: a pressure button or a stick) */
    int byte;    /* 0x8: which byte of the data */
    int bit;     /* 0xC: which bit of that byte */
} Pad2Button;

/* The 40 buttons a controller can report. */
#define PAD2_BUTTONS 40

/* One reading from a controller, as the driver writes it. Each connection has two, one after the other, and the
   driver fills them in turn; the newer has the larger `count`. */
typedef struct Pad2Reading {
    unsigned char state;      /* 0x00: the controller's state (scePad2GetState) */
    unsigned char b1;         /* 0x01: not known yet */
    unsigned char dataLen;    /* 0x02: how many bytes of button data */
    unsigned char profileLen; /* 0x03: how many bytes of button list follow the data */
    int good;                 /* 0x04: 0 when the reading is not good (no controller answering) */
    unsigned char unk08[0x14];
    unsigned char data[32];   /* 0x1C: the button data, then the button list; all 0xFF when cleared */
    unsigned char unk3C[0x40];
    int count;                /* 0x7C: a running count; the newer reading has the larger one */
} Pad2Reading;

/* The library's record of one controller connection; pad2_info holds 16. */
typedef struct Pad2Port {
    int open;                         /* 0x000: 1 while the connection is open */
    int linked;                       /* 0x004: 1 once the controller's kind is known (scePad2LinkDriver) */
    int lastCount;                    /* 0x008: the count of the reading last seen (scePad2CheckDma) */
    int kind;                         /* 0x00C: the controller's kind, the driver's number for it */
    Pad2Reading *readings;            /* 0x010: the two readings, in memory the game gave */
    Pad2Button buttons[PAD2_BUTTONS]; /* 0x014: where each button sits in the data */
    unsigned char unk294[0xA0];
} Pad2Port;

extern Pad2Port pad2_info[16];

/* The newer of a connection's two readings (libpad2_26B890.c). */
Pad2Reading *scePad2GetSide(int port);
Pad2Reading *scePad2GetSide2(int port);

/* Works out where each button sits in a reading's data, from the controller's button list (libdbc_26B960.c). */
int scePad2SetButtonOrder(unsigned char *bits, Pad2Button *o);

#endif
