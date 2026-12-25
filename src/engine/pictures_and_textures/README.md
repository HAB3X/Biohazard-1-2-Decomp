# Pictures and textures

**You are in:** [start](../../README.md) > [src](../..) > [engine](..) > **pictures and textures**

**This folder:** Pictures, textures and video memory.

Built into the main executable. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [bm_picture_header.c](bm_picture_header.c)

| Function | What it does |
|---|---|
| `read_bmp_header` | read_bmp_header: reads the front part of a BMP picture file (the common Windows picture type) and notes what the loader needs |

### [flps2vram.c](flps2vram.c)

| Function | What it does |
|---|---|
| `flPS2GetTextureBuffWidth` | Returns the exponent a texture of this width is set up with: the smallest power of two from 2 to 1024 that is at least the width, as its logarithm (1 when the ... |
| `Tex_Swizzle4` | Swizzles a picture of 4-bit pixels (width x height, rows of width / 2 bytes) from p_input into the GS layout at p_output, one 128 x 128 page at a time |
| `Tex_Swizzle8` | Swizzles a picture of 8-bit pixels (width x height) from p_input into the GS layout at p_output, one 128 x 64 page at a time |
| `Tex_Swizzle8Kernel` | Swizzles one 8-bit page: copies it in four groups of two rows of 32 bytes each, picking the bytes through the column tables clm_tbl8_ptr; p_page_w is the ... |

### [fltex.c](fltex.c)

| Function | What it does |
|---|---|
| `flPS2DmaAddCntTag` | Writes a DMA "cnt" tag at p: qwc quadwords of data follow it, then the next tag (with irq 1 the copy signals when it gets there) |
| `flPS2DmaAddNextTag` | Writes a DMA "next" tag at p: qwc quadwords follow, then the chain goes on at next (a scratchpad address, 0x70000000 up, is marked as one; the scratchpad is a ... |
| `flPS2DmaAddCallTag` | Writes a DMA "call" tag at p: qwc quadwords follow, then the chain at addr runs and comes back here |
| `flPS2DmaAddRetTag` | Writes a DMA "ret" tag at p: qwc quadwords follow, then the chain goes back to where it was called from |
| `flPS2VIF1CodeAddMscnt` | Writes the VIF code MSCNT (go on with VU1's program from where it stopped) after three empty codes |
| `flPS2VIF1CodeAddUnpackr` | Writes the VIF codes that copy qwc quadwords into VU1's memory at addr (STCYCL 4/4 then UNPACK V4-32, the address counted from the current half of that memory) |
| `flPS2VIF1CodeAddDirectHL` | Writes the VIF code DIRECTHL: the n quadwords that follow go straight to the GS. Returns the place after it |
| `flPS2VIF1CalcLoadImageSize` | Answers how many bytes of DMA tags an image of size bytes needs to go up to VRAM: 128 for each 0x70000 bytes (one copy) or part of them |
| `flPS2VIF1CalcEndLoadImageSize` | Answers 0x40, the size of the packet that ends an image upload |
| `Tex_AlphaToGs` | Turns a 32-bit picture's see-through values (alpha) into the GS's scale: the GS takes 0 to 128 (128 solid), so 255 becomes 128 and the others are halved (at ... |
| `Tex_FindFree` | Answers a free texture slot + 1 (0x101 when all 256 are in use) |
| `flReleaseTextureHandle` | Frees texture handle tex: waits for DMA to stop, takes it out of VRAM, frees its pixels and clears its slot |
| `flReleasePaletteHandle` | Frees palette slot pal (counted from 1) the same way as flReleaseTextureHandle |
| `Pal_FindFree` | Answers a free palette slot + 1 as a handle's high half (0x101 &lt;&lt; 16 when all 256 are in use) |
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
| `flPS2GetTextureInfoFromContext` | Fills a texture's entry from context c and works out its GS sizes; 0 when the width or height is not a power of two from 32 to 1024 |

### [gs_tex_regs_p.c](gs_tex_regs_p.c)

| Function | What it does |
|---|---|
| `Gs_ScreenX` | Gs_ScreenX: turns a place across the screen into the number the graphics chip uses, by taking off how far the picture is scrolled sideways (gSysScrollX) |
| `Gs_ScreenXf` | Gs_ScreenXf: the same as Gs_ScreenX for a number with a decimal point |
| `Gs_DepthToZ` | Gs_DepthToZ: turns a depth (how far into the screen a point is, from -1 to 1) into the number the graphics chip's depth memory uses: (1 - z) / 2 times the ... |

### [ipu.c](ipu.c)

| Function | What it does |
|---|---|
| `decode_effect_movie_picture` | Decodes the next picture of the playing movie when one is loaded |
| `decode_movie_next_picture` | Decodes the movie's next picture through the IPU (first feeding the whole stream), waits for the picture's DMA, hands it on (store_decoded_picture_in_texture) ... |
| `load_effect_movie` | Loads picture id's file (gEffectMovieFileFmt) into the work area and lays out the movie's buffers after it |
| `start_movie_ipu_input_chain` | Starts DMA channel 4 (to the IPU) in chain mode from the tag at addr |
| `release_effect_movie` | Releases the effect movie: frees its texture asset and clears its work |
| `build_movie_ipu_ref_dma_chain` | A DMA chain at tag (written uncached) that sends size bytes from addr, at most 0xFFFF0 a link |
| `start_movie_ipu_output_dma` | Starts DMA channel 3 (from the IPU) into addr for size bytes (counted in 16-byte quadwords) |
| `peek_movie_ipu_byte` | Peeks the next byte of the IPU's input (an FDEC of no bits), then takes its eight bits off (File 1 only) |
| `store_decoded_picture_in_texture` | Writes the decoded picture to the movie's texture, then flips the flag the next picture waits on |

### [packet_tim2.c](packet_tim2.c)

| Function | What it does |
|---|---|
| `Tex_CreateFromTim2` | Makes a texture (and, for 4- and 8-bit pictures, a palette) from picture 0 of the TIM2 file tim2 with all its mip levels: copies the pixels into a heap block ... |

### [packet_tim2_p.c](packet_tim2_p.c)

| Function | What it does |
|---|---|
| `Packet_Alloc` | Packet_Alloc: hands out a piece of the scratch memory in which each frame's drawing commands are written |

### [texconv.c](texconv.c)

| Function | What it does |
|---|---|
| `Tex_Size` | Bytes of a texture of psm, width x height at the top level, over levels mip levels (each half the width and height of the one before) |
| `Tex_Swizzle` | Swizzles width x height pixels at src into the GS memory layout at dst: is8Bit 0 for 4-bit pixels (Tex_Swizzle4), 1 for 8-bit (Tex_Swizzle8) |
| `Tex_Swizzle4Block` | A 128 x 128 block of 4-bit pixels (rows of 64 bytes) into GS memory, as 32 swizzled 32 x 16 pieces |
| `Tex_Swizzle4Kernel` | Swizzles one 32 x 16 piece of 4-bit pixels at src into dst: four column groups, each by its table of gTexSwizzle4Tbls giving the source nibble of every ... |
| `Tex_Swizzle8Block` | A 128 x 64 block of 8-bit pixels into GS memory, as 32 swizzled 16 x 16 pieces |

### [texture.c](texture.c)

| Function | What it does |
|---|---|
| `flCreateTextureHandle` | Makes a texture handle from img (one mip level) with mode (the record's mode: 1 and 4 keep it out of GS memory for now) |
| `Tex_Upload` | Sends the texture of handle to GS memory, unless mode is TEX_MODE_DEFERRED or TEX_MODE_ON_DEMAND (the texture goes up later) |
| `Tex_SendLevels` | Queues the copy of every mip level of rec from its pixels in main memory (mem) to its place in GS memory (Tex_LevelVram), one DMA chain per level (DMA: the ... |
| `Tex_LevelVram` | Answers where mip level level of rec starts in GS memory (in 256-byte blocks): its start plus the sizes of the levels before it |
| `Pal_SetupRec` | Fills the palette record of handle from img: its format (16, 24 or 32 bits a colour), mode, size as a picture (16 by 16 for 256 colours, 8 by 2 for 16), one ... |
| `Pal_Upload` | Sends the palette of handle to GS memory unless mode is 1 or 4 (it becomes 4 when no GS memory is free), as Tex_Upload does for textures |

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
| `plTIM2GetPaletteAddressFromImage` | Answers where the picture's palette starts in the file, or NULL when it has none |
| `validate_single_picture_tim2_header` | Answers 1 when the file starts "TIM2", is version 3 (or version 4 with format 0 or 1) and holds one picture; else 0 |
| `InputTim2AlignRegulation` | Answers n rounded up to the file's alignment: 16 bytes when its format byte is 0, else 128 |
| `get_tim2_picture_header` | Answers picture index's header, stepping over the file header and the earlier pictures |
| `locate_tim2_mip_pixels` | Answers where mipmap level mip's pixels start: after the picture header (and its mipmap header when it has more than one level), plus the padded sizes of the ... |
| `locate_tim2_palette` | Answers where the picture's palette starts (after its padded headers and its pixels), or NULL when it has none |

### [vr01.c](vr01.c)

| Function | What it does |
|---|---|
| `flPS2AddVramList` | Adds a texture's video memory record to the list after the given record |
| `flPS2RewriteVramList` | Rewrites a video memory record for a texture, taking a new one when none is given |
| `flPS2SearchVramSpace` | Searches the video memory list for a gap of len blocks at the given alignment |

### [vram.c](vram.c)

| Function | What it does |
|---|---|
| `flPS2PullVramWork` | Takes the first unused video memory record, or NULL when all 512 are in use |
| `flPS2PushVramWork` | Unlinks a video memory record from the list and frees it |
| `flPS2SearchVramList` | The VRAM allocation holding texture t, if it's in VRAM |
| `flPS2DeleteVramList` | Takes texture t out of VRAM |
| `flPS2DeleteAllVramList` | Throws away every picture held in video memory |
| `Vram_AllocBlock` | Reserves a block of video memory of the given size and returns its address, or 0 when none is left |
| `release_vram_block` | Frees the block at addr: blocks are a stack, so the allocator goes back to it |

### [vram_slots.c](vram_slots.c)

| Function | What it does |
|---|---|
| `VramSlot_Insert` | Links slot into the slot list after pos (at the head when pos is NULL) |
| `VramSlot_FindVictim` | The slot from which texRec can take GS memory by evicting the textures there that are not among the handleCount handles (pass 0: only textures drawn on demand, ... |

Made by `tools/signs.py`.
