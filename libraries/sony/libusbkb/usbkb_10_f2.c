// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libusbkb > usbkb_10_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/usbkb/usbkb_6.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */


extern unsigned char RDATA[];

typedef struct { int led; int mkey; int len; unsigned short keycode[62]; } KbData;

typedef struct { int state; int cnt; int delay; int interval; unsigned short last; unsigned short buf[4]; int wr; int rd; int count; } KbRep;

typedef struct { int f0; int f4; int f8; int raw; KbRep rep; } KbEnt;

typedef struct { int f0; KbEnt* ents; KbData cur; int mode; int idx; KbData* out; } KbCtx;

extern KbCtx USBKB;

extern int clear_repbuf(int i);

extern int push_repbuf(int i, unsigned short v);

extern int pop_repbuf(int i, unsigned short* out);

extern int cnv_keycode(int map, unsigned char a, unsigned char b, int count, unsigned short* src, unsigned short* dst);

/* Finishes a "which keys are pressed" request: turns the driver's report into the keys the game sees, and works the
   key repeat (a held key being reported again and again).
   Out: 0, or -1 when the driver reports the keyboard gone.
   The driver's report (RDATA): byte 0 the keyboard's lights, byte 1 how many key slots follow, byte 2 the held
   modifier keys (Shift, Ctrl and so on), and from byte 4 one code for each pressed key (0 for an empty slot).
   Step map: (1) keyboard gone? (2) raw mode: copy the keys without key repeat (they are still turned into characters
   by cnv_keycode); (3) check the repeat timer, which vblank_e_handler counts up each TV picture, and queue a
   repeated key when it is due; (4) no new report: hand out a queued key if there is one; (5) a new report: find the
   newly pressed keys, start or stop the repeat, and remember the report.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/usbkb/usbkb_6.c SetResult_Read
int SetResult_Read(void)  {
    unsigned char* raw = RDATA;
    KbData* out = USBKB.out;
    KbEnt* e = &USBKB.ents[USBKB.idx];
    KbRep* q = &e->rep;
    KbData tmp;
    unsigned short buf[64];
    unsigned short key;
    int i, j, n, m, k;
    unsigned char* s;
    unsigned char* d;

    /* Step 1. A length of 0xFF says the keyboard is gone. */
    if (raw[1] == 0xFF) return -1;
    /* Step 2. Raw mode (no key repeat): copy the lights, the held modifier keys and the pressed keys (leaving out empty
       slots), turn the keys into characters, and finish. An empty report becomes one 0 key. */
    if (e->raw == 1) {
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
            cnv_keycode(USBKB.idx, out->mkey, out->led, out->len, out->keycode, out->keycode);
        }
        return 0;
    }
    /* Step 3. Key repeat. The timer (cnt) is counted up elsewhere, by vblank_e_handler. State 1, waiting for the first
       repeat: when the delay is up, queue the key and move to state 2, "repeating". State 2: each time the interval is
       up, queue the key again. When the wait is 2 ticks or more, a 0 (an empty report) is queued beside the key, so
       one report of the key is kept apart from the next. */
    switch (q->state) {
    case 0:
        break;
    case 1:
        if (q->cnt >= q->delay) {
            q->cnt = 0;
            clear_repbuf(USBKB.idx);
            if (q->delay >= 2) push_repbuf(USBKB.idx, 0);
            push_repbuf(USBKB.idx, q->last);
            if (q->interval >= 2) push_repbuf(USBKB.idx, 0);
            q->state = 2;
        }
        break;
    case 2:
        if (q->cnt >= q->interval) {
            q->cnt = 0;
            push_repbuf(USBKB.idx, q->last);
            if (q->interval >= 2) push_repbuf(USBKB.idx, 0);
        }
        break;
    }
    /* Step 4. The driver has nothing new. If a repeated key is queued, report it; otherwise report no keys. */
    if (raw[1] == 0) {
        if (pop_repbuf(USBKB.idx, &key) == 0) {
            out->len = 1;
            out->keycode[0] = key;
            out->led = USBKB.cur.led;
            out->mkey = USBKB.cur.mkey;
        } else {
            out->len = 0;
        }
        return 0;
    }
    /* A report whose first key is 1 is the keyboard saying too many keys are held: stop repeating and report nothing. */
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
    clear_repbuf(USBKB.idx);
    /* No key held, or the modifier keys changed: report "nothing" and stop repeating. */
    if (tmp.keycode[0] == 0 || tmp.mkey != USBKB.cur.mkey) {
        out->keycode[0] = 0;
        out->len = 1;
        q->last = 0;
        out->led = tmp.led;
        out->mkey = tmp.mkey;
        q->state = 0;
    /* Otherwise report only the keys that were not already held last time, turned into characters. */
    } else {
        if (USBKB.cur.keycode[0]) {
            k = 0;
            for (i = 0; i < tmp.len; i++) {
                for (j = 0; j < USBKB.cur.len; j++) {
                    if (tmp.keycode[i] == USBKB.cur.keycode[j]) break;
                }
                if (j == USBKB.cur.len) out->keycode[k++] = tmp.keycode[i];
            }
            out->len = k;
        } else {
            for (i = 0; i < tmp.len; i++) out->keycode[i] = tmp.keycode[i];
            out->len = i;
        }
        out->led = tmp.led;
        out->mkey = tmp.mkey;
        cnv_keycode(USBKB.idx, out->mkey, out->led, out->len, out->keycode, out->keycode);
        /* A new key starts the repeat timer for that key. With no new key, check the repeating key is still held; if
           not, stop repeating. */
        if (out->len > 0) {
            q->last = out->keycode[out->len - 1];
            if (q->delay > 0 && q->interval > 0) q->state = 1;
        } else {
            cnv_keycode(USBKB.idx, tmp.mkey, tmp.led, tmp.len, tmp.keycode, buf);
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
    d = (unsigned char*)&USBKB.cur;
    for (i = 0; i < sizeof(KbData); i++) *d++ = *s++;
    return 0;
}
