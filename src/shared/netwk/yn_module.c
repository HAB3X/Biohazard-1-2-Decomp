/* NETWK.BIN: looking up network devices, and loading and unloading their IOP modules. The IOP calls are retried
 * until they succeed, or a set number of times. The symbol names of these three describe sockets and rooms; the
 * code does neither. */
#include "common.h"

typedef struct DEVW {
    s32 state;          /* -1: no device in this slot */
    u8 unk04[0x10];
    char *name;
    char *vendor;
} DEVW;

extern DEVW DeviceWork[35];

/* The pause between two tries: seven nops, as in yn_netcnf.c. */
#define YN_WAIT7() __asm__ volatile ("nop\n nop\n nop\n nop\n nop\n nop\n nop")

int strcmp();
int sceSifStopModule(s32 id, s32 argLen, char *args, s32 *result);
int sceSifUnloadModule(s32 id);
int sceSifLoadModule(char *path, s32 argLen, char *args);
int sceSifLoadStartModule(char *path, s32 argLen, char *args, s32 *result);

/* The slot of the device with this name and vendor, or -1. */
s32 roomtable_find_by_keys(char *name, char *vendor) {
    s32 i;
    DEVW *d;

    for (i = 0; i < 35; i++) {
        d = &DeviceWork[i];
        if (d->state != -1 && strcmp(d->name, name) == 0 && strcmp(d->vendor, vendor) == 0) {
            return i;
        }
    }
    return -1;
}

/* Stops and unloads a module. */
s32 snap_socket_recv_blocking(s32 id) {
    s32 ret;
    s32 result;

    while ((ret = sceSifStopModule(id, 0, 0, &result)) < 0) {
        YN_WAIT7();
    }
    if (0 <= ret) {
        while ((ret = sceSifUnloadModule(id)) < 0) {
            YN_WAIT7();
        }
    }
    return ret;
}

/* Loads a module, starting it too when result is given; tries == 0 retries for ever. */
s32 snap_socket_send_retry(char *path, s32 argLen, char *args, s32 *result, s32 tries) {
    s32 ret;
    s32 i;

    if (result == 0) {
        if (tries == 0) {
            while ((ret = sceSifLoadModule(path, argLen, args)) < 0) {
                YN_WAIT7();
            }
        } else {
            for (i = 0; i < tries; i++) {
                ret = sceSifLoadModule(path, argLen, args);
                if (0 <= ret) {
                    return ret;
                }
                YN_WAIT7();
            }
        }
    } else {
        if (tries == 0) {
            while ((ret = sceSifLoadStartModule(path, argLen, args, result)) < 0) {
                YN_WAIT7();
            }
        } else {
            for (i = 0; i < tries; i++) {
                ret = sceSifLoadStartModule(path, argLen, args, result);
                if (0 <= ret) {
                    return ret;
                }
                YN_WAIT7();
            }
        }
    }
    return ret;
}
