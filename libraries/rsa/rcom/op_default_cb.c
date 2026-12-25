// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > op_default_cb.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (op_default_cb.c). OP_default_callback: the callback
   OP_decode and OP_encode install, which moves values between the current BER item and an R_EITEMS list.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/bsafe.h"
#include "nethttp/rcom-1.1.0/op_ctx.h"
#include "rcom/r_eitem.h"
#include "rcom/r_eitems.h"

/* The function OP_decode and OP_encode install for the "call" step. It moves values between the script and the caller's
   list of named values. By request number: under 32, copy a named value into the present item with that kind; 65, the
   same keeping the value's own kind; 68, give a value's length; 66, add the present item as a named value; 67, add a
   plain number as a named value; 64, say whether a value exists. (A script is a list of steps the library's packer runs
   to write or read keys and certificates in their standard packed form. Registers are the script runner's numbered
   slots for values; the present item is the packed value the script is at.) Out: 0; 1 when the named value is missing;
   2 for an unknown request.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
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
