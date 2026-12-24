// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > stream joint > sjutl.c */
/* CRI stream joints: splitting chunks, and the tags in a stream (7 characters of id, the length in hexadecimal, then
   the content).
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sjutl.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define SJ_TAG_ID_LEN 7
#define SJ_TAG_LEN_OFS 8
#define SJ_TAG_HDR_LEN 16
#include "cri/sj.h"
#include "cri/string_2.h"

char sj_hex_digit[] = "0123456789abcdef";
int sj_hex_value[112] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0, 0, 0, 0, 0, 0,
    0, 10, 11, 12, 13, 14, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 10, 11, 12, 13, 14, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* Cuts a stretch of data in two. In: `ck`, the stretch; `nbyte`, where to cut; `head`, gets the first `nbyte` bytes
   (the whole stretch if it is shorter); `rest`, gets what is left, with no address when nothing is left.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sjutl.c SJ_SplitChunk
void SJ_SplitChunk(SfdSjChunk *ck, int nbyte, SfdSjChunk *head, SfdSjChunk *rest) {
    *head = *ck;
    rest->len = head->len;
    if (nbyte < head->len) {
        head->len = nbyte;
    }
    rest->len -= head->len;
    if (rest->len == 0) {
        rest->data = 0;
    } else {
        rest->data = head->data + head->len;
    }
}

/* Writes a number as seven hexadecimal digits in small letters, with no end mark. The headers of tagged data hold
   their lengths this way.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sjutl.c sj_val_to_hexstr
void sj_val_to_hexstr(int value, char *text) {
    text[6] = sj_hex_digit[value & 15];
    value >>= 4;
    text[5] = sj_hex_digit[value & 15];
    value >>= 4;
    text[4] = sj_hex_digit[value & 15];
    value >>= 4;
    text[3] = sj_hex_digit[value & 15];
    value >>= 4;
    text[2] = sj_hex_digit[value & 15];
    value >>= 4;
    text[1] = sj_hex_digit[value & 15];
    value >>= 4;
    text[0] = sj_hex_digit[value & 15];
}

/* Reads a number written as seven hexadecimal digits.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sjutl.c sj_hexstr_to_val
int sj_hexstr_to_val(signed char *text) {
    int value;

    value = sj_hex_value[text[0]];
    value = value * 16 + sj_hex_value[text[1]];
    value = value * 16 + sj_hex_value[text[2]];
    value = value * 16 + sj_hex_value[text[3]];
    value = value * 16 + sj_hex_value[text[4]];
    value = value * 16 + sj_hex_value[text[5]];
    value = value * 16 + sj_hex_value[text[6]];
    return value;
}

/* Turns a stretch of memory into one "tag": a labelled block of a stream. Its 16-byte header holds a name of up to 7
   letters (bytes 0-6) and, from byte 8, the content's length written as hexadecimal text (base-16 digits); the
   content follows the header. In: `tag`, the stretch; `id`, the name.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sjutl.c SJ_MakeTag
void SJ_MakeTag(SfdSjChunk *tag, const char *id) {
    memset(tag->data, 0, tag->len);                              /* clear the whole stretch */
    strncpy(tag->data, id, SJ_TAG_ID_LEN);                       /* the name: up to 7 letters */
    sj_val_to_hexstr(tag->len - SJ_TAG_HDR_LEN, tag->data + SJ_TAG_LEN_OFS); /* the content's length, from byte 8 */
}

/* Gives the content of a tag: where it starts (after the header) and its length (read from the header). In: `tag`;
   `content`, where to put them.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sjutl.c SJ_GetTagContent
void SJ_GetTagContent(char *tag, SfdSjChunk *content) {
    content->data = tag + SJ_TAG_HDR_LEN;
    content->len = sj_hexstr_to_val((signed char *)tag + SJ_TAG_LEN_OFS);
}

/* Looks through a stretch of tags, one after another, for the one with a given name. In: `ck`, the stretch; `id`, the
   name; `endid`, a name that ends the search early, or 0; `content`, where to put the found tag's content. Out: the
   tag, or 0 when it is not there.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sjutl.c SJ_SearchTag
char *SJ_SearchTag(SfdSjChunk *ck, const char *id, const char *endid, SfdSjChunk *content) {
    char *tag;
    char *end;

    content->data = 0;
    content->len = 0;
    end = ck->data + ck->len;
    for (tag = ck->data; tag < end; tag += sj_hexstr_to_val((signed char *)tag + SJ_TAG_LEN_OFS) + SJ_TAG_HDR_LEN) {
        if (strncmp(tag, id, SJ_TAG_ID_LEN) == 0) {
            SJ_GetTagContent(tag, content);
            break;
        }
        if (endid != 0 && strncmp(tag, endid, SJ_TAG_ID_LEN) == 0) {
            return 0;
        }
    }
    if (tag < end) {
        return tag;
    }
    return 0;
}
