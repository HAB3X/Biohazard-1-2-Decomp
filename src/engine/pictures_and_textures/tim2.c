/* BOTH GAMES | engine > pictures and textures > tim2.c */
/* TIM2 pictures (the PS2's common picture file). A file is a header, then for each picture a picture header, the pixels
   of each mipmap level (smaller copies, half the size each, for drawing far away) and a palette (clut, its list of
   colours), each part padded to the file's alignment (16 or 128 bytes). This file finds those parts and describes their
   pixel formats for the texture code (packet_tim2.c, which loads the game's TIM2 pictures). Only files with one picture
   are taken.
   Games: Both games.
   Versions: Japanese. */
#include "tim2.h"

/* The pixel formats of image types 1-5 (images) and clut types 1-3 (palettes): for red, green, blue and alpha (how
   see-through a pixel is), how many bits each has, where they sit and a mask of that many bits. The PS2 keeps red in
   the lowest bits and blue in the highest; each macro first writes them the other way round, then swaps the two
   places, as the original code does. */
#define SET_16(f) \
    (f)->r.bits = 5; (f)->r.shift = 10; (f)->r.mask = 0x1F; \
    (f)->g.bits = 5; (f)->g.shift = 5; (f)->g.mask = 0x1F; \
    (f)->b.bits = 5; (f)->b.shift = 0; (f)->b.mask = 0x1F; \
    (f)->a.bits = 1; (f)->a.shift = 15; (f)->a.mask = 1; \
    (f)->r.shift = 0; (f)->b.shift = 10
#define SET_24(f) \
    (f)->r.bits = 8; (f)->r.shift = 16; (f)->r.mask = 0xFF; \
    (f)->g.bits = 8; (f)->g.shift = 8; (f)->g.mask = 0xFF; \
    (f)->b.bits = 8; (f)->b.shift = 0; (f)->b.mask = 0xFF; \
    (f)->a.bits = 0; (f)->a.shift = 0; (f)->a.mask = 0; \
    (f)->r.shift = 0; (f)->b.shift = 16
#define SET_32(f) \
    (f)->r.bits = 8; (f)->r.shift = 16; (f)->r.mask = 0xFF; \
    (f)->g.bits = 8; (f)->g.shift = 8; (f)->g.mask = 0xFF; \
    (f)->b.bits = 8; (f)->b.shift = 0; (f)->b.mask = 0xFF; \
    (f)->a.bits = 8; (f)->a.shift = 24; (f)->a.mask = 0xFF; \
    (f)->r.shift = 0; (f)->b.shift = 16
#define SET_NONE(f) \
    (f)->r.shift = 0; (f)->r.bits = 0; (f)->r.mask = 0; \
    (f)->g.shift = 0; (f)->g.bits = 0; (f)->g.mask = 0; \
    (f)->b.shift = 0; (f)->b.bits = 0; (f)->b.mask = 0; \
    (f)->a.shift = 0; (f)->a.bits = 0; (f)->a.mask = 0

/* After a picture header with mipmaps: the levels' GS registers, then each level's image size, from level 0 (as
   locate_tim2_mip_pixels reads them). */
typedef struct {
    u64 miptbp1;
    u64 miptbp2;
    u32 sizes[0];   /* 0x10 */
} Tim2MipHeader;

/* Answers how many mipmap levels the file's picture has after the first (0 for a file that is not a one-picture TIM2).
   The second number is not used. Runs when a texture is made from a TIM2 file (packet_tim2.c's Tex_CreateFromTim2),
   as the game loads its pictures.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x001935C0
s32 plTIM2GetMipmapTextureNum(Tim2File *tim, s32 unused) {
    if (validate_single_picture_tim2_header(tim) == 0) {
        return 0;
    }
    return (u8)(get_tim2_picture_header(tim, 0)->mipmaps - 1);
}

/* Describes each mipmap level's pixels in fmt[0] to fmt[levels - 1]: width and height (halved each level), bytes a
   pixel, bytes a row, and where red, green, blue and alpha (see-through) sit. Answers 1, or 0 for a file it does not
   take or one with more than 7 levels. Runs when a texture is made from a TIM2 file (Tex_CreateFromTim2).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00193610
s32 plTIM2SetContextFromImage(PixFormat *fmt, Tim2File *tim) {
    Tim2Picture *ph;
    s32 i;
    s32 w, h;

    if (validate_single_picture_tim2_header(tim) == 0) {
        return 0;
    }
    ph = get_tim2_picture_header(tim, 0);
    if (ph->mipmaps > 7) {
        return 0;
    }
    w = ph->width;
    h = ph->height;
    for (i = 0; i < ph->mipmaps; i++) {
        fmt->flags = 0;
        fmt->width = w;
        fmt->height = h;
        /* By image type: 4 is 4 bits a pixel and 5 is 8 (both use a palette: flag 4; flag 0x10 marks 4 bits); 1, 2
           and 3 are 16, 24 and 32-bit colour. */
        switch (ph->imageType) {
        case 4:
            fmt->flags |= 0x14;
            fmt->bpp = 0;
            fmt->pitch = fmt->width >> 1;
            SET_NONE(fmt);
            break;
        case 5:
            fmt->flags |= 4;
            fmt->bpp = 1;
            fmt->pitch = fmt->bpp * fmt->width;
            SET_NONE(fmt);
            break;
        case 1:
            fmt->bpp = 2;
            fmt->pitch = fmt->bpp * fmt->width;
            SET_16(fmt);
            break;
        case 2:
            fmt->bpp = 3;
            fmt->pitch = fmt->bpp * fmt->width;
            SET_24(fmt);
            break;
        case 3:
            fmt->bpp = 4;
            fmt->pitch = fmt->bpp * fmt->width;
            SET_32(fmt);
            break;
        }
        /* The next level is half as wide and half as tall. */
        fmt++;
        w >>= 1;
        h >>= 1;
    }
    return 1;
}

/* Describes the picture's palette in fmt: 16, 24 or 32-bit colours (clut types 1 to 3), 16 colours for a 4-bit picture
   or 256 for an 8-bit one, as one row. Answers 1, or 0 when the file is not a one-picture TIM2, has more than 7
   levels, or its colour type or count is not one of those. The third number is not used. Runs when a texture with a
   palette is made from a TIM2 file (Tex_CreateFromTim2).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x001938D0
s32 plTIM2SetPaletteContextFromImage(PixFormat *fmt, Tim2File *tim, s32 unused) {
    Tim2Picture *ph;

    if (validate_single_picture_tim2_header(tim) == 0) {
        return 0;
    }
    ph = get_tim2_picture_header(tim, 0);
    if (ph->mipmaps > 7) {
        return 0;
    }
    fmt->flags = 0;
    /* The colour format. */
    switch (ph->clutType) {
    case 1:
        fmt->bpp = 2;
        SET_16(fmt);
        break;
    case 2:
        fmt->bpp = 3;
        SET_24(fmt);
        break;
    case 3:
        fmt->bpp = 4;
        SET_32(fmt);
        break;
    default:
        return 0;
    }
    /* The colour count must fit the picture's type. */
    switch (ph->imageType) {
    case 4:
        if (ph->clutColors != 16) {
            return 0;
        }
        fmt->width = 16;
        fmt->height = 1;
        break;
    case 5:
        if (ph->clutColors != 256) {
            return 0;
        }
        fmt->width = 256;
        fmt->height = 1;
        break;
    default:
        return 0;
    }
    fmt->pitch = fmt->bpp * fmt->width;
    return 1;
}

/* Answers where mipmap level mip's pixels start in the file. Runs as each level of a TIM2 picture is copied
   (Tex_CreateFromTim2).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00193B00
u8 *plTIM2GetPixelAddressFromImage(Tim2File *tim, s32 mip) {
    return locate_tim2_mip_pixels(tim, 0, mip);
}

/* Answers where the picture's palette starts in the file, or 0 (none) when it has no palette. Runs when a TIM2
   picture's colours are copied (Tex_CreateFromTim2).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x00193B10
u8 *plTIM2GetPaletteAddressFromImage(Tim2File *tim) {
    return locate_tim2_palette(tim, 0);
}

/* Answers 1 when the file starts "TIM2", is version 3 (or version 4 whose format byte, the alignment choice, is 0 or
   1) and holds one picture; else 0. Every lookup of a TIM2 file's parts checks it first.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 validate_single_picture_tim2_header(Tim2File *tim) {
    u32 fmt;

    if (tim->magic[0] != 'T' || tim->magic[1] != 'I' || tim->magic[2] != 'M' || tim->magic[3] != '2') {
#ifdef VERSION_F2_PAL
        if (tim->magic[0] == 'C' && tim->magic[1] == 'L' && tim->magic[2] == 'T' && tim->magic[3] == '2') {
            return 0;       /* a file with only a palette */
        }
#endif
        return 0;
    }
    fmt = tim->format;
    if (tim->version != 3) {
        if (tim->version != 4 || (fmt & 0xFF) > 1) {
            return 0;
        }
    }
    if (tim->pictures != 1) {
        return 0;
    }
    return 1;
}

/* Answers n rounded up to the file's alignment: 16 bytes when the whole format value is 0, else 128 (the version
   check reads only its low byte). The lookups use it to step over padded parts.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00193BF0
static u32 InputTim2AlignRegulation(Tim2File *tim, u32 n) {
    u32 align = tim->format == 0 ? 0x10 : 0x80;

    if (n % align != 0) {
        n += align - (n - align * (n / align)) % align;
    }
    return n;
}

/* match: built with one compiler setting (register lifetimes) off, as the original was. */
#pragma push
#pragma opt_lifetimes off
/* Answers picture index's header: it steps over the file header (16 bytes, padded) and, for each earlier picture, its
   48-byte header (padded) and its total size. The lookups here always ask for picture 0, the first, so the walk never
   runs.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static Tim2Picture *get_tim2_picture_header(Tim2File *tim, s32 index) {
    s32 i;
    Tim2File *f = tim;
    Tim2Picture *ph;

    tim = (Tim2File *)((u8 *)tim + InputTim2AlignRegulation(f, 0x10));
    ph = (Tim2Picture *)tim;
    for (i = 0; i < index; i++) {
        if (i >= f->pictures) {
            break;
        }
        tim = (Tim2File *)((u8 *)tim + InputTim2AlignRegulation(f, 0x30));
        tim = (Tim2File *)((u8 *)tim + ph->totalSize);
        ph = (Tim2Picture *)tim;
    }
    return ph;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/* Answers where mipmap level mip's pixels start: after the picture header (and its mipmap header when it has more than
   one level), plus the padded sizes of the earlier levels. index is not used (picture 0 always). Runs from
   plTIM2GetPixelAddressFromImage.
   Name: worked out from what it does.
   match: built at setting 4 and written as the same library is in Street Fighter III 3rd Strike
   (GetTim2PictureData), as the original was.
   Games: Both games.
   Versions: Japanese. */
u8 *locate_tim2_mip_pixels(Tim2File *tim, s32 index, s32 mip) {
    s32 headerSize;
    s32 mipHeaderSize;
    s32 i;
    s32 imageSize;
    u8 *data;
    u8 *image;
    u8 *picture;
    s32 k;
    s32 n;
    u8 *sizes[7];
    u32 size;

    data = (u8 *)get_tim2_picture_header(tim, 0);
    picture = data;
    headerSize = sizeof(Tim2Picture);
    data += headerSize;
    /* More than one level: note where each level's size is kept, and step over the mipmap header (32 bytes for up to 4
       levels, else 48). */
    if (picture[0x11] > 1) { /* byte 0x11 of the picture header is its level count (Tim2Picture.mipmaps) */
        n = picture[0x11];
        for (i = 0, k = n - 1; i < k; i++) {
#ifdef VERSION_F2_PAL
            sizes[i] = (u8 *)((i << 2) + (u32)picture + sizeof(Tim2Picture) + (u32)&((Tim2MipHeader *)0)->sizes);
#else
            /* Where level i's size is kept: 16 bytes into the mipmap header, 4 bytes a level. */
            sizes[i] = (u8 *)((u32)data + (i << 2) + (u32)&((Tim2MipHeader *)0)->sizes);
#endif
        }
        if (n < 5) {
            mipHeaderSize = 0x20;
        } else {
            mipHeaderSize = 0x30;
        }
        data += mipHeaderSize;
        headerSize += mipHeaderSize;
    }
    /* The first level starts after the padded headers; add the earlier levels' padded sizes. */
    data = picture + InputTim2AlignRegulation(tim, headerSize);
    if (picture[0x11] > 1) {
        imageSize = 0;
        for (i = 0; i < mip; i++) {
            size = *(u32 *)sizes[i];
            size = InputTim2AlignRegulation(tim, size);
            imageSize += size;
        }
        image = data + imageSize;
    } else {
        image = data;
    }
    return image;
}
#pragma pop

/* Answers where the picture's palette starts (after its padded headers and its pixels), or 0 (none) when it has none.
   The headers are the 48-byte (0x30) picture header plus, with more than one level, the mipmap header (32 bytes,
   0x20, for up to 4 levels, else 48). index is not used (picture 0 always). Runs from
   plTIM2GetPaletteAddressFromImage.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u8 *locate_tim2_palette(Tim2File *tim, s32 index) {
    u8 *p = (u8 *)get_tim2_picture_header(tim, 0);
    Tim2Picture *ph = (Tim2Picture *)p;
    s32 hsize = 0x30;
    if (ph->mipmaps > 1) {
        hsize += ph->mipmaps <= 4 ? 0x20 : 0x30;
    }
    p += InputTim2AlignRegulation(tim, hsize);
    if (ph->clutSize != 0) {
        return p + ph->imageSize;
    }
    return NULL;
}
