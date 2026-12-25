/* BOTH GAMES | engine > models and animation > keyframe.c */
/* Motion channels: how a motion (an animation) says one value of a bone (a turn, a place, a scale) over time. A channel
   is a list of keys: at frame F the value is V. Between two keys the value is worked out: along a straight line
   (linear), or along a smooth curve shaped by each key's in and out tangents (Hermite, the slope as the curve arrives
   at and leaves the key), or by each key's own choice (complex: type 0x10000 linear, 0x20000 curved). Keys come as
   decimal numbers (floats, 4 bytes each) or as short whole numbers (2 bytes each: the Short forms). A channel remembers
   the key it was last at (state) to find the next one fast. Frames are motion frames.
   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 kind;            /* 0x0: 0x2X float keys, 0x1X 16-bit; X: 1 linear, 2 tangents, 3 mixed */
    u8 value;           /* 0x1 */
    u16 nkeys;          /* 0x2 */
    s32 keys;           /* 0x4: offset in the motion's data */
} MotionChannel;

/* The keys, by the channel's kind. in and out are the tangents; type: 0x10000 linear, 0x20000 with tangents. */
typedef struct {
    f32 value, frame;
} KeyF1;                /* 0x21 */

typedef struct {
    f32 value, frame, in, out;
} KeyF2;                /* 0x22 */

typedef struct {
    s32 type;
    f32 value, frame, in, out;
} KeyF3;                /* 0x23 */

typedef struct {
    s16 value, frame;
} KeyS1;                /* 0x11 */

typedef struct {
    s16 value, frame, in, out;
} KeyS2;                /* 0x12 */

typedef struct {
    s32 type;
    s16 value, frame, in, out;
} KeyS3;                /* 0x13 */

extern u8 *gMotionData;          /* the current motion's data */

s16 flFCVSeekFcurveKeyLinear(MotionChannel *c, KeyF1 **a, KeyF1 **b, s16 at, f32 frame);
s16 flFCVSeekFcurveKeyHermite(MotionChannel *c, KeyF2 **a, KeyF2 **b, s16 at, f32 frame);
s16 flFCVSeekFcurveKeyComplex(MotionChannel *c, KeyF3 **a, KeyF3 **b, s16 at, f32 frame);
s16 flFCVSeekFcurveKeyLinearShort(MotionChannel *c, KeyS1 **a, KeyS1 **b, s16 at, f32 frame);
s16 flFCVSeekFcurveKeyHermiteShort(MotionChannel *c, KeyS2 **a, KeyS2 **b, s16 at, f32 frame);
s16 flFCVSeekFcurveKeyComplexShort(MotionChannel *c, KeyS3 **a, KeyS3 **b, s16 at, f32 frame);

f32 flFCVGetValueLinear(f32 frame, MotionChannel *c, s16 *state);
f32 flFCVGetValueHermite(f32 frame, MotionChannel *c, s16 *state);
f32 flFCVGetValueComplex(f32 frame, MotionChannel *c, s16 *state);
f32 flFCVGetValueLinearShort(f32 frame, MotionChannel *c, s16 *state);
f32 flFCVGetValueHermiteShort(f32 frame, MotionChannel *c, s16 *state);
f32 flFCVGetValueComplexShort(f32 frame, MotionChannel *c, s16 *state);

/* flFCVGetValue2: fl stands for Capcom's low-level library, FCV for animation curve.
   Gives a channel's value at a frame, by the channel's kind (0x21 to 0x23 decimal-number keys, 0x11 to 0x13 short
   whole-number keys; 1 linear, 2 curved, 3 each key's own choice). The game calls it for each bone's moving value every
   frame a motion plays (flGetFcurveValue). Name: from Monster Hunter 1's symbols (the same library).
   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x00170240
f32 flFCVGetValue2(f32 frame, MotionChannel *c, s16 *state) {
    f32 v;

    switch (c->kind) {
    case 0x21:
        v = flFCVGetValueLinear(frame, c, state);
        break;
    case 0x22:
        v = flFCVGetValueHermite(frame, c, state);
        break;
    case 0x23:
        v = flFCVGetValueComplex(frame, c, state);
        break;
    case 0x11:
        v = flFCVGetValueLinearShort(frame, c, state);
        break;
    case 0x12:
        v = flFCVGetValueHermiteShort(frame, c, state);
        break;
    case 0x13:
        v = flFCVGetValueComplexShort(frame, c, state);
        break;
    }
    return v;
}

/* flFCVGetValueLinear: fl stands for Capcom's low-level library, FCV for animation curve.
   A float channel's value at a frame, along straight lines between its keys {value, frame}; on or outside the keys, the
   nearest key's value. Name: from Monster Hunter 1's decomp (mh1-xbox).
   Called every frame for each animated channel of a pose (through flFCVGetValue2).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00170300
f32 flFCVGetValueLinear(f32 frame, MotionChannel *c, s16 *state) {
    KeyF1 *a = NULL;
    KeyF1 *b = NULL;

    *state = flFCVSeekFcurveKeyLinear(c, &a, &b, *state, frame);
    if (b == NULL) {
        return a->value;
    }
    return flFCVFcurveInterpolateLinear(frame, a->value, a->frame, b->value, b->frame);
}

/* flFCVGetValueHermite: fl stands for Capcom's low-level library, FCV for animation curve.
   A float channel's value at a frame, along curves between its keys {value, frame, in, out}: from the first key's out
   tangent to the next key's in tangent. Name: from Monster Hunter 1's decomp (mh1-xbox).
   Called every frame for each animated channel of a pose (through flFCVGetValue2).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00170390
f32 flFCVGetValueHermite(f32 frame, MotionChannel *c, s16 *state) {
    KeyF2 *a = NULL;
    KeyF2 *b = NULL;

    *state = flFCVSeekFcurveKeyHermite(c, &a, &b, *state, frame);
    if (b == NULL) {
        return a->value;
    }
    return flFCVFcurveInterpolateHermite(frame, a->value, a->frame, a->out, b->value, b->frame, b->in);
}

/* flFCVGetValueComplex: fl stands for Capcom's low-level library, FCV for animation curve.
   A float channel's value at a frame, each key choosing straight (0x10000) or curved (0x20000) to the next; any other
   type gives 0. Name: from Monster Hunter 1's decomp (mh1-xbox).
   Called every frame for each animated channel of a pose (through flFCVGetValue2).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00170420
f32 flFCVGetValueComplex(f32 frame, MotionChannel *c, s16 *state) {
    KeyF3 *a = NULL;
    KeyF3 *b = NULL;

    *state = flFCVSeekFcurveKeyComplex(c, &a, &b, *state, frame);
    if (b == NULL) {
        return a->value;
    }
    switch (a->type) {
    case 0x10000:
        return flFCVFcurveInterpolateLinear(frame, a->value, a->frame, b->value, b->frame);
    case 0x20000:
        return flFCVFcurveInterpolateHermite(frame, a->value, a->frame, a->out, b->value, b->frame, b->in);
    }
    return 0.0f;
}

/* flFCVGetValueLinearShort: fl stands for Capcom's low-level library, FCV for animation curve.
   As flFCVGetValueLinear, with 16-bit keys. Name: from Monster Hunter 1's decomp (mh1-xbox).
   Called every frame for each animated channel of a pose (through flFCVGetValue2).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00170500
f32 flFCVGetValueLinearShort(f32 frame, MotionChannel *c, s16 *state) {
    KeyS1 *a = NULL;
    KeyS1 *b = NULL;

    *state = flFCVSeekFcurveKeyLinearShort(c, &a, &b, *state, frame);
    if (b == NULL) {
        return a->value;
    }
    return flFCVFcurveInterpolateLinear(frame, a->value, a->frame, b->value, b->frame);
}

/* flFCVGetValueHermiteShort: fl stands for Capcom's low-level library, FCV for animation curve.
   As flFCVGetValueHermite, with 16-bit keys. Name: from Monster Hunter 1's decomp (mh1-xbox).
   Called every frame for each animated channel of a pose (through flFCVGetValue2).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x001705B0
f32 flFCVGetValueHermiteShort(f32 frame, MotionChannel *c, s16 *state) {
    KeyS2 *a = NULL;
    KeyS2 *b = NULL;

    *state = flFCVSeekFcurveKeyHermiteShort(c, &a, &b, *state, frame);
    if (b == NULL) {
        return a->value;
    }
    return flFCVFcurveInterpolateHermite(frame, a->value, a->frame, a->out, b->value, b->frame, b->in);
}

/* flFCVGetValueComplexShort: fl stands for Capcom's low-level library, FCV for animation curve.
   As flFCVGetValueComplex, with 16-bit keys. Name: from Monster Hunter 1's decomp (mh1-xbox).
   Called every frame for each animated channel of a pose (through flFCVGetValue2).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00170680
f32 flFCVGetValueComplexShort(f32 frame, MotionChannel *c, s16 *state) {
    KeyS3 *a = NULL;
    KeyS3 *b = NULL;

    *state = flFCVSeekFcurveKeyComplexShort(c, &a, &b, *state, frame);
    if (b == NULL) {
        return a->value;
    }
    switch (a->type) {
    case 0x10000:
        return flFCVFcurveInterpolateLinear(frame, a->value, a->frame, b->value, b->frame);
    case 0x20000:
        return flFCVFcurveInterpolateHermite(frame, a->value, a->frame, a->out, b->value, b->frame, b->in);
    }
    return 0.0f;
}

/* Finds the keys around a frame in a decimal-number straight-line channel: a the key at or before it, b the next one
   (nothing, NULL, when the frame is on a key, before the first or after the last). It looks from key at (where the
   last lookup ended), one key at a time forward or back, so a motion played in order finds its keys at once. Out:
   where it ended, kept for next time. Called by flFCVGetValueLinear, every frame a motion plays.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x001707E0
s16 flFCVSeekFcurveKeyLinear(MotionChannel *c, KeyF1 **a, KeyF1 **b, s16 at, f32 frame) {
    KeyF1 *k = (KeyF1 *)(c->keys + (u32)gMotionData);

    *a = NULL;
    *b = NULL;
    /* Before the first key (or only one key): the first key alone. */
    if (frame <= k->frame || c->nkeys == 1) {
        *a = k;
        *b = NULL;
        return 0;
    }
    /* At or after the last key: the last key alone. */
    if (!(frame < k[c->nkeys - 1].frame)) {
        *a = &k[c->nkeys - 1];
        *b = NULL;
        return c->nkeys - 1;
    }
    if (at < 0) {
        at = 0;
    } else if (at >= c->nkeys) {
        at = c->nkeys - 1;
    }
    k += at;
    /* From the last place, step until the frame is on a key or between two. */
    for (;;) {
        if (k->frame == frame) {
            *a = k;
            *b = NULL;
            return at;
        }
        if (k->frame < frame && frame < k[1].frame) {
            *a = k;
            *b = k + 1;
            return at;
        }
        if (frame < k->frame) {
            at--;
            k--;
        } else {
            at++;
            k++;
        }
    }
}

/* As flFCVSeekFcurveKeyLinear, for a float curved channel. Name: from Monster Hunter 1's decomp (mh1-xbox).
   Called by flFCVGetValueHermite.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00170940
s16 flFCVSeekFcurveKeyHermite(MotionChannel *c, KeyF2 **a, KeyF2 **b, s16 at, f32 frame) {
    KeyF2 *k = (KeyF2 *)(c->keys + (u32)gMotionData);

    *a = NULL;
    *b = NULL;
    if (frame <= k->frame || c->nkeys == 1) {
        *a = k;
        *b = NULL;
        return 0;
    }
    if (!(frame < k[c->nkeys - 1].frame)) {
        *a = &k[c->nkeys - 1];
        *b = NULL;
        return c->nkeys - 1;
    }
    if (at < 0) {
        at = 0;
    } else if (at >= c->nkeys) {
        at = c->nkeys - 1;
    }
    k += at;
    for (;;) {
        if (k->frame == frame) {
            *a = k;
            *b = NULL;
            return at;
        }
        if (k->frame < frame && frame < k[1].frame) {
            *a = k;
            *b = k + 1;
            return at;
        }
        if (frame < k->frame) {
            at--;
            k--;
        } else {
            at++;
            k++;
        }
    }
}

/* As flFCVSeekFcurveKeyLinear, for a float channel of mixed keys. Name: from Monster Hunter 1's decomp (mh1-xbox).
   Called by flFCVGetValueComplex.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00170AA0
s16 flFCVSeekFcurveKeyComplex(MotionChannel *c, KeyF3 **a, KeyF3 **b, s16 at, f32 frame) {
    KeyF3 *k = (KeyF3 *)(c->keys + (u32)gMotionData);

    *a = NULL;
    *b = NULL;
    if (frame <= k->frame || c->nkeys == 1) {
        *a = k;
        *b = NULL;
        return 0;
    }
    if (!(frame < k[c->nkeys - 1].frame)) {
        *a = &k[c->nkeys - 1];
        *b = NULL;
        return c->nkeys - 1;
    }
    if (at < 0) {
        at = 0;
    } else if (at >= c->nkeys) {
        at = c->nkeys - 1;
    }
    k += at;
    for (;;) {
        if (k->frame == frame) {
            *a = k;
            *b = NULL;
            return at;
        }
        if (k->frame < frame && frame < k[1].frame) {
            *a = k;
            *b = k + 1;
            return at;
        }
        if (frame < k->frame) {
            at--;
            k--;
        } else {
            at++;
            k++;
        }
    }
}

/* As flFCVSeekFcurveKeyLinear, for 16-bit keys. Name: from Monster Hunter 1's decomp (mh1-xbox).
   Called by flFCVGetValueLinearShort.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00170C10
s16 flFCVSeekFcurveKeyLinearShort(MotionChannel *c, KeyS1 **a, KeyS1 **b, s16 at, f32 frame) {
    KeyS1 *k = (KeyS1 *)(c->keys + (u32)gMotionData);

    *a = NULL;
    *b = NULL;
    if (frame <= k->frame || c->nkeys == 1) {
        *a = k;
        *b = NULL;
        return 0;
    }
    if (!(frame < k[c->nkeys - 1].frame)) {
        *a = &k[c->nkeys - 1];
        *b = NULL;
        return c->nkeys - 1;
    }
    if (at < 0) {
        at = 0;
    } else if (at >= c->nkeys) {
        at = c->nkeys - 1;
    }
    k += at;
    for (;;) {
        if (k->frame == frame) {
            *a = k;
            *b = NULL;
            return at;
        }
        if (k->frame < frame && frame < k[1].frame) {
            *a = k;
            *b = k + 1;
            return at;
        }
        if (frame < k->frame) {
            at--;
            k--;
        } else {
            at++;
            k++;
        }
    }
}

/* As flFCVSeekFcurveKeyLinear, for a 16-bit curved channel. Name: from Monster Hunter 1's decomp (mh1-xbox).
   Called by flFCVGetValueHermiteShort.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00170DA0
s16 flFCVSeekFcurveKeyHermiteShort(MotionChannel *c, KeyS2 **a, KeyS2 **b, s16 at, f32 frame) {
    KeyS2 *k = (KeyS2 *)(c->keys + (u32)gMotionData);

    *a = NULL;
    *b = NULL;
    if (frame <= k->frame || c->nkeys == 1) {
        *a = k;
        *b = NULL;
        return 0;
    }
    if (!(frame < k[c->nkeys - 1].frame)) {
        *a = &k[c->nkeys - 1];
        *b = NULL;
        return c->nkeys - 1;
    }
    if (at < 0) {
        at = 0;
    } else if (at >= c->nkeys) {
        at = c->nkeys - 1;
    }
    k += at;
    for (;;) {
        if (k->frame == frame) {
            *a = k;
            *b = NULL;
            return at;
        }
        if (k->frame < frame && frame < k[1].frame) {
            *a = k;
            *b = k + 1;
            return at;
        }
        if (frame < k->frame) {
            at--;
            k--;
        } else {
            at++;
            k++;
        }
    }
}

/* As flFCVSeekFcurveKeyLinear, for a 16-bit channel of mixed keys. Name: from Monster Hunter 1's decomp (mh1-xbox).
   Called by flFCVGetValueComplexShort.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00170F30
s16 flFCVSeekFcurveKeyComplexShort(MotionChannel *c, KeyS3 **a, KeyS3 **b, s16 at, f32 frame) {
    KeyS3 *k = (KeyS3 *)(c->keys + (u32)gMotionData);

    *a = NULL;
    *b = NULL;
    if (frame <= k->frame || c->nkeys == 1) {
        *a = k;
        *b = NULL;
        return 0;
    }
    if (!(frame < k[c->nkeys - 1].frame)) {
        *a = &k[c->nkeys - 1];
        *b = NULL;
        return c->nkeys - 1;
    }
    if (at < 0) {
        at = 0;
    } else if (at >= c->nkeys) {
        at = c->nkeys - 1;
    }
    k += at;
    for (;;) {
        if (k->frame == frame) {
            *a = k;
            *b = NULL;
            return at;
        }
        if (k->frame < frame && frame < k[1].frame) {
            *a = k;
            *b = k + 1;
            return at;
        }
        if (frame < k->frame) {
            at--;
            k--;
        } else {
            at++;
            k++;
        }
    }
}
