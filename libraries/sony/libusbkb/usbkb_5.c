// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libusbkb > usbkb_5.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/usbkb/usbkb_5.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */


extern int semaid_rpc;

extern char cdUsbKeybd[];

extern void WaitSema(int);

extern void SignalSema(int);

extern int SetResult(void);

extern int sceSifCheckStatRpc(void *);

/* Collects the answer to the question last sent to the keyboard driver. In: `mode`, 0 to wait for it, 1 to check
   without waiting; `out`, where to put the request's result. Out: 0 when the answer was collected, 1 when it is not in
   yet, -1 when the library is not started, -11 for a bad mode.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/usbkb/usbkb_5.c sceUsbKbSync
int sceUsbKbSync(int mode, int *out)  {
    if (semaid_rpc == -1) return -1;
    switch (mode) {
    /* Waiting form: the lock is free once the answer has arrived. */
    case 0:
        WaitSema(semaid_rpc);
        *out = SetResult();
        SignalSema(semaid_rpc);
        return 0;
    /* Checking form: look whether the request is still out. */
    case 1:
        if (sceSifCheckStatRpc(cdUsbKeybd) == 0) {
            *out = SetResult();
            return 0;
        }
        return 1;
    }
    return -11;
}

#include "libgcc/types_7.h"

void iSignalSema(int);

/* Runs when the keyboard driver has answered. Frees the library's lock, so the answer can be collected and the next
   question sent.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/usbkb/usbkb_5.c rpccall_end
void rpccall_end(void)  {
    iSignalSema(semaid_rpc);
}

typedef int (*Fn223410)(void);

/* One keyboard's key repeat state, counted up once per TV picture (each "vertical blank", the pause between two
   pictures) while a key is held. */
typedef struct {
    int state;    /* 0 no key repeating; 1 or 2 while one repeats */
    int count;    /* TV pictures counted since the key went down */
    int delay;    /* how many pictures before the first repeat (sceUsbKbSetRepeat); 0 switches repeat off */
    int interval; /* how many pictures between repeats */
} KbdRepeat;

typedef struct {
    char unk0[0x10];
    KbdRepeat repeat;
    char unk20[0x18];
} KbdDevice;

typedef struct {
    int device_count;
    KbdDevice *devices;
    char pad[0x88];
    int mode;
    int f94;
    int f98;
} G223410;

extern G223410 USBKB;

/* The answer-copying steps, one per request number (1 GetInfo, 2 Read, 3 GetLocation, 4 SetLEDStatus, 5
   SetLEDMode); entry 0 is not used. */
extern void * const dat_0048AB00[6];

/* Finishes the request that was last sent: runs the step that copies that kind of answer to where the game asked for
   it, then marks the library as having no request out. Out: the step's result; 0 when there was no request.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/usbkb/usbkb_5.c SetResult
int SetResult(void)  {
    int r = 0;
    int m = USBKB.mode;
    if (m >= 1 && m <= 5) r = ((Fn223410*)dat_0048AB00)[m]();
    /* No request out, and no place for an answer (`result` in libusbkb.c's UsbKbState). */
    USBKB.mode = 0;
    USBKB.f98 = 0;
    return r;
}

/* Runs each time the TV starts a new picture. Moves on the key-repeat timer of every keyboard that has a key held and
   repeat switched on. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/usbkb/usbkb_5.c vblank_e_handler
int vblank_e_handler(void) {
    int i;

    for (i = 0; i < USBKB.device_count; i++) {
        KbdRepeat *repeat = &USBKB.devices[i].repeat;

        if (repeat->delay > 0 && repeat->interval > 0 && repeat->state != 0 && repeat->state >= 0 && repeat->state < 3) {
            repeat->count++;
        }
    }
    /* match: end of an interrupt handler. In plain words: this runs as an interruption (a short job the hardware
       starts at each new picture), so it lets every memory write finish ("sync") and lets interruptions in again
       ("ei") before it returns. */
    __asm__ __volatile__("sync");
    __asm__ __volatile__("ei");
    return 0;
}
