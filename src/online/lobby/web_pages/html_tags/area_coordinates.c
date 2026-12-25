/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > html tags > area_coordinates.c */
/* NETWK.BIN: a browser tag whose value is four numbers separated by commas (the corners of an area on the page).
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "capcom/html.h"
#include "area_coordinates_decls.h"

#define AREA_VALUE_LEN 256      /* the longest value it reads */

/* match: the file builds only at optimisation level 4, and only with the four reading loops written out one after the
   other (a loop over the four numbers gives 47 instructions instead of 117). */
#pragma optimization_level 4

/* read_area_coords_attribute: reads four numbers separated by commas from a tag of a lobby web page, such as
   "10,20,110,60": the corners of a part of the page that can be chosen.

   In: tag, the reader's place in the page. Each number is built digit by digit (times ten, plus the digit) and
   stored as it grows; anything that is not a digit is skipped. If the text ends early, the numbers not reached keep
   their old values. Out: always 0. Capcom's table lists this function for the tag HREF, but the code reads corner
   numbers.
   Name: from Monster Hunter 1's symbols.

   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
s32 read_area_coords_attribute(char *tag) {
    u8 value[272];      /* the attribute's text (256 bytes are filled)
                           match: 272 bytes, as the original's working memory for it */
    s32 i;
    u16 n;

    get_tag_in_parameter(tag, (char *)value, AREA_VALUE_LEN);
    i = 0;
    n = 0;
    while (value[i] != 0 && value[i] != ',') {
        /* A digit (':' is the character after '9'): add it on, then make room for the next. */
        if (value[i] >= '0' && value[i] < ':') {
            n += value[i] - '0';
            gHtml->area.coords[0] = n;
            n *= 10;
        }
        i++;
    }
    if (value[i] == 0) {
        return 0;
    }
    i++;
    n = 0;
    while (value[i] != 0 && value[i] != ',') {
        if (value[i] >= '0' && value[i] < ':') {
            n += value[i] - '0';
            gHtml->area.coords[1] = n;
            n *= 10;
        }
        i++;
    }
    if (value[i] == 0) {
        return 0;
    }
    i++;
    n = 0;
    while (value[i] != 0 && value[i] != ',') {
        if (value[i] >= '0' && value[i] < ':') {
            n += value[i] - '0';
            gHtml->area.coords[2] = n;
            n *= 10;
        }
        i++;
    }
    if (value[i] == 0) {
        return 0;
    }
    i++;
    n = 0;
    while (value[i] != 0 && value[i] != ',') {
        if (value[i] >= '0' && value[i] < ':') {
            n += value[i] - '0';
            gHtml->area.coords[3] = n;
            n *= 10;
        }
        i++;
    }
    return 0;
}
