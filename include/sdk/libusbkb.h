/* Declarations for Sony's USB keyboard library (libusbkb). The online lobby lets the player type with a USB keyboard;
   this library talks to the keyboard driver, usbkb.irx, which runs on the console's second processor (the IOP). The
   library sends the driver numbered requests and collects the answers, and it repeats a held key by itself.
   One record, USBKB, holds the library's state; each keyboard has a 0x38-byte (56-byte) record of its own.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifndef SDK_LIBUSBKB_H
#define SDK_LIBUSBKB_H

#include "sdk/sif.h"

/* The driver's service number: sceUsbKbInit connects to it. */
#define USBKB_SERVICE 0x80000211

/* The request numbers, sent with sceSifCallRpc. SetResult (usbkb_5.c) runs the step for the one that is out. */
#define USBKB_REQ_GET_INFO      1 /* sceUsbKbGetInfo: how many keyboards can be and are plugged in */
#define USBKB_REQ_READ          2 /* sceUsbKbRead: which keys are pressed */
#define USBKB_REQ_GET_LOCATION  3 /* sceUsbKbGetLocation: which USB port a keyboard is in */
#define USBKB_REQ_SET_LED       4 /* sceUsbKbSetLEDStatus: switch a keyboard's lock lights */
#define USBKB_REQ_SET_LED_MODE  5 /* sceUsbKbSetLEDMode: who works the lights */
#define USBKB_REQ_CLEAR_RBUF    6 /* sceUsbKbClearRbuf: throw away the keys waiting in the driver */

/* The request and answer areas' sizes in bytes (SDATA and RDATA below). */
#define USBKB_SDATA_SIZE 16
#define USBKB_RDATA_SIZE 144

/* The console's interruption number for "the TV has finished a picture" (Sony's INTC_VBLANK_E). The library counts
   the key-repeat timer on it, so one tick is one TV picture: 60 a second on a Japanese (NTSC) console. */
#define USBKB_INTC_VBLANK_END 3

/* One keyboard's key repeat: a held key is reported again and again. The times are counted in TV pictures. */
typedef struct UsbKbRepeat {
    int state;                /* 0x00: 0 no key repeating; 1 waiting for the first repeat; 2 repeating */
    int timer;                /* 0x04: TV pictures since the last repeat (vblank_e_handler counts them) */
    int delay;                /* 0x08: pictures before the first repeat (sceUsbKbSetRepeat); 0 switches repeat off */
    int interval;             /* 0x0C: pictures between repeats */
    unsigned short last;      /* 0x10: the key that repeats */
    unsigned short queue[4];  /* 0x12: up to four keys waiting to be reported, oldest first */
    int queueIn;              /* 0x1C: where the next key goes in the queue (0 to 3, then back to 0) */
    int queueOut;             /* 0x20: where the next key comes out */
    int queued;               /* 0x24: how many keys are waiting */
} UsbKbRepeat;

/* One keyboard's record (0x38 = 56 bytes; KeybdAtrb is the list of them). */
typedef struct UsbKbDev {
    int ledmode;              /* 0x00: who works the lock lights (sceUsbKbSetLEDMode); sceUsbKbInit sets 1 */
    int codetype;             /* 0x04: 0 raw key numbers, 1 characters (sceUsbKbSetCodeType; 1 is the default) */
    int arrange;              /* 0x08: the key layout (sceUsbKbSetArrangement): 0 the 101-key table, 1 the Japanese
                                 106-key table, 2 the 106-key table with kana (sceUsbKbCnvRawCode); 1 is the default */
    int rmode;                /* 0x0C: how keys are read (sceUsbKbSetReadMode): 0 with key repeat, 1 raw */
    UsbKbRepeat repeat;       /* 0x10 */
} UsbKbDev;

/* The keys one read gives back (the game passes one to sceUsbKbRead). */
typedef struct UsbKbData {
    unsigned int led;         /* 0x00: the lock lights that are on: 1 Num Lock, 2 Caps Lock (added together) */
    unsigned int mkey;        /* 0x04: the modifier keys held (Shift, Ctrl, Alt; bits 1 and 5 are the two Shifts) */
    int len;                  /* 0x08: how many keys follow */
    unsigned short keycode[62]; /* 0x0C: the keys */
} UsbKbData;

/* The library's own record, USBKB (0xA0 = 160 bytes). */
typedef struct UsbKbState {
    int max;                  /* 0x00: how many keyboards the driver can handle (sceUsbKbInit asks it) */
    UsbKbDev *dev;            /* 0x04: the keyboards' records (KeybdAtrb); the asm reads this word as USBKB_dev */
    UsbKbData old;            /* 0x08: the last report read, to tell newly pressed keys from held ones */
    int cmd;                  /* 0x90: the request that is out (USBKB_REQ_...), 0 for none */
    int no;                   /* 0x94: which keyboard it is for */
    void *result;             /* 0x98: where its answer goes; the asm reads this word as USBKB_result */
    int intc;                 /* 0x9C: the number AddIntcHandler gave the key-repeat timer, to remove it again */
} UsbKbState;

/* sceUsbKbGetInfo's answer. */
typedef struct UsbKbInfo {
    int max_connect;          /* how many keyboards can be plugged in */
    int now_connect;          /* how many are */
    unsigned char status[127]; /* one state byte per keyboard */
} UsbKbInfo;

/* The library's data. Name: USBKB, cdUsbKeybd, SDATA, RDATA, KeybdAtrb and semaid_rpc from Monster Hunter's symbol
   table; USBKB_dev, USBKB_result, SDATA_byte1 and RDATA_byte1 worked out from what they are (each is a word of the
   record before it, which the asm reads under its own address). */
extern UsbKbState USBKB;
extern UsbKbDev *USBKB_dev;       /* USBKB.dev */
extern void *USBKB_result;        /* USBKB.result */
extern sceSifClientData cdUsbKeybd; /* the connection to the driver */
extern unsigned char SDATA[USBKB_SDATA_SIZE];  /* the request sent to the driver: byte 0 the keyboard */
extern unsigned char RDATA[USBKB_RDATA_SIZE];  /* the driver's answer */
extern char SDATA_byte1[];        /* SDATA[1] */
extern char RDATA_byte1[];        /* RDATA[1] */
extern UsbKbDev KeybdAtrb[];      /* the keyboards' records */
extern int semaid_rpc;            /* the library's lock (a semaphore): -1 when the library is not started */

#endif
