/* BOTH GAMES | online > connection > netdev_search_module.c */
/* Network devices: calls the IOP search module over SIF RPC.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/netdev07.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "capcom/net_state.h"
#include "collection_f2.h"
#include "sony_libkernl_decls.h"
#include "netdev_search_module_decls.h"


/* search_sif_call_rpc: sends a command to the small program on the console's second processor that looks for USB
   network devices (the name: SIF is the link between the two processors, RPC a remote call). DeviceUpdateStatus uses it
   to count and list the USB devices. In: cmd, the command's number. Out: the answer; -1 when the call failed.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00233130
int search_sif_call_rpc(int cmd) {
    int r;

    /* The same 64-byte block (0x40) carries the question there and the answer back. */
    r = sceSifCallRpc(Search_sif, cmd, 0, SifRpcWork_buf, 0x40, SifRpcWork_buf, 0x40, 0, 0);
    if (r < 0) {
        return -1;
    }
    return r;
}

/* set_device_no: works out what a plugged-in USB network device is.

   Every USB device reports who made it and which product it is, as two numbers. The game has two lists of devices it
   can use: modems and network adaptors. In: out, the notes to fill in; vendor and product, the two numbers; one unused
   value; status, kept in the notes. DeviceUpdateStatus calls it for each USB place that has a device. Out: 0 when the
   device is on a list (its kind, driver and names are copied); -1 when it is unknown (the notes are filled with 0xFF
   bytes, the "empty" mark).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00233180
s32 set_device_no(NetDevice *out, s32 vendor, s32 product, s32 unused, s32 status) {
    NetDevice *p;
    s32 i;

    for (i = 0;; i++) {
        p = &Modem_device_list[i];
        if (p->vendorId == 0) {
            break;
        }
        if (p->vendorId == vendor && p->productId == product) {
            out->type = p->type;
            out->driver = p->driver;
            out->vendorId = vendor;
            out->productId = product;
            out->status = status;
            out->vendor = p->vendor;
            out->product = p->product;
            return 0;
        }
    }
    for (i = 0;; i++) {
        p = &Ether_device_list[i];
        if (p->vendorId == 0) {
            break;
        }
        if (p->vendorId == vendor && p->productId == product) {
            out->type = p->type;
            out->driver = p->driver;
            out->vendorId = vendor;
            out->productId = product;
            out->status = status;
            out->vendor = p->vendor;
            out->product = p->product;
            return 0;
        }
    }
    memset(out, 0xFF, sizeof(NetDevice));
    return -1;
}
