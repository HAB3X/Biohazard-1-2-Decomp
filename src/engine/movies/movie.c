/* BOTH GAMES | engine > movies > movie.c */
/* The movie player: the opening, title, menu background, select screen, ending, game over and message movies. It uses
   CRI's Sofdec library (the movie decoder) and reads the movies (.sfd files) from the AFS archives (the disc's big
   files of game data). Each decoded frame is a picture made of 16 by 16 pixel squares (macroblocks) one after another;
   it is copied into the graphics chip's memory (the GS, see docs/GLOSSARY.md) and drawn as one big rectangle (a
   sprite). A "packet" is a list of commands sent to the GS in one go; DMA is the chip that sends it while the main
   processor goes on. The player keeps one movie at a time (gMovie); gOptionsMovieKind says its size: 1 or 2 full
   screen, 3 small (256 by 224), 0 the in-game ones.
   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "options.h"
#include "sce.h"
#include "ps2mem.h"
#include "libgraph.h"
#include "libdma.h"
#include "cri.h"
#include "game.h"
#include "game_setup.h"
#include "gamedecl.h"
#include "room_change_decls.h"
#include "engine_pictures_and_textures_decls.h"
#include "engine_sound_decls.h"
#include "engine_starting_up_decls.h"
#include "engine_text_decls.h"

/* Used by the US and PAL code below only. */
void load_big_font(void);

/* SUBMAIN.BIN: the game's movie player on CRI Sofdec. Movies come from the AFS archives; each
   decoded frame (RGBA, 16x16 macroblocks one after another) is uploaded to GS memory and drawn
   as a sprite. */

/* The player */
typedef struct {
    MwPly *ply;             /* 0x00 */
    MwsfdCrePrm cprm;       /* 0x04 */
    MwsfdFrmObj frm;        /* 0x34: the last frame shown */
    u8 stat;                /* 0x80 */
    u8 unk81[0xB];
    s16 width;              /* 0x8C */
    s16 height;             /* 0x8E */
    u8 unk90;
    s8 unk91;               /* 0x91 */
    u8 unk92[4];
    u16 errFrames;          /* 0x96: frames in state 1 */
} Movie;

/* Its memory: Sofdec's work area, then the GS packets */
typedef struct {
    u32 work;               /* 0x00: Sofdec's work area (64-byte aligned) */
    u32 workSize;           /* 0x04 */
    s16 width;              /* 0x08 */
    s16 height;             /* 0x0A */
    u32 *upload;            /* 0x0C: upload packet (and the end of the work area) */
    u128 *sprite[2];        /* 0x10: two sprite packets, used in turn */
    u32 vram;               /* 0x18: GS block address of the picture */
    s32 which;              /* 0x1C */
    u32 *blocks;            /* 0x20: the upload packet's per-macroblock part */
    s32 packetSize;         /* 0x24 */
} MovieMem;

extern Movie gMovieWork;
extern Movie *gMovie;
extern s32 D_0023BC74;
extern s32 gMovieWidth;      /* picture width */
extern s32 gMovieHeight;      /* picture height */
extern s32 D_0023BD20;      /* frame number (for the debug display) */
extern u32 D_0023BD24;      /* the frame being shown */
extern MovieMem *gMovieMem;
extern s32 D_0023A148;
extern s8 gMovieFileName[];
extern u8 D_0048BF9B[];
extern s8 D_0048BF9C[];
extern struct { u8 used, id; } D_0035C810[0x14];

/* Options */
extern u8 D_003065A5[];     /* run update_movie every frame */
extern u8 gOptionsMovieKind[];     /* movie kind: 0 none, 1/2 full screen, 3 small */
extern u8 gOptionsLanguage[];     /* English titles */
extern u8 D_003065CF[];     /* the movie is preparing */
extern u8 gOptionsVramKind[];     /* GS memory for movies: 0 none, 1 small, 2 a movie's */
extern u16 gOptionsVramBlock[];    /* its GS address */
extern s32 gOptionsVramSize[];    /* its size */
extern u32 gOptionsWorkMemory[];
extern u32 D_0030662C[];

/* SysWork */
extern s32 D_00281DBC[];    /* width */
extern s32 D_00281DC0[];    /* display height */
extern void *D_0028217C[];  /* the GIF DMA channel */

u32 Vram_AllocBlock(u32 size);
#define MOVIE_SPEED_UP(on)
#if defined(VERSION_F1_PAL) || defined(VERSION_F2_PAL)
extern u8 gOptionsPictureRate[];    /* 1: the player chose the 60 Hz picture */
s32 mwPlySetSpeed(MwPly *ply, s32 speed);   /* in thousandths */
#endif
#ifdef VERSION_F2_PAL
void func_00197A90(void);
#endif
#ifdef VERSION_F1_PAL
extern u8 gOptionsLanguage[];
extern char *D_00206A50[];          /* per language, the letters its movie file names end with */
#endif

void Movie_ClearSlots(void);
void Movie_SetFullScreenVram(void);
void alloc_movie_gs_memory(s32 w, s32 h);
void release_movie_gs_memory(void);
u32 *build_movie_upload_packet(u32 *p, u32 src, s32 dbp, s32 psm, s32 w, s32 h);
void point_movie_upload_at_frame(u32 *p, u32 src, s32 w, s32 h);
u32 *build_movie_sprite_packet(u32 *p, s32 x, s32 y, s32 z, s32 w, s32 h);
void rebuild_movie_packets(void);
void upload_and_draw_movie_frame(u32 frame, s32 w, s32 h, s32 justDraw);
void draw_movie_frame(u32 frame, s32 w, s32 h);
void redraw_movie_frame(u32 frame, s32 w, s32 h);
void setup_movie_player_memory(s16 w, s16 h);
void create_movie_player(s16 w, s16 h);
void Movie_StopPlayback(void);
void Movie_Destroy(void);

/* Empties a table of 20 two-byte slots (D_0035C810): each one marked unused and numbered by its place. No C code
   reads the slots yet, so what they are for is not known. Runs when the in-game picture memory is taken
   (Movie_SetFullScreenVram) and from the drop-shadow drawing (Shadow_DrawQueued) once a movie has been set up.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Movie_ClearSlots(void) {
    s32 i;

    for (i = 0; i < 20; i++) {
        D_0035C810[i].used = 0;
        D_0035C810[i].id = i;
    }
}

/* Frees the screen-sized block of graphics memory that movie frames and shadow drawing share, if it is held. Runs when
   a scene's or room's data is let go (release_scene_subsystems, release_scene_caches_variant, File 2's
   release_room_resources).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Movie_FreeGsMemory(void) {
    if (gOptionsVramKind[0] != 0) {
        release_vram_block(gOptionsVramBlock[0]);
        gOptionsVramKind[0] = 0;
        gOptionsVramBlock[0] = 0;
        gOptionsVramSize[0] = 0;
    }
}

#ifdef VERSION_F2
extern s32 D_0024B004;      /* File 2: cleared whenever the picture's memory is asked for */
#endif
#ifdef VERSION_F2_PAL
extern s32 pal_movie_D_00281DBC[];
#define D_00281DBC pal_movie_D_00281DBC
#endif

/* Takes a screen-sized block of graphics memory for the in-game pictures (drop shadows and the like), if none is
   held, and empties the 20 slots (Movie_ClearSlots). Its size is the screen's width in pixels (D_00281DBC) times
   896 bytes (0x380): 448 lines at 2 bytes a pixel. Runs when a room finishes loading, when the map or the menu
   icons open, after a movie gives its memory back, and when File 2 starts drawing play or a message screen.
   Name: worked out from what it does.

   How the games differ: File 2 also sets the shadow drawing back to its first packet area (D_0024B004 = 0, which of
   two areas the shadows are built in this frame), and empties the slots even when the memory is already held.

   Games: Both games.
   Versions: Japanese. */
void Movie_SetFullScreenVram(void) {
#ifdef VERSION_F2   /* File 2 also clears D_0024B004 and runs Movie_ClearSlots when the memory is already there */
    if (gOptionsVramKind[0] != 0) {
        D_0024B004 = 0;
        Movie_ClearSlots();
    } else {
        gOptionsVramSize[0] = D_00281DBC[0] * 0x380;
        gOptionsVramBlock[0] = Vram_AllocBlock(gOptionsVramSize[0]);
        D_0024B004 = 0;
        gOptionsVramKind[0] = 1;
        Movie_ClearSlots();
    }
#else
    if (gOptionsVramKind[0] == 0) {
        gOptionsVramSize[0] = D_00281DBC[0] * 0x380;
        gOptionsVramBlock[0] = Vram_AllocBlock(gOptionsVramSize[0]);
        gOptionsVramKind[0] = 1;
        Movie_ClearSlots();
    }
#endif
}
#ifdef VERSION_F2_PAL
#undef D_00281DBC
#endif


/* Drops every texture kept in graphics memory. Runs when the title screen moves on to the character or scenario
   step, when File 1's character select makes its choice, and when a message scene starts.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Vram_DeleteAllTextures(void) {
#if defined(VERSION_F1_PAL) || defined(VERSION_F2_PAL)
    flPS2DmaWait();
    Frame_RunSystemFrames(1);
#endif
    flPS2DeleteAllVramList();
}

/* Takes graphics memory for a w by h movie picture (4 bytes a pixel), giving back the block held before. The screen
   waits three frames (a tenth of a second) first. Does nothing when debug switch 0xE (movies off) is on. Runs when a
   movie player is made (create_movie_player, Movie_CreateFixedPlayer).
   Name: worked out from what it does.

   How the games differ: File 2 rounds the height up to whole 32-line pages of graphics memory.

   Games: Both games.
   Versions: Japanese. */
void alloc_movie_gs_memory(s32 w, s32 h) {
#ifdef VERSION_F2
    s32 rows;

#endif
    if (disabled_feature_query_zero(0xE) == 0) {
#if !defined(VERSION_F1_PAL) && !defined(VERSION_F2_PAL)
        Frame_RunSystemFrames(3);
#endif
#ifdef VERSION_F1_US_V2_00
        flPS2DmaWait();
#endif
        if (gOptionsVramKind[0] != 0) {
            release_vram_block(gOptionsVramBlock[0]);
            gOptionsVramKind[0] = 0;
            gOptionsVramBlock[0] = 0;
            gOptionsVramSize[0] = 0;
        }
#ifdef VERSION_F2
        /* File 2 rounds the height up to whole 32-line GS pages. */
        rows = h;
        if (h % 32 != 0) {
            rows = (h / 32 + 1) * 32;
        }
        gOptionsVramSize[0] = w * rows * 4;
#else
        gOptionsVramSize[0] = w * h * 4;
#endif
        gOptionsVramBlock[0] = Vram_AllocBlock(gOptionsVramSize[0]);
        gOptionsVramKind[0] = 2;
        gMovieWidth = w;
        gMovieHeight = h;
    }
}

/* Gives back the movie's graphics memory when it is held. During a game it then takes the screen-sized block again for
   the in-game pictures. Runs when the movie player is removed (Movie_Destroy).
   Name: worked out from what it does.

   How the games differ: File 2 first waits for the DMA to finish and for three frames.

   Games: Both games.
   Versions: Japanese. */
void release_movie_gs_memory(void) {
    if (gOptionsVramKind[0] != 0) {
#ifdef VERSION_F2
        flPS2DmaWait();
        Frame_RunSystemFrames(3);
#endif
        release_vram_block(gOptionsVramBlock[0]);
        gOptionsVramKind[0] = 0;
        gOptionsVramBlock[0] = 0;
        gOptionsVramSize[0] = 0;
        if (gOptions.inGame != 0) {
            Movie_SetFullScreenVram();
        }
    }
}
#ifdef VERSION_F2_PAL
/* Builds the packet that copies a w by h picture into graphics memory, as the copy below does for the other releases.
   Games: File 2 only.
   Versions: The PAL release only. */
u32 *build_movie_upload_packet(u32 *p, u32 src, s32 dbp, s32 psm, s32 w, s32 h) {
    s32 x;
    s32 bh;
    s32 bw;
    s32 y;
    s32 fbw = gMovieWidth / 64;  /* match: read before the header's stores; declaration order sets the registers */

    *p++ = 0x10000004;
    *p++ = 0;
    *p++ = 0;
    *p++ = 0;
    *((u64 *)p)++ = 0x8003 | ((u64)0x10000000 << 32);
    *((u64 *)p)++ = 0xE;
    *((u64 *)p)++ = 0;
    *((u64 *)p)++ = 0x3F;
    *((u64 *)p)++ = ((u64)psm << 56) | (((u64)dbp << 32) | ((u64)fbw << 48));
    *((u64 *)p)++ = 0x50;
    *((u64 *)p)++ = 0x10 | ((u64)0x10 << 32);
    *((u64 *)p)++ = 0x52;
    x = 0;
    gMovieMem->blocks = p;
    bh = h / 16;
    bw = w / 16;
    for (; x < bw; x++) {
        for (y = 0; y < bh; y++) {
            *p++ = 0x10000004;
            *p++ = 0;
            *p++ = 0;
            *p++ = 0;
            *((u64 *)p)++ = 2 | ((u64)0x10000000 << 32);
            *((u64 *)p)++ = 0xE;
            *((u64 *)p)++ = ((u64)(x * 16) << 32) | ((u64)(y * 16) << 48);
            *((u64 *)p)++ = 0x51;
            *((u64 *)p)++ = 0;
            *((u64 *)p)++ = 0x53;
            *((u64 *)p)++ = 0x8040 | ((u64)0x08000000 << 32);
            *((u64 *)p)++ = 0;
            *p++ = 0x30000040;
            *p++ = src;
            *p++ = 0;
            *p++ = 0x51000040;
        }
    }
    *p++ = 0x70000000;
    *p++ = 0;
    *p++ = 0;
    *p++ = 0;
    return p;
}
#else

/* Builds the packet that copies a w by h picture into graphics memory at dbp (the place in graphics memory, in the
   chip's 256-byte units; psm is its colour format, the chip's number for how a pixel is stored). It is one copy per
   16 by 16 square, column by column; where each square comes from is filled in per frame. Returns the end of the
   packet. Runs when the movie's packets are built again for a new picture size (rebuild_movie_packets).
   The numbers written are the graphics chip's own: DMA tags (how much the DMA chip sends next), GIF tags (how the GS
   reads what follows) and GS register numbers, each said in words at its step.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 2's PAL release. */
u32 *build_movie_upload_packet(u32 *p, u32 src, s32 dbp, s32 psm, s32 w, s32 h) {
    s32 x;
    s32 bh;
    s32 bw;
    s32 y;
    s32 fbw = gMovieWidth / 64;  /* the picture's width in 64-pixel units. Code note: read here, before the stores, as
                                    the original does */

    /* The packet's header: where the picture goes in graphics memory and how wide it is. DMA tag: send the next 4
       rows of 16 bytes. */
    p[0] = 0x10000004;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    /* GIF tag: three register settings follow, each a value then its register number (0xE), and this is the last
       tag (0x8000). */
    ((u64 *)p)[2] = 0x8003 | ((u64)0x10000000 << 32);
    ((u64 *)p)[3] = 0xE;
    /* Register 0x3F (TEXFLUSH): finish with the old textures first. */
    ((u64 *)p)[4] = 0;
    ((u64 *)p)[5] = 0x3F;
    /* Register 0x50 (BITBLTBUF): where the copy goes (dbp), its width in 64-pixel units and its colour format. */
    ((u64 *)p)[6] = ((u64)psm << 56) | (((u64)dbp << 32) | ((u64)fbw << 48));
    ((u64 *)p)[7] = 0x50;
    /* Register 0x52 (TRXREG): each copy is 16 by 16 pixels. */
    ((u64 *)p)[8] = 0x10 | ((u64)0x10 << 32);
    ((u64 *)p)[9] = 0x52;
    x = 0;
    p += 20;
    gMovieMem->blocks = p;
    bh = h / 16;
    bw = w / 16;
    /* One copy for each square, column by column. */
    for (; x < bw; x++) {
        for (y = 0; y < bh; y++) {
            /* DMA tag: the next 4 rows of 16 bytes; GIF tag: two register settings follow. */
            p[0] = 0x10000004;
            p[1] = 0;
            p[2] = 0;
            p[3] = 0;
            ((u64 *)p)[2] = 2 | ((u64)0x10000000 << 32);
            ((u64 *)p)[3] = 0xE;
            /* Register 0x51 (TRXPOS): where this square goes in the picture, in pixels. */
            ((u64 *)p)[4] = ((u64)(x * 16) << 32) | ((u64)(y * 16) << 48);
            ((u64 *)p)[5] = 0x51;
            /* Register 0x53 (TRXDIR) = 0: start the copy from main memory into graphics memory. */
            ((u64 *)p)[6] = 0;
            ((u64 *)p)[7] = 0x53;
            /* GIF tag: 64 rows of 16 bytes of picture follow (one 16 by 16 square at 4 bytes a pixel, 1 KB), and
               this is the last tag. */
            ((u64 *)p)[8] = 0x8040 | ((u64)0x08000000 << 32);
            ((u64 *)p)[9] = 0;
            /* DMA tag: send those 64 rows from src (filled in per frame by point_movie_upload_at_frame); then the
               VIF code that passes them straight to the GS. */
            p[20] = 0x30000040;
            p[21] = src;
            p[22] = 0;
            p[23] = 0x51000040;
            p += 24;
        }
    }
    /* The end of the packet (DMA tag: stop here). */
    p[0] = 0x70000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    return p + 4;
}
#endif

/* Points the upload packet's square copies at a new frame (src), square by square. A 480-line movie skips two squares'
   worth (2 KB) after each column, so only its middle 448 lines are sent. Runs every frame a new movie picture is
   sent (upload_and_draw_movie_frame).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void point_movie_upload_at_frame(u32 *p, u32 src, s32 w, s32 h) {
    s32 x = 0;
    s32 y;
    s32 bh = h / 16;
    s32 bw = w / 16;

    /* macroblocks column by column */
    for (; x < bw; x++) {
        for (y = 0; y < bh; y++) {
            p[21] = src;
#ifdef VERSION_F2_PAL
            p = (u32 *)((u64 *)p + 11);
            src += 0x400;
            p = (u32 *)((u64 *)p + 1);
#else
            p += 24;
            src += 0x400;
#endif
        }
        if (gMovieHeight == 0x1E0) {
            src += 0x800;
        }
    }
}

/* Packs a screen point for the GS: x and y (in sixteenths of a pixel) and the depth z. build_movie_sprite_packet uses
   it for the movie rectangle's two corners.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline u64 GsXyz(s32 x, s32 y, s32 z) {
    return ((s64)z << 32) | ((s64)x | ((s64)y << 16));
}
#ifdef VERSION_F2_PAL     /* centred on the screen's own height, which differs between 50 and 60 Hz */
#define SPRITE_Y(y) (oy + (y))
#else
#define SPRITE_Y(y) ((y) + 0x7200)
#endif

/* Builds the packet that draws the movie picture as one rectangle at (x, y), w by h pixels on screen. Returns the end
   of the packet. Runs when the movie's packets are built again for a new picture size (rebuild_movie_packets). The
   numbers written are the graphics chip's own (GS register numbers and their settings), each said in words at its
   step.
   Name: worked out from what it does.

   Code note: u is used again for the right edge after the top edge's texture row is worked out, and the words are
   written in this order, so the program comes out the same as the original.

   Games: Both games.
   Versions: Japanese. */
u32 *build_movie_sprite_packet(u32 *p, s32 x, s32 y, s32 z, s32 w, s32 h) {
    s32 x0;
    s32 y0;
    s32 x1;
    s32 tw;
    s32 r;
    s32 y1;
    s32 u;
    s32 v;
    s32 th;
    s32 ox;
#ifdef VERSION_F2_PAL
    s32 oy;
    s32 th2;
#endif
    s32 tv;

    /* The texture's size as powers of two (the GS needs them); a height between 256 and 512 counts as 512. */
    v = gMovieWidth;
    for (tw = 0; v >= 2; tw++) {
        r = v % 2;
        v /= 2;
    }
    if (r != 0) {
        tw++;
    }
    v = gMovieHeight;
    th = 0;
    if (v > 0x100 && v < 0x200) {
        v = 0x200;
    }
    for (; v >= 2; th++) {
        r = v % 2;
        v /= 2;
    }
    if (r != 0) {
        th++;
    }
#ifdef VERSION_F2_PAL
    *p++ = 0xF000000A;
    *p++ = 0;
    *p++ = 0;
    *p++ = 0x5100000A;
    *((u64 *)p)++ = 5 | ((u64)0x10000000 << 32);
    *((u64 *)p)++ = 0xE;
    *((u64 *)p)++ = 0x44;
    *((u64 *)p)++ = 0x42;           /* ALPHA_1 */
    *((u64 *)p)++ = 5;
    *((u64 *)p)++ = 8;              /* TEST_1 */
    *((u64 *)p)++ = 0;
    *((u64 *)p)++ = 0x3F;           /* TEXFLUSH */
    *((u64 *)p)++ = gMovieMem->vram | ((u64)(gMovieWidth / 64) << 14) | ((u64)tw << 26) | ((u64)th << 30)
        | ((u64)1 << 35);
    *((u64 *)p)++ = 6;             /* TEX0_1 */
    *((u64 *)p)++ = 0x20;
    *((u64 *)p)++ = 0x14;          /* TEX1_1 */
    *((u64 *)p)++ = 0x8001 | ((u64)0x64000000 << 32);
    *((u64 *)p)++ = 0x535310;
#else
    /* DMA and VIF tags: send the next 10 rows of 16 bytes straight to the GS. GIF tag: five register settings. */
    p[0] = 0xF000000A;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x5100000A;
    ((u64 *)p)[2] = 5 | ((u64)0x10000000 << 32);
    ((u64 *)p)[3] = 0xE;
    ((u64 *)p)[4] = 0x44;
    ((u64 *)p)[5] = 0x42;           /* ALPHA_1: how the picture is mixed with what is behind it (setting 0x44) */
    ((u64 *)p)[6] = 5;
    ((u64 *)p)[7] = 8;              /* TEST_1: the drawing tests (setting 5) */
    ((u64 *)p)[8] = 0;
    ((u64 *)p)[9] = 0x3F;           /* TEXFLUSH: finish with the old textures first */
    ((u64 *)p)[10] = gMovieMem->vram | ((u64)(gMovieWidth / 64) << 14) | ((u64)tw << 26) | ((u64)th << 30) |
                     ((u64)1 << 35);
    ((u64 *)p)[11] = 6;             /* TEX0_1: the texture: where the movie picture is, its width, its size as
                                       powers of two (tw, th) and how it is drawn */
    ((u64 *)p)[12] = 0;
    ((u64 *)p)[13] = 0x14;          /* TEX1_1: 0, the texture's plain filtering */
    /* GIF tag: one drawing of six values, the last tag; the six are (0x535310 read from the right) the shape, its
       colour, then texture place and corner twice. */
    ((u64 *)p)[14] = 0x8001 | ((u64)0x64000000 << 32);
    ((u64 *)p)[15] = 0x535310;
#endif
    /* The rectangle's corners in sixteenths of a pixel, moved to the middle of the GS's drawing area. */
    x0 = x * 16;
    x1 = (x + w) * 16;
    y0 = y * 16;
    y1 = (y + h) * 16;
    ox = (0x1000 - D_00281DBC[0]) / 2 * 16;
#ifdef VERSION_F2_PAL
    oy = (0x1000 - D_00281DC0[0]) / 2 * 16;
    if (gMovieHeight == 0xF0) {
        u = 0;
        th2 = gMovieHeight;
    } else {
        th2 = h;
        u = 0;
    }
#else
    /* The small movie shows its whole height. */
    if (gOptionsMovieKind[0] == 3) {
        u = 0;
        h = gMovieHeight;
    } else {
        u = 0;
    }
#endif
    tv = u * 16;
    u = gMovieWidth * 16;
#ifdef VERSION_F2_PAL
    *((u64 *)p)++ = 0x116;
    *((u64 *)p)++ = (0x80808080) | ((u64)0x3F800000 << 32);
    *((u64 *)p)++ = (u64)tv << 16;
    *((u64 *)p)++ = GsXyz(ox + x0, SPRITE_Y(y0), z);
    *((u64 *)p)++ = u | ((u64)(th2 * 16) << 16);
    *((u64 *)p)++ = GsXyz(ox + x1, SPRITE_Y(y1), z);
    return p;
#else
    ((u64 *)p)[16] = 0x116;         /* the shape: a textured rectangle (sprite) */
    ((u64 *)p)[17] = (0x80808080) | ((u64)0x3F800000 << 32); /* colour 128 of 255 in each part: the picture as is */
    ((u64 *)p)[18] = (u64)tv << 16;
    ((u64 *)p)[19] = GsXyz(ox + x0, SPRITE_Y(y0), z);
    ((u64 *)p)[20] = u | ((u64)(h * 16) << 16);
    ((u64 *)p)[21] = GsXyz(ox + x1, SPRITE_Y(y1), z);
    return p + 44;
#endif
}

/* Builds the upload packet and the two drawing packets again for the current picture size. The small movie is drawn
   twice its size from the top left; the others fill the screen's width, centred top to bottom (448 lines at most).
   The upload is first built pointing at a block of 1 KB of zeros (a black square); each new frame points it at the
   frame's own squares. Runs when a movie picture is drawn and the graphics memory has moved or the size is new.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void rebuild_movie_packets(void) {
    u8 zero[1024];
    s32 h;

    gMovieMem->vram = gOptionsVramBlock[0];
    memset(zero, 0, sizeof(zero));
    gMovieMem->sprite[0] = (u128 *)((u32)gMovieMem->upload + gMovieMem->packetSize);
    gMovieMem->sprite[1] = (u128 *)((u32)gMovieMem->upload + gMovieMem->packetSize + 0xC0);
    h = gMovieHeight;
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL) || defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    /* match: written as a self-assigning ternary the branch keeps its delay slot empty. */
    h = h > 0x1C0 ? 0x1C0 : h;
#else
    if (h > 0x1C0) {
        h = 0x1C0;
    }
#endif
    build_movie_upload_packet(gMovieMem->upload, (u32)zero, gMovieMem->vram, 0, gMovieWidth, h);
#ifdef VERSION_F2_PAL
    if (gMovieHeight == 0xF0) {
        h = 0x140;
    }
#else
    if (gOptionsMovieKind[0] == 3) {
        build_movie_sprite_packet((u32 *)gMovieMem->sprite[0], 0, 0, 1, gMovieWidth * 2, gMovieHeight * 2);
        build_movie_sprite_packet((u32 *)gMovieMem->sprite[1], 0, 0, 1, gMovieWidth * 2, gMovieHeight * 2);
        return;
    }
#endif
    build_movie_sprite_packet((u32 *)gMovieMem->sprite[0], 0, (D_00281DC0[0] - h) / 2, 1, D_00281DBC[0], h);
    build_movie_sprite_packet((u32 *)gMovieMem->sprite[1], 0, (D_00281DC0[0] - h) / 2, 1, D_00281DBC[0], h);
}

/* Copies frame into graphics memory (unless frame is 0 or justDraw is 1) and queues the picture to be drawn. The two
   drawing packets are used in turn, one per frame. Does nothing unless movie memory is held. Runs every frame a movie
   shows (through draw_movie_frame and redraw_movie_frame).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void upload_and_draw_movie_frame(u32 frame, s32 w, s32 h, s32 justDraw) {
    u32 *sprite;

    if (gOptionsVramKind[0] == 2) {
        /* The memory moved: build the packets again. */
        if (gMovieMem->vram != gOptionsVramBlock[0]) {
            rebuild_movie_packets();
        }
        if (justDraw != 1) {
#ifdef VERSION_F1_US_V2_00
            flPS2DmaWait();
#endif
            /* A new frame: point the upload at it and send it to the GS. */
            if (frame != 0) {
                /* A 480-line movie starts one square (16 lines, 1 KB) in, so its middle 448 lines show. */
                if (gMovieHeight == 0x1E0) {
                    frame += 0x400;
                }
                D_0023BD24 = frame;
                point_movie_upload_at_frame(gMovieMem->blocks, frame, w, h);
                ((sceDmaChan *)D_0028217C[0])->chcr.TTE = 0;
                FlushCache(0);
                flPS2DmaWait();
                sceDmaSend((sceDmaChan *)D_0028217C[0], gMovieMem->upload);
                sceGsSyncPath(0, 0);
            }
            /* Draw the last frame sent, with this frame's drawing packet. */
            if (D_0023BD24 != 0) {
                sprite = (u32 *)(gMovieMem->which != 0 ? gMovieMem->sprite[0] : gMovieMem->sprite[1]);
#ifdef VERSION_F2
                flPS2DmaWait();
#endif
                flPS2psAddQueue(sprite);
                gMovieMem->which ^= 1;
            }
        }
    }
}

/* Copies movie frame into graphics memory and draws it at w by h. A new size builds the packets again first. Runs
   every frame a movie plays and has a new picture (update_movie); you see the movie move on.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void draw_movie_frame(u32 frame, s32 w, s32 h) {
    if (gOptionsVramKind[0] == 2) {
        if (w != gMovieWidth || h != gMovieHeight) {
            gMovieWidth = w;
            gMovieHeight = h;
            rebuild_movie_packets();
        }
        upload_and_draw_movie_frame(frame, w, h, 0);
    }
}

/* Draws the last movie picture again at w by h, with no new frame. A new size builds the packets again first. Runs
   when a movie player is made (create_movie_player, Movie_CreateFixedPlayer), before the first frame is decoded.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void redraw_movie_frame(u32 frame, s32 w, s32 h) {
    if (gOptionsVramKind[0] == 2) {
        if (w != gMovieWidth || h != gMovieHeight) {
            gMovieWidth = w;
            gMovieHeight = h;
            rebuild_movie_packets();
        }
        upload_and_draw_movie_frame(frame, w, h, 1);
    }
}

/* Clears the movie player's memory (1.8 to 5 MB, by the movie's kind) and lays out its parts: the decoder's work area,
   then the packets. Runs when a movie player is made (create_movie_player, Movie_CreateFixedPlayer).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void setup_movie_player_memory(s16 w, s16 h) {
    u32 size;
    s32 packets;

    /* The memory's size and place by movie kind: 0 and 3 in the work memory, 1 and 2 in their own big block. */
    switch (gOptionsMovieKind[0]) {
    case 0:
#ifdef VERSION_F1_PAL
        size = 0x3C0000;
#else
        size = 0x2C0000;
#endif
        packets = 0x10000;
        gMovieMem = (MovieMem *)gOptionsWorkMemory[0];
        break;
    case 3:
#ifdef VERSION_F1_PAL
        size = 0x2C0000;
#else
        size = 0x1C0000;
#endif
        packets = 0x10000;
        gMovieMem = (MovieMem *)(gOptionsWorkMemory[0] + 0x100000);
        break;
    case 1:
    case 2:
        size = 0x4E4000;
        gMovieMem = (MovieMem *)D_0030662C[0];
        packets = 0x16000;
        break;
    }
    memset(gMovieMem, 0, size);
    /* The work area starts on a 64-byte line after this record (0x6B rounds it up); the packets go after the work
       area, with a little room to spare (0x1EB rounds that up). */
    gMovieMem->work = ((u32)gMovieMem + 0x6B) & ~0x3F;
    gMovieMem->packetSize = packets;
    gMovieMem->workSize = size - ((packets + 0x1EB) & ~0x3F);
    gMovieMem->upload = (u32 *)(gMovieMem->work + gMovieMem->workSize);
    gMovieMem->width = w;
    gMovieMem->height = h;
}

/* Makes the movie player for movies up to w by h pixels: the memory, the decoder's settings and the graphics memory.
   When anything fails no player is made (gMovie->ply stays empty). During a game no in-game movie is made while an
   event scene runs (the switch D_0048BF88), unless the switch D_0048BF9B (not identified yet) is on. Runs each time a
   movie starts: the opening, title, menu, select, ending, game over and message movies all call it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void create_movie_player(s16 w, s16 h) {
    MwsfdCrePrm *c;

    D_0023BD20 = 0;
    /* No in-game movie during an event scene (unless D_0048BF9B is set). */
    if (gOptionsMovieKind[0] == 0 && gOptions.inGame != 0 && D_0048BF88[0] != 0 && D_0048BF9B[0] == 0) {
        return;
    }
    setup_movie_player_memory(w, h);
    gMovie = &gMovieWork;
    gMovie->width = w;
    gMovie->height = h;
    c = &gMovie->cprm;
    memset(c, 0, sizeof(MwsfdCrePrm));
    /* Sofdec's settings: ftype 3 is the kind of file (a Sofdec movie); unk20 (0x11) and unk14 (2) are not
       identified yet. */
    c->unk20 = 0x11;
    c->ftype = 3;
    /* The decoder's settings: how fast the movie may read (bits a second) and how many frames it keeps, by movie
       kind. */
    switch (gOptionsMovieKind[0]) {
    case 0:
    case 3:
#if defined(VERSION_F1_PAL)
        c->maxBps = 3000000;
        c->nfrmPool = 2;
#elif defined(VERSION_F2_PAL)
        if (gOptionsPictureRate[0] == 1) {
            c->maxBps = 1500000;
            c->nfrmPool = 2;
        } else {
            c->maxBps = 1500000;
            c->nfrmPool = 1;
        }
#else
        c->maxBps = 1500000;
        c->nfrmPool = 1;
#endif
        break;
    default:
        if (gOptions.inGame == 0) {
            c->nfrmPool = 2;
            c->maxBps = 4800000;
        } else if (gOptionsMovieKind[0] == 2) {
            c->nfrmPool = 2;
            c->maxBps = 4000000;
        } else {
            c->nfrmPool = 2;
            c->maxBps = 3000000;
        }
        break;
    }
    c->maxWidth = (u16)gMovieMem->width;
    c->maxHeight = (u16)gMovieMem->height;
    c->unk14 = 2;
    c->workSize = mwPlyCalcWorkCprmSfd(c);
    if (c->workSize >= gMovieMem->workSize) {
        gMovieMem = NULL;
#ifdef VERSION_F2_PAL
        func_00197A90();
#endif
        return;
    }
    D_0023BC74 = gMovieMem->work;
    c->work = D_0023BC74;
    alloc_movie_gs_memory((u16)gMovieMem->width, (u16)gMovieMem->height);
    if (gOptionsVramKind[0] != 2) {
        gMovieMem = NULL;
        return;
    }
    D_0048BF9C[0] = 0;
    D_0023BD24 = 0;
    D_003065A5[0] = 1;
    gMovieMem->vram = 0;
    redraw_movie_frame(0, (u16)gMovieMem->width, (u16)gMovieMem->height);
    gMovie->ply = mwPlyCreateSofdec(c);
    if (gMovie->ply == NULL) {
        gMovieMem = NULL;
        D_003065A5[0] = 0;
        return;
    }
#if defined(VERSION_F1_PAL) || defined(VERSION_F2_PAL)
    if (gOptionsPictureRate[0] == 1) {
        mwPlySetSpeed(gMovie->ply, 1198);
    }
#endif
    gMovie->unk91 = 0;
    gMovie->errFrames = 0;
    gMovieFileName[0] = 0;
}

extern char D_0035BA70[];
extern char D_0035BA80[];           /* (English titles) */

/* Plays the opening movie once: PS2opening.sfd (D_0035BA70), or the English PS2opening_Evl.sfd (D_0035BA80). Does
   nothing when debug switch 0xE (movies off) is on. Runs when the title's demo shows the opening and when a new game
   starts with its opening.
   Name: worked out from what it does.

   How the games differ: File 2's caller says which one to play (english); File 1 reads it from gOptionsLanguage. The
   player is 320 lines high in File 2 and 368 in File 1.

   Games: File 2 only.
   Versions: Japanese. */
#ifdef VERSION_F2
void Movie_PlayOpening(s32 english) {
#else
/* File 1's opening: as File 2's above, with the language read from gOptionsLanguage.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Movie_PlayOpening(void) {
#endif
    s32 fid;

    if (disabled_feature_query_zero(0xE) != 0) {
        return;
    }
    MOVIE_SPEED_UP(1)
    gMovie = &gMovieWork;
    if (gMovie->ply == NULL) {
#ifdef VERSION_F2
        create_movie_player(0x200, 0x140);
#else
        create_movie_player(0x200, 0x170);
#endif
        if (gMovie->ply == NULL) {
            return;
        }
    }
#ifdef VERSION_F2
    if (english == 0) {
#else
    if (gOptionsLanguage[0] == 0) {
#endif
        fid = lookup_sound_archive_name(D_0035BA70);
    } else {
        fid = lookup_sound_archive_name(D_0035BA80);
    }
    if (fid == -1) {
        Movie_Destroy();
        return;
    }
    mwPlyEntryAfs(gMovie->ply, 3, fid);
    mwPlySetLpFlg(gMovie->ply, 0);
    mwPlyStartSeamless(gMovie->ply);
    mwPlyReleaseSeamless(gMovie->ply);
}

extern char D_0035BA50[];   /* "PS2continue.sfd" */
extern char D_0035BA60[];   /* "%02d_%d_%d" */


/* The message movies by scenario: names (each byte inverted) and their AFS file ids. */
typedef struct {
    char *name;
    u8 fid;
} MsgMovie;

typedef struct {
    s32 scenario;       /* -1 ends the table */
    MsgMovie *movies;   /* ends with a NULL name */
} ScenarioMsgMovies;

extern ScenarioMsgMovies D_00358B60[];

/* Finds the message movie with this name for the current scenario and returns its file number in the movie archive; -1
   when there is none, 0 in scenario 6 (End of the Road, a File 2 scenario; File 1's code answers 0 there without
   looking). The names are stored with every bit flipped (each byte's bits all turned over) so they cannot be read on
   the disc. Runs when a message scene's movies start (Movie_PlayMessageMovies) and when the title's demo cut starts.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Movie_FindMessageMovieId(const char *name) {
    char buf[256];
    ScenarioMsgMovies *r;
    MsgMovie *m;
    s32 len;
    s32 i;
    char *d;
    char *s;

    /* Scenario 6 has none: answer 0. */
    if (gOptions.scenario == 6) {
        return 0;
    }
    m = NULL;
    /* Find the scenario's list of movies. */
    for (r = D_00358B60; r->scenario >= 0; r++) {
        if (r->scenario == gOptions.scenario) {
            m = r->movies;
            break;
        }
    }
    if (m == NULL) {
        return -1;
    }
    /* Flip each name back and compare it. */
    for (; (s = m->name) != NULL; m++) {
        len = strlen(s);
        d = buf;
        for (i = 0; i < len; i++) {
            if (*s == 0) {
                break;
            }
            *d++ = *s++ ^ 0xFF;
        }
        *d = 0;
        if (strcmp(buf, name) == 0) {
            return m->fid;
        }
    }
    return -1;
}

/* Adds the continue movie (PS2continue.sfd) to the player's list of movies to play. Always returns 1. Runs when a
   message scene's movies or the title's demo cut are queued.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Movie_QueueContinue(void) {
#ifdef VERSION_F1_PAL
    sprintf((char *)gMovieFileName, D_0035BA50, D_00206A50[gOptionsLanguage[0]]);
#else
    strcpy((char *)gMovieFileName, D_0035BA50);
#endif
    mwPlyEntryAfs(gMovie->ply, 3, lookup_sound_archive_name((char *)gMovieFileName));
    return 1;
}

/* Plays the movies that go with the messages being shown, one after another. Each message's movie is named
   "<message>_<text>_<speaker>"; message 99 (0x63) is the continue movie. When none is found the player is removed.
   Runs when a message scene plays (Msg_Play) and in the scenario's opening (GamePhase_ScenarioIntro); you see the
   story movie.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Movie_PlayMessageMovies(void) {
    s32 skip;
    s32 i;
    s32 n;
    s32 fid;
    u8 a;
    u8 t;
    u8 c;

    if (disabled_feature_query_zero(0xE) != 0) {
        return;
    }
    /* In a game with a full-screen movie kind, only make the player this time. */
    skip = 0;
    if (gOptions.inGame != 0 && gOptionsMovieKind[0] == 2) {
        skip = 1;
        gOptionsMovieKind[0] = 1;
    }
    gMovie = &gMovieWork;
    if (gMovie->ply == NULL) {
        create_movie_player(0x200, 0x140);
        if (gMovie->ply == NULL) {
            return;
        }
    }
    if (skip) {
        return;
    }
    gMovie->unk91 = 1;
    n = 0;
    if (gOptions.inGame != 0) {
        /* Queue each message's movie. */
        for (i = 0; i < gGame.msgCount; i++) {
            t = gGame.msgs[i][1];
            c = gGame.msgs[i][2];
            a = gGame.msgs[i][0];
            if (a == 0x63) {
                if (Movie_QueueContinue() == 0) {
                    continue;
                }
            } else {
                sprintf((char *)gMovieFileName, D_0035BA60, a, t, c);
                if ((fid = Movie_FindMessageMovieId((char *)gMovieFileName)) == -1) {
                    continue;
                }
                D_0023A148 = fid;
                mwPlyEntryAfs(gMovie->ply, 2, fid);
            }
            n++;
        }
        if (n == 0) {
            Movie_Destroy();
            return;
        }
    }
    /* Play them once, without looping, and clear the screen's background. */
    mwPlySetLpFlg(gMovie->ply, 0);
    mwPlyStartSeamless(gMovie->ply);
    mwPlyReleaseSeamless(gMovie->ply);
    gMovie->unk91 = 0;
    set_background_colour(0);
}

/* Stops the movie. The player stays (Movie_Destroy removes it). Runs when a message scene's movie is cut short
   (Msg_Play) and when update_movie sees the movie end.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Movie_StopPlayback(void) {
    gMovie = &gMovieWork;
    MOVIE_SPEED_UP(0)
    if (gMovie->ply != NULL) {
        gMovie->ply->vtbl->stop(gMovie->ply);
    }
}

/* Stops the movie, removes the player and gives back its graphics memory. It also forgets the file name and the movie
   kind, turns off the switch that runs update_movie every frame (D_003065A5) and turns on D_0048BF9C (its use is not
   known yet). Runs whenever a screen or scene with a movie ends: title, menus, select screens, scenario openings,
   message scenes (48 callers).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Movie_Destroy(void) {
    gMovie = &gMovieWork;
    D_0023A148 = -1;
    gMovieFileName[0] = 0;
    if (gMovie->ply != NULL) {
        gMovie->ply->vtbl->stop(gMovie->ply);
        gMovie->ply->vtbl->destroy(gMovie->ply);
        gMovie->ply = NULL;
    }
    D_003065A5[0] = 0;
    D_0048BF9C[0] = 1;
    gOptionsMovieKind[0] = 0;
    release_movie_gs_memory();
    gMovieMem = NULL;
    MOVIE_SPEED_UP(0)
}

typedef struct {
    const char *n[5];
} StatNames;
extern StatNames D_00358E80;        /* state names */
extern char D_0035BAC0[], D_0035BAD0[], D_0035BAE0[], D_0035BAF0[], D_0035BAF8[], D_0035BB08[],
    D_0035BB18[], D_0035BB28[], D_0035BB38[];

/* Runs every frame while a movie plays: shows its next frame and follows the decoder's state. State 1 (getting ready)
   counts frames and gives up after 300 (10 seconds at 30 frames a second); states 3 and 4 (finished, error) remove
   the player. Debug switch 0x76 shows the time, frame and state on screen.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void update_movie(void) {
    s32 time;           /* Code note: the declaration order keeps the program the same as the original */
    s32 tunit;
    MwsfdFrmObj frm;
    StatNames names = D_00358E80;
    MwsfdPlyInf inf;
    char s[256];
    s32 t;
    s32 line;

    D_003065CF[0] = 0;
    if (gMovie != NULL && gMovie->ply != NULL) {
        mwPlyGetPlyInf(gMovie->ply, &inf);
        if (disabled_feature_query_zero(0x76) != 0) {
            gMovie->ply->vtbl->getTime(gMovie->ply, &time, &tunit);
            t = time / tunit;
        }
        gMovie->stat = gMovie->ply->vtbl->getStat(gMovie->ply);
        /* The decoder's state: 0 stopped, 1 getting ready, 2 playing, 3 finished, 4 error. */
        switch (gMovie->stat) {
        case 0:
            break;
        case 1:
            D_003065CF[0] = 1;
            gMovie->errFrames++;
            if (gMovie->errFrames >= 300) {
                Movie_Destroy();
            }
            break;
        case 2:
#if defined(VERSION_F1_US_V2_00) || defined(VERSION_F1_PAL)
            frm.bufadr = 0;
#endif
            /* Playing: draw the frame and keep its size and number. */
            mwPlyGetCurFrm(gMovie->ply, &frm);
            draw_movie_frame(frm.bufadr, (u16)gMovie->width, (u16)gMovie->height);
            if (frm.bufadr != 0) {
                gMovie->width = frm.width;
                gMovie->height = frm.height;
                D_0023BD20 = frm.frmno;
                gMovie->frm = frm;
                mwPlyRelCurFrm(gMovie->ply);
            }
            break;
        case 3:
            Movie_Destroy();
            break;
        case 4:
            Movie_Destroy();
            break;
        }
        /* Debug switch 0xE (movies off) stops it. */
        if (disabled_feature_query_zero(0xE) != 0) {
            Movie_StopPlayback();
        }
        /* The debug display. */
        if (disabled_feature_query_zero(0x76) != 0) {
            line = 2;
            sprintf(s, D_0035BAC0, t);
            draw_debug_text_colored(0xA, line++, -1, s);
            sprintf(s, D_0035BAD0, D_0023BD20);
            draw_debug_text_colored(0xA, line++, -1, s);
            sprintf(s, D_0035BAE0, names.n[gMovie->stat]);
            draw_debug_text_colored(0xA, line++, -1, s);
            if (gOptions.inGame != 0) {
                sprintf(s, D_0035BAF0, gMovieFileName, D_0023A148);
                draw_debug_text_colored(0xA, line++, -1, s);
            }
            if (disabled_feature_query_zero(0x56) != 0) {
                sprintf(s, D_0035BAF8, inf.dropFrm);
                draw_debug_text_colored(0xA, line++, -1, s);
                sprintf(s, D_0035BB08, inf.skipDec);
                draw_debug_text_colored(0xA, line++, -1, s);
                sprintf(s, D_0035BB18, inf.skipDisp);
                draw_debug_text_colored(0xA, line++, -1, s);
                sprintf(s, D_0035BB28, inf.unkC);
                draw_debug_text_colored(0xA, line++, -1, s);
                sprintf(s, D_0035BB38, inf.unk10);
                draw_debug_text_colored(0xA, line, -1, s);
            }
        }
    }
}

/* Answers the movie decoder's state (0 stopped, 1 getting ready, 2 playing, 3 finished, 4 error); 2 when no movie is
   loaded or movies are off. The screens that wait for a movie ask it each frame: the select screens, the scenario
   opening, message scenes, the title.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Movie_GetState(void) {
    if (disabled_feature_query_zero(0xE) != 0) {
        return 2;
    }
    if (gMovie == NULL) {
        return 2;
    }
    if (gMovie->ply == NULL) {
        return 2;
    }
    return gMovie->stat;
}

/* Answers 1 while a movie is loaded and not stopped, else 0. The scenario opening, message scenes and the title's
   demo ask it each frame to know when the movie is over.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Movie_IsRunning(void) {
    Movie *m = gMovie;

    if (m->ply == NULL) {
        return 0;
    }
    return m->stat != 0;
}

extern char D_0035BBC0[], D_0035BBE0[], D_0035BC00[], D_0035BC20[];   /* PS2title1/2_jpn/eng.sfd */

/* Plays the title movie: part 1, then part 2 five times, without looping. gOptionsLanguage picks the Japanese or the
   English one. Runs when the title screen starts its opening movie (start_opening_movie_if_enabled).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Movie_PlayTitle(void) {
    s32 fid1;
    s32 fid2;

    if (disabled_feature_query_zero(0xE) != 0) {
        return;
    }
    MOVIE_SPEED_UP(0)
    gOptionsMovieKind[0] = 2;
    gMovie = &gMovieWork;
    if (gMovie->ply == NULL) {
        create_movie_player(0x200, 0x1C0);
        if (gMovie->ply == NULL) {
            gOptionsMovieKind[0] = 0;
            return;
        }
    }
    if (gOptionsLanguage[0] == 0) {
        fid1 = lookup_sound_archive_name(D_0035BBC0);
        fid2 = lookup_sound_archive_name(D_0035BBE0);
    } else {
        fid1 = lookup_sound_archive_name(D_0035BC00);
        fid2 = lookup_sound_archive_name(D_0035BC20);
    }
    if (fid1 == -1 || fid2 == -1) {
        Movie_Destroy();
        return;
    }
    mwPlyEntryAfs(gMovie->ply, 3, fid1);
    mwPlyEntryAfs(gMovie->ply, 3, fid2);
    mwPlyEntryAfs(gMovie->ply, 3, fid2);
    mwPlyEntryAfs(gMovie->ply, 3, fid2);
    mwPlyEntryAfs(gMovie->ply, 3, fid2);
    mwPlyEntryAfs(gMovie->ply, 3, fid2);
    mwPlySetLpFlg(gMovie->ply, 0);
    mwPlyStartSeamless(gMovie->ply);
}

void Movie_StartMenuLoop(void);
/* Plays the menus' background: part 2 of the title movie, looping. gOptionsLanguage picks the Japanese or the English
   one. Runs when the main menu opens (Menu_StartMovieIfEnabled) and after the title movie.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Movie_StartMenuLoop(void) {
    s32 fid;

    if (disabled_feature_query_zero(0xE) == 0) {
        MOVIE_SPEED_UP(0)
        gOptionsMovieKind[0] = 2;
        gMovie = &gMovieWork;
        if (gMovie->ply == NULL) {
            create_movie_player(0x200, 0x1C0);
            if (gMovie->ply == NULL) {
                gOptionsMovieKind[0] = 0;
                return;
            }
        }
        if (gOptionsLanguage[0] == 0) {
            fid = lookup_sound_archive_name(D_0035BBE0);
        } else {
            fid = lookup_sound_archive_name(D_0035BC20);
        }
        if (fid == -1) {
            Movie_Destroy();
            return;
        }
        mwPlyEntryAfs(gMovie->ply, 3, fid);
        mwPlySetLpFlg(gMovie->ply, 1);
        mwPlyStartSeamless(gMovie->ply);
    }
}

extern char D_0035BB48[];        /* "PS2select.sfd" */

void func_001A8BA0(void);

/* Gets the movie and the sound out of the way when the console is switched off (PowerOffThread runs it). Steps: ask
   the movie player to stop (its function at table place 0x28, with 1; not identified yet, taken as a stop by its use
   here), unpause the three sound streams, run func_001A8BA0 (not identified yet), stop the sound files' loading, lock
   the sound library (so it starts nothing new), and wait for the DMA to finish.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Movie_StopAndSilence(void) {
    MwPly *ply = gMovie->ply;

    if (ply != NULL) {
        ply->vtbl->unk28(ply, 1);
    }
    unpause_three_nonnull_stream_channels();
    func_001A8BA0();
    ADXF_StopPtLd();
    adxm_lock_counted();
    flPS2DmaWait();
}

/* A texture for a w x h movie picture: its description (the fields each have their own symbol). */
extern u32 D_00358EA0[4];
extern s32 D_00358EA4[];      /* width */
extern s32 D_00358EA8[];      /* height */
extern s32 D_00358EAC[];      /* bytes a line */
extern s32 D_0023BD14;
extern u32 D_0023BCB8;      /* its handle */
u32 flCreateTextureHandle(u32 *tex, u32 flag);

/* Makes the texture the movie frames are written into, w by h (the first value is not used), and returns its handle.
   Runs when the effect movies' texture is loaded (rescache_alloc_load_type4).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u32 Movie_CreateTexture(s32 unused, s32 w, s32 h) {
    D_00358EA4[0] = w;
    D_00358EA8[0] = h;
    D_00358EAC[0] = w * 4;
    D_0023BD14 = w;
    D_0023BCB8 = flCreateTextureHandle(D_00358EA0, 4);
    return D_0023BCB8;
}

void Movie_StartSelectLoop(void);
/* Plays the select screen's background movie (PS2select.sfd), looping. Runs when the character and scenario select
   screens open.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Movie_StartSelectLoop(void) {
    s32 fid;

    if (disabled_feature_query_zero(0xE) == 0) {
        MOVIE_SPEED_UP(0)
        gOptionsMovieKind[0] = 2;
        gMovie = &gMovieWork;
        if (gMovie->ply == NULL) {
            create_movie_player(0x200, 0x1A0);
            if (gMovie->ply == NULL) {
                gOptionsMovieKind[0] = 0;
                return;
            }
        }
        if ((fid = lookup_sound_archive_name(D_0035BB48)) == -1) {
            Movie_Destroy();
            return;
        }
        mwPlyStartAfsLp(gMovie->ply, 3, fid);
    }
}

/* Plays the online screens' background movie (file 5 of movie archive 2; its file name is not in the code) as the small
   movie (256 by 224 pixels), looping. Runs when the network screens open or go back to their first page (account
   screens, mail, the lobby list, network settings).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Movie_PlaySmallLoop(void) {
    if (disabled_feature_query_zero(0xE) == 0) {
        gOptionsMovieKind[0] = 3;
        gMovie = &gMovieWork;
        if (gMovie->ply == NULL) {
            create_movie_player(0x100, 0xE0);
            if (gMovie->ply == NULL) {
                gOptionsMovieKind[0] = 0;
                return;
            }
        }
        mwPlyStartAfsLp(gMovie->ply, 2, 5);
    }
}

void load_font_and_start_text_list(u32 mode);

/* Ends the movie, then loads font file 7, starts the text list and turns text drawing on. Runs when the network screens
   leave a page that had a movie behind it (account screens, the lobby list, the connection-lost screens).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Movie_EndAndLoadFont(void) {
    Movie_Destroy();
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
    load_big_font();
#else
    load_font_and_start_text_list(7);
#endif
    set_active_font_render_flag(1);
}

#ifdef VERSION_F2
extern char D_0035BC38[];
#else
/* File 1 only. */
char D_0035BC38[] = "PS2option.sfd";
#endif

/* Plays the OPTIONS screen's background movie (PS2option.sfd), looping. Runs when the OPTIONS or COLLECTION screens
   open or come back to their menu.
   Name: worked out from what it does.

   How the games differ: File 1 plays it small (256 by 224); File 2 full size.

   Games: Both games.
   Versions: Japanese. */
void Movie_StartOptionsLoop(void) {
    s32 fid;

    if (disabled_feature_query_zero(0xE) == 0) {
        MOVIE_SPEED_UP(0)
#ifdef VERSION_F2   /* File 2 plays it full size */
        gOptionsMovieKind[0] = 2;
#else
        gOptionsMovieKind[0] = 3;
#endif
        gMovie = &gMovieWork;
        if (gMovie->ply == NULL) {
#ifdef VERSION_F2
            create_movie_player(0x200, 0x1C0);
#else
            create_movie_player(0x100, 0xE0);
#endif
            if (gMovie->ply == NULL) {
                gOptionsMovieKind[0] = 0;
                return;
            }
        }
        if ((fid = lookup_sound_archive_name(D_0035BC38)) == -1) {
            Movie_Destroy();
            return;
        }
        mwPlyEntryAfs(gMovie->ply, 3, fid);
        mwPlySetLpFlg(gMovie->ply, 1);
        mwPlyStartSeamless(gMovie->ply);
    }
}

/* Stops and removes the movie player (it only calls Movie_Destroy). File 1's OPTIONS and COLLECTION screens call it
   when they leave a movie.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Movie_StopAndDestroy(void) {
    Movie_Destroy();
}

/* Plays file fid of movie archive 2 at 512 by 128 pixels, looping. Its one caller is the network front end's fade
   out (StartFadeOut).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Movie_LoopFile(s32 fid) {
    if (disabled_feature_query_zero(0xE) == 0) {
        gOptionsMovieKind[0] = 0;
        gMovie = &gMovieWork;
        if (gMovie->ply == NULL) {
            create_movie_player(0x200, 0x80);
            if (gMovie->ply == NULL) {
                gOptionsMovieKind[0] = 0;
                return;
            }
        }
        mwPlyStartAfsLp(gMovie->ply, 2, fid);
    }
}

char D_0035BC48[] = "PS2demo01.sfd";
char D_0035BC58[] = "PS2demo02.sfd";

#ifndef VERSION_F2
/* The same as create_movie_player, with fixed settings (3 million bits a second), but with no event-scene check, and
   with the switch unk91 set to 1 at the start (create_movie_player sets 0; what the switch does is not known yet).
   Returns 0 when it was made, -1 when it could not be. Runs when the title's demo cut and ending start.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Movie_CreateFixedPlayer(s16 w, s16 h) {
    MwsfdCrePrm *c;

    D_0023BD20 = 0;
    setup_movie_player_memory(w, h);
    gMovie = &gMovieWork;
    gMovie->width = w;
    gMovie->height = h;
    c = &gMovie->cprm;
    memset(c, 0, sizeof(MwsfdCrePrm));
    /* Sofdec's settings: ftype 3 is the kind of file (a Sofdec movie); unk20 (0x11) and unk14 (2) are not
       identified yet. */
    c->unk20 = 0x11;
    c->ftype = 3;
    c->nfrmPool = 2;
    c->maxBps = 3000000;
    c->maxWidth = (u16)gMovieMem->width;
    c->maxHeight = (u16)gMovieMem->height;
    c->unk14 = 2;
    c->workSize = mwPlyCalcWorkCprmSfd(c);
    if (c->workSize >= gMovieMem->workSize) {
        gMovieMem = NULL;
        return -1;
    }
    D_0023BC74 = gMovieMem->work;
    c->work = D_0023BC74;
    alloc_movie_gs_memory((u16)gMovieMem->width, (u16)gMovieMem->height);
    if (gOptionsVramKind[0] != 2) {
        gMovieMem = NULL;
        return -1;
    }
    D_0048BF9C[0] = 0;
    D_0023BD24 = 0;
    D_003065A5[0] = 1;
    gMovieMem->vram = 0;
    redraw_movie_frame(0, (u16)gMovieMem->width, (u16)gMovieMem->height);
    gMovie->ply = mwPlyCreateSofdec(c);
    if (gMovie->ply == NULL) {
        gMovieMem = NULL;
        D_003065A5[0] = 0;
        return -1;
    }
#ifdef VERSION_F1_PAL
    if (gOptionsPictureRate[0] == 1) {
        mwPlySetSpeed(gMovie->ply, 1198);
    }
#endif
    gMovie->unk91 = 1;
    gMovie->errFrames = 0;
    gMovieFileName[0] = 0;
    return 0;
}
#endif

/* Plays a demo movie (the ones that run when the title is left alone): PS2demo01.sfd when which is 0, else
   PS2demo02.sfd.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Movie_PlayDemo(s32 which) {
    s32 fid;

    if (disabled_feature_query_zero(0xE) == 0) {
        MOVIE_SPEED_UP(1)
        gOptionsMovieKind[0] = 2;
        gMovie = &gMovieWork;
        if (gMovie->ply == NULL) {
            create_movie_player(0x200, 0x1C0);
            if (gMovie->ply == NULL) {
                gOptionsMovieKind[0] = 0;
                return;
            }
        }
        if (which == 0) {
            fid = lookup_sound_archive_name(D_0035BC48);
        } else {
            fid = lookup_sound_archive_name(D_0035BC58);
        }
        if (fid == -1) {
            Movie_Destroy();
            return;
        }
        mwPlyStartAfs(gMovie->ply, 3, fid);
    }
}

extern char D_0035BB78[];   /* the first one's name */
extern char D_0035BB88[];
extern char D_0035BBA0[];

#ifndef VERSION_F2
extern char D_0035BB58[], D_0035BB68[];

/* Plays the ending movie once: PS2ending.sfd, or when english is set the English PS2end2.sfd (320 lines high). Runs
   when the title's demo plays the ending.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Movie_PlayEnding(s32 english) {
    s32 fid;

    if (disabled_feature_query_zero(0xE) != 0) {
        return;
    }
    MOVIE_SPEED_UP(1)
    gOptionsMovieKind[0] = 2;
    if (english == 0) {
        gMovie = &gMovieWork;
        if (gMovie->ply == NULL) {
            create_movie_player(0x200, 0x1C0);
            if (gMovie->ply == NULL) {
                gOptionsMovieKind[0] = 0;
                return;
            }
        }
        fid = lookup_sound_archive_name(D_0035BB58);
        if (fid == -1) {
            Movie_Destroy();
        } else {
            mwPlyEntryAfs(gMovie->ply, 3, fid);
        }
    } else {
        gMovie = &gMovieWork;
        if (gMovie->ply == NULL) {
            create_movie_player(0x200, 0x140);
            if (gMovie->ply == NULL) {
                gOptionsMovieKind[0] = 0;
                return;
            }
        }
        fid = lookup_sound_archive_name(D_0035BB68);
        if (fid == -1) {
            Movie_Destroy();
        } else {
            mwPlyEntryAfs(gMovie->ply, 3, fid);
        }
    }
    mwPlySetLpFlg(gMovie->ply, 0);
    mwPlyStartSeamless(gMovie->ply);
    mwPlyReleaseSeamless(gMovie->ply);
    gMovie->unk91 = 0;
    set_background_colour(0);
}
#endif

#ifndef VERSION_F2
/* Plays the game over movie (PS2youdead.sfd) once, then starts the sound file named in D_0035BB88 (its name is not
   in the C yet) on stream 1, paused, and clears the screen's background. No C code calls it; File 2 has its own
   (movie_f2.c).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Movie_PlayGameOver(void) {
    s32 fid;
#ifdef VERSION_F1_PAL
    char name[128];
#endif

    if (disabled_feature_query_zero(0xE) == 0) {
        MOVIE_SPEED_UP(1)
        gOptionsMovieKind[0] = 0;
        gMovie = &gMovieWork;
        if (gMovie->ply == NULL) {
            create_movie_player(0x200, 0x140);
            if (gMovie->ply == NULL) {
                return;
            }
        }
#ifdef VERSION_F1_PAL
        sprintf(name, D_0035BB78, D_00206A50[gOptionsLanguage[0]]);
        fid = lookup_sound_archive_name(name);
#else
        fid = lookup_sound_archive_name(D_0035BB78);
#endif
        if (fid == -1) {
            Movie_Destroy();
        } else {
            mwPlyEntryAfs(gMovie->ply, 3, fid);
            mwPlySetLpFlg(gMovie->ply, 0);
            mwPlyStartSeamless(gMovie->ply);
            mwPlyReleaseSeamless(gMovie->ply);
        }
        start_named_AFS_member(1, D_0035BB88);
        pause_ADXT_channel(1);
        set_background_colour(0);
    }
}
#endif

#ifndef VERSION_F2
/* Plays the continue movie (PS2continue.sfd) once, then starts the sound file named in D_0035BBA0 (its name is not in
   the C yet) on stream 1, paused, and clears the screen's background. No C code calls it; File 2 has its own
   (movie_f2.c).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Movie_PlayContinue(void) {
    s32 fid;
#ifdef VERSION_F1_PAL
    char name[128];
#endif

    if (disabled_feature_query_zero(0xE) == 0) {
        gOptionsMovieKind[0] = 0;
        gMovie = &gMovieWork;
        if (gMovie->ply == NULL) {
            create_movie_player(0x200, 0x140);
            if (gMovie->ply == NULL) {
                return;
            }
        }
#ifdef VERSION_F1_PAL
        sprintf(name, D_0035BA50, D_00206A50[gOptionsLanguage[0]]);
        fid = lookup_sound_archive_name(name);
#else
        fid = lookup_sound_archive_name(D_0035BA50);
#endif
        if (fid == -1) {
            Movie_Destroy();
        } else {
            mwPlyEntryAfs(gMovie->ply, 3, fid);
            mwPlySetLpFlg(gMovie->ply, 0);
            mwPlyStartSeamless(gMovie->ply);
            mwPlyReleaseSeamless(gMovie->ply);
        }
        start_named_AFS_member(1, D_0035BBA0);
        pause_ADXT_channel(1);
        set_background_colour(0);
    }
}
#endif

#include "fltex.h"
#include "system.h"
#include "engine_pictures_and_textures_decls.h"
#include "engine_movies_decls.h"
#include "movie_decls.h"

/* Copies a movie frame (w by h pixels, stored as 16 by 16 squares) out of src into a plain picture at dst, row by row,
   for a texture. Runs each time an effect movie's picture is written into its texture (write_movie_frame_to_texture).
   Name: worked out from what it does.

   Code note: the locals are declared in this order so the program comes out the same as the original.

   Games: File 1 only.
   Versions: Japanese. */
void copy_movie_frame_blocks(u8 *dst, u8 *src, s32 w, s32 h) {
    s32 by = 0;
    s32 bx;
    s32 i;
    s32 pitch;
    s32 bw = w / 16;
    s32 skip;
    s32 bh;

    pitch = bw * 16;
    skip = (pitch - bw) * 0x40;
    bh = h / 16;

    for (; by < bh; by++) {
        for (bx = 0; bx < bw; bx++) {
            for (i = 0; i < 16; i++) {
                flPS2_Mem_move64(src, dst + i * pitch * 4, 1);
                src += 0x40;
            }
            dst += 0x40;
        }
        dst += skip;
    }
}

/* Writes a movie frame into texture h (numbered from 1) and drops the texture's old copy from graphics memory so the
   new one is used. Runs each time an effect movie (a movie shown on a surface in play) decodes a new picture.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void write_movie_frame_to_texture(u16 h, u8 *src, s32 w, s32 ht) {
    FlTexture *t = &flTexture[h - 1];

    copy_movie_frame_blocks((u8 *)flPS2GetSystemBuffAdrs(t->mem_handle), src, w, ht);
    flPS2DeleteVramList(t);
}
