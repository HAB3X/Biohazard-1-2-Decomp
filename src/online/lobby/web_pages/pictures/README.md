# Pictures

**You are in:** [start](../../../../README.md) > [src](../../../..) > [online](../../..) > [lobby](../..) > [web pages](..) > **pictures**

**This folder:** Unpacking a page's PNG and BMP pictures and making textures of them.

## How it works

- Fetches a page's pictures: one request each, 20 at most (PAGE_IMG_MAX); any more fail.
- Each picture that arrives is unpacked (PNG or BMP; PNG uses zlib, libraries/open_source/zlib) and given a place in the list of textures.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [asking_for_page_images.c](asking_for_page_images.c)

| Function | What it does |
|---|---|
| `CheckHTMLSource` | Takes the page's answer from the server once it has come |
| `request_page_images` | Asks the server for the page's pictures, 20 at most (PAGE_IMG_MAX; the others fail), one request each; a picture with no address counts as loaded |
| `CheckAllImages` | Looks at the page's picture requests: each picture that has come gets its place in the list of textures (pictures loaded into the graphics chip's memory, ready ... |

### [image_heap.c](image_heap.c)

| Function | What it does |
|---|---|
| `zcalloc` | zcalloc: gets memory for unpacking a picture |
| `zcfree` | zcfree: gives memory got with zcalloc back to that block |
| `Img_InitHeap` | Img_InitHeap: empties the block of memory pictures are unpacked in (64 KB) and makes it one free piece again |

### [image_heap_f1.c](image_heap_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `_png_free_all` | _png_free_all: throws away every picture the lobby's web pages have unpacked |

### [page_textures.c](page_textures.c)

| Function | What it does |
|---|---|
| `release_page_textures` | release_page_textures: throws away the pictures the lobby's web page was using, when the page is left, so their memory is free for the next page |
| `PageTex_Get` | PageTex_Get: gives one of the page's loaded pictures by its place in the list |
| `PageTex_Add` | PageTex_Add: loads a picture from the disc for the lobby's web page viewer and adds it to the page's list (128 at most; a full list ignores the request) |
| `load_browser_static_graphics` | load_browser_static_graphics: loads the web page viewer's own pictures |

### [png_and_bmp.c](png_and_bmp.c)

| Function | What it does |
|---|---|
| `pool_find_free_slot` | Finds a free cell of the image heap's list (64 cells); 0 (none) when all are used |
| `pool_free` | Gives back the image heap's block with the given address (id) by taking its cell out of the list (the browser's BsMemFree, for this heap) |
| `U32Val` | Gives v back unchanged: it does nothing in the game |
| `zcalloc` | Gives out n cleared bytes of the image heap: the memory zlib (the unpacking library) asks for |
| `_png_malloc` | Gives n cleared bytes of the image heap |
| `Png_ReadInto` | Copies the next n bytes of the PNG file into dst (fewer at its end) |
| `_png_read_chunk` | Steps over the next n bytes of the PNG file (fewer at its end) and leaves the reader's place marker (s->ptr) on them, without copying (not a PNG chunk, ... |
| `Png_FilterRow` | Undoes the filter of one row of a PNG picture |
| `_png_read_start_row` | Gets ready to read a PNG picture's rows: notes the rows and width, and takes memory for one row (with 32 bytes of room before it) and a cleared copy of the ... |
| `_png_read_finish_row` | Moves on to the next row; after the last one, resets zlib (the unpacking library) so it is ready for the next picture |
| `Png_DecodeIdat` | Reads the next row of the PNG picture into dst (as the standard PNG library's row reader does) |
| `Img_TexWidth` | Gives the texture width for a picture w wide: as Img_TexSize, except that a palette picture (8 bits, one byte, a pixel) whose height is not 32 or 64 gets at ... |
| `plPNGSetContextFromImage` | Reads a PNG picture's header and describes it in img |
| `Img_TexSize` | Gives a texture size for n pixels: n itself for 32, 64, 128, 256 or 512, else the next of them up (512 at most) |
| `Png_ReadImage` | Reads the PNG picture's rows into dst, a texture of img's size |
| `load_png_texture` | Makes a texture of a PNG picture |
| `plBMPSetContextFromImage` | Reads a BMP picture's header and describes it in img: colour at 3 bytes a pixel (24 bits), or a palette picture at 1 byte a pixel (8 bits) |
| `bmp_pixel_data_offset` | Gives where the pixels of the BMP at p start (the file keeps how far in, in bytes, at byte 10); 0 (none) when it is not a BMP. Called by load_bmp_texture |
| `copy_bmp_rows_bottom_up` | Copies a BMP's pixels into the texture dst |
| `upload_bmp_palette_to_clut` | Makes the palette of a palette BMP picture: 256 colours, from the BMP's blue-green-red order and in the order the graphics chip wants (gClutOrder), each fully ... |
| `Png_CreatePalette` | Makes the palette of a palette PNG picture: its colours in the order the graphics chip wants (gClutOrder) |
| `load_bmp_texture` | Makes a texture (and, for an 8-bit picture, a palette) from a BMP picture |
| `NetAutoLoad` | Loads the network settings from the memory card, one step a frame |

Made by `tools/signs.py`.
