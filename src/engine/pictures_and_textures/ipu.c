/* BOTH GAMES | engine > pictures and textures > ipu.c */
/* Effect movies: short looping movies (data\rom\eff_mov\eff_NNN.mov) that the game shows as a moving picture on a
   texture (a picture laid on a surface of the scene), one movie picture each frame. The IPU, the PS2's picture decoder
   chip (it unpacks MPEG pictures), decodes them; DMA (the console's copier, which moves data without the main chip)
   feeds the movie in on channel 4 and takes each picture out on channel 3. Both are driven by writing their registers
   (HW_REG32: 0x10002000 the IPU's command, 0x10002010 its control, 0x1000B000 and 0x1000B400 the two DMA channels).
   load_effect_movie sets one up, decode_effect_movie_picture is the frame step, release_effect_movie lets it go. The
   movie's work, gMovieWork, is shared with the other movie player in engine/movies/movie.c.
   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "options.h"
#include "ps2mem.h"
#include "collection_f2.h"
#include "gamedecl.h"
#include "engine_movies_decls.h"
#include "engine_pictures_and_textures_decls.h"


/* This file's view of the movie work (src/engine/movies/movie.c's Movie is the other): 0x98 bytes, of which the
   effect movies use the first word (non-zero while one is set up) and the texture asset key at 0x84. */
typedef struct {
    s32 active;
    u8 unk4[0x80];
    s32 textureAsset;       /* 0x84: key of the texture the decoded pictures go to */
    u8 unk88[0x10];
} MovieWork;

extern MovieWork gMovieWork;
extern MovieWork *gMovie;
void decode_movie_next_picture(u8 *dec);

typedef struct {
    s32 unk0;
    u32 stream;     /* 0x04 */
    s32 size;       /* 0x08 */
    u32 pictureWidth;       /* 0x0C: the picture's width in pixels */
    u32 pictureHeight;      /* 0x10: its height in pixels */
    u32 frames;     /* 0x14 */
    u32 frame;      /* 0x18 */
    s32 width;      /* 0x1C */
    s32 height;     /* 0x20 */
    s32 flag;       /* 0x24: toggled each time a picture is handed on */
    u32 chain;      /* 0x28 */
    u32 out;        /* 0x2C */
    u32 unk30;
    u32 unk34;
    u32 unk38;
    u32 unk3C;
    u32 env[1];     /* 0x40 */
} IpuMovie;

extern IpuMovie *gEffectMovieDecoder;
s32 sceIpuSync(s32 mode, u16 timeout);
void sceIpuStopDMA(void *env);
void sceIpuRestartDMA(void *env);
void build_movie_ipu_ref_dma_chain(u32 tag, u32 addr, s32 size);
void start_movie_ipu_input_chain(u32 addr);
void start_movie_ipu_output_dma(u32 addr, s32 size);
u32 peek_movie_ipu_byte(void);
void store_decoded_picture_in_texture(IpuMovie *m);
void write_movie_frame_to_texture(); /* SUBMAIN.BIN: write_movie_frame_to_texture */
extern s32 D_0023BCB8;


/* Decodes the next picture of the effect movie, when one is set up and has its texture. Movie_DecodeFrame runs it every
   frame (30 a second) while an effect movie plays.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void decode_effect_movie_picture(void) {
    gMovie = &gMovieWork;
    if (gMovie != NULL && gMovie->active != 0 && gMovie->textureAsset != 0) {
        decode_movie_next_picture((u8 *)gMovie);
    }
}

/* Decodes the movie's next picture into its texture. On the first picture it feeds the whole movie to the IPU; each
   picture it reads the picture's first byte for its decoding options, decodes it (the IPU's "decode one picture"
   command, IDEC), waits for the copy out to finish, hands it to the texture and counts the picture, back to 0 after
   the last (the movie loops). decode_effect_movie_picture calls it every frame an effect movie shows.
   The IPU is driven by writing two of its registers: its command (0x10002000; the top hex digit picks the command:
   0 clear its input, 1 decode one picture, 4 read bits from the stream) and its control (0x10002010; 0x40000000
   resets it).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void decode_movie_next_picture(u8 *dec) {
    u32 r;

    if (gEffectMovieDecoder != NULL) {
        /* The first picture: build the copy list of the whole movie, reset the IPU and clear its input, start feeding
           it, then hold the feed. */
        if (gEffectMovieDecoder->frame == 0) {
            build_movie_ipu_ref_dma_chain(gEffectMovieDecoder->chain, gEffectMovieDecoder->stream + 0x10,
                    gEffectMovieDecoder->size);
            HW_REG32(0x10002010) = 0x40000000;
            sceIpuSync(0, 0);
            HW_REG32(0x10002000) = 0;
            sceIpuSync(0, 0);
            start_movie_ipu_input_chain(gEffectMovieDecoder->chain);
            HW_REG32(0x10002010) = 0;
            sceIpuStopDMA(&gEffectMovieDecoder->env);
        }
        /* Each picture: let the feed go on, and send the decoded picture out to out (width x height blocks of 16 by 16
           dots). */
        sceIpuRestartDMA(&gEffectMovieDecoder->env);
        start_movie_ipu_output_dma(gEffectMovieDecoder->out, gEffectMovieDecoder->width * gEffectMovieDecoder->height);
        /* The picture's first byte holds on/off switches: all but switch 4 go into the IPU's control, switch 4 goes
           into the decode command (0x10010000: command 1, decode one picture, with its fixed option 0x10000). */
        r = peek_movie_ipu_byte();
        HW_REG32(0x10002010) = (r & ~4) << 16;
        HW_REG32(0x10002000) = (((r >> 2) & 1) << 24) | 0x10010000;
        sceIpuSync(0, 0);
        /* Wait while channel 3 is still copying the picture out. */
        while ((HW_REG32(0x1000B000) >> 8) & 1) {
        }
        /* Skip 32 bits of the stream (the next picture's start), hold the feed, and store the picture. */
        HW_REG32(0x10002000) = 0x40000020;
        sceIpuSync(0, 0);
        sceIpuStopDMA(&gEffectMovieDecoder->env);
        store_decoded_picture_in_texture(gEffectMovieDecoder);
        /* The next picture; after the last, back to the first. */
        if (++gEffectMovieDecoder->frame >= gEffectMovieDecoder->frames) {
            gEffectMovieDecoder->frame = 0;
        }
    }
}

/* Sets up effect movie number id: reads its file (the name from gEffectMovieFileFmt) into the work memory, reads its
   header (size, picture width and height in dots, number of pictures), and lays out its buffers after the file, each on
   a 64-byte boundary: the copy list, the decoded picture and three more of 4 bytes a dot. The pictures go to the
   movie texture (its handle D_0023BCB8, made by Movie_CreateTexture). EffectMovie_StartRequested runs it when the
   game asks for an effect movie.
   Name: worked out from what it does.

   Code note: one variable walks the buffers (the file's end, then each buffer on a 64-byte boundary in turn), as in
   the original.

   Games: Both games.
   Versions: Japanese. */
void load_effect_movie(s32 id) {
    char path[256];
    u8 *file;
    u32 next;
    s32 size;
    u32 work;
    u32 n;

    gMovie = &gMovieWork;
    /* The texture the pictures go to, and the decoder's notes at the start of the work memory. */
    gMovie->textureAsset = D_0023BCB8;
    gEffectMovieDecoder = (IpuMovie *)(work = gOptions.workMemory);
    memset(gEffectMovieDecoder, 0, 0x64);
    file = (u8 *)((work + 0xA3) & ~0x3F);
    /* Read the file. */
    sprintf(path, gEffectMovieFileFmt, id);
    size = flFileLength(path);
    gfx_decode_image_dispatch(path, file, 1, size);
    /* The header: the stream's size, the picture's size (in 16-dot blocks too) and how many pictures. */
    gEffectMovieDecoder->stream = (u32)file;
    gEffectMovieDecoder->size = *(u32 *)(file + 4) - 8;
    gEffectMovieDecoder->pictureWidth = *(s16 *)(file + 8);
    gEffectMovieDecoder->pictureHeight = *(s16 *)(file + 0xA);
    gEffectMovieDecoder->frames = *(u32 *)(file + 0xC);
    gEffectMovieDecoder->frame = 0;
    gEffectMovieDecoder->width = gEffectMovieDecoder->pictureWidth >> 4;
    gEffectMovieDecoder->height = gEffectMovieDecoder->pictureHeight >> 4;
    /* The buffers after the file. */
    next = (u32)file + size;
    next = (next + 0x3F) & ~0x3F;
    gEffectMovieDecoder->chain = next;
    next = (next + 0x7F) & ~0x3F;
    gEffectMovieDecoder->out = next;
    n = gEffectMovieDecoder->pictureWidth * gEffectMovieDecoder->pictureHeight * 4;
    gEffectMovieDecoder->unk0 = 0;
    next = (next + n + 0x3F) & ~0x3F;
    gEffectMovieDecoder->unk30 = next;
    next = (next + n + 0x3F) & ~0x3F;
    gEffectMovieDecoder->unk34 = next;
    next = (next + n + 0x3F) & ~0x3F;
    gEffectMovieDecoder->unk3C = next;
    gMovieWork.active = 1;
}

/* Starts DMA channel 4 (to the IPU) following the copy list at addr (chain mode: it reads each link's tag and copies
   what it names).
   Runs for each picture of an effect movie (decode_movie_next_picture).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void start_movie_ipu_input_chain(u32 addr) {
    /* The list's address, no count (a chain has none), then start: 0x105 is start (0x100), chain mode (4) and to the
       IPU (1). */
    HW_REG32(0x1000B430) = addr;
    HW_REG32(0x1000B420) = 0;
    HW_REG32(0x1000B400) = 0x105;
}

/* Ends the effect movie: frees its texture (the asset numbered 0xFF0, the key it was loaded under) and clears its
   work. When the other movie player is in use (gOptions.unk15, the switch that runs SUBMAIN's update_movie each
   frame, is on), that one is stopped instead (Movie_Destroy). The game runs it when an effect movie is no longer
   wanted or the room is left.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void release_effect_movie(void) {
    gMovie = &gMovieWork;
    if (gOptions.unk15 != 0) {
        Movie_Destroy();
        return;
    }
    if (gMovie->active != 0) {
        if (gMovie->textureAsset != 0) {
            release_assets_by_key_range(0xFF0, 1);
            gMovie->textureAsset = 0;
        }
        gMovie->active = 0;
        memset(&gMovieWork, 0, sizeof(gMovieWork));
    }
}

/* Writes the copy list (a DMA chain) at tag that sends size bytes from addr: one link per 1,048,560 bytes (0xFFFF0,
   just under 1 MB) at most, each naming its length in 16-byte units; the last link ends the list. It is written
   through the uncached address (tag | 0x20000000: the same memory, but written straight to it rather than through
   the processor's fast copy, the cache) so the copier sees it at once. Runs on an effect movie's first picture.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void build_movie_ipu_ref_dma_chain(u32 tag, u32 addr, s32 size) {
    u64 *p = (u64 *)(tag | 0x20000000);
    s32 n;
    u32 id;

    while (size > 0) {
        n = size < 0xFFFF0 ? size : 0xFFFF0;
        size -= n;
        id = size != 0 ? 3 : 0;
        *p = (u64)(u32)(((n + 15) / 16 * 16) / 16) | (((u64)addr << 32) | ((u64)id << 28));
        addr += n;
        p += 2;
    }
}

/* Starts DMA channel 3 (from the IPU) into addr for size 16-by-16 blocks (each 1,024 bytes, counted in 16-byte units).
   Runs for each picture of an effect movie.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void start_movie_ipu_output_dma(u32 addr, s32 size) {
    /* Channel 3's registers: the address (0x1000B010), the count in 16-byte units (0x1000B020), then 0x100 into its
       control (0x1000B000) starts it. */
    HW_REG32(0x1000B010) = addr;
    HW_REG32(0x1000B020) = (u32)(size << 10) >> 4;
    HW_REG32(0x1000B000) = 0x100;
}

#ifndef VERSION_F2
/* Answers the next byte of the movie stream: it asks the IPU to read 0 bits (command 4, FDEC, "read bits from the
   stream", 0x40000000), which shows the next byte without moving on, then reads 8 bits (0x40000008) to move past
   it. decode_movie_next_picture uses it for each picture's first byte. The same code is in Devil May Cry 3's decomp
   (dmc3-decomp, CC0): src/game/unsorted/unit_00418390.c, func_00418AE0.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
u32 peek_movie_ipu_byte(void) {
    int byte;

    HW_REG32(0x10002000) = 0x40000000;
    sceIpuSync(0, 0);
    byte = (HW_REG32(0x10002000) >> 24) & 0xFF;
    sceIpuSync(0, 0);
    HW_REG32(0x10002000) = 0x40000008;
    sceIpuSync(0, 0);
    return byte;
}
#endif

/* Copies the decoded picture into the movie's texture (write_movie_frame_to_texture) and switches m->flag between 0
   and 1 each picture (no code we have reads it, so what it is for is not known yet).
   Runs for each picture of an effect movie; the player sees the next picture of the film.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void store_decoded_picture_in_texture(IpuMovie *m) {
    s32 w = m->pictureWidth;
    s32 ht = m->pictureHeight;

    write_movie_frame_to_texture(gMovie->textureAsset, m->out, w, ht);
    m->flag ^= 1;
}
