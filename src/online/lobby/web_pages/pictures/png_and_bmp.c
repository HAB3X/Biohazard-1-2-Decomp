/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > pictures > png_and_bmp.c */
/* NETWK.BIN: unpacks PNG and BMP pictures and makes textures of them (a texture is a picture loaded into the graphics
   chip's memory, ready to draw). The lobby's web pages show these pictures. File 1 also keeps NetAutoLoad here, which
   loads the network settings from the memory card.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/image_decode.c.

   Some names are still listed by address or under another name; a #define gives each the name used here.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */
#define zcalloc _zlib_calloc
#define Mem_GetAddr flPS2GetSystemBuffAdrs
#define Mem_Free flPS2ReleaseSystemMemory
#define Pal_SetupRec flPS2GetPaletteInfoFromContext
#define Pal_Upload flPS2CreatePaletteHandle
#ifdef VERSION_F2
#define _png_free_all ImageHeap_Init
#endif

#include "capcom/common_9.h"
#include "capcom/html.h"
#include "capcom/texture.h"
#include "capcom/heap.h"
#include "online_lobby_menus_decls.h"
#include "capcom/mem_util.h"
#include "netwk_cnfwork.h"
#include "mcjob.h"
#include "png_and_bmp_decls.h"

static s32 Img_TexSize(s32 n);

typedef struct BmpHeader {
    u16 type;       /* 0x00: "BM" */
    u8 pad02[0x10];
    u16 widthLo;    /* 0x12 */
    u16 widthHi;    /* 0x14 */
    u16 heightLo;   /* 0x16 */
    u16 heightHi;   /* 0x18 */
    u8 pad1A[2];
    u16 bitCount;   /* 0x1C: 8 or 24 */
} BmpHeader;

/* The chunk names and the signature, compared with memcmp (MH2's names), and the PNG reader's messages. */
const char gPngIHDR[8] = "IHDR";
const char gPngIDAT[8] = "IDAT";
const char gPngIEND[8] = "IEND";
const char gPngtRNS[8] = "tRNS";
const u8 gPngSignature[8] = {0x89, 'P', 'N', 'G', 0x0D, 0x0A, 0x1A, 0x0A};
const char gPngPLTE[16] = "PLTE";
const char gMsgNotPng[56] = "This is not PNG image. @plPNGSetContextFromImage";
const char gZlibVersion[8] = "1.1.4";
const char gMsgPngFormat[64] = "format not support %d %d. @plPNGSetContextFromImage";
char gMsgNotBmp[] = "This is not BMP image. @plBMPSetContextFromImage";
char gMsgBmpDepth[] = "Not support except 8bit or 24bit. @plCreateContextFromBMPImage";
u8 gClutOrder[32] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
    0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F,
};

/* Finds a free cell of the image heap's list (64 cells); 0 (none) when all are used. The image heap is the memory the
   picture reader borrows while it unpacks a picture. Runs each time the unpacker asks for memory (zcalloc calls it).
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
static ObPoolSlot *pool_find_free_slot(void) {
    s32 i;

    for (i = 0; i < 64; i++) {
        if (gImageHeapCells[i].used == 0) {
            return &gImageHeapCells[i];
        }
    }
    return NULL;
}

/* Gives back the image heap's block with the given address (id) by taking its cell out of the list (the browser's
   BsMemFree, for this heap). In: a0, the unpacker's own first input, not read. Runs when the unpacker gives memory
   back (zcfree calls it).
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void pool_free(s32 a0, s32 id) {
    ObPoolSlot *prev = gImageHeapCells;
    ObPoolSlot *c = prev;

    while (1) {
        if (c->next == gImageHeapEnd) {
            break;
        }
        c = prev->next;
        if (c->id == id) {
            c->used = 0;
            c->id = 0;
            prev->next = c->next;
            c->next = 0;
            break;
        }
        prev = c;
    }
}

/* Gives v back unchanged: it does nothing in the game. zcalloc uses it once.
   Name: worked out from what it does.

   Code note: it is there only so the program comes out the same as the original (it makes the cell's address be read
   before its size).

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
static inline u32 U32Val(u32 v) {
    return v;
}

/* Gives out n cleared bytes of the image heap: the memory zlib (the unpacking library) asks for. It looks for the first
   gap between two blocks (in address order) big enough, takes a free cell for it and links it in. n is rounded up to
   the next 16 (always at least one more byte). Out: the block, or 0 (none) when n is 0, no cell is free or no gap is
   big enough. Runs while a PNG picture is unpacked (zlib's inflateInit2_ and _png_malloc call it).
   Name: from Monster Hunter 1's symbols, which call it _zlib_calloc (the #define at the top).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void *zcalloc(void *opaque, u32 items, u32 size) {
    u32 n;
    ObPoolSlot *c;
    ObPoolSlot *nx;
    ObPoolSlot *slot;

    n = items * size;
    if (n == 0) {
        return NULL;
    }
    /* Round up to 16. */
    n += 0x10 - (n & 0xF);
    c = gImageHeapCells;
    /* Walk the blocks: a gap between this block's end and the next one's start that holds n. */
    while (1) {
        nx = c->next;
        if (n <= (u32)(nx->id - (c->id + c->used))) {
            /* Take a free cell, link it after this block, clear the memory. */
            slot = pool_find_free_slot();
            if (slot == NULL) {
                return NULL;
            }
            slot->used = n;
            slot->id = c->id + c->used;
            slot->next = c->next;
            c->next = slot;
            memset((void *)U32Val(slot->id), 0, slot->used);
            return (void *)slot->id;
        }
        /* The last block: no room. */
        if (nx == gImageHeapEnd) {
            return NULL;
        }
        c = nx;
    }
}

/* Gives n cleared bytes of the image heap. Runs while a PNG picture is read (the PNG reader's functions call it for
   their working memory).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x007513D0
// src: MH1 0x005ED930
void *_png_malloc(u32 n) {
    return zcalloc(NULL, 1, n);
}

/* Copies the next n bytes of the PNG file into dst (fewer at its end). Out: the bytes copied; at the end of the file,
   0, with the reader's error set to -3 ("the file ran out"). Runs while a PNG picture's pixels are unpacked
   (Png_DecodeIdat calls it).
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x007513F0
s32 Png_ReadInto(PngState *s, u8 *dst, s32 n) {
    s32 left = s->left;

    if (left == 0) {
        s->err = -3;
        return 0;
    }
    if (left < n) {
        n = left;
    }
    memcpy(dst, s->data + (s->size - left), n);
    s->left -= n;
    return n;
}

/* Steps over the next n bytes of the PNG file (fewer at its end) and leaves the reader's place marker (s->ptr) on them,
   without copying (not a PNG chunk, whatever Capcom's name says). Out: the bytes stepped over; at the end of the file,
   0 and error -3. Runs while a PNG picture's header and parts are read (plPNGSetContextFromImage, Png_DecodeIdat).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00751480
// src: MH1 0x005ED9E0
static s32 _png_read_chunk(PngState *s, s32 n) {
    s32 left = s->left;

    if (left == 0) {
        s->err = -3;
        return 0;
    }
    if (left < n) {
        n = left;
    }
    s->ptr = s->data + (s->size - left);
    s->left -= n;
    return n;
}

/* Undoes the filter of one row of a PNG picture. A PNG stores each row as differences, to pack it smaller; the filter
   says which (the row's first byte): 0 none, 1 from the pixel to the left (Sub), 2 from the pixel above (Up), 3 from
   the average of the two (Average), 4 from whichever of left, above and above-left is nearest a guess (Paeth). In: row,
   the row's bytes; prev, the row above (zeros for the first row). An unknown filter clears the row's first byte. Runs
   for each row as a PNG picture is unpacked (Png_DecodeIdat calls it).
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x007514E0
void Png_FilterRow(PngRowInfo *info, u8 *row, u8 *prev, s32 filter) {
    switch (filter) {
    case 0:
        break;
    case 1: {
        /* Sub: add the byte one pixel to the left. */
        u32 i;
        u32 end = info->rowBytes;
        u32 bpp = (info->pixelBits + 7) >> 3;
        u8 *rp = row + bpp;
        u8 *lp = row;

        for (i = bpp; i < end; i++) {
            *rp = *rp + *lp++;
            rp++;
        }
        break;
    }
    case 2: {
        /* Up: add the byte above. */
        u32 i;
        u32 end = info->rowBytes;
        u8 *rp = row;
        u8 *pp = prev;

        for (i = 0; i < end; i++) {
            *rp = *rp + *pp++;
            rp++;
        }
        break;
    }
    case 3: {
        /* Average: the first pixel adds half the byte above; the rest add the average of left and above. */
        u32 i;
        u8 *rp = row;
        u8 *pp = prev;
        u8 *lp = row;
        u32 bpp = (info->pixelBits + 7) >> 3;
        u32 end = info->rowBytes - bpp;

        for (i = 0; i < bpp; i++) {
            u32 v = (u32)*pp++ >> 1;
            *rp = *rp + v;
            rp++;
        }
        for (i = 0; i < end; i++) {
            *rp = *rp + (*pp++ + *lp++) / 2;
            rp++;
        }
        break;
    }
    case 4: {
        /* Paeth: the first pixel adds the byte above; the rest add the nearest of left, above and above-left. */
        u32 i;
        u8 *rp = row;
        u8 *pp = prev;
        u8 *lp = row;
        u8 *cp = prev;
        u32 bpp = (info->pixelBits + 7) >> 3;
        u32 end = info->rowBytes - bpp;

        for (i = 0; i < bpp; i++) {
            *rp = *rp + *pp++;
            rp++;
        }
        for (i = 0; i < end; i++) {
            s32 a, b, c, pa, pb, pc, p;

            b = *pp++;
            c = *cp++;
            a = *lp++;
            p = b - c;
            pc = a - c;
            pa = p < 0 ? -p : p;
            pb = pc < 0 ? -pc : pc;
            pc = (p + pc) < 0 ? -(p + pc) : p + pc;
            p = (pa <= pb && pa <= pc) ? a : (pb <= pc) ? b : c;
            *rp = *rp + p;
            rp++;
        }
        break;
    }
    default:
        *row = 0;
        break;
    }
}

/* Gets ready to read a PNG picture's rows: notes the rows and width, and takes memory for one row (with 32 bytes of
   room before it) and a cleared copy of the previous row. Runs before a PNG picture's first row is unpacked
   (Png_DecodeIdat calls it).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00751C60
// src: MH1-SYM lobby 0x005EE1C0
void _png_read_start_row(void) {
    u32 n;
    u8 depth;

    gPng.zs.avail_in = 0;
    gPng.rows = gPng.height;
    gPng.rowWidth = gPng.width;
    gPng.rowSize = gPng.rowBytes + 1;
    depth = gPng.pixelBits;
    /* The row's room in bytes: the width rounded up to 8 pixels, times the bits a pixel, in bytes; plus 1 for the
       row's filter byte and one pixel more. 64 more bytes are taken below, 32 of them before the row. */
    n = (gPng.width + 7) & ~7;
    n = ((n * depth + 7) >> 3) + 1 + ((depth + 7) >> 3);
    gPng.rowAlloc = _png_malloc(n + 64);
    gPng.row = gPng.rowAlloc + 32;
    gPng.prevRow = _png_malloc(gPng.rowBytes + 1);
    memset(gPng.prevRow, 0, gPng.rowBytes + 1);
    gPng.started = 1;
}

/* Moves on to the next row; after the last one, resets zlib (the unpacking library) so it is ready for the next
   picture. Runs after each row of a PNG picture is unpacked (Png_DecodeIdat calls it).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00751D50
// src: MH1-SYM lobby 0x005EE2B0
void _png_read_finish_row(void) {
    gPng.rowNo++;
    if (gPng.rowNo >= gPng.rows) {
        inflateReset(&gPng.zs);
    }
}

/* A 4-byte number as a PNG file writes it, biggest part first. */
#define PNG_U32(p) (((p)[0] << 24) + ((p)[1] << 16) + ((p)[2] << 8) + (p)[3])

/* Reads the next row of the PNG picture into dst (as the standard PNG library's row reader does). The picture's pixels
   are packed with zlib (the unpacking library) in the file's IDAT parts (a PNG is made of named parts: a 4-byte length,
   a 4-byte name, the data and a 4-byte check value); this feeds them to zlib until a whole row is unpacked, then undoes
   the row's filter. When the file ends early it stops; an unpacking error is kept in gPng.err. Runs for each row of a
   PNG picture on a lobby web page (Png_ReadImage calls it).
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 Png_ReadRow (mh2-decomp image_decode.c, CC0): the same steps
void Png_DecodeIdat(u8 *dst) {
    s32 ret;

    /* The first row: set the rows up. */
    if (!gPng.started) {
        _png_read_start_row();
    }
    gPng.zs.next_out = gPng.row;
    gPng.zs.avail_out = gPng.rowSize;
    do {
        /* zlib needs more: find the next IDAT chunk (skipping any other kind; IEND ends the picture). */
        if (gPng.zs.avail_in == 0) {
            while (!gPng.idatLeft) {
                /* Step over the last part's 4-byte check value, then read the next part's length and name. */
                _png_read_chunk(&gPng, 4);
                _png_read_chunk(&gPng, 4);
                gPng.idatLeft = PNG_U32(gPng.ptr);
                _png_read_chunk(&gPng, 4);
                if (memcmp(gPng.ptr, gPngIDAT, 4) != 0) {
                    if (memcmp(gPng.ptr, gPngIEND, 4) == 0) {
                        goto done;
                    }
                    _png_read_chunk(&gPng, gPng.idatLeft);
                    gPng.idatLeft = 0;
                }
                if (gPng.err) {
                    goto done;
                }
            }
            /* Read up to a buffer's worth of the chunk. */
            gPng.zs.avail_in = gPng.zbufSize;
            gPng.zs.next_in = gPng.zbuf;
            if (gPng.idatLeft < gPng.zbufSize) {
                gPng.zs.avail_in = gPng.idatLeft;
            }
            Png_ReadInto(&gPng, gPng.zbuf, gPng.zs.avail_in);
            if (gPng.err) {
                goto done;
            }
            gPng.idatLeft -= gPng.zs.avail_in;
        }
        /* Unpack; stop at the end of the data or on an error. */
        ret = inflate_blocks_statemachine(&gPng.zs, Z_PARTIAL_FLUSH);
        if (ret == Z_STREAM_END) {
            break;
        }
        if (ret < 0) {
            gPng.err = ret;
            return;
        }
    } while (gPng.zs.avail_out);
/* Undo the row's filter, keep it as the previous row, and copy the pixels out. */
done:
    gPng.rowInfo.colorType = gPng.colorType;
    gPng.rowInfo.width = gPng.rowWidth;
    gPng.rowInfo.channels = gPng.channels;
    gPng.rowInfo.bitDepth = gPng.bitDepth;
    gPng.rowInfo.pixelBits = gPng.pixelBits;
    gPng.rowInfo.rowBytes = (gPng.rowInfo.width * gPng.rowInfo.pixelBits + 7) >> 3;
    if (((char *)gPng.row)[0]) {
        Png_FilterRow(&gPng.rowInfo, gPng.row + 1, gPng.prevRow + 1, ((char *)gPng.row)[0]);
    }
    memcpy(gPng.prevRow, gPng.row, gPng.rowBytes + 1);
    memcpy(dst, gPng.row + 1, (gPng.width * gPng.rowInfo.pixelBits + 7) >> 3);
    _png_read_finish_row();
}

/* Gives the texture width for a picture w wide: as Img_TexSize, except that a palette picture (8 bits, one byte, a
   pixel) whose height is not 32 or 64 gets at least 128; the code shows no reason. Runs as a PNG or BMP picture's
   texture is described (plPNGSetContextFromImage, load_bmp_texture).
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x007520C0
s32 Img_TexWidth(s32 w, s32 h) {
    s32 r;

    if (gPng.pixelBits != 8 || h == 32 || h == 64) {
        return Img_TexSize(w);
    }
    switch (w) {
    default:
        if (w < 128) {
            r = 128;
        } else if (w < 256) {
            r = 256;
        } else {
            r = 512;
        }
        return r;
    case 512:
    case 256:
    case 128:
        return w;
    }
}

/* Reads a PNG picture's header and describes it in img. When the game runs it: as the lobby's web pages load a picture.
   It checks the PNG mark, sets up zlib, and reads the chunks up to the pixels: IHDR (sizes and kind), tRNS (the
   see-through colour), PLTE (the palette). The texture's size is rounded up to 32, 64, 128, 256 or 512 pixels. Out: 1,
   or 0 when it is not a PNG, zlib fails, the file is cut short, or the picture is not one this reads (8 bits a colour
   part, at most 256 by 256 pixels, and colour, palette or grey with one byte a pixel). Called by load_png_texture.
   Name: from the game's own text ("@plPNGSetContextFromImage").
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 plPNGSetContextFromImage (mh2-decomp image_decode.c, CC0): the same steps
s32 plPNGSetContextFromImage(Image *img, u8 *data) {
    u32 len;
    s32 ct;

    /* Not a PNG: say so and stop. */
    if (memcmp(data, gPngSignature, 8) != 0) {
        plReport(gMsgNotPng);
        return 0;
    }
    /* Set up zlib with 0x2100 bytes (8448) of memory to read into. */
    gPng.zbufSize = 0x2100;
    gPng.zbuf = _png_malloc(gPng.zbufSize);
    gPng.zs.opaque = &gPng;
    switch (inflateInit_(&gPng.zs, gZlibVersion, sizeof(z_stream))) {
    case Z_OK:
        break;
    case Z_MEM_ERROR:
    case Z_STREAM_ERROR:
    case Z_VERSION_ERROR:
    default:
        return 0;
    }
    gPng.data = data;
    gPng.zs.next_out = gPng.zbuf;
    gPng.zs.avail_out = gPng.zbufSize;
    _png_read_chunk(&gPng, 8);
    /* Read each chunk: its length and name. */
    do {
        _png_read_chunk(&gPng, 4);
        len = PNG_U32(gPng.ptr);
        _png_read_chunk(&gPng, 4);
        /* IHDR: width, height, bit depth, colour kind and the channels it has. */
        if (memcmp(gPng.ptr, gPngIHDR, 4) == 0) {
            _png_read_chunk(&gPng, 13);
            gPng.width = PNG_U32(gPng.ptr);
            gPng.height = PNG_U32(gPng.ptr + 4);
            gPng.bitDepth = gPng.ptr[8];
            gPng.colorType = gPng.ptr[9];
            gPng.compression = gPng.ptr[10];
            gPng.filterMethod = gPng.ptr[11];
            gPng.interlace = gPng.ptr[12];
            _png_read_chunk(&gPng, 4);
            switch (gPng.colorType) {
            case 0:
            case 3:
                gPng.channels = 1;
                break;
            case 2:
                gPng.channels = 3;
                break;
            case 4:
                gPng.channels = 2;
                break;
            case 6:
                gPng.channels = 4;
                break;
            }
            gPng.pixelBits = gPng.bitDepth * gPng.channels;
            gPng.rowBytes = (gPng.width * gPng.pixelBits + 7) >> 3;
        } else if (memcmp(gPng.ptr, gPngtRNS, 4) == 0) {
            /* tRNS: the see-through colour (RGB) or the palette's see-through entries. */
            if (gPng.colorType == 2) {
                _png_read_chunk(&gPng, len);
                gPng.hasTrns = 1;
                gPng.trnsR = (gPng.ptr[0] << 8) + gPng.ptr[1];
                gPng.trnsG = (gPng.ptr[2] << 8) + gPng.ptr[3];
                gPng.trnsB = (gPng.ptr[4] << 8) + gPng.ptr[5];
            } else if (gPng.colorType == 3) {
                gPng.trns = gPng.ptr + 4;
                gPng.hasTrns = 1;
                _png_read_chunk(&gPng, len);
                gPng.trnsCount = len;
            }
            _png_read_chunk(&gPng, 4);
        } else if (memcmp(gPng.ptr, gPngIEND, 4) == 0) {
            /* IEND or IDAT: the header is over. */
            break;
        } else if (memcmp(gPng.ptr, gPngIDAT, 4) == 0) {
            gPng.idatLeft = len;
            break;
        } else if (memcmp(gPng.ptr, gPngPLTE, 4) == 0) {
            /* PLTE: the palette. */
            gPng.palette = gPng.ptr + 4;
            _png_read_chunk(&gPng, len);
            gPng.paletteCount = len / 3;
            _png_read_chunk(&gPng, 4);
        } else {
            /* Any other chunk: step over it. */
            _png_read_chunk(&gPng, len);
            _png_read_chunk(&gPng, 4);
        }
    } while (!gPng.err);
    if (gPng.err != 0) {
        return 0;
    }
    /* A kind this does not read: say so. */
    if (gPng.bitDepth != 8 || gPng.width > 0x100 || gPng.height > 0x100 ||
        ((ct = gPng.colorType & 7) != 2 && gPng.pixelBits != 24 && ct != 3 && gPng.pixelBits != 8)) {
        plReport(gMsgPngFormat, gPng.colorType, gPng.bitDepth);
        return 0;
    }
    /* Describe the texture: 4 bytes a pixel (red, green, blue, see-through), or for a palette picture 1 byte a pixel,
       a palette number. */
    img->width = gPng.width;
    img->height = gPng.height;
    img->height = Img_TexSize(img->height);
    img->width = Img_TexWidth(img->width, img->height);
    img->flags = 0;
    if (gPng.pixelBits != 8) {
        img->bpp = 4;
        img->pitch = img->width * 4;
        IMAGE_RGBA8888(img);
        IMAGE_GS_ORDER_32(img);
    } else {
        img->flags |= IMAGE_INDEXED;
        img->bpp = 1;
        img->pitch = img->bpp * img->width;
        img->r.shift = 0;
        img->r.bits = 0;
        img->r.mask = 0;
        img->g.shift = 0;
        img->g.bits = 0;
        img->g.mask = 0;
        img->b.shift = 0;
        img->b.bits = 0;
        img->b.mask = 0;
        img->a.shift = 0;
        img->a.bits = 0;
        img->a.mask = 0;
    }
    return 1;
}

/* Gives a texture size for n pixels: n itself for 32, 64, 128, 256 or 512, else the next of them up (512 at most). Runs
   as a PNG or BMP picture's texture is described (plPNGSetContextFromImage, Img_TexWidth, load_bmp_texture).
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00752860
static s32 Img_TexSize(s32 n) {
    s32 r;

    switch (n) {
    default:
        if (n < 32) {
            r = 32;
        } else if (n < 64) {
            r = 64;
        } else if (n < 128) {
            r = 128;
        } else if (n < 256) {
            r = 256;
        } else {
            r = 512;
        }
        return r;
    case 512:
    case 256:
    case 128:
    case 64:
    case 32:
        return n;
    }
}

/* Reads the PNG picture's rows into dst, a texture of img's size. A colour picture becomes 4 bytes a pixel, the fourth
   saying how see-through it is (0x80 fully shown, 0 for the see-through colour); a palette picture stays 1 byte a
   pixel. The texture's room past the picture is cleared (black). It stops on an unpacking error. Called by
   load_png_texture.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 Png_ReadImage (mh2-decomp image_decode.c, CC0): the same steps
void Png_ReadImage(Image *img, u8 *dst) {
    u8 *row;
    u8 *src;
    s32 y;
    s32 x;
    u8 r;
    u8 g;
    u8 b;

    row = _png_malloc(gPng.rowBytes + 1);
    switch (gPng.pixelBits) {
    case 24:
        /* RGB. */
        for (y = 0; y < img->height; y++) {
            /* Below the picture: black. */
            if (gPng.height <= y) {
                for (x = 0; x < img->width; x++) {
                    dst[0] = 0;
                    dst[1] = 0;
                    dst[2] = 0;
                    dst[3] = 0x80;
                    dst += 4;
                }
            } else {
                Png_DecodeIdat(row);
                if (gPng.err) {
                    return;
                }
                src = row;
                for (x = 0; x < img->width; x++) {
                    /* Right of the picture: black. */
                    if (gPng.width <= x) {
                        for (; x < img->width; x++) {
                            dst[0] = 0;
                            dst[1] = 0;
                            dst[2] = 0;
                            dst[3] = 0x80;
                            dst += 4;
                        }
                        break;
                    }
                    r = src[0];
                    g = src[1];
                    b = src[2];
                    dst[0] = r;
                    dst[1] = g;
                    dst[2] = b;
                    src += 3;
                    /* The see-through colour gets alpha 0. */
                    if (gPng.hasTrns) {
                        if (gPng.trnsR == r && gPng.trnsG == g && gPng.trnsB == b) {
                            dst[3] = 0;
                            dst += 4;
                        } else {
                            dst[3] = 0x80;
                            dst += 4;
                        }
                    } else {
                        dst[3] = 0x80;
                        dst += 4;
                    }
                }
            }
        }
        break;
    case 8:
        /* Palette: copy the numbers. */
        for (y = 0; y < img->height; y++) {
            if (gPng.height <= y) {
                for (x = 0; x < img->width; x++) {
                    *dst++ = 0;
                }
            } else {
                Png_DecodeIdat(row);
                if (gPng.err) {
                    return;
                }
                src = row;
                for (x = 0; x < img->width; x++) {
                    if (gPng.width <= x) {
                        for (; x < img->width; x++) {
                            *dst++ = 0;
                        }
                        break;
                    }
                    *dst++ = *src++;
                }
            }
        }
        break;
    }
}

/* Makes a texture of a PNG picture. When the game runs it: as the lobby's web pages show a picture. It reads the
   header, unpacks the rows into the texture's memory and, for a palette picture, makes its palette. Out: the
   texture's number (the number the game knows it by; the palette's number sits in the top 16 bits) and the picture's
   size in w and h; -1 no free texture, -2 not a PNG this reads (or bad data), -3 the texture could not be described.
   ImgCache_MakeTexture calls it for each PNG a page shows.
   Name: worked out from what it does.

   How the games differ: File 1 frees the pixels' memory once the texture is made, and gives the texture back at once
   (-1) when its record is of mode 4; File 2 keeps the pixels' memory, and gives up (-1) when the memory or the palette
   fails.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 Png_CreateTexture (mh2-decomp, CC0): the same steps
s32 load_png_texture(u8 *data, s32 size, s32 mode, u16 *w, u16 *h) {
    Image img;
    u32 handle;
    TexRec *t;
    u32 pal;

    /* Start the image heap and the reader; find a free texture. */
    Img_InitHeap();
    memset(&gPng, 0, sizeof(PngState));
    gPng.size = size;
    gPng.left = size;
    gPng.ptr = NULL;
    handle = Tex_FindFree();
    if (handle == 0) {
        return -1;
    }
    t = &flTexture[(handle & 0xFFFF) - 1];
    /* Read the header and describe the texture. */
    if (plPNGSetContextFromImage(&img, data) == 0) {
        _png_free_all();
        return -2;
    }
    if (flPS2GetTextureInfoFromContext(&img, 1, handle, mode) == 0) {
        _png_free_all();
        return -3;
    }
    /* Memory for the pixels, then unpack them. */
    t->mem = flPS2GetSystemMemoryHandle(t->size, 2);
#ifdef VERSION_F2
    if (t->mem == NULL) {
        _png_free_all();
        gs_free_texture_handle(handle);
        return -1;
    }
#endif
    Png_ReadImage(&img, Mem_GetAddr(t->mem));
    if (gPng.err) {
        inflateEnd(&gPng.zs);
        _png_free_all();
        Mem_Free(t->mem);
#ifdef VERSION_F2
        gs_free_texture_handle(handle);
#endif
        return -2;
    }
    /* Make the texture; a palette picture also gets its palette. */
    flPS2CreateTextureHandle(handle, mode);
#ifdef VERSION_F2
    if (gPng.pixelBits == 8) {
        pal = Png_CreatePalette(mode);
        if (pal == 0) {
            inflateEnd(&gPng.zs);
            _png_free_all();
            Mem_Free(t->mem);
            gs_free_texture_handle(handle);
            return -1;
        }
        handle |= pal;
    }
    inflateEnd(&gPng.zs);
    _png_free_all();
#else
    if (t->mode != 4 && gPng.pixelBits == 8) {
        handle |= Png_CreatePalette(mode);
    }
    inflateEnd(&gPng.zs);
    _png_free_all();
    Mem_Free(t->mem);
    if (t->mode == 4) {
        flReleaseTextureHandle_NOWAITDMA(handle & 0xFFFF);
        pal = (handle & 0xFFFF0000) >> 16;
        if (pal != 0) {
            flReleasePaletteHandle_NOWAITDMA(pal);
        }
        return -1;
    }
#endif
    *w = gPng.width;
    *h = gPng.height;
    return handle;
}

/* Reads a BMP picture's header and describes it in img: colour at 3 bytes a pixel (24 bits), or a palette picture at 1
   byte a pixel (8 bits). Out: 1, or 0 when it is not a BMP ("BM") or has another depth. Called by load_bmp_texture.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00753040
s32 plBMPSetContextFromImage(Image *img, BmpHeader *bmp) {
    u16 bits;

    /* 0x4D42 is the letters "BM" that start every BMP file. */
    if (bmp->type != 0x4D42) {
        plReport(gMsgNotBmp /* "This is not BMP image. @plBMPSetContextFromImage" */);
        return 0;
    }
    img->width = bmp->widthLo | (bmp->widthHi << 16);
    img->height = bmp->heightLo | (bmp->heightHi << 16);
    bits = bmp->bitCount;
    if (bits != 24 && bits != 8) {
        plReport(gMsgBmpDepth /* "Not support except 8bit or 24bit. @plCreateContextFromBMPImage" */);
        return 0;
    }
    img->flags = 0;
    if (bits == 24) {
        img->bpp = 3;
        img->pitch = img->width * 3;
        IMAGE_RGB888(img);
    } else {
        img->flags |= IMAGE_INDEXED;
        img->bpp = 1;
        img->pitch = img->bpp * img->width;
        img->r.shift = 0;
        img->r.bits = 0;
        img->r.mask = 0;
        img->g.shift = 0;
        img->g.bits = 0;
        img->g.mask = 0;
        img->b.shift = 0;
        img->b.bits = 0;
        img->b.mask = 0;
        img->a.shift = 0;
        img->a.bits = 0;
        img->a.mask = 0;
    }
    return 1;
}

/* Gives where the pixels of the BMP at p start (the file keeps how far in, in bytes, at byte 10); 0 (none) when it is
   not a BMP. Called by load_bmp_texture.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
u8 *bmp_pixel_data_offset(u8 *p) {
    if (((BmpHeader *)p)->type != 0x4D42) {
        return NULL;
    }
    return p + (*(u16 *)(p + 0xA) | (*(u16 *)(p + 0xC) << 16));
}

/* Copies a BMP's pixels into the texture dst. A BMP keeps its rows bottom to top, each padded to 4 bytes; this turns
   them top to bottom. 24-bit pixels go from BGR to RGB; 8-bit palette numbers are copied. Room past the picture's w by
   h is cleared. Called by load_bmp_texture.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void copy_bmp_rows_bottom_up(Image *img, u8 *dst, u8 *src, s32 depth, u16 w, u16 h, BmpHeader *bmp) {
    s32 pad;
    s32 x;
    s32 y;
    s32 stride;
    u8 *p;
    u8 b;
    u8 g;
    u8 r;

    switch (depth) {
    case 24:
        /* 24-bit: each row 3 bytes a pixel plus its padding. */
        pad = w % 4;
        stride = w * 3 + pad;
        for (y = 0; y < img->height; y++) {
            if (h <= y) {
                for (x = 0; x < img->width; x++) {
                    dst[0] = 0;
                    dst[1] = 0;
                    dst[2] = 0;
                    dst += 3;
                }
            } else {
                for (x = 0; x < img->width; x++) {
                    if (w <= x) {
                        dst[0] = 0;
                        dst[1] = 0;
                        dst[2] = 0;
                        dst += 3;
                    } else {
                        p = src + x * 3 + stride * (h - 1 - y);
                        b = p[0];
                        g = p[1];
                        r = p[2];
                        dst[0] = r;
                        dst[1] = g;
                        dst[2] = b;
                        dst += 3;
                    }
                }
            }
        }
        break;
    case 8:
        /* 8-bit: each row padded up to 4 bytes. */
        stride = w % 4;
        if (stride != 0) {
            stride = 4 - stride;
        }
        stride += w;
        for (y = 0; y < img->height; y++) {
            if (h <= y) {
                for (x = 0; x < img->width; x++) {
                    *dst++ = 0;
                }
            } else {
                for (x = 0; x < img->width;) {
                    if (w <= x) {
                        for (; x < img->width; x++) {
                            *dst++ = 0;
                        }
                        break;
                    } else {
                        /* Code note: written in this order so the program comes out the same as the original. */
                        *dst++ = *(u8 *)((u32)(src + x) + stride * (h - 1 - y));
                        x++;
                    }
                }
            }
        }
        break;
    }
}

/* Makes the palette of a palette BMP picture: 256 colours, from the BMP's blue-green-red order and in the order the
   graphics chip wants (gClutOrder), each fully shown (0x80 in its see-through byte). Out: the palette's number in the
   top 16 bits (the number the game knows it by); 0 only when File 2 finds no memory (see the @bug below). Called by
   load_bmp_texture.
   Name: worked out from what it does (first given by a fan's label list).

   How the games differ: File 2 also gives up (0) when there is no memory, and keeps the memory afterwards; File 1
   frees it once the palette is sent to the chip.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
u32 upload_bmp_palette_to_clut(s32 mode, u8 *bmp) {
    Image img;
    u32 handle;
    TexRec *t;
    u8 *pal;
    u8 *src;
    s32 i;
    u8 *p;

    /* A free palette. */
    handle = Pal_FindFree();
    /* @bug: Pal_FindFree gives 0x101 << 16 when all 256 palette records are in use, never 0, so this test cannot catch
       a full table (as in flCreateTextureHandle). */
    if (handle == 0) {
        return handle;
    }
    t = &gPalRecs[((handle & 0xFFFF0000) >> 16) - 1];
    /* Describe it: 256 colours of 32 bits. */
    img.flags = 0;
    img.bpp = 4;
    IMAGE_RGBA8888(&img);
    IMAGE_GS_ORDER_32(&img);
    img.width = 0x100;
    img.height = 1;
    img.pitch = img.bpp * img.width;
    Pal_SetupRec(&img, handle, mode);
    t->mem = flPS2GetSystemMemoryHandle(t->size, 2);
#ifdef VERSION_F2
    if (t->mem == NULL) {
        flReleasePaletteHandle_NOWAITDMA((handle & 0xFFFF0000) >> 16);
        return 0;
    }
#endif
    pal = Mem_GetAddr(t->mem);
    /* Copy the colours in the chip's order. */
    src = bmp + 54; /* past the BMP file and picture headers */
    for (i = 0; i < 256; i++) {
        p = pal + (u16)((u16)((i & 0xE0) + gClutOrder[i & 0x1F]) * 4);
        p[2] = src[0];
        p[1] = src[1];
        p[0] = src[2];
        p[3] = 0x80;
        src += 4;
    }
    Pal_Upload(handle, mode);
#ifndef VERSION_F2
    Mem_Free(t->mem);
#endif
    return handle;
}

#pragma push
#pragma optimization_level 4
/* Makes the palette of a palette PNG picture: its colours in the order the graphics chip wants (gClutOrder). A colour
   the tRNS part marks as at all see-through becomes fully see-through (0 in its see-through byte); the rest are fully
   shown (0x80). Out: the palette's number in the top 16 bits, or 0 when File 2 finds no memory. Called by
   load_png_texture for a palette picture.
   Name: from Monster Hunter 2's decomp.

   Code note (match:): the original used other compiler settings for this function (the pragma lines).

   How the games differ: File 2 also gives up (0) when there is no memory, and keeps the memory afterwards; File 1
   frees it once the palette is sent to the chip.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 src/lobby/image_decode.c Png_CreatePalette (mh2-decomp, CC0)
u32 Png_CreatePalette(s32 mode) {
    Image img;
    u32 handle;
    TexRec *t;
    u8 *pal;
    u8 *src;
    u8 *p;
    u16 i;

    /* A free palette. */
    handle = Pal_FindFree();
    if (handle == 0) {
        return handle;
    }
    t = &gPalRecs[((handle & 0xFFFF0000) >> 16) - 1];
    /* Describe it: 256 colours of 32 bits. */
    img.flags = 0;
    img.bpp = 4;
    IMAGE_RGBA8888(&img);
    IMAGE_GS_ORDER_32(&img);
    img.width = 0x100;
    img.height = 1;
    img.pitch = img.bpp * img.width;
    Pal_SetupRec(&img, handle, mode);
    t->mem = flPS2GetSystemMemoryHandle(t->size, 2);
#ifdef VERSION_F2
    if (t->mem == NULL) {
        flReleasePaletteHandle_NOWAITDMA((handle & 0xFFFF0000) >> 16);
        return 0;
    }
#endif
    pal = Mem_GetAddr(t->mem);
    /* Copy the colours in the chip's order. */
    src = gPng.palette;
    for (i = 0; i < gPng.paletteCount; i++) {
        p = pal + (u16)((u16)((i & 0xE0) + gClutOrder[i & 0x1F]) * 4);
        p[0] = src[0];
        p[1] = src[1];
        p[2] = src[2];
        src += 3;
        if (gPng.hasTrns) {
            if (i < gPng.trnsCount && gPng.trns[i] != 0xFF) {
                p[3] = 0;
            } else {
                p[3] = 0x80;
            }
        } else {
            p[3] = 0x80;
        }
    }
    Pal_Upload(handle, mode);
#ifndef VERSION_F2
    Mem_Free(t->mem);
#endif
    return handle;
}
#pragma pop

/* Makes a texture (and, for an 8-bit picture, a palette) from a BMP picture. When the game runs it: as the lobby's web
   pages show a BMP (ImgCache_MakeTexture calls it). Out: the texture's number (the number the game knows it by; the
   palette's in the top 16 bits) and the picture's size in w and h; -1 no free texture (or it cannot be used), -2 not
   a BMP, -3 the texture could not be described.
   Name: worked out from what it does.

   Code note: Img_TexSize is kept private to this file, as in the original, so the program comes out the same.

   How the games differ: File 1 gives the texture back at once (-1) when its record is of mode 4; File 2 keeps the
   pixels and gives up when the memory or the palette fails.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 load_bmp_texture(u8 *bmp, s32 mode, u16 *w, u16 *h) {
    Image img;
    u16 width;
    u16 height;
    u32 handle;
    TexRec *t;
    s32 bits;
    u32 pal;

    handle = Tex_FindFree();
    /* @bug: Tex_FindFree gives 0x101 when all 256 texture records are in use, never 0, so this test cannot catch a
       full table (as in flCreateTextureHandle). */
    if (handle == 0) {
        return -1;
    }
    /* Read the header; the texture's size is rounded up. */
    t = &flTexture[(handle & 0xFFFF) - 1];
    if (plBMPSetContextFromImage(&img, (BmpHeader *)bmp) == 0) {
        return -2;
    }
    width = img.width;
    height = img.height;
    img.height = Img_TexSize(img.height);
    img.width = Img_TexWidth(img.width, img.height);
    if (flPS2GetTextureInfoFromContext(&img, 1, handle, mode) == 0) {
        return -3;
    }
    /* Memory for the pixels, then copy them in. */
    t->mem = flPS2GetSystemMemoryHandle(t->size, 2);
#ifdef VERSION_F2
    if (t->mem == NULL) {
        gs_free_texture_handle(handle);
        return -1;
    }
#endif
    copy_bmp_rows_bottom_up(&img, Mem_GetAddr(t->mem), bmp_pixel_data_offset(bmp),
        bits = ((BmpHeader *)bmp)->bitCount, width, height, (BmpHeader *)bmp);
    /* Make the texture; an 8-bit picture also gets its palette. */
    flPS2CreateTextureHandle(handle, mode);
#ifdef VERSION_F2
    /* File 2 keeps the pixels when it succeeds and gives up when the palette fails */
    if (bits == 8) {
        pal = upload_bmp_palette_to_clut(mode, bmp);
        if (pal == 0) {
            Mem_Free(t->mem);
            gs_free_texture_handle(handle);
            return -1;
        }
        handle |= pal;
    }
#else
    if (t->mode != 4 && bits == 8) {
        handle |= upload_bmp_palette_to_clut(mode, bmp);
    }
    Mem_Free(t->mem);
    if (t->mode == 4) {
        flReleaseTextureHandle_NOWAITDMA(handle & 0xFFFF);
        pal = (handle & 0xFFFF0000) >> 16;
        if (pal != 0) {
            flReleasePaletteHandle_NOWAITDMA(pal);
        }
        return -1;
    }
#endif
    *w = width;
    *h = height;
    return handle;
}

#ifndef VERSION_F2
/* Loads the network settings from the memory card, one step a frame. When the game runs it: as the online mode starts.
   It checks the card (in the port net_common_w.unk79 names: 0 the first, 1 the second), loads the settings file into
   the work memory (0x31F000 bytes, about 3.1 MB, into it) and unpacks it. On an error it shows the message for it for
   300 frames (10 seconds; the game runs 30 frames a second) or until the player confirms. The messages, by their
   numbers in the online text list: 0x7B "checking", 0x7C "loading", 0x7D "loaded", 0x80 no card, 0x7F no file, 0x7E a
   broken save, 0x86 the card in the other port is broken. Out: 1 loaded, -1 given up, 0 still working. Steps: 0 set
   up; 1 "checking", start the card check; 2 its answer; 3 "loading", start the load; 4 its answer, unpack; 5 "loaded"
   for up to 10 seconds; 6 done. 10 to 12 no card; 20 to 22 no file; 30 to 32 a broken save; 40 to 42 the other port's
   card is broken (0x86, then 0x7E). In each, wait holds the card job's answer and the first step counts it down before
   the message's wait. ms_net_patch_set calls it once a frame.
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
// src: MH1 NetAutoLoad (mh1-xbox netfile2l.c): the same steps for one card port
s32 NetAutoLoad(void) {
    s32 r = 0;
    u8 u;

    switch (net_common_w.sub) {
    case 0:
        /* Step 0: clear the error marks, start the card jobs. */
        net_common_w.timer = 20;
        net_common_w.unk3 = 0;
        err_status_no_card = 0;
        net_common_w.sub++;
        err_status_no_file = 0;
        net_common_w.unk79 = 0;
        err_status_ng_err = 0;
        McActInit(0);
        break;
    case 1:
        /* Step 1: "checking", start the check (the test lets it go on the next frame). */
        Ncm_mssage_disp_req(0x7B);
        if (--net_common_w.timer > 0) {
            net_common_w.sub++;
            McActSave0Set(net_common_w.unk79, gOptionsWorkMemory[0] + 0x31F000, 1);
        }
        break;
    case 2:
        /* Step 2: the check's answer: done, still working, or an error kind (no card, no file, broken). */
        Ncm_mssage_disp_req(0x7B);
        McActMain();
        net_common_w.wait = McActResult();
        switch (net_common_w.wait) {
        case -251:
        case 0:
            net_common_w.sub++;
            net_common_w.timer = 20;
        case -1:
            return 0;
        case -255:
            err_status_no_card |= 1 << net_common_w.unk79;
            break;
        case -254:
        case -253:
        case -252:
            err_status_no_file |= 1 << net_common_w.unk79;
            break;
        case -256:
            err_status_ng_err |= 1 << net_common_w.unk79;
            break;
        }
        /* Pick the error steps. */
        if (err_status_no_card == 1) {
            net_common_w.sub = 10;
            net_common_w.timer = 20;
        } else if ((err_status_no_card | err_status_no_file) == 1) {
            net_common_w.sub = 20;
            net_common_w.timer = 20;
        } else {
            net_common_w.unk79 = ((err_status_ng_err & 1) != 0) ^ 1;
            net_common_w.sub = 40;
            net_common_w.timer = 20;
        }
        break;
    case 3:
        /* Step 3: "loading", start the load. */
        Ncm_mssage_disp_req(0x7C);
        if (--net_common_w.timer > 0) {
            net_common_w.sub++;
            McActLoadSet(net_common_w.unk79, gOptionsWorkMemory[0] + 0x31F000);
        }
        break;
    case 4:
        /* Step 4: the load's answer: unpack the settings (a bad file is a broken save). */
        McActMain();
        net_common_w.wait = McActResult();
        switch (net_common_w.wait) {
        case 0:
            if (Save_UnpackBlock() == 0) {
                u = net_common_w.sub;
                net_common_w.timer = 300;
                net_common_w.sub = u + 1;
            case -1:
                return 0;
            }
            goto e256;
        case -255:
            net_common_w.sub = 10;
            net_common_w.timer = 20;
            break;
        case -254:
        case -253:
        case -252:
            net_common_w.sub = 20;
            net_common_w.timer = 20;
            break;
        case -256:
        e256:
            net_common_w.sub = 30;
            net_common_w.timer = 20;
            break;
        }
        break;
    case 5:
        /* Step 5: "loaded" for 300 frames (10 seconds), or until confirm after the first 60 (2 seconds; 0xF0 is 240
           frames left). */
        Ncm_mssage_disp_req(0x7D);
        if (--net_common_w.timer <= 0) {
            net_common_w.sub++;
        } else if (net_common_w.timer < 0xF0) {
            if (is_confirm_pressed() != 0) {
                net_common_w.sub++;
            }
        }
        break;
    case 6:
        /* Step 6: loaded. */
        r = 1;
        break;
    case 10:
        /* No card: the message, then up to 300 frames (10 seconds) or confirm, then give up. */
        Ncm_mssage_disp_req(0x80);
        if (--net_common_w.wait <= 0) {
            u = net_common_w.sub;
            net_common_w.timer = 300;
            net_common_w.sub = u + 1;
        }
        break;
    case 11:
        Ncm_mssage_disp_req(0x80);
        if (--net_common_w.timer <= 0) {
            net_common_w.sub++;
        } else if (net_common_w.timer < 0xF0) {
            if (is_confirm_pressed() != 0) {
                net_common_w.sub++;
            }
        }
        break;
    case 12:
        r = -1;
        break;
    case 20:
        /* No file: the same. */
        Ncm_mssage_disp_req(0x7F);
        if (--net_common_w.wait <= 0) {
            u = net_common_w.sub;
            net_common_w.timer = 300;
            net_common_w.sub = u + 1;
        }
        break;
    case 21:
        Ncm_mssage_disp_req(0x7F);
        if (--net_common_w.timer <= 0) {
            net_common_w.sub++;
        } else if (net_common_w.timer < 0xF0) {
            if (is_confirm_pressed() != 0) {
                net_common_w.sub++;
            }
        }
        break;
    case 22:
        r = -1;
        break;
    case 30:
        /* A broken save: the same. */
        Ncm_mssage_disp_req(0x7E);
        if (--net_common_w.wait <= 0) {
            u = net_common_w.sub;
            net_common_w.timer = 300;
            net_common_w.sub = u + 1;
        }
        break;
    case 31:
        Ncm_mssage_disp_req(0x7E);
        if (--net_common_w.timer <= 0) {
            net_common_w.sub++;
        } else if (net_common_w.timer < 0xF0) {
            if (is_confirm_pressed() != 0) {
                net_common_w.sub++;
            }
        }
        break;
    case 32:
        r = -1;
        break;
    case 40:
        /* The other port's card is broken: the same. */
        Ncm_mssage_disp_req(0x86);
        if (--net_common_w.wait <= 0) {
            u = net_common_w.sub;
            net_common_w.timer = 300;
            net_common_w.sub = u + 1;
        }
        break;
    case 41:
        Ncm_mssage_disp_req(0x7E);
        if (--net_common_w.timer <= 0) {
            net_common_w.sub++;
        } else if (net_common_w.timer < 0xF0) {
            if (is_confirm_pressed() != 0) {
                net_common_w.sub++;
            }
        }
        break;
    case 42:
        r = -1;
        break;
    }
    return r;
}
#endif
