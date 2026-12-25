// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libusbkb > usbkb_6_scan.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/usbkb/usbkb_6.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here. The record is in include/sdk/libusbkb.h.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libusbkb.h"

extern int clear_repbuf(int i);

extern int push_repbuf(int i, unsigned short v);

extern int pop_repbuf(int i, unsigned short* out);

extern int cnv_keycode(int kb, unsigned char mods, unsigned char locks, int count, unsigned short* src,
                       unsigned short* dst);

/* Finishes a "which keys are pressed" request (request 2; SetResult runs it after the game's keyboard reading asks):
   turns the driver's report into the keys the game sees, and works the key repeat (a held key being reported again and
   again). Out: 0, or -1 when the driver reports the keyboard gone. Name: from Monster Hunter's symbol table. The
   driver's report (RDATA): byte 0 the keyboard's lights, byte 1 how many key slots follow, byte 2 the held modifier
   keys (Shift, Ctrl and so on), byte 3 not used, and from byte 4 one code for each pressed key (0 for an empty slot).
   The keys go to `out`, the UsbKbData the game handed sceUsbKbRead; `q` is the keyboard's key repeat.
   Step map: (1) keyboard gone? (2) raw mode: copy the keys without key repeat (they are still turned into characters
   by cnv_keycode); (3) check the repeat timer, which vblank_e_handler counts up each TV picture, and queue a
   repeated key when it is due; (4) no new report: hand out a queued key if there is one; (5) a new report: find the
   newly pressed keys, start or stop the repeat, and remember the report.
   Games: Both games; File 2 also has its own copy in usbkb_10_f2.c.
   Versions: Japanese. */
// src: SYPHON src/lib/usbkb/usbkb_6.c SetResult_Read
int SetResult_Read(void)  {
    unsigned char* raw = RDATA;
    UsbKbData* out = USBKB.result;
    UsbKbDev* e = &USBKB.dev[USBKB.no];
    UsbKbRepeat* q = &e->repeat;
    UsbKbData tmp;
    unsigned short buf[64];
    unsigned short key;
    int i, j, n, m, k;
    unsigned char* s;
    unsigned char* d;

    /* Step 1. A length of 0xFF says the keyboard is gone. */
    if (raw[1] == 0xFF) return -1;
    /* Step 2. Raw mode (no key repeat): copy the lights, the held modifier keys and the pressed keys (leaving out empty
       slots), turn the keys into characters, and finish. An empty report becomes one 0 key. */
    if (e->rmode == 1) {
        out->led = raw[0];
        out->len = raw[1];
        out->mkey = raw[2];
        if (out->len) {
            n = 0;
            for (i = 0; i < out->len; i++) {
                if (raw[i + 4]) out->keycode[n++] = raw[i + 4];
            }
            out->len = n;
            if (n == 0) {
                out->keycode[0] = 0;
                out->len = 1;
            }
            cnv_keycode(USBKB.no, out->mkey, out->led, out->len, out->keycode, out->keycode);
        }
        return 0;
    }
    /* Step 3. Key repeat. The timer (timer) is counted up elsewhere, by vblank_e_handler. State 1, waiting for the
       first repeat: when the delay is up, queue the key and move to state 2, "repeating". State 2: each time the
       interval is up, queue the key again. When the wait is 2 TV pictures or more, a 0 (an empty report) is queued
       beside the key, so one report of the key is kept apart from the next. */
    switch (q->state) {
    case 0:
        break;
    case 1:
        if (q->timer >= q->delay) {
            q->timer = 0;
            clear_repbuf(USBKB.no);
            if (q->delay >= 2) push_repbuf(USBKB.no, 0);
            push_repbuf(USBKB.no, q->last);
            if (q->interval >= 2) push_repbuf(USBKB.no, 0);
            q->state = 2;
        }
        break;
    case 2:
        if (q->timer >= q->interval) {
            q->timer = 0;
            push_repbuf(USBKB.no, q->last);
            if (q->interval >= 2) push_repbuf(USBKB.no, 0);
        }
        break;
    }
    /* Step 4. The driver has nothing new. If a repeated key is queued, report it; otherwise report no keys. */
    if (raw[1] == 0) {
        if (pop_repbuf(USBKB.no, &key) == 0) {
            out->len = 1;
            out->keycode[0] = key;
            out->led = USBKB.old.led;
            out->mkey = USBKB.old.mkey;
        } else {
            out->len = 0;
        }
        return 0;
    }
    /* A report whose first key is 1 is the keyboard saying too many keys are held: stop repeating, report nothing. */
    if (raw[4] == 1) {
        q->state = 0;
        out->len = 0;
        return 0;
    }
    /* Step 5. A new report. Gather its keys, leaving out empty slots, and empty the repeat queue. */
    tmp.led = raw[0];
    tmp.len = raw[1];
    tmp.mkey = raw[2];
    n = 0;
    for (i = 0; i < tmp.len; i++) {
        if (raw[i + 4]) tmp.keycode[n++] = raw[i + 4];
    }
    tmp.len = n;
    clear_repbuf(USBKB.no);
    /* No key held, or the modifier keys changed: report "nothing" and stop repeating. */
    if (tmp.keycode[0] == 0 || tmp.mkey != USBKB.old.mkey) {
        out->keycode[0] = 0;
        out->len = 1;
        q->last = 0;
        out->led = tmp.led;
        out->mkey = tmp.mkey;
        q->state = 0;
    /* Otherwise report only the keys that were not already held last time, turned into characters. */
    } else {
        if (USBKB.old.keycode[0]) {
            k = 0;
            for (i = 0; i < tmp.len; i++) {
                for (j = 0; j < USBKB.old.len; j++) {
                    if (tmp.keycode[i] == USBKB.old.keycode[j]) break;
                }
                if (j == USBKB.old.len) out->keycode[k++] = tmp.keycode[i];
            }
            out->len = k;
        } else {
            for (i = 0; i < tmp.len; i++) out->keycode[i] = tmp.keycode[i];
            out->len = i;
        }
        out->led = tmp.led;
        out->mkey = tmp.mkey;
        cnv_keycode(USBKB.no, out->mkey, out->led, out->len, out->keycode, out->keycode);
        /* A new key starts the repeat timer for that key. With no new key, check the repeating key is still held; if
           not, stop repeating. */
        if (out->len > 0) {
            q->last = out->keycode[out->len - 1];
            if (q->delay > 0 && q->interval > 0) q->state = 1;
        } else {
            cnv_keycode(USBKB.no, tmp.mkey, tmp.led, tmp.len, tmp.keycode, buf);
            for (i = 0; i < tmp.len; i++) {
                if (buf[i] == q->last) break;
            }
            if (i == tmp.len) {
                q->state = 0;
                out->len = 1;
                out->keycode[0] = 0;
                out->led = tmp.led;
                out->mkey = tmp.mkey;
            }
        }
    }
    /* Remember this report for next time. */
    s = (unsigned char*)&tmp;
    d = (unsigned char*)&USBKB.old;
    for (i = 0; i < sizeof(UsbKbData); i++) *d++ = *s++;
    return 0;
}

