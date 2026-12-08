/* Network devices: calls the IOP search module over SIF RPC.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/netdev07.c. */
#include "mh1/types.h"

extern u8 Search_sif[0x28];

extern u8 SifRpcWork_buf[0x20];

int sceSifCallRpc();
void *memset(void *, int, u32);

typedef struct {
    s32 type;
    s32 driver;
    s32 vendor_id;
    s32 product_id;
    s32 status;     /* 0x10 */
    s32 unk14;
    s32 unk18;
} DEVREC;           /* 0x1C */

extern DEVREC D_002186D0[];
extern DEVREC D_00218740[];

/* Sends a command to the device search RPC server and returns its result, or -1 on failure. */
// src: MH1 0x00233130
int search_sif_call_rpc(int cmd) {
    int r;

    r = sceSifCallRpc(Search_sif, cmd, 0, SifRpcWork_buf, 0x40, SifRpcWork_buf, 0x40, 0, 0);
    if (r < 0) {
        return -1;
    }
    return r;
}

/* Fills dev from the table entry for this USB vendor and product (the Ethernet adapters, then the modems), with
   the given status; all 0xFF and -1 when neither table has it. */
// src: mh1-xbox set_device_no
s32 set_device_no(DEVREC *out, s32 vendor, s32 product, s32 unused, s32 status) {
    DEVREC *p;
    s32 i;

    for (i = 0;; i++) {
        p = &D_002186D0[i];
        if (p->vendor_id == 0) {
            break;
        }
        if (p->vendor_id == vendor && p->product_id == product) {
            out->type = p->type;
            out->driver = p->driver;
            out->vendor_id = vendor;
            out->product_id = product;
            out->status = status;
            out->unk14 = p->unk14;
            out->unk18 = p->unk18;
            return 0;
        }
    }
    for (i = 0;; i++) {
        p = &D_00218740[i];
        if (p->vendor_id == 0) {
            break;
        }
        if (p->vendor_id == vendor && p->product_id == product) {
            out->type = p->type;
            out->driver = p->driver;
            out->vendor_id = vendor;
            out->product_id = product;
            out->status = status;
            out->unk14 = p->unk14;
            out->unk18 = p->unk18;
            return 0;
        }
    }
    memset(out, 0xFF, sizeof(DEVREC));
    return -1;
}
