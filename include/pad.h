/* BOTH GAMES | include > pad.h */
#ifndef PAD_H
#define PAD_H

#include "common.h"

/* Controllers: what libpad2 reads, the state of each socket, and what the game uses. */

typedef struct {
    u8 status;          /* 0xFF: nothing read */
    u8 unk1;
    u16 buttons;        /* active low as read; the game flips it */
    u8 stick[4];        /* 0x04: right x, y, left x, y (0-255, 128 centre) */
    u8 pressure[12];    /* 0x08 */
    u8 unk14[0x20 - 0x14];
} PadData;              /* 0x20 */

typedef struct {
    u8 state;           /* 0 not open, 1 settled (a controller was read, or none is there), 2 being identified */
    u8 profileRead;     /* the button profile has been read since the controller was connected */
    u8 port;
    u8 slot;
    u8 unk4;
    u8 vibrate;         /* 0x05: has a motor */
    u8 socket;
    u8 kind;            /* 0x07: 0 digital, 1 analog, 2 analog with pressure */
    void *buffer;       /* the library's DMA buffer for this socket */
    u32 profile;        /* 0x0C: scePad2GetButtonProfile */
    s32 actuators;      /* 0x10 */
    s32 vibTimer;       /* 0x14: frames until the motor stops */
} PadPort;              /* 0x18 */

typedef struct {
    s16 x;
    s16 y;
    s16 mag;            /* 0-127 */
    s16 angle;          /* degrees */
    f32 rad;
} PadStick;             /* 0x0C */

typedef struct {
    u8 status;          /* the socket's state */
    u8 flags;           /* 0x20 left stick, 0x40 right stick */
    u16 type;           /* 0x02 */
    u8 port;
    u8 slot;
    u8 vibrate;         /* 0x06 */
    u8 unk7;
    u32 buttons;        /* 0x08: the game's button bits */
    PadStick left;      /* 0x0C */
    PadStick right;     /* 0x18 */
} PadInfo;              /* 0x24 */

typedef struct {
    u32 mask;           /* libpad2 button bit */
    u32 unk4;
} PadMap;

/* The game's view of a controller (flpad_root; flpad_adr, gPadInputPorts and gPadInputs, point at it). */
typedef struct {
    u8 status;
    u8 flags;
    u16 type;           /* 0x02: 0 none, 0x8000 unknown */
    u8 id[4];           /* 0x04: port, slot, motor */
    u32 cur;            /* 0x08: buttons held */
    u32 prev;           /* 0x0C */
    u32 pressed;        /* 0x10 */
    u32 released;       /* 0x14 */
    u32 changed;        /* 0x18 */
    PadStick left;      /* 0x1C */
    PadStick right;     /* 0x28 */
    u32 pressed2;       /* 0x34 */
    s16 hold[24];       /* 0x38: frames each button has been held (low byte, up to 255) */
    u8 unk68[0x78 - 0x68];
} Input;                /* 0x78 */

/* A pad's analog dead zones (tarpad): y for the left stick, z for the right. */
typedef struct {
    s16 x, y, z, w;
} PadVec;

extern Input *gPadInputPorts;
extern Input *gPadInputs;
extern PadVec gPadDeadZones[1];        /* dead zones */

extern PadData ps2pad_clear;          /* "nothing pressed" */
extern PadData ps2pad_backup[1];       /* last frame */
extern PadData gPadRawData[1];       /* this frame */
extern PadPort ps2slot[2];
extern PadInfo gPadStates[1];
extern PadMap gPadButtonMaps[1][16];    /* button map in use */

#endif
