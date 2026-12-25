// cc: mwcps2-3.0b52-030722 -O3 -str readonly -DTARGET_PS2
/* BOTH GAMES | engine > pictures and textures > flps2vram.c */
/* Getting pictures ready for the graphics chip (the GS, which draws the screen): pictures whose pixels are 4 or 8 bits
   each (16 or 256 colours from a colour table) must be "swizzled", their pixels put in the order the chip's memory
   stores them, before they are sent. The picture is cut into pages (128 x 128 pixels for 4-bit, 128 x 64 for 8-bit) and
   each page is reordered. Tex_Swizzle4 and Tex_Swizzle8 do a whole picture; Tex_Swizzle8Kernel (and texconv.c's block
   functions) do one page. flPS2GetTextureBuffWidth gives the width a texture is set up with. The game runs them when it
   loads a picture.

   From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission):
   src/anniversary/sf33rd/AcrSDK/ps2/flps2vram.c. These functions compile to the same bytes as Outbreak's.

   Games: Both games.
   Versions: Japanese. */
#include "capcom/flps2vram.h"
#include "cri/common_11.h"
#include "capcom/memfound.h"
#include "capcom/plcommon.h"
#include "capcom/prilay.h"
#include "capcom/flps2debug.h"
#include "capcom/flps2dma.h"
#include "capcom/flps2etc.h"
#include "capcom/foundaps2.h"

#include "capcom/libgraph_4.h"

#include "capcom/memory.h"

extern s32* clm_tbl8_ptr[4];

void PageConv4to32(u8* p_input, u8* p_output, s32 p_page_w);
void PageConv8to32(u8* p_input, u8* p_output, s32 p_page_w);

/* Answers the width a texture of this many pixels is set up with, as a power of two: the smallest of 2, 4, 8 up to 1024
   that is at least the width, given as its power (1 to 10; 1 when the width is over 1024). The texture code asks it
   when it reads a texture's or a colour table's size.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/sf33rd/AcrSDK/ps2/flps2vram.c flPS2GetTextureBuffWidth
s16 flPS2GetTextureBuffWidth(s16 width) {
    s32 i = 1;

    while (1) {
        /* Two to the power i is wide enough: answer i. */
        if ((1 << i) >= width) {
            return i;
        }

        i += 1;

        /* Wider than 1024 pixels: answer 1. */
        if (i > 10) {
            return 1;
        }
    }
}

// src: SF3 src/anniversary/sf33rd/AcrSDK/ps2/flps2vram.c Conv4to32
/* Tex_Swizzle4: Tex_ stands for textures, Swizzle for pixel reordering.
   Swizzles a picture of 4-bit pixels (width x height; each row width / 2 bytes) from p_input into the graphics chip's
   order at p_output, one page of 128 x 128 pixels at a time. The texture loading code runs it on each 4-bit picture.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese. */
void Tex_Swizzle4(s32 width, s32 height, u8* p_input, u8* p_output) {
    s32 i;
    s32 j;
    s32 k;
    s32 n_page_h;
    s32 n_page_w;
    s32 p_page_w;
    s32 n_input_width;
    s32 n_output_width;
    s32 n_input_height;
    s32 n_output_height;
    u8* pi0;
    u8* pi1;
    u8* po;
    u8 input_page[8192];

    /* How many pages across and down the picture is (a part page counts as one). */
    n_page_w = p_page_w = (width - 1) / 128 + 1;
    n_page_h = (height - 1) / 128 + 1;
    n_input_width = 0x40;
    n_output_width = 0x100;
    n_input_height = 0x80;
    n_output_height = 0x20;

    for (i = 0; i < n_page_h; i++) {
        for (j = 0; j < n_page_w; j++) {
            /* Copy this page's 128 rows of 64 bytes into a page-sized buffer, then reorder it into the output. */
            pi0 = p_input + (n_input_width * n_input_height * i * n_page_w) + (j * n_input_width);
            pi1 = input_page;

            for (k = 0; k < n_input_height; k++) {
                memcpy(pi1, pi0, n_input_width);
                pi0 += n_input_width * n_page_w;
                pi1 += n_input_width;
            }

            po = p_output + (n_output_width * n_output_height * i * n_page_w) + (j * n_output_width);
            PageConv4to32(input_page, po, p_page_w);
        }
    }
}

// src: SF3 src/anniversary/sf33rd/AcrSDK/ps2/flps2vram.c Conv8to32
/* Tex_Swizzle8: Tex_ stands for textures, Swizzle for pixel reordering.
   Swizzles a picture of 8-bit pixels (width x height) from p_input into the graphics chip's order at p_output, one page
   of 128 x 64 pixels at a time. The texture loading code runs it on each 8-bit picture.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese. */
void Tex_Swizzle8(s32 width, s32 height, u8* p_input, u8* p_output) {
    s32 i;
    s32 j;
    s32 k;
    s32 n_page_h;
    s32 n_page_w;
    s32 p_page_w;
    s32 n_input_width;
    s32 n_output_width;
    s32 n_input_height;
    s32 n_output_height;
    u8* pi0;
    u8* pi1;
    u8* po;
    u8 input_page[8192];

    /* How many pages across and down the picture is (a part page counts as one). */
    p_page_w = n_page_w = (width - 1) / 128 + 1;
    n_page_h = (height - 1) / 64 + 1;
    n_input_width = 0x80;
    n_output_width = 0x100;
    n_input_height = 0x40;
    n_output_height = 0x20;

    for (i = 0; i < n_page_h; i++) {
        for (j = 0; j < n_page_w; j++) {
            /* Copy this page's 64 rows of 128 bytes into a page-sized buffer, then reorder it into the output. */
            pi0 = p_input + (n_input_width * n_input_height * i * n_page_w) + (j * n_input_width);
            pi1 = input_page;

            for (k = 0; k < n_input_height; k++) {
                memcpy(pi1, pi0, n_input_width);
                pi0 += n_input_width * n_page_w;
                pi1 += n_input_width;
            }

            po = p_output + (n_output_width * n_output_height * i * n_page_w) + (j * n_output_width);
            PageConv8to32(input_page, po, p_page_w);
        }
    }
}

// src: SF3 src/anniversary/sf33rd/AcrSDK/ps2/flps2vram.c BlockConv8to32
/* Swizzles one part of an 8-bit page: four groups of two rows of 32 bytes, picking each byte from the input by the
   column tables (clm_tbl8_ptr, one for each group). p_page_w is the picture's width in pages, which sets how far apart
   the output rows are (256 bytes per page). Runs for each part of each 8-bit page.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese. */
void Tex_Swizzle8Kernel(u8* p_input, u8* p_output, s32 p_page_w) {
    s32 i;
    s32 j;
    s32 k;
    s32** pTbl;
    s32* tbl;
    u8* pIn = p_input;
    u8* pOut = p_output;

    pTbl = clm_tbl8_ptr;

    /* Each group uses its own table and reads the next 0x200 (512) bytes of the input. */
    for (k = 0; k < 4; k++) {
        tbl = *pTbl++;

        for (i = 0; i < 2; i++) {
            for (j = 0; j < 32; j++) {
                *pOut++ = pIn[*tbl++];
            }

            pOut += (p_page_w << 8) - 0x20;
        }

        pIn += 0x200;
    }
}
