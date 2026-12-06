/* NETWK.BIN, File 2: keeps the length of the field being typed. */
#include "common.h"
#include "mh1/types.h"

typedef struct {
    u8 unk0[0x2C];
    u8 unk2C;                       /* 0x2C */
    u8 unk2D;
    u16 unk2E;                      /* 0x2E: the longest the first text has been */
    u16 unk30;                      /* 0x30: the longest the second text has been */
    u8 unk32;
    u8 unk33;                       /* 0x33 */
    u8 unk34[0x18];
    char text0[0x114];              /* 0x4C */
    u8 text1[1];                    /* 0x160 */
} F2Fields;

extern F2Fields *D_0023C050;
u32 strlen(const char *);
void request_bank_twelve_sound_by_event_second_entry_candidate(s32);

/* Keeps the longer of the field being typed and its kept length, then keeps the second text's length. */
void func_005A1540(void) {
    if (D_0023C050->unk33 == 0) {
        if (D_0023C050->text1[0] != 0) {
            if (D_0023C050->unk30 < strlen((char *)D_0023C050->text1)) {
                D_0023C050->unk30 = strlen((char *)D_0023C050->text1);
            }
        } else {
            if (D_0023C050->unk2E < (u16)strlen(D_0023C050->text0)) {
                D_0023C050->unk2E = strlen(D_0023C050->text0);
            }
        }
    }
    D_0023C050->unk30 = strlen((char *)D_0023C050->text1);
    D_0023C050->unk2C = 0;
    request_bank_twelve_sound_by_event_second_entry_candidate(1);
}
