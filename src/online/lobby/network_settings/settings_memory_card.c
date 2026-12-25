/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > network settings > settings_memory_card.c */
/* NETWK.BIN (the online program): the memory card work of the network settings screens (where the player picks the
   saved network settings to connect with): which card slot is used, formatting a card, and looking for the settings
   files on it. Each long job runs one step a call while the card works: -2 while it runs, -1 when done, else one of the
   screens' error codes (yn_mc_error_conv lists them).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
#define MemcardWork D_00308D74

#include "capcom/common_9.h"
#include "capcom/yn.h"
#include "capcom/types_4.h"
#include "settings_memory_card_decls.h"

typedef struct YN_MC {
    u8 _pad0[1];
    s8 state;       /* 0x1 */
    u8 _pad2[3];
    s8 slot;        /* 0x5 */
} YN_MC;

typedef struct MC_W {
    u8 _pad0[0xA4];
    s32 busy;       /* 0xA4 */
    u8 _padA8[0xB4 - 0xA8];
} MC_W;

extern MC_W MemcardWork;
s32 yn_mc_error_conv(s32);
void McActListSet(int, char *, u8 *);

/* Formats (wipes and prepares) the memory card in the chosen slot. Answers -2 while it runs or the card is busy, -15
   when the slot is not 0 or 1, else the result in the screens' codes (yn_mc_error_conv). Runs every frame after the
   player agrees to format a card in the settings list.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x0053AF00
s32 Yn_McFormat(YN_MC *w) {
    s32 result;

    switch (w->state) {
    case 0:
        /* Step 0: when the card is free, start the format; runs on into step 1 in the same call. */
        if (w->slot >= 2) {
            return -15;
        }
        if (MemcardWork.busy != 0) {
            break;
        }
        w->state++;
        McActInit(0);
        McActFormatSet(w->slot);
    case 1:
        /* Step 1: one step of the card's work; when it has finished, answer its result. */
        McActMain();
        result = McActResult();
        if (result != -1) {
            w->state = 0;
            return yn_mc_error_conv(result);
        }
        break;
    }
    return -2;
}

/* Notes which memory card slot (0 or 1) the settings screens use. Runs when the player moves between slots.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x0053AFC0
void yn_mc_set_current(YN_MC *w, s8 slot) {
    w->slot = slot;
}

/* Answers the memory card slot that yn_mc_set_current noted. The settings list asks it to draw the slot's line and to
   check that the card is still there.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00AC99F0
// src: MH1 0x0053AFD0
s32 yn_mc_get_current(YnCardCheck *check) {
    return check->slot;
}

/* Looks for the network settings ("BWNETCNF", Sony's shared settings folder) on the card in the chosen slot. Answers -2
   while it runs, -1 when done, -15 when the slot is not 0 or 1, else the error in the screens' codes. Runs every frame
   while the settings list reads a card.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 yn_mc_ynfile_check(YN_MC *w) {
    s32 result;

    switch (w->state) {
    case 0:
        /* Step 0: start listing the card's settings files; runs on into step 1 in the same call. */
        if (w->slot >= 2) {
            return -15;
        }
        w->state++;
        McActInit(0);
        McActListSet(w->slot, D_005FE6A8, table);
    case 1:
        /* Step 1: one step of the card's work; when it has finished, answer done or the error. */
        McActMain();
        result = McActResult();
        if (result == -1) {
            break;
        }
        w->state = 0;
        if (result < 0) {
            return yn_mc_error_conv(result);
        }
        return -1;
    }
    return -2;
}

/* Does nothing (empty in the original). The settings list calls it when the player picks a slot.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x0053B0C0
void yn_mc_gmfile_current_set(void) {
}

/* Looks for the game's own network settings file ("BISLPM-65286NET") on the card in the chosen slot. Answers -2 while
   it runs or the card is busy, -1 when done, -15 when the slot is not 0 or 1, else the error in the screens' codes.
   Runs every frame while the settings list checks a card.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x0053B0D0
s32 Yn_McGmfileCheck(YN_MC *w) {
    s32 result;

    switch (w->state) {
    case 0:
        /* Step 0: when the card is free, start listing the file; runs on into step 1 in the same call. */
        if (w->slot >= 2) {
            return -15;
        }
        if (MemcardWork.busy != 0) {
            break;
        }
        w->state++;
        McActInit(0);
        McActListSet(w->slot, lit_230_00541190, table);
    case 1:
        /* Step 1: one step of the card's work; when it has finished, answer done or the error. */
        McActMain();
        result = McActResult();
        if (result != -1) {
            w->state = 0;
            if (result < 0) {
                return yn_mc_error_conv(result);
            }
            return -1;
        }
        break;
    }
    return -2;
}

/* Saves nothing and answers -1 (done). The settings list calls it where a save of the game's file would go.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x0053B1B0
s32 yn_mc_gmfile_save(void) {
    return -1;
}

/* Turns a memory card job's result into the settings screens' code, which picks the message the player sees:
     job's result                          screens' code
     0     done                            -1
     -1    still working                   -2
     -256  the card could not be read      -3
     -255  no card in the slot             -4
     -254  the card is not formatted       -5
     -253  no save, but room for one       -7
     -252  no save, and no room for one    -6
     anything else                         -3
   The card jobs above run it each frame while a card job is going.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00AC9AE0
// src: MH1 0x0053B1C0
s32 yn_mc_error_conv(s32 err) {
    switch (err) {
    case 0:
        return -1;
    case -1:
        return -2;
    case -256:
        return -3;
    case -255:
        return -4;
    case -254:
        return -5;
    case -253:
        return -7;
    case -252:
        return -6;
    default:
        return -3;
    }
}
