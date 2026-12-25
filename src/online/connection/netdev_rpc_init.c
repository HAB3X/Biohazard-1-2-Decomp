/* BOTH GAMES | online > connection > netdev_rpc_init.c */
/* Network devices: initialises the CpInet RPC.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/netdev09.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "capcom/net_state.h"
#include "online_connection_decls.h"
#include "net_devices_decls.h"

/* DeviceUpdateStatus: looks again at which USB network devices are plugged in, in case the player has plugged one in or
   pulled one out. Runs when the network programs start (DeviceModuleInitialize_blocking), after an Ethernet driver is
   taken out, and when the connection is closed.

   It does nothing once a device has been chosen. It asks the device searcher how many USB devices there are; if the
   number has changed, it asks about each of the 32 USB places in turn and files what is there (set_device_no), then
   adds the built-in kinds (places 32 to 34) that are present to get the total. Out: 1 when the list changed; 0 when
   not.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Games: Both games.
   Versions: Japanese. */
s32 DeviceUpdateStatus(void) {
    s32 count;
    s32 i;
    u32 *status;
    u32 *unused;
    u32 *productId;

    /* A device is already chosen: leave the list alone. */
    if (CurDevice != 0) {
        return 0;
    }
    /* Ask the device searcher (question 0) how many USB devices there are; the answer comes back in the first
       4-byte number of the block both chips share (SifRpcWork_buf). */
    search_sif_call_rpc(0);
    count = SifRpcWork_buf[0];
    if (count != UsbDeviceNum) {
        /* The number changed. For each USB place, ask about it (question 1, with the place's number in the first
           4-byte number). The answer's four numbers: 0 the device maker's number (-1: nothing there), 1 its product
           number, 2 a value the game passes on but never uses, 3 its state. */
        i = 0;
        status = &SifRpcWork_buf[3];
        unused = &SifRpcWork_buf[2];
        productId = &SifRpcWork_buf[1];
        for (; i < 32; i++) {
            SifRpcWork_buf[0] = i;
            search_sif_call_rpc(1);
            /* Nothing there: fill its entry with 0xFF bytes, the "empty" mark. Else file what is there. */
            if (SifRpcWork_buf[0] == -1) {
                memset(&DeviceWork[i], 0xFF, sizeof(NetDevice));
            } else {
                set_device_no(&DeviceWork[i], SifRpcWork_buf[0], *productId, *unused, *status);
            }
        }
        /* Keep the new count, and add the built-in kinds that are present to make the total. */
        UsbDeviceNum = count;
        TotalDeviceNum = count;
        for (i = 32; i < 35; i++) {
            if (DeviceWork[i].type != -1) {
                TotalDeviceNum++;
            }
        }
        return 1;
    }
    return 0;
}

/* bind_rpc_blocking: links the game to a helper program on the console's second processor, trying again and again until
   that program is there. In: client, the link's notes; id, the helper's number.

   Between tries it does a little busy work that does nothing (sets a number to 65,536, then to 0): what is left of a
   pause between tries, made too short to matter. Runs when the network programs start, and when the USB device searcher
   is loaded again after a driver is taken out.
   Code note: the original keeps that number in memory and reads it back, so the code does too ("volatile").
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00233940
void bind_rpc_blocking(SifClientData *client, int id) {
    volatile int i;

    for (;;) {
        if (sceSifBindRpc(client, id, 0) >= 0 && client->serve != 0) {
            break;
        }
        i = 0x10000;
        i *= 0;
    }
}

/* rpc_initialize: gets the game's internet calls ready (CpInetInitialize), which talk to the network program by remote
   calls (RPC: asking a program on the console's second processor to run a function). Runs once the network device's
   driver programs are loaded (DeviceLoadDriver, DeviceLoadDriver2). Out: always 0.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x002339E0
int rpc_initialize(void) {
    CpInetInitialize();
    return 0;
}
