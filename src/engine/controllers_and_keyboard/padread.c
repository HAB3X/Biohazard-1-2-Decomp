/* BOTH GAMES | engine > controllers and keyboard > padread.c */
/* Reading the controller once a frame. Sony's pad library (libpad2) gives each controller socket's raw data: the
   buttons (a bit each, 0 while pressed), the two sticks (0 to 255 on each axis, 128 the middle) and, on a pressure pad,
   how hard each button is pressed. This file turns that into the game's button bits (through the pad's button map),
   each stick's angle (degrees) and push (0 to 127), its direction bits, and how many frames each button has been held.
   The game reads port 0, the first controller.
   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "pad.h"
#include "libpad2.h"
#include "engine_controllers_and_keyboard_decls.h"
#include "capcom/libm.h"


void read_pad_port0(void);
s32 decode_controller_packet(s32 port);
void read_pad_socket(s32 port);
static s32 scale_stick_axis(u32 v);

/* Updates a pad's buttons for the frame: last frame's, this frame's, the ones pressed just now, released just now, and
   either. Name: from Monster Hunter 1's decomp (mh1-xbox).
   Runs every frame for the first controller (poll_port0_pad).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0018EFD0
void flupdate_pad_button_data(Input *in, u32 buttons) {
    in->prev = in->cur;
    in->cur = buttons;
    in->pressed = in->cur & (in->prev ^ in->cur);
    in->released = in->prev & (in->prev ^ in->cur);
    in->changed = in->pressed | in->released;
}

/* Counts how many frames each of the 24 buttons has been held (up to 255 frames, about 8.5 seconds at 30 a second), and
   puts a released one back to 0. Name: worked out from what it does.
   Runs every frame for the first controller.
   Games: Both games.
   Versions: Japanese. */
void count_button_hold_frames(Input *in) {
    s16 i;

    for (i = 0; i < 24; i++) {
        if (in->cur & gPadButtonBits[i]) {
            if (*(u8 *)&in->hold[i] != 0xFF) {
                (*(u8 *)&in->hold[i])++;
            }
        } else {
            in->hold[i] = 0;
        }
    }
}

#pragma push
#pragma opt_propagation off
/* Reads the first controller (port 0) into the game's input record (the first of gPadInputPorts): whether a known
   controller is plugged in, its sticks, its buttons, the presses and releases and how long each button is held. Runs
   once a frame, just after the frame's picture has been handed to the screen (service_after_frame), so the next frame's
   game logic sees the newest buttons.
   Name: worked out from what it does.

   match: needs `#pragma opt_propagation off` (set when matched; not re-tried in the review).

   Games: Both games.
   Versions: Japanese. */
void poll_port0_pad(void) {
    Input *in;
    PadInfo *p;

    read_pad_port0();
    p = &gPadStates[0];
    gPadKnownInPort0 = 0;
    gPadInputPorts->status = p->status;
    gPadInputPorts->flags = p->flags;
    gPadInputPorts->type = p->type;
    /* Which port and slot this is: four bytes copied in one go (the original copies them as one 4-byte word). */
    *(f32 *)gPadInputPorts->id = *(f32 *)&p->port;
    in = gPadInputPorts;
    if (in->type != 0 && in->type != 0x8000) {
        gPadKnownInPort0++;
    }
    p = &gPadStates[0];
    in->right = p->right;
    in->left = p->left;
    flupdate_pad_button_data(in, p->buttons);
    count_button_hold_frames(gPadInputPorts);
    gPadInputPorts->pressed2 = gPadInputPorts->pressed;
}
#pragma pop

/* Turns a stick axis as the controller sends it (0 to 255, 128 the middle) into -127 to 127. Values 87 to 168 give 0
   (the dead zone, so a stick resting near the middle does not move you). What is left, -87 to 87, is multiplied by the
   stick scale D_00239CAC (1.46 in the game's data), which stretches it to -127 to 127. Name: worked out from what it
   does. Runs every frame for each stick of the first controller.
   Games: Both games.
   Versions: Japanese. */
static s32 scale_stick_axis(u32 v) {
    f32 f = v;

    if (f >= 128.0f) {
        f -= 168.0f;
        if (f < 0.0f) {
            f = 0.0f;
        }
    } else {
        if (f > 87.0f) {
            f = 87.0f;
        }
        f -= 87.0f;
    }
    f *= D_00239CAC;
    return f;
}

#pragma push
#pragma opt_propagation off
#ifdef VERSION_F2_PAL
/* Works out a stick's angle and how far it is pushed, as the copy below does for the other releases.

   match: the PAL disc also needs `#pragma opt_propagation off`, as the copy below.
   Games: File 2 only.
   Versions: The PAL release only. */
void compute_stick_angle_and_magnitude(PadStick *s, s16 dead) {
    f32 rad;

    if ((s->y | s->x) == 0) {
        rad = 0.0f;
    } else {
        rad = atan2(-s->y, s->x);
        if (rad < 0.0f) {
            rad += kGpTwoPi;
        }
    }
    s->rad = rad;
    s->angle = 360.0f * (rad / kGpTwoPi);
    s->mag = sqrt((double)(s->x * s->x) + (double)(s->y * s->y));
    if (s->mag > 0x7F) {
        s->mag = 0x7F;
    }
    if (s->mag < dead) {
        s->x = 0;
        s->y = 0;
        s->rad = 0;
        s->angle = 0;
        s->mag = 0;
    }
}
#else
/* Works out a stick's angle (in radians, the maths unit where a full turn is about 6.28, and in degrees 0 to 360) and
   how far it is pushed (0 to 127). Pushed less than dead, it counts as centred: everything is 0. Name: worked out from
   what it does (first given by a fan's label list).

   match: needs `#pragma opt_propagation off` (set when matched; not re-tried in the review).

   Runs every frame for each stick of the first controller.
   Games: Both games.
   Versions: Japanese; not in File 2's PAL release. */
void compute_stick_angle_and_magnitude(PadStick *s, s16 dead) {
    f32 zero;
    f32 rad;

    if ((s->y | s->x) == 0) {
        zero = 0.0f;
        rad = zero;
    } else {
        rad = atan2(-s->y, s->x);
        zero = 0.0f;
        if (rad < zero) {
            rad += kGpTwoPi;
        }
    }
    s->rad = rad;
    s->angle = 360.0f * (rad / kGpTwoPi);
    s->mag = sqrt((double)(s->x * s->x) + (double)(s->y * s->y));
    if (s->mag > 0x7F) {
        s->mag = 0x7F;
    }
    if (s->mag < dead) {
        s->x = 0;
        s->y = 0;
        s->rad = zero;
        s->angle = 0;
        s->mag = 0;
    }
}
#endif
#pragma pop

/* The direction buttons for each of the 16 slices of a stick's angle (22.5 degrees each, from the right). */
u8 gStickDirectionBits[16] = {
    8, 9, 9, 1, 1, 5, 5, 4, 4, 6, 6, 2, 2, 10, 10, 8,
};

/* Answers which directions a stick is pushed in, as the same button codes the d-pad uses (gStickDirectionBits gives the
   code for each of the 16 slices of the stick's angle, 22.5 degrees each), so the stick can act as the direction
   buttons. A push of 37 or more (of 127) counts; below that it answers 0 (no direction). Name: from the game's symbols
   (Monster Hunter 1's symbol table). Runs every frame for each stick of the first controller.
   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x00195670
u8 lever_analog_to_digital(PadStick *s) {
    if (s->mag < 0x25) {
        return 0;
    }
    return gStickDirectionBits[(u32)(s->angle / 22.5f)];
}

#pragma push
#pragma opt_propagation off
/* read_pad_port0: pad stands for controller. Reads port 0 into gPadStates: drops opposite directions pressed together
   (gDpadCancelTable), works out both sticks' angles and adds the directions each stick is pushed in as button codes of
   their own (the right stick's from 0x10000, the left's from 0x100000), so the game can treat a stick like the d-pad.
   Name: worked out from what it does.

   match: needs `#pragma opt_propagation off` (set when matched; not re-tried in the review).

   Runs every frame (poll_port0_pad).
   Games: Both games.
   Versions: Japanese. */
void read_pad_port0(void) {
    PadInfo *p;
    PadVec *dz;
    s32 r;
    s32 l;

    if (decode_controller_packet(0) != 0) {

        p = &gPadStates[0];
        dz = &gPadDeadZones[0];
        p->vibrate = ps2slot[0].vibrate;
        p->buttons = (p->buttons & 0xFFF0) | gDpadCancelTable[p->buttons & 0xF];
        compute_stick_angle_and_magnitude(&p->right, dz->y);
        compute_stick_angle_and_magnitude(&p->left, dz->z);
        r = lever_analog_to_digital(&p->right) & 0xFF;
        l = lever_analog_to_digital(&p->left) & 0xFF;
        p->buttons |= r << 16;
        p->buttons |= l << 20;
    }
    gPort0FixedAnalog = gFixedAnalogSwitch;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/* Reads one controller socket (Sony's open line to one controller), once a frame for the first controller
   (decode_controller_packet). The first frame after a controller is found it reads the controller's button profile (a
   list of which buttons, sticks and pressure-sensing buttons it has) and picks its kind and button map; every frame
   after that it reads the buttons and sticks (and on a pressure-sensing controller the 12 pressures), and stops the
   shaking when its time runs out. Ported from Monster Hunter 2's decomp (mh2-decomp, CC0): Pad_ReadPort. Name: worked
   out from what it does.

   match: built at the compiler's optimization level 4, as MH2's controller code is; at level 3 the output differs.

   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x0018B800
void read_pad_socket(s32 port) {
    u8 data[40];
    u8 buttonProfile[4];
    u8 vibBytes[4];
    s32 i;

    gPadRawData[port] = ps2pad_backup[port];
    /* The socket's state: 1 a controller ready to read; 0 or anything else no controller: clear the slot and stop. */
    switch (scePad2GetState(ps2slot[port].socket)) {
    case 1:
        ps2slot[port].state = 2;
        break;
    case 0:
        /* unk4: a word of the port's record whose use is not known yet; it is cleared with the rest. */
        ps2slot[port].state = 1;
        ps2slot[port].tries = 0;
        ps2slot[port].unk4 = 0;
        ps2slot[port].vibrate = 0;
        ps2slot[port].profile = 0;
        ps2slot[port].actuators = 0;
        gPadRawData[port] = ps2pad_clear;
        gPadStates[port].type = 0;
        gPadStates[port].flags = 0;
        gPadStates[port].status = ps2slot[port].state;
        return;
    case 2:
    case 3:
    default:
        ps2slot[port].state = 2;
        ps2slot[port].tries = 0;
        ps2slot[port].unk4 = 0;
        ps2slot[port].vibrate = 0;
        ps2slot[port].profile = 0;
        ps2slot[port].actuators = 0;
        gPadRawData[port] = ps2pad_clear;
        gPadStates[port].type = 0;
        gPadStates[port].flags = 0;
        gPadStates[port].status = ps2slot[port].state;
        return;
    }
    /* The first read: the button profile and the rumble motors. Kind 0 digital only, 1 with sticks, 2 with sticks and
       pressures; each picks its button map. Rumble is on when it has a motor. */
    if (ps2slot[port].tries == 0) {
        gPadRawData[port] = ps2pad_clear;
        if (scePad2GetButtonProfile(ps2slot[port].socket, buttonProfile) < 0) {
            return;
        }
        ps2slot[port].profile =
            (buttonProfile[3] << 24) | (buttonProfile[2] << 16) | (buttonProfile[1] << 8) | buttonProfile[0];
        if (sceVibGetProfile(ps2slot[port].socket, vibBytes) >= 0) {
            ps2slot[port].actuators = vibBytes[0];
        }
        /* The profile's top half lists the parts that send a range of values, not just on or off: the sticks (codes
           from 0x10000) and the pressure-sensing buttons (codes from 0x100000). With pressures: kind 2; sticks only:
           kind 1; neither: kind 0. */
        if (ps2slot[port].profile & 0xFFFF0000) {
            if (ps2slot[port].profile & 0xFFF00000) {
                ps2slot[port].kind = 2;
            } else {
                ps2slot[port].kind = 1;
            }
        } else {
            ps2slot[port].kind = 0;
        }
        switch (ps2slot[port].kind) {
        /* Each map entry pairs a controller button (mask) with a second value (unk4, not named yet). */
        case 0:
            gPadStates[port].type = 1;
            gPadStates[port].flags = 0;
            for (i = 0; i < 16; i++) {
                gPadButtonMaps[port][i].mask = gDigitalPadMap[i].mask;
                gPadButtonMaps[port][i].unk4 = gDigitalPadMap[i].unk4;
            }
            break;
        case 1:
            gPadStates[port].type = 1;
            gPadStates[port].flags = 0x60;
            for (i = 0; i < 16; i++) {
                gPadButtonMaps[port][i].mask = gAnalogPadMap[i].mask;
                gPadButtonMaps[port][i].unk4 = gAnalogPadMap[i].unk4;
            }
            break;
        case 2:
            gPadStates[port].type = 1;
            gPadStates[port].flags = 0x73;
            for (i = 0; i < 16; i++) {
                gPadButtonMaps[port][i].mask = gAnalogPadMap[i].mask;
                gPadButtonMaps[port][i].unk4 = gAnalogPadMap[i].unk4;
            }
            break;
        }
        if ((ps2slot[port].actuators & 3) == 0) {   /* neither motor */
            ps2slot[port].vibrate = 0;
        } else {
            ps2slot[port].vibrate = 1;
        }
        ps2slot[port].tries++;
    } else {
        /* After that: the buttons (two bytes), then the sticks and pressures by kind; count the rumble time down. */
        if (scePad2Read(ps2slot[port].socket, data) < 0) {
            return;
        }
        ps2slot[port].state = 1;
        gPadRawData[port].status = 0;
        gPadRawData[port].unk1 = 0;
        gPadRawData[port].buttons = (data[0] << 8) | data[1];
        switch (ps2slot[port].kind) {
        case 0:
            break;
        case 1:
            gPadRawData[port].stick[0] = data[2];
            gPadRawData[port].stick[1] = data[3];
            gPadRawData[port].stick[2] = data[4];
            gPadRawData[port].stick[3] = data[5];
            break;
        case 2:
            gPadRawData[port].stick[0] = data[2];
            gPadRawData[port].stick[1] = data[3];
            gPadRawData[port].stick[2] = data[4];
            gPadRawData[port].stick[3] = data[5];
            gPadRawData[port].pressure[0] = data[6];
            gPadRawData[port].pressure[1] = data[7];
            gPadRawData[port].pressure[2] = data[8];
            gPadRawData[port].pressure[3] = data[9];
            gPadRawData[port].pressure[4] = data[10];
            gPadRawData[port].pressure[5] = data[11];
            gPadRawData[port].pressure[6] = data[12];
            gPadRawData[port].pressure[7] = data[13];
            gPadRawData[port].pressure[8] = data[14];
            gPadRawData[port].pressure[9] = data[15];
            gPadRawData[port].pressure[10] = data[16];
            gPadRawData[port].pressure[11] = data[17];
            break;
        default:
            gPadRawData[port] = ps2pad_clear;
            break;
        }
        if (ps2slot[port].vibTimer != 0) {
            if (--ps2slot[port].vibTimer == 0) {
                flPADShockSet(port, 0, 0);
            }
        }
    }
    gPadStates[port].status = ps2slot[port].state;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/* Reads a port's controller for this frame: flips the buttons (the controller sends 0 for pressed), turns each of the
   16 buttons on the controller into the game's own button code through the controller's map, and scales the sticks it
   has. A controller of an unknown type (type 0x8000) gives no buttons. With no controller read this frame (status 0xFF)
   everything is 0 and it still answers 1. Answers 0 when the port is not open, else 1. Name: worked out from what it
   does (first given by a fan's label list).

   match: optimization level 4, as read_pad_socket (MH2 builds its pad code so).

   Runs every frame for the first controller.
   Games: Both games.
   Versions: Japanese. */
s32 decode_controller_packet(s32 port) {
    u16 *btn;
    s32 i;
    PadMap *map;
    u32 b;

    if (ps2slot[port].state == 0) {
        return 0;
    }
    read_pad_socket(port);
    if (gPadRawData[port].status == 0xFF) {
        gPadStates[port].buttons = 0;
        gPadStates[port].right.x = 0;
        gPadStates[port].right.y = 0;
        gPadStates[port].left.x = 0;
        gPadStates[port].left.y = 0;
        return 1;
    }
    if (gPadStates[port].type != 0 && !(gPadStates[port].type & 1)) {
        gPadStates[port].type = 0x8000;
    }
    gPadRawData[port].buttons = ~gPadRawData[port].buttons;
    switch (gPadStates[port].type) {
    case 0x01:
    case 0x02:
    case 0x04:
    case 0x08:
    case 0x10:
    case 0x20:
#ifdef VERSION_F2_PAL
        b = 0;
        map = gPadButtonMaps[port];
#else
        map = gPadButtonMaps[port];
        b = 0;
#endif
#ifndef VERSION_F2_PAL
        btn = &gPadRawData[port].buttons;
#endif
        for (i = 0; i < 16; i++) {
#ifdef VERSION_F2_PAL
            if (gPadRawData[port].buttons & map[i].mask) {
#else
            if (*btn & map[i].mask) {
#endif
                b |= gPadButtonBits[i];
            }
        }
        gPadStates[port].buttons = b;
        if (gPadStates[port].flags & 0x20) {
            gPadStates[port].right.x = scale_stick_axis(gPadRawData[port].stick[2]);
            gPadStates[port].right.y = scale_stick_axis(gPadRawData[port].stick[3]);
        }
        if (gPadStates[port].flags & 0x40) {
            gPadStates[port].left.x = scale_stick_axis(gPadRawData[port].stick[0]);
            gPadStates[port].left.y = scale_stick_axis(gPadRawData[port].stick[1]);
        }
        ps2pad_backup[port] = gPadRawData[port];
        ps2pad_backup[port].buttons = ~ps2pad_backup[port].buttons;
        break;
    default:
        gPadStates[port].buttons = 0;
        gPadStates[port].right.x = 0;
        gPadStates[port].right.y = 0;
        gPadStates[port].left.x = 0;
        gPadStates[port].left.y = 0;
        break;
    }
    return 1;
}
#pragma pop

/* Keeps the switch that locks the controllers to analog mode (v: 1 locks it, 0 frees it). The code only keeps the
   number: read_pad_port0 copies it each frame into gPort0FixedAnalog, which no C code reads yet. Name: from Monster
   Hunter G's symbols. Called by flPADFixedAnalogSelectSwitch (File 2: forward_analog_select_switch).
   Games: Both games.
   Versions: Japanese. */
// src: MHG 0x00157870
void tarPADFixedAnalogSelectSwitch(u8 v) {
    gFixedAnalogSwitch = v;
}

/* flPADFixedAnalogSelectSwitch: fl stands for Capcom's low-level library, PAD for controller.
   Sets the analog lock, as tarPADFixedAnalogSelectSwitch does. File 2's twin is forward_analog_select_switch
   (own1_f2.c). Name: from Monster Hunter 1's decomp (mh1-xbox).
   Called when the game checks what controller is in the first port (poll_pad_identify).
   Games: File 1 only.
   Versions: Japanese. */
void flPADFixedAnalogSelectSwitch(u8 v) {
    tarPADFixedAnalogSelectSwitch(v);
}

/* Answers 1 when a controller of a known type is in port 0, else 0. Name: worked out from what it does (Capcom's own
   name for it, get_analog_mode in Monster Hunter G's symbols, says something it does not do).
   Called when the game checks the controller, and when a save's summary is written.
   Games: Both games.
   Versions: Japanese. */
// src: MHG 0x00151CB0
u8 is_known_pad_in_port0(void) {
    return gPadKnownInPort0;
}

/* The boot's controller check, once a frame: answers -1 while the first pad is still being identified; then turns the
   analog lock on and answers 1 when a known pad is in, else 0. File 2's twin is check_first_pad_ready (own2_f2.c).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 poll_pad_identify(void) {
    u8 i;

    for (i = 0; i < 1; i++) {
        if (gPadInputPorts[i].status == 2) {
            return -1;
        }
    }
    flPADFixedAnalogSelectSwitch(1);
#ifdef VERSION_F1_PAL
    /* only a pad of type 1 with both sticks will do */
    if (gPadInputPorts[0].type == 0) {
        return -2;
    }
    if (gPadInputPorts[0].type != 1 || gPadInputPorts[0].flags != 0x73) {
        return -2;
    }
#endif
    return (s8)is_known_pad_in_port0();
}
