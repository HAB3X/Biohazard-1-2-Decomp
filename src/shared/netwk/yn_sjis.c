/* NETWK.BIN: the network settings screens' text conversions: kana between the settings files' UTF-8 and the game's
 * Shift-JIS (only the kana rows map; other characters become one fixed mark), and full-width typing to half-width.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/yn/netcnf_nm.c. */
#define yn_utf8_to_sjis convert_three_byte_font_tokens_to_shifted_two_byte_codes
#define yn_sjis_to_utf8 Yn_SjisToUtf8
#include "common.h"

extern u8 D_005ECAF0[];    /* the half-width form of each full-width symbol from 0x8140 */

/* The Shift-JIS kana for a UTF-8 kana's last two bytes. */
static inline u16 utf8_kana_to_sjis(u16 code) {
    if (code >= 0x8181 && code < 0x81C0) {
        code += 0x11E;
    } else if (code >= 0x8280 && code < 0x8294) {
        code += 0x5E;
    } else if (code >= 0x82A1 && code < 0x82C0) {
        code += 0x9F;
    } else if (code >= 0x8380 && code < 0x83A0) {
        code -= 0x21;
    } else if (code >= 0x83A0 && code < 0x83B7) {
        code -= 0x20;
    } else {
        code = 0x815B;
    }
    return code;
}

static inline u16 sjis_kana_to_utf8(u16 code) {
    if (code >= 0x829F && code < 0x82DE) {
        code -= 0x11E;
    } else if (code >= 0x82DE && code < 0x82F2) {
        code -= 0x5E;
    } else if (code >= 0x8340 && code < 0x835F) {
        code -= 0x9F;
    } else if (code >= 0x835F && code < 0x837F) {
        code += 0x21;
    } else if (code >= 0x8380 && code < 0x8397) {
        code += 0x20;
    } else {
        code = 0x83BC;
    }
    return code;
}

// src: MH1 yn_utf8_to_sjis
void yn_utf8_to_sjis(char *dst, u8 *src) {
    s32 code;

    while ((code = *src) != 0) {
        if (code >= 0x80) {
            code = (src[1] << 8) + src[2];
            src += 3;
            code = utf8_kana_to_sjis(code);
            dst[0] = code >> 8;
            dst[1] = code;
            dst += 2;
        } else {
            *dst = code;
            src++;
            dst++;
        }
    }
    *dst = 0;
}

/* The other way; the result is cut off before it reaches 0x100 bytes. */
// src: MH1 yn_sjis_to_utf8
void yn_sjis_to_utf8(u8 *dst, u8 *src) {
    s32 n = 0;
    s32 code;

    while ((code = *src) != 0) {
        if (code >= 0x80) {
            if (n >= 0xFD) {
                break;
            }
            code = ((code & 0xFF) << 8) + src[1];
            src += 2;
            code = sjis_kana_to_utf8(code);
            dst[0] = 0xE3;
            n += 3;
            dst[1] = code >> 8;
            dst[2] = code;
            dst += 3;
        } else {
            if (n >= 0xFF) {
                break;
            }
            *dst = code;
            src++;
            dst++;
            n++;
        }
    }
    *dst = 0;
}

/* Full-width symbols, digits and letters become their half-width forms; the long-vowel dash and others stay. */
void func_005CD140(u8 *src, u8 *dst) {
    u8 c2;
    s32 c;

    while ((c = *src) != 0) {
        if (c >= 0x80) {
            c2 = src[1];
            src += 2;
            if (c == 0x81) {
                if (c2 == 0x5B) {
                    dst[0] = c;
                    dst[1] = c2;
                    dst += 2;
                } else if (c2 >= 0x40 && c2 < 0xA0) {
                    *dst++ = D_005ECAF0[c2 - 0x40];
                }
            } else if (c == 0x82) {
                if (c2 >= 0x4F && c2 < 0x59) {
                    *dst++ = c2 - 0x1F;
                } else if (c2 >= 0x60 && c2 < 0x7A) {
                    *dst++ = c2 - 0x1F;
                } else if (c2 >= 0x81 && c2 < 0x9B) {
                    *dst++ = c2 - 0x20;
                } else {
                    dst[0] = c;
                    dst[1] = c2;
                    dst += 2;
                }
            } else {
                dst[0] = c;
                dst[1] = c2;
                dst += 2;
            }
        } else {
            *dst = c;
            src++;
            dst++;
        }
    }
    *dst = 0;
}
