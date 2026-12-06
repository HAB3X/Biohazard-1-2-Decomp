/* NETWK.BIN, File 1: the browser's drop-down list: a choice's text is trimmed and added to the list. */
#define bsw D_0023C0A8
#include "mh1/lobby_f.h"
extern u8 *bsw;
extern u8 D_005E46F0[]; /* the character classes: bit 1 is white space */

int strlen(const char *);
int stockMiddlePulldown(void *a, void *b, int c);

#ifdef NON_MATCHING   /* 54 instructions differ: the two loops are laid out another way and the delay slots stay empty */
/* Skips the white space at the start of the text and cuts it off at the end, remembers the longest text (bsw + 0x18)
   and, when nothing is blocked, adds it to the list at bsw + 0x7F1 (the number of entries is the byte at 0x8F1). */
void Disp_Send_PullDown(u8 *text) {
    u8 *end;
    u16 len;

    while (*text != 0 && (D_005E46F0[*text] & 2)) {
        text++;
    }
    len = strlen((char *)text);
    if (len != 0) {
        end = text + (len - 1);
        while (*end == 0x20 || *end == 9) {
            *end = 0;
            end--;
        }
    }
    len = strlen((char *)text);
    if (F(u16, bsw, 0x18) < len) {
        F(u16, bsw, 0x18) = len;
    }
    if (F(s8, bsw, 0x186) == 0 && F(u8, bsw, 0xE96B) == 0) {
        stockMiddlePulldown(text, bsw + 0x7F1, F(u8, bsw, 0x8F1));
        F(u8, bsw, 0x8F1) = 0;
    }
}
#endif
