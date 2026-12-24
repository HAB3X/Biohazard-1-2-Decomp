// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > op_default_cb.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (op_default_cb.c). OP_default_callback: the callback
   OP_decode and OP_encode install, which moves values between the current BER item and an R_EITEMS list.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/bsafe.h"
#include "nethttp/rcom-1.1.0/op_ctx.h"
#include "rcom/r_eitem.h"
#include "rcom/r_eitems.h"

/* The function OP_decode and OP_encode install for the "call" step. It moves values between the script and the
   caller's list of named values: checking one exists, copying one in, or adding one from the present item. Out: 0,
   or an error.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/op_default_cb.c OP_default_callback
int OP_default_callback(OpCtx *ctx, void *items, long *out, long code, long key1, long key2) {
    void *eitems;
    R_EITEM *item;

    eitems = items;
    if (code < 32) {
        if (R_EITEMS_find_item(eitems, key1, key2, 0, &item, 0) != 0) {
            return 1;
        }
        BER_ITEM_set_all(ctx->curItem, 0, code, item->data, item->length, 0, 0);
    } else if (code == 65) {
        if (R_EITEMS_find_item(eitems, key1, key2, 0, &item, 0) != 0) {
            return 1;
        }
        BER_ITEM_set_all(ctx->curItem, 0, item->type, item->data, item->length, 0, 0);
    } else if (code == 68) {
        if (R_EITEMS_find_item(eitems, key1, key2, 0, &item, 0) != 0) {
            return 1;
        }
        *out = item->length;
    } else if (code == 66) {
        R_EITEMS_add(eitems, key1, key2, ctx->curItem->tag, (int)ctx->curItem->data, ctx->curItem->len, 16);
    } else if (code == 67) {
        R_EITEMS_add(eitems, key1, key2, 2, 0, *out, 16);
    } else if (code == 64) {
        R_EITEMS_find_item(eitems, key1, key2, 0, &item, 0);
        *out = (item != 0);
        return 0;
    } else {
        return 2;
    }
    return 0;
}
