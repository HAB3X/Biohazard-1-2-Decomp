// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* BOTH GAMES | online > connection > network_modules.c */
/* Loading and unloading IOP modules for the network, trying again while the IOP refuses. The IOP is the PlayStation 2's
   second processor, which runs the drivers for the network adaptor, the modem and USB; a module is one such driver
   program, loaded from a file. Runs when the game picks and loads a network device's drivers.
   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "sce.h"
#include "kernel.h"
#include "sony_libkernl_decls.h"
#include "network_modules_decls.h"

/* match: a short pause between tries, seven "do nothing" instructions (nops), as the original has; only a block
   written in the processor's own instructions (asm) gives these. */
#define RETRY_DELAY() \
    asm {             \
        nop           \
        nop           \
        nop           \
        nop           \
        nop           \
        nop           \
        nop           \
    }

/* Stops a module (a small program loaded on the IOP, the PlayStation 2's input/output chip, which runs the network
   devices), then unloads it, trying each step again until it works. id is the module's number. Answers the unload's
   result. Runs when the game takes the USB device searcher out before it loads a driver (DeviceLoadDriver,
   DeviceLoadDriver2) and when it takes a driver out (DeviceRollbackDriver).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
s32 module_unload_00232D00(s32 id) {
    s32 r;
    s32 res;

    while ((r = sceSifStopModule(id, 0, 0, &res)) < 0) {
        RETRY_DELAY()
    }
    if (0 <= r) {
        while ((r = sceSifUnloadModule(id)) < 0) {
            RETRY_DELAY()
        }
    }
    return r;
}

#pragma push
#pragma opt_propagation off
/* Loads the module (a small program for the IOP, the input/output chip) in file path, with len bytes of start-up
   settings for it (args); with result given it also starts it and keeps its start answer there. It tries up to tries
   times, or until it loads when tries is 0. Answers the module's number, or the last error (below 0). Runs when the
   game loads a network device's driver (DeviceLoadDriver and the start-up's module loading).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   match: the pragma around it turns one compiler setting off, as the original was built.

   Games: Both games.
   Versions: Japanese. */
s32 module_load_00232F60(const char *path, s32 len, const char *args, s32 *result, s32 tries) {
    s32 r;
    s32 i;
    s32 n = tries;

    /* Load only (no result) or, below, load and start; each for ever (tries 0) or up to tries times. */
    if (result == NULL) {
        if (n == 0) {
            while ((r = sceSifLoadModule(path, len, args)) < 0) {
                RETRY_DELAY()
            }
        } else {
            for (i = 0; i < n; i++) {
                r = sceSifLoadModule(path, len, args);
                if (0 <= r) {
                    return r;
                }
                RETRY_DELAY()
            }
        }
    } else {
        if (n == 0) {
            while ((r = sceSifLoadStartModule(path, len, args, result)) < 0) {
                RETRY_DELAY()
            }
        } else {
            for (i = 0; i < n; i++) {
                r = sceSifLoadStartModule(path, len, args, result);
                if (0 <= r) {
                    return r;
                }
                RETRY_DELAY()
            }
        }
    }
    return r;
}
#pragma pop

#pragma push
#pragma opt_propagation off
#pragma opt_common_subs off
/* Loads and starts the module (a small program for the IOP, the input/output chip) in file path through the high-memory
   loader (gHighLoaderPath: a helper module that, as its name says, loads others high in the IOP's memory), passing the
   path and its len bytes of start-up settings in one 251-byte block; answers -1 when they do not fit. It tries up to
   tries times (0: for ever) until the module's start answer is not an error (-1 to -4), keeps its module number in *id
   and answers 0. Runs when the game loads a network device's driver (DeviceLoadDriver2), the USB device searcher, and
   the start-up's modules.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   match: the pragmas around it turn two compiler settings off, as the original was built.

   Games: Both games.
   Versions: Japanese. */
s32 module_loadhigh(const char *path, s32 len, const char *args, u32 *id, s32 tries) {
    char buf[251] = "";
    s32 res;
    s32 mod;
    s32 n;
    s32 m;
    s32 i;

    n = strlen(path);
    if (len + n + 1 >= sizeof(buf)) {
        return -1;
    }
    /* The loader's arguments: the path, a 0 byte, then args. */
    memset(buf, 0, sizeof(buf));
    memcpy(buf, path, n);
    m = n + 1;
    memcpy(buf + m, args, len);
    m += len;
    if (tries == 0) {
        tries = 0x7FFFFFFF;
    }
    /* Start the loader until the module it loads starts without an error. */
    for (i = 0; i < tries; i++) {
        while (sceSifLoadStartModule(gHighLoaderPath, m, buf, &res) < 0) {
            RETRY_DELAY()
        }
        mod = res;
        RETRY_DELAY()
        if ((mod & ~3) != ~3) {
            break;
        }
    }
    /* Drop the answer's lowest three bits (divide by 8): the rest is the module's number. */
    if (id != NULL) {
        *id = (u32)(mod & ~7) >> 3;
    }
    return 0;
}
#pragma pop
