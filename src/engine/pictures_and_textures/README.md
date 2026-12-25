# Pictures and textures

**You are in:** [start](../../README.md) > [src](../..) > [engine](..) > **pictures and textures**

**This folder:** Pictures, textures and video memory.

## How it works

- Loads pictures (TIM2, Sony's picture format, and BMP) into graphics memory as textures, the pictures laid over 3D models and screens.
- Before upload a picture is swizzled: its pixels are put into the order the graphics chip reads fastest.
- A texture's width is set up as a power of two, from 2 up to 1024.
- The picture's see-through values are scaled to the chip's range (0 to 128, 128 solid) and sent with DMA tags, headings that tell the copier how much to send next.
- The texture packs (.tex files) are in docs/FORMATS.md, Texture packs.

Built into the main executable. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [bm_picture_header.c](bm_picture_header.c)

| Function | What it does |
|---|---|
| `read_bmp_header` | read_bmp_header: reads the front part of a BMP picture file (the common Windows picture type) and notes what the loader needs |

### [flps2vram.c](flps2vram.c)

| Function | What it does |
|---|---|
| `flPS2GetTextureBuffWidth` | Answers the width a texture of this many pixels is set up with, as a power of two: the smallest of 2, 4, 8 up to 1024 that is at least the width, given as its ... |
| `Tex_Swizzle4` | Swizzles a picture of 4-bit pixels (width x height; each row width / 2 bytes) from p_input into the graphics chip's order at p_output, one page of 128 x 128 ... |
| `Tex_Swizzle8` | Swizzles a picture of 8-bit pixels (width x height) from p_input into the graphics chip's order at p_output, one page of 128 x 64 pixels at a time |
| `Tex_Swizzle8Kernel` | Swizzles one part of an 8-bit page: four groups of two rows of 32 bytes, picking each byte from the input by the column tables (clm_tbl8_ptr, one for each ... |

### [fltex.c](fltex.c)

| Function | What it does |
|---|---|
| `flPS2DmaAddCntTag` | Writes a DMA "cnt" tag at p: qwc quadwords of data follow it, then the next tag (with irq 1 the copy signals when it gets there; a quadword is 16 bytes) |
| `flPS2DmaAddNextTag` | Writes a DMA "next" tag at p: qwc quadwords follow, then the chain goes on at next (a scratchpad address, 0x70000000 up, is marked as one; the scratchpad is a ... |
| `flPS2DmaAddCallTag` | Writes a DMA "call" tag at p: qwc quadwords (16 bytes each) follow, then the chain at addr runs and comes back here |
| `flPS2DmaAddRetTag` | Writes a DMA "ret" tag at p: qwc quadwords (16 bytes each) follow, then the chain goes back to where it was called from |
| `flPS2VIF1CodeAddMscnt` | Writes the VIF code MSCNT (go on with VU1's program from where it stopped) after three empty codes |
| `flPS2VIF1CodeAddUnpackr` | Writes the VIF codes that copy qwc quadwords (16 bytes each) into VU1's memory at addr, as they are: one code sets a plain one-after-another copy (STCYCL 4/4), ... |
| `flPS2VIF1CodeAddDirectHL` | Writes the VIF code DIRECTHL: the n quadwords (16 bytes each) that follow go straight to the GS. Returns the place after it |
| `flPS2VIF1CalcLoadImageSize` | Answers how many bytes of DMA tags an image of size bytes needs to go up to VRAM: 128 for each 458,752 bytes (0x70000, 448 KB, the most one copy takes) or part ... |
| `flPS2VIF1CalcEndLoadImageSize` | Answers 64 (0x40), the size in bytes of the packet that ends an image upload |
| `Tex_AlphaToGs` | Turns a 32-bit picture's see-through values (alpha) into the GS's scale: the GS takes 0 to 128 (128 solid), so 255 becomes 128 and the others are halved (at ... |
| `Tex_FindFree` | Answers a free texture slot + 1 (257, 0x101, when all 256 are in use) |
| `flReleaseTextureHandle` | Frees texture handle tex: waits for DMA to stop, takes it out of VRAM, frees its pixels and clears its slot |
| `flReleasePaletteHandle` | Frees palette slot pal (counted from 1) the same way as flReleaseTextureHandle |
| `Pal_FindFree` | Answers a free palette slot + 1, moved up into the top half of a handle number (a handle keeps the texture in its low half and the palette in its high half: ... |
| `flPS2GetTextureVramBlock` | Answers how many VRAM blocks a texture needs: whole pages (the GS's 8 KB units, whose size in dots depends on the pixel format) for each mipmap level, 32 ... |
| `flPS2GetPaletteVramBlock` | Answers how many VRAM blocks a palette needs: 2 for a palette one line high, 4 for a taller one in a 32-, 24- or 16-bit format |
| `flPS2GetVramFreeArea` | Gives each of the n handles' texture and palette a place in VRAM if it has none |
| `flRetrieveTextureInfo` | Describes a texture's pixels into fmt: its size, bytes per dot, and for each colour (red, green, blue, alpha) how many bits it has and where they sit |
| `flPS2ReloadTexture` | Makes sure the textures and palettes of the n handles are in VRAM, uploading those that are not; when VRAM is full it pushes another texture out ... |
| `flReloadTexture` | Makes sure the textures and palettes of the n handles are in VRAM (it only calls flPS2ReloadTexture) |
| `flFCVSetBaseAddress` | Sets gMotionData, the data of the motion in use (the name is Capcom's; FCV is its animation curve code) |
| `flReleasePaletteHandle_NOWAITDMA` | Frees palette handle pal like flReleasePaletteHandle, but without waiting for DMA to stop first |
| `flCreateTextureFromBMP_mem` | Makes a texture from a BMP picture file in memory: 24-bit only (any other depth returns 0) |
| `flPS2ConvertTextureFromContext` | Fills a texture's pixel memory from the source pixels of each of its mipmap levels, in the texture's GS format: 4- and 8-bit pictures are copied (or swizzled: ... |
| `flPS2ConvertContext` | Converts each dot of a picture from one pixel format to another |

### [fltex01.c](fltex01.c)

| Function | What it does |
|---|---|
| `flPS2GetTextureInfoFromContext` | Fills in texture handle's entry in the texture table from the picture's description c, when the game makes a texture from a picture file (a BMP or TIM2 file, ... |

### [gs_tex_regs_p.c](gs_tex_regs_p.c)

| Function | What it does |
|---|---|
| `Gs_ScreenX` | Gs_ScreenX: turns a place across the screen into the number the graphics chip uses, by taking off how far the picture is scrolled sideways (gSysScrollX) |
| `Gs_ScreenXf` | Gs_ScreenXf: the same as Gs_ScreenX for a number with a decimal point (still in pixels) |
| `Gs_DepthToZ` | Gs_DepthToZ: turns a depth (how far into the screen a point is, from -1 to 1) into the number the graphics chip's depth memory uses: (1 - z) / 2 times the ... |

### [ipu.c](ipu.c)

| Function | What it does |
|---|---|
| `decode_effect_movie_picture` | Decodes the next picture of the effect movie, when one is set up and has its texture |
| `decode_movie_next_picture` | Decodes the movie's next picture into its texture |
| `load_effect_movie` | Sets up effect movie number id: reads its file (the name from gEffectMovieFileFmt) into the work memory, reads its header (size, picture width and height in ... |
| `start_movie_ipu_input_chain` | Starts DMA channel 4 (to the IPU) following the copy list at addr (chain mode: it reads each link's tag and copies what it names) |
| `release_effect_movie` | Ends the effect movie: frees its texture (the asset numbered 0xFF0, the key it was loaded under) and clears its work |
| `build_movie_ipu_ref_dma_chain` | Writes the copy list (a DMA chain) at tag that sends size bytes from addr: one link per 1,048,560 bytes (0xFFFF0, just under 1 MB) at most, each naming its ... |
| `start_movie_ipu_output_dma` | Starts DMA channel 3 (from the IPU) into addr for size 16-by-16 blocks (each 1,024 bytes, counted in 16-byte units) |
| `peek_movie_ipu_byte` | Answers the next byte of the movie stream: it asks the IPU to read 0 bits (command 4, FDEC, "read bits from the stream", 0x40000000), which shows the next byte ... |
| `store_decoded_picture_in_texture` | Copies the decoded picture into the movie's texture (write_movie_frame_to_texture) and switches m->flag between 0 and 1 each picture (no code we have reads it, ... |

### [packet_tim2.c](packet_tim2.c)

| Function | What it does |
|---|---|
| `Tex_CreateFromTim2` | Makes a texture from picture 0 of TIM2 file `file`, with all its mip levels, and for a 4- or 8-bit picture its palette too |

### [packet_tim2_p.c](packet_tim2_p.c)

| Function | What it does |
|---|---|
| `Packet_Alloc` | Packet_Alloc: hands out a piece of the scratch memory in which each frame's drawing commands are written |

### [texconv.c](texconv.c)

| Function | What it does |
|---|---|
| `Tex_Size` | Answers how many bytes a picture takes: pixel kind psm (32, 24, 16, 8 or 4 bits a pixel), width by height pixels at its biggest, kept at levels sizes in all ... |
| `Tex_Swizzle` | Swizzles width by height pixels at src into the GS's order at dst: is8Bit 0 for 4-bit pixels, 1 for 8-bit |
| `Tex_Swizzle4Block` | Swizzles one 128 by 128 block of 4-bit pixels (rows of 64 bytes) into the GS's order, as 32 pieces of 32 by 16 in the order gSwizzle4BlockOrder gives |
| `Tex_Swizzle4Kernel` | Swizzles one 32 by 16 piece of 4-bit pixels from src into dst: in four column groups, each with its table (gTexSwizzle4Tbls) giving, for every pixel of dst, ... |
| `Tex_Swizzle8Block` | Swizzles one 128 by 64 block of 8-bit pixels into the GS's order, as 32 pieces of 16 by 16 in the order gSwizzle8BlockOrder gives |

### [texture.c](texture.c)

| Function | What it does |
|---|---|
| `flCreateTextureHandle` | Makes a texture handle from img (one mip level) with mode, which says when its pixels go to GS memory: modes 1 and 4 (TEX_MODE_DEFERRED and TEX_MODE_ON_DEMAND) ... |
| `Tex_Upload` | Sends the texture of handle to GS memory, unless mode is 1 or 4 (TEX_MODE_DEFERRED or TEX_MODE_ON_DEMAND: the texture goes up when it is first drawn) |
| `Tex_SendLevels` | Queues the copy of every mip level of rec from its pixels in main memory (mem) to its place in GS memory (Tex_LevelVram), one list of copy jobs per level for ... |
| `Tex_LevelVram` | Answers where mip level level of rec starts in GS memory (in 256-byte blocks): its start plus the sizes of the levels before it |
| `Pal_SetupRec` | Fills the palette (colour list) record of handle from img: its format (16, 24 or 32 bits a colour), mode, size as a picture (16 by 16 for 256 colours, 8 by 2 ... |
| `Pal_Upload` | Sends the palette (colour list) of handle to GS memory unless mode is 1 or 4 (TEX_MODE_DEFERRED or TEX_MODE_ON_DEMAND: it goes up when first drawn; it becomes ... |

### [texture_f1.c](texture_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `flReleaseTextureHandle_NOWAITDMA` | flReleaseTextureHandle_NOWAITDMA: throws a loaded picture away to free its memory, without first waiting for the graphics hardware to finish its drawing ... |

### [texture_f2.c](texture_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `flReleaseTextureHandle_NOWAITDMA` | flReleaseTextureHandle_NOWAITDMA: throws a loaded picture away to free its memory, without first waiting for the graphics hardware to finish its drawing ... |

### [tim2.c](tim2.c)

| Function | What it does |
|---|---|
| `plTIM2GetMipmapTextureNum` | Answers how many mipmap levels the file's picture has after the first (0 for a file that is not a one-picture TIM2) |
| `plTIM2SetContextFromImage` | Describes each mipmap level's pixels in fmt[0] to fmt[levels - 1]: width and height (halved each level), bytes a pixel, bytes a row, and where red, green, blue ... |
| `plTIM2SetPaletteContextFromImage` | Describes the picture's palette in fmt: 16, 24 or 32-bit colours (clut types 1 to 3), 16 colours for a 4-bit picture or 256 for an 8-bit one, as one row |
| `plTIM2GetPixelAddressFromImage` | Answers where mipmap level mip's pixels start in the file |
| `plTIM2GetPaletteAddressFromImage` | Answers where the picture's palette starts in the file, or 0 (none) when it has no palette |
| `validate_single_picture_tim2_header` | Answers 1 when the file starts "TIM2", is version 3 (or version 4 whose format byte, the alignment choice, is 0 or 1) and holds one picture; else 0 |
| `InputTim2AlignRegulation` | Answers n rounded up to the file's alignment: 16 bytes when the whole format value is 0, else 128 (the version check reads only its low byte) |
| `get_tim2_picture_header` | Answers picture index's header: it steps over the file header (16 bytes, padded) and, for each earlier picture, its 48-byte header (padded) and its total size |
| `locate_tim2_mip_pixels` | Answers where mipmap level mip's pixels start: after the picture header (and its mipmap header when it has more than one level), plus the padded sizes of the ... |
| `locate_tim2_palette` | Answers where the picture's palette starts (after its padded headers and its pixels), or 0 (none) when it has none |

### [vr01.c](vr01.c)

| Function | What it does |
|---|---|
| `flPS2AddVramList` | Puts texture t into VRAM's list just after record after (or first, at the start of the texture room, when after is 0), at the first address after it that is a ... |
| `flPS2RewriteVramList` | Puts texture t in record at's place in VRAM. The texture record at held before is thrown out, and so are the records after it, one by one, until t fits before ... |
| `flPS2SearchVramSpace` | Looks along VRAM's list for a gap of len 256-byte units, lined up on align |

### [vram.c](vram.c)

| Function | What it does |
|---|---|
| `flPS2PullVramWork` | Takes the first unused texture record (one whose address is 0) and counts it in gVramNodeCount; 0 when all 512 are in use |
| `flPS2PushVramWork` | Takes texture record e off the list, joining its neighbours up, marks its texture as no longer in VRAM (flag 4: kept in main memory until it is next drawn), ... |
| `flPS2SearchVramList` | Answers the record holding texture t in VRAM, or 0 (none) when t is not there |
| `flPS2DeleteVramList` | Takes texture t out of VRAM, when it is there |
| `flPS2DeleteAllVramList` | Throws every texture out of VRAM, record by record, until the list is empty |
| `Vram_AllocBlock` | Takes the next fixed block of VRAM of size bytes and answers its address, or 0 when all 6 are taken |
| `release_vram_block` | Frees the fixed block at addr |

### [vram_slots.c](vram_slots.c)

| Function | What it does |
|---|---|
| `VramSlot_Insert` | Links slot into the slot list just after pos, or at the front when pos is 0 |
| `VramSlot_FindVictim` | Finds where texture texRec can go by throwing out the textures already there |

Made by `tools/signs.py`.
