// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | menus > results > sgltext.c */
/* SINGLE.BIN: the offline mode's text screen (a chapter list, the chapter's pages of text and what has been
   collected), drawn with 2D sprites. Its work (0x320 bytes) is gSglText. Start with init_single_text_screen, which
   sets the work up; run_results_screen (results_f1.c, results_f2.c) then calls the draw_* functions page by page:
   draw_single_item_list_page is the item list page, draw_results_note a note found. get_results_chapter_line and
   get_results_note_text decode the text; draw_single_sprites and draw_single_sprites_one_picture are the sprite
   routines every page uses, and draw_animated_cursor draws the animated cursor. In this folder "facts" are the
   lines of the message table that the list page shows, and "notes" are the entries of newfact.dat. */
#include "common.h"
#include "game.h"
#include "sgltext.h"

typedef struct {
    s16 x, y, w, h;
    u32 color;
    s16 u0, v0, u1, v1;
} SpriteQuad;

/* D_00358F00's entry (as GAME.BIN's, gametask.c). */
typedef struct {
    u16 id;
    u8 unk2[10];
} Entry358F00;

#ifdef VERSION_F2
#define NOTES 17
#else
#define NOTES 15
#endif

extern SglPicture D_0083A2A0[];
extern SglSprite D_0083A880[];
extern SglSprite D_0083A898[];
extern Entry358F00 D_00358F00[];        /* ends with id 999 */

extern u8 *gOptionsWorkMemory[];            /* (Options) work buffer */
extern SglText *D_003065F4[];       /* (Options) work memory */
extern u8 *D_003065FC[];            /* (Options) work memory */
extern s32 D_0083B010[];            /* where each picture is in result.tex */
extern u8 D_0048BF88[];
extern u8 D_0048C00C[];
extern u8 D_0048C00D[];
extern u8 D_0048C00E[];
extern u8 D_0048C02A[];
extern char D_0083B600[];           /* "data\rom\scene\pit_tex\result.tex" */
extern char D_0083B630[];           /* "data\rom\scene\item_msg\evelist.dat" */
extern char D_0083B660[];           /* "data\rom\scene\item_msg\spitem.dat" */
extern char D_0083B690[];           /* "data\rom\scene\item_msg\newfact.dat" */
extern SglSprite D_0083ABB8[];
extern SglSprite D_0083AF00[];
extern SglSprite D_0083AF0C[];
extern SglSprite D_0083A840[];          /* per chapter, its title */
extern SglSprite D_0083A8B0[];
extern SglSprite D_0083AC30[];
extern SglSprite D_0083AC48[];
extern SglSprite D_0083AC90[];
extern SglSprite D_0083AEA0[];          /* the arrow up */
extern SglSprite D_0083AEAC[];          /* and down */
extern SglPos D_0083AEC0[];             /* text places: the item share, five items, six facts */
extern u32 D_0023B9A0;
extern u32 D_0023B9A4;
extern u8 D_0048AEA9[];                 /* facts collected */
extern u16 D_0048AC10[];
extern char D_0083B760[];               /* the item share's format */

u32 strlen(const char *s);
void set_blend_mode(s32 a, s32 b);
void flSetRenderState(s32 state, u32 value);
s32 flReloadTexture();
s32 Sprite2D_DrawTexRectScreen();
s32 Sprite2D_DrawRectScreen();
void draw_single_sprites(SglSprite *s, s32 n, u32 color, s32 opaque);
void draw_single_sprites_one_picture(SglSprite *s, SglPicture *pic, s32 n, u32 color, s32 opaque);
void *memset(void *p, s32 c, u32 n);
void set_current_asset_registry_key(s32 base);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 byNumber);
void lz_decompress_halfwords(u8 *src, u8 *dst);
void rescache_alloc_load_variantA(s32 id, u32 addr);
s32 rescache_lookup_current(s32 id);
void load_item_message_files(s32 which);
void func_001D6CF0(void);
void func_0034BBC0(s32 a);
void draw_menu_backdrop_and_border(void);
void set_font_square_size(s32 size);
void set_active_font_cursor_xy(s32 x, s32 y);
void set_active_font_draw_order(s32 z);
void set_active_font_palette_index(s32 clut);
void set_active_font_packed_rgba(u32 color);
void draw_text_at_cursor(char *s);
char *get_results_note_text(s32 k);
void draw_animated_cursor(void);
u8 func_0034D570(void);
char *func_006AB9D0(u16 id);
char *get_results_chapter_line(s32 chapter, s32 line);
s32 sprintf(char *s, const char *fmt, ...);

/* Loads the screen's six pictures (result.tex).
   File 1 only. */
void load_result_texture_six_views(void) {
    u8 *buf;
    u8 *unpacked;
    u32 *t;
    s32 i;

    set_current_asset_registry_key(0x2600);
    buf = gOptionsWorkMemory[0];
    unpacked = (u8 *)((u32)buf + 0x100000);     /* match: integer arithmetic */
    if (gfx_decode_image_dispatch(D_0083B600, buf, 1, 0) != 0) {
        lz_decompress_halfwords(buf, unpacked);
        for (t = gSglText->tex, i = 0; i < 6; i++, t++) {
            rescache_alloc_load_variantA(i + 0x2600, (u32)(unpacked + D_0083B010[i]));
            *t = rescache_lookup_current(i + 0x2600);
        }
        D_0048C00E[0] = 0;
        D_0048C00C[0] = 0;
        D_0048C00D[0] = 0;
        D_0048BF88[0] = 0;
        D_0048C02A[0] = 0;
        load_item_message_files(0);
    }
}

/* Sets the screen up: its work, pictures and the three message files.
   File 1 only. */
void init_single_text_screen(void) {
    s32 n;

    gSglText = D_003065F4[0];
    memset(gSglText, 0, sizeof(SglText));
    load_result_texture_six_views();
    gSglText->text = (void *)D_003065FC[0];
    n = gfx_decode_image_dispatch(D_0083B630, gSglText->text, 1, 0);
    gSglText->unk90 = (u8 *)gSglText->text + n;
    n = gfx_decode_image_dispatch(D_0083B660, gSglText->unk90, 1, 0);
    gSglText->notes = (void *)(gSglText->unk90 + n);
    gfx_decode_image_dispatch(D_0083B690, gSglText->notes, 1, 0);
    func_001D6CF0();
    func_0034BBC0(1);
}

/* Draws the results screen: its pictures, the share of items found, the five items from the top one
   with the arrows, and the new facts.
   File 1 only. */
void draw_single_item_list_page(void) {
    s32 i;
    s32 place;           /* in D_0083AEC0 */
    s32 x;
    s32 y;
    s32 end;
    s32 factPlace;
    char buf[0x100];
    s32 k;              /* an item, then a fact's index */
    char *line;
    s32 chapter;

    /* match: this declaration order. */
    flSetRenderState(0x6C, 0);
    draw_single_sprites(D_0083ABB8, 1, 0x30000060, 0);
    draw_menu_backdrop_and_border();
    flSetRenderState(0x6C, 0);
    draw_single_sprites(D_0083ABB8, 1, 0, 0);
    draw_single_sprites(D_0083A8B0, 0x16, 0xFFFFFFFF, 0);
    draw_single_sprites(&D_0083A840[gSglText->chapter], 1, 0xFFFFFFFF, 1);
    draw_single_sprites(D_0083AC30, 2, D_0023B9A0, 0);
    draw_single_sprites(D_0083AC48, 6, D_0023B9A4, 0);
    draw_single_sprites(D_0083AC90, 0x2C, 0xFFFFFFFF, 0);
    draw_animated_cursor();
    set_active_font_draw_order(-2);
    set_active_font_packed_rgba(0x80808080);
    set_font_square_size(0x14);
    set_active_font_palette_index(0);
    sprintf(buf, D_0083B760, func_0034D570());
    set_active_font_cursor_xy(D_0083AEC0[0].x, D_0083AEC0[0].y);
    draw_text_at_cursor(buf);
    set_font_square_size(0x12);
    i = gSglText->top;
    chapter = gSglText->chapter;
    for (place = 1, end = i + 5; i < end; place++, i++) {
        k = gSglText->items[i];
        if (k == -1) {
            break;
        }
        x = D_0083AEC0[place].x;
        y = D_0083AEC0[place].y;
        line = get_results_chapter_line(chapter, k);
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(line);
    }
    if (gSglText->top != 0) {
        draw_single_sprites(D_0083AEA0, 1, 0xFFFFFFFF, 0);
    }
    if (gSglText->top + 5 < gSglText->nitems) {
        draw_single_sprites(D_0083AEAC, 1, 0xFFFFFFFF, 0);
    }
    set_font_square_size(0x10);
    for (factPlace = 6, k = 0; k < D_0048AEA9[0]; factPlace++, k++) {
        set_active_font_cursor_xy(D_0083AEC0[factPlace].x, D_0083AEC0[factPlace].y);
        draw_text_at_cursor(func_006AB9D0(D_0048AC10[0x11F2 / 2 + k]));
    }
    flSetRenderState(0x6C, 1);
}

/* Line of chapter, decoded into the work's line buffer.
   Both games. */
char *get_results_chapter_line(s32 chapter, s32 line) {
    /* match: the offsets taken first and added to the pointer in turn give the original's registers. */
    s32 off = line * 0x40;
    s32 base = chapter * 0x1000;
    char *src = (char *)gSglText->text;
    char *dst = gSglText->line;
    s32 n;
    s32 i;
    src += base;
    src += off;
    n = strlen(src);

    for (i = 0; i < n; i++) {
        *dst++ = *src++ ^ 0xFF;
    }
    *dst = 0;
    return gSglText->line;
}

/* The x that centres n characters (10 wide) on the 0x280 wide screen.
   Both games. */
static inline s32 Centred(s32 n) {
    return (0x280 - n * 10) / 2;
}

/* Draws the note shown, centred line by line.
   Both games. */
void draw_results_note(void) {
    char line[0x100];
    s32 y;
    char *s;
    s32 n;

    flSetRenderState(0x6C, 0);
    draw_single_sprites(D_0083ABB8, 1, 0x30000060, 0);
    draw_single_sprites(D_0083AF00, 1, 0xFFFFFFFF, 0);
    draw_menu_backdrop_and_border();
    flSetRenderState(0x6C, 0);
    draw_single_sprites(D_0083ABB8, 1, 0, 0);
    draw_single_sprites(D_0083AF0C, 0x15, 0xFFFFFFFF, 0);
    set_active_font_draw_order(-2);
    set_active_font_packed_rgba(0x80808080);
    set_font_square_size(0x14);
    set_active_font_palette_index(0);
    y = 0x90;
    for (s = get_results_note_text(gSglText->note), n = 0; *s != 0; s++) {
        if (*s == '\n') {
            line[n] = 0;
            set_active_font_cursor_xy(Centred(strlen(line)), y);
            draw_text_at_cursor(line);
            y += 0x18;
            n = 0;
        } else {
            line[n] = *s;
            n++;
        }
    }
}

/* Note k (below NOTES), decoded into the work's buffer.
   Both games. */
char *get_results_note_text(s32 k) {
    /* match: as in get_results_chapter_line. */
    s32 off;
    char *src;
    char *dst;
    s32 n;
    s32 i;

    if (k < 0 || k > NOTES - 1) {
        return NULL;
    }
    off = k * 0x100;
    src = (char *)gSglText->notes;
    dst = gSglText->buf;
    src += off;
    n = strlen(src);
    for (i = 0; i < n; i++) {
        *dst++ = *src++ ^ 0xFF;
    }
    *dst = 0;
    return gSglText->buf;
}

/* Draws n sprites with their pictures (D_0083A2A0), tinted color (opaque: the other blend); as GAME.BIN's
   ScreenSprites_Draw.
   Both games. */
void draw_single_sprites(SglSprite *s, s32 n, u32 color, s32 opaque) {
    u32 tex;
    SglBox b;
    SpriteQuad q;
    SpriteQuad *qp;
    SglPicture *d;
    s32 i;

    for (i = 0; i < n; i++, s++) {
        if (s->kind == 0) {
            d = &D_0083A2A0[s->id];
            tex = gSglText->tex[d->tex];
            qp = &q;   /* match: the local's address is taken here, as the matching code has it; not retried without */
            if (tex != 0) {
                if (opaque == 0) {
                    set_blend_mode(4, 5);
                } else {
                    set_blend_mode(4, 1);
                }
                flSetRenderState(0x63, 0x10000);
                flSetRenderState(0x6C, 0);
                flReloadTexture(1, &tex);
                flSetRenderState(4, tex);
                qp->x = s->x;
                qp->y = s->y;
                qp->w = s->w;
                qp->h = s->h;
                qp->color = color;
                if (s->flip) {
                    qp->u0 = d->u + d->w - 1;
                    qp->u1 = d->u;
                    qp->v0 = d->v;
                    qp->v1 = d->v + d->h - 1;
                } else {
                    qp->u0 = d->u;
                    qp->u1 = d->u + d->w - 1;
                    qp->v0 = d->v;
                    qp->v1 = d->v + d->h - 1;
                }
                Sprite2D_DrawTexRectScreen(qp);
            }
        } else {
            set_blend_mode(4, 5);
            b.x0 = s->x;
            b.y0 = s->y;
            b.x1 = b.x0 + s->w;
            b.y1 = b.y0 + s->h;
            b.color = color;
            Sprite2D_DrawRectScreen(&b);
        }
    }
}

/* The same with one picture for all of them.
   Both games. */
void draw_single_sprites_one_picture(SglSprite *s, SglPicture *d, s32 n, u32 color, s32 opaque) {
    u32 tex;
    SglBox b;
    SpriteQuad q;
    SpriteQuad *qp;
    s32 i;

    for (i = 0; i < n; i++, s++) {
        if (s->kind == 0) {
            tex = gSglText->tex[d->tex];
            qp = &q;   /* match: the local's address is taken here, as the matching code has it; not retried without */
            if (tex != 0) {
                if (opaque == 0) {
                    set_blend_mode(4, 5);
                } else {
                    set_blend_mode(4, 1);
                }
                flSetRenderState(0x63, 0x10000);
                flSetRenderState(0x6C, 0);
                flReloadTexture(1, &tex);
                flSetRenderState(4, tex);
                qp->x = s->x;
                qp->y = s->y;
                qp->w = s->w;
                qp->h = s->h;
                qp->color = color;
                if (s->flip) {
                    qp->u0 = d->u + d->w - 1;
                    qp->u1 = d->u;
                    qp->v0 = d->v;
                    qp->v1 = d->v + d->h - 1;
                } else {
                    qp->u0 = d->u;
                    qp->u1 = d->u + d->w - 1;
                    qp->v0 = d->v;
                    qp->v1 = d->v + d->h - 1;
                }
                Sprite2D_DrawTexRectScreen(qp);
            }
        } else {
            set_blend_mode(4, 5);
            b.x0 = s->x;
            b.y0 = s->y;
            b.x1 = b.x0 + s->w;
            b.y1 = b.y0 + s->h;
            b.color = color;
            Sprite2D_DrawRectScreen(&b);
        }
    }
}

/* The index of id in D_00358F00; 999 when it is not there (as GAME.BIN's NpcRecord_FindIndex).
   Both games. */
u16 find_single_picture_index(u16 id) {
    u16 r = 999;
    u16 i;
    s32 cur;

    for (i = 0; (cur = D_00358F00[i].id) != 999; i++) {
        if (id == cur) {
            r = i;
            break;
        }
    }
    return r;
}

/* The animated cursor: the next 32-pixel frame of picture 5.
   Both games. */
void draw_animated_cursor(void) {
    SglPicture pic;

    pic.tex = 5;
    pic.u = gSglText->anim;
    pic.v = 0;
    pic.w = 0x20;
    pic.h = 0x20;
    draw_single_sprites_one_picture(D_0083A898, &pic, 1, 0xFF804000, 0);
    draw_single_sprites(D_0083A880, 2, 0xFFFFFFFF, 0);
    gSglText->anim = (gSglText->anim + 1) & 0x1F;
}
