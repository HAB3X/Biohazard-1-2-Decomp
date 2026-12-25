// cc: mwcps2-3.0b52-030722 -O3 -str readonly -DTARGET_PS2
/* BOTH GAMES | engine > controllers and keyboard > ps2PAD.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission):
   src/anniversary/sf33rd/AcrSDK/ps2/ps2PAD.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names. The rest of the donor's file is not part of the game: only its
   declarations are kept here, and most of them are not used.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/ps2PAD.h"
#include "cri/common_11.h"
#include "capcom/mlPAD.h"
#include "capcom/flPADUSR.h"
#include "capcom/flps2etc.h"
#include "capcom/structs_3.h"

#include "capcom/libdbc.h"
#include "capcom/libpad2_2.h"
#include "capcom/libvib.h"

#include "capcom/math_3.h"
#include "ps2PAD_decls.h"





u8 lever_analog_to_digital(PAD_STICK* st);
s32 flPADShockSet(s32 pad_id, u32 level, u32 time);
void PADPortOpen(s32 port, s32 slot, PS2Slot* adrs);
void PADDeviceDestroy();

u8 lever_analog_to_digital(PAD_STICK* st);

void PADPortOpen(s32 port, s32 slot, PS2Slot* adrs);

void PADDeviceDestroy();


/* flPADShockSet: Capcom's low-level library, controller shock set. Makes the controller shake, or stops it. In this
   game only the controller reader calls it: read_pad_socket stops the shaking (time 0) when a shake's frame count runs
   out. The game's own shakes go through vibe.c instead.

   In: pad_id, which controller; level, how hard, 0 to 7; time, for how many frames (0 stops it). Out: 1 when the
   command was sent; 0 for a controller that cannot shake. A controller has a big motor (strength 0 to 255) and a
   small one (on or off). The game sets the big motor to level times 32 plus 15 (so 15 to 239) and switches the small
   one on, and sends both packed into two bytes: the small motor's on/off and the big motor's strength, split across
   the byte boundary as Sony's shaking code wants it.
   Name: from Street Fighter III 3rd Strike's decomp.

   @bug (a fault in the original game's code): the test of the controller's shake type writes 3 into it where it meant
   to compare it with 3 (one = where == was meant). So every call sets the type to 3 and the other way (type 2, one
   byte) never runs. A controller of type 2 would be sent the wrong bytes; with the standard DualShock 2 (type 3) the
   player sees no fault.

   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/sf33rd/AcrSDK/ps2/ps2PAD.c flPADShockSet
s32 flPADShockSet(s32 pad_id, u32 level, u32 time) {
    s32 vib_data_size;
    u8 vib_data[2];
    u8 profile;
    u8 big;
    u8 small;

    /* A controller that cannot shake (shake type 0): nothing to do. */
    if (ps2slot[pad_id].vprofile == 0) {
        return 0;
    }

    /* How many frames to shake for. */
    ps2slot[pad_id].vib_timer = time;

    /* Time 0: stop: both motors off. (Each test below sets the type to 3: the @bug.) */
    if (time == 0) {
        if ((ps2slot[pad_id].vprofile = 3) != 0) {
            profile = 3;
            vib_data_size = 2;
            vib_data[0] = 0;
            vib_data[1] = 0;
        } else {
            profile = 2;
            vib_data_size = 1;
            vib_data[0] = 0;
        }
    } else {
        /* Shake: level 0 to 7 (& 7 keeps it in range), big motor level x 32 + 15 (<< 5 is x 32, | 0xF adds the
           15), small motor on. */
        level &= 7;
        small = 1;
        big = (level << 5) | 0xF;

        if ((ps2slot[pad_id].vprofile = 3) != 0) {
            profile = 3;
            vib_data_size = 2;
            /* A byte holds eight on-off digits (bits). First byte: the small motor's on-off in its first digit, then
               the big motor's strength without its top digit (its value below 128) in the other seven; second byte: the
               big motor's top digit (1 when the strength is 128 or more). */
            vib_data[0] = ((big & 0x7F) << 1) | (small & 1);
            vib_data[1] = (big & 0x80) >> 7;
        } else {
            profile = 2;
            vib_data_size = 1;
            vib_data[0] = big;
        }
    }

    /* Send it to the controller through Sony's shaking code. */
    sceVibSetActParam(ps2slot[pad_id].socket_id, 1, &profile, vib_data_size, vib_data);
    return 1;
}
