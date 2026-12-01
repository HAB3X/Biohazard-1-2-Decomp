/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/shared/main/hddwork.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
#include "common.h"
#include "options.h"
#include "cri.h"
#include "mcjob.h"
void func_001B43C0(char *s);
void func_001B5090(char *s);
void func_001B7130(char *s);
/* Text with <tags>: "<Cn>" sets colour n. */
s32 func_001B5450(char *s);
void func_001B4320(s32 x, s32 y);
void func_001B5FB0(char *s);

char *func_001C05A0(char *s, char *tag);
char *func_001C0600(char *s, char *out);
void func_001C06A0(u8 *tag);
s32 func_001C1FF0(s32 x, s32 y, char *s, s32 max);
s32 func_001C2250(s32 x, s32 y, char *s, s32 max);

/* Draws a line of tagged text at (x, y); with max > 0 only its first max characters.
   Returns how many characters were drawn when it stopped early, else 0. */
s32 func_001C1FF0(s32 x, s32 y, char *s, s32 max) {
    char text[0x8C];
    char one[4];
    s32 i;
    s32 n;
    char *p;
    s32 count;
    char *q;

    count = 0;
    func_001B4320(x, y);
    while (*s != 0) {
        if ((p = func_001C05A0(s, text)) == NULL) {
            s = func_001C0600(s, text);
            if (max == 0) {
                func_001B5090(text);
            } else {
                p = text;
                q = one;
                while ((u8)*p != 0) {
                    n = func_001B5450(p) & 3;
                    for (i = 0; i < n; i++) {
                        *q++ = *p++;
                    }
                    *q = 0;
                    func_001B5090(one);
                    count++;
                    q = one;
                    if (count >= max) {
                        return count;
                    }
                }
            }
        } else {
            func_001C06A0((u8 *)text);
            s = p;
        }
    }
    return 0;
}

/* Draws a line of tagged text at (x, y); with max > 0 only its first max characters.
   Returns how many characters were drawn when it stopped early, else 0. */
s32 func_001C2250(s32 x, s32 y, char *s, s32 max) {
    char text[0x8C];
    char one[4];
    s32 i;
    s32 n;
    char *p;
    s32 count;
    char *q;

    count = 0;
    func_001B4320(x, y);
    while (*s != 0) {
        if ((p = func_001C05A0(s, text)) == NULL) {
            s = func_001C0600(s, text);
            if (max == 0) {
                func_001B7130(text);
            } else {
                p = text;
                q = one;
                while ((u8)*p != 0) {
                    n = func_001B5450(p) & 3;
                    for (i = 0; i < n; i++) {
                        *q++ = *p++;
                    }
                    *q = 0;
                    func_001B7130(one);
                    count++;
                    q = one;
                    if (count >= max) {
                        return count;
                    }
                }
            }
        } else {
            func_001C06A0((u8 *)text);
            s = p;
        }
    }
    return 0;
}
