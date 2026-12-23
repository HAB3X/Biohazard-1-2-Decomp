// cc: mwcps2-3.0b52-030722 -O3 -str readonly -DTARGET_PS2
/* BOTH GAMES | engine > controllers and keyboard > ps2PAD.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission):
   src/anniversary/sf33rd/AcrSDK/ps2/ps2PAD.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names. The rest of the donor's file is not part of the game: only its
   declarations are kept here, and most of them are not used. */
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


/* flPADShockSet: Capcom's low-level library, controller shock set.
   Starts or stops the rumble of pad pad_id: level 0 to 7 is the strength, time the number of frames; time 0 stops it.
   @bug: `ps2slot[pad_id].vprofile = 3` is an assignment inside the if, so the pad's vibration profile is overwritten
   with 3 on every call and the else branch (profile 2) never runs.
   Both games. */
// src: SF3 src/anniversary/sf33rd/AcrSDK/ps2/ps2PAD.c flPADShockSet
s32 flPADShockSet(s32 pad_id, u32 level, u32 time) {
    s32 vib_data_size;
    u8 vib_data[2];
    u8 profile;
    u8 big;
    u8 small;

    if (ps2slot[pad_id].vprofile == 0) {
        return 0;
    }

    ps2slot[pad_id].vib_timer = time;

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
        level &= 7;
        small = 1;
        big = (level << 5) | 0xF;

        if ((ps2slot[pad_id].vprofile = 3) != 0) {
            profile = 3;
            vib_data_size = 2;
            vib_data[0] = ((big & 0x7F) << 1) | (small & 1);
            vib_data[1] = (big & 0x80) >> 7;
        } else {
            profile = 2;
            vib_data_size = 1;
            vib_data[0] = big;
        }
    }

    sceVibSetActParam(ps2slot[pad_id].socket_id, 1, &profile, vib_data_size, vib_data);
    return 1;
}
