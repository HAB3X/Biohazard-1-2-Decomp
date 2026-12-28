// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | menus > collection > collection_subtitles_f2.c */
/* DEMO.BIN, File 2 only: the movie subtitles of the Collection (the gallery of unlocked extras): loading their files
   and showing them frame by frame while a movie plays; and the card message box. Times are in frames: the subtitle
   files count 60 a second, halved when the game runs at its half rate (30 a second).
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/render_state.h"
#include "options.h"
#include "collection.h"
#include "demoui.h"
#include "object.h"
#include "collection_f2.h"
#include "engine_text_decls.h"
#include "menus_collection_types.h"
#include "actor_step.h"
#include "partner_ai_file2.h"
#include "menus_collection_decls.h"
#include "menus_collection_f2_decls.h"

extern s32 gOptionsWorkMemory[];        /* File 2's gOptions (Options) at 0x5C; include/options.h lacks File 2's
                                           layout */
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
#define WORK_MEMORY gOptionsWorkMemory[0]
#else
#define WORK_MEMORY (*(s32 *)0x3137FC)
#endif
void flMemcpy(void *dst, const void *src, s32 n);

/* A packed table being appended to (24-byte records, their offsets relative to its base). */
/* A movie's subtitle record (24 bytes). */
typedef struct {
    u16 unk0;
    u16 time;               /* 0x2: the frame it shows on (0xFFFF ends) */
    u16 unk4;
    s16 line;               /* 0x6: its entry of the text file */
    s32 frames;             /* 0x8: how long */
    u8 unkC[0xC];
} SubtitleRec;

typedef struct {
    u8 unk0[0xC];
    u8 unkC;
} CardMsgWork;

s32 SubtitlePack_ReadHeader(u8 *file, PackTable *t);
s32 SubtitlePack_Append(PackTable *src, PackTable *dst);
void clear_message_queue(void);
void create_text_message_unless_suppressed(s32 a, s32 b, u8 *c, s32 d, s32 e, u8 *f);
char **QuitConfirm_GetText(void);
void MovieSubtitles_RunFrame(void);
#define SUB_ENTRY *entry
#define LOCAL_NAME(name) (name)

/* Loads the chosen scenario's subtitle text file (the folder D_0056C040 names, then "dm", the scenario's number and
   ".bin") into out; with no file it marks out empty (its first 4 bytes 0). Its name says picture, but it loads the text
   the subtitles show. MovieSubtitles_Start calls it before a COLLECTION movie plays.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Scenario_LoadPicture(s32 *out) {
    char path[256];

    sprintf(path, D_0056C030, D_0056C040, gOptionsScenario[0]);
    if (gfx_decode_image_dispatch(LOCAL_NAME(path), out, 0x10001, 0) <= 0) {
        *out = 0;
    }
}

#pragma push
#pragma optimization_level 4
/* MovieSubtitles_Start: gets a movie's subtitles ready before the movie plays.

   What the player sees: in the Collection (the gallery of unlocked extras), the movies play with their lines of
   speech written at the bottom of the screen, each at its moment.
   When the game runs it: once, when the player picks a movie from the list, before the movie starts.
   How it works: each movie has a small file on the disc, named "dm" + two numbers + a letter + ".bin", that lists
   which line shows at which moment. Some movies use a second file as well (the table D_00568950). All their lists
   are joined into one, and the text of the lines is loaded. MovieSubtitles_RunFrame then shows the lines.
   In: the four numbers of the movie's row in the Collection's table.
     scenario   the row's first number. 1: the movie times its text another way (start_timed_text), no file.
                Otherwise it becomes the "chosen scenario", which picks the text to load.
     nameFirst, nameSecond   the two numbers in the file's name
     nameLetter the letter in the file's name: 0 is "a", 1 is "b", and so on
   Out: nothing. gCollectionWork->unk22D4 (the subtitles' state) is left at 1 (timed text), 0 (no subtitles) or the
   place of the first subtitle record.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void MovieSubtitles_Start(s32 scenario, s32 nameFirst, s32 nameSecond, s32 nameLetter) {
    char path[256];     /* the file name being built */
    PackTable t;        /* the list read from one file */
    PackTable pack;     /* all the lists joined */
    u8 *file;           /* where a file is loaded to */
    u8 *copy;
    s32 n;              /* how many extra files this movie uses */
    s32 i;
    char *p;

    if (scenario == 1) {
        /* The other way of timing text. Its second number 1: no text at all. */
        if (nameFirst == 1) {
            return;
        }
        start_timed_text(nameLetter);
        gCollectionWork->unk22D4 = 1;
    } else {
        /* Start with no subtitles and an empty joined list, kept in the first 0x3000 bytes of the memory the
           options menu lends us. */
        gCollectionWork->unk22D4 = 0;
        pack.base = 0;
        pack.n = 0;
        pack.unk8 = 0;
        pack.unkC = 0;
        pack.rec = (u8 *)gOptionsWorkMemory[0];
        memset(pack.rec, 0, 0x3000);
        gOptionsScenario[0] = scenario;
        n = 0;
        /* Three movies of scenario 6 are special. File 01-00 sets the frame count unk22E0 to 0x28 (40; what it
           times is not known). Files 09-02 and 10-01 use one extra file. */
        if (scenario == 6) {
            if (nameFirst == 1) {
                if (nameSecond == 0) {
                    gCollectionWork->unk22E0 = 0x28;
                }
            }
            if ((nameFirst == 9 && nameSecond == 2) || (nameFirst == 10 && nameSecond == 1)) {
                n = 1;
            }
        }
        /* Two movies of scenario 2 take their text from elsewhere: file 00 from text set 0x28 (40), and file 01
           from scenario 6's, as its file 01-03-a. */
        if (scenario == 2) {
            if (nameFirst == 0) {
                gOptionsScenario[0] = 0x28;
            }
            if (nameFirst == 1) {
                nameFirst = 1;  /* changes nothing; it is in the original */
                gOptionsScenario[0] = 6;
                nameSecond = 3;
                nameLetter = 0;
            }
        }
        /* Build the file's name (0x61 is the letter "a") and load the file 0x10000 bytes into the lent memory. The
           loader is called "image" but loads any file from the disc. No file: no subtitles. */
        file = (u8 *)(gOptionsWorkMemory[0] + 0x10000);
        sprintf(path, D_0056C050, nameFirst, nameSecond, nameLetter + 0x61);
        p = path;
        if (gfx_decode_image_dispatch(p, file, 0x10001, 0) == 0) {
            return;
        }
        /* Read the file's list and add it to the joined list. */
        if (SubtitlePack_ReadHeader(file, &t) == 0) {
            SubtitlePack_Append(&t, &pack);
        }
        /* The same for each extra file. Its name comes from the table; a letter of -1 there is "use the movie's
           own letter". */
        for (i = 0; i < n; i++) {
            /* The work memory again, 64 KB (0x10000) in. match: the original reads the work memory's place
               (gOptionsWorkMemory[0]) by its fixed address, 0x3137FC, so this does too. */
            file = (u8 *)(WORK_MEMORY + 0x10000);
            {
                SubtitleAdd *f = &D_00568950[i];
                s32 mb = f->b;
                s32 mc = f->c;
                s32 md = f->d;

                if (md == -1) {
                    md = nameLetter;
                }
                sprintf(path, D_0056C050, mb, mc, md + 0x61);
            }
            if (gfx_decode_image_dispatch(p, file, 0x10001, 0) == 0) {
                return;
            }
            if (SubtitlePack_ReadHeader(file, &t) == 0) {
                SubtitlePack_Append(&t, &pack);
            }
        }
        /* Copy the joined list (24 bytes a record) to its lasting place. If it has any records, point unk22D4 at
           the first and load the text of the lines for the chosen scenario. */
        copy = gCollectionWork->subtitleRecords;
        memset(copy, 0, 0x8000);
        memcpy(copy, pack.rec, pack.n * 0x18);
        if (pack.n != 0) {
            gCollectionWork->unk22D4 = (s32)copy;
            Scenario_LoadPicture(gCollectionWork->subtitleFile);
        }
    }
    /* Load the letters' pictures (font 6) and empty the list of lines waiting to be shown. */
    load_font_and_start_text_list(6);
    start_message_queue();
}

#ifdef NON_MATCHING   /* the order of the added files' loads in the loop */
#pragma pop
#endif

/* Appends the source list's subtitle records (24 bytes each) to the joined list and moves each record's time (at byte
   2) on by the joined list's base (the sum of the earlier files' bases), so the new file's subtitles come after them.
   A time of 0xFFFF ends a list and is not moved; a last record of the joined list that only ends it is dropped first.
   Always answers 0. MovieSubtitles_Start runs it for each subtitle file of a movie, before the movie plays.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 SubtitlePack_Append(PackTable *src, PackTable *dst) {
    s32 base;
    s32 i;
    u8 *r;

    base = dst->base;
    dst->base = base + src->base;
    r = dst->rec + dst->n * 0x18;
    if (dst->n != 0 && *(u16 *)(r - 0x16) == 0xFFFF) {
        r -= 0x18;
        dst->n--;
    }
    for (i = 0; i < src->n; i++, r += 0x18) {
        flMemcpy(r, src->rec + i * 0x18, 0x18);
        if (*(u16 *)(r + 2) != 0xFFFF) {
            *(u16 *)(r + 2) += base;
        }
    }
    dst->n += src->n;
    return 0;
}

/* Reads a subtitle file's header into t: where its lists start (the place kept at byte 32, 0x20), then it steps past
   the file's groups of lists to the number of subtitle records and the records themselves (56 bytes, 0x38, each).
   Always answers 0. MovieSubtitles_Start runs it on each file it loads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 SubtitlePack_ReadHeader(u8 *file, PackTable *t) {
    s32 n;
    s32 i;
    s32 j;
    s32 v;

    t->base = *(s32 *)(file + 0x20);
    n = *(s32 *)(file + 0x24);
    file += 0x28;
    file += (n << 4) & ~3;
    /* Skip the chunk lists: each block has two, of 0x38 bytes an entry. */
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < 2; j++) {
            v = *(s32 *)file;
            file += 4;
            file += (v * 0x38) & ~3;
        }
    }
    t->n = *(s32 *)file;
    t->rec = file + 4;
    return 0;
}
#ifdef VERSION_F2_US
/* The US build has an empty function here.
   Games: File 2 only.
   Versions: The USA release only. */
void MovieSubtitles_RunFrame(void) {
}
#else

/* Once a frame while a COLLECTION movie plays: when the movie's frame count reaches the next record's time, it shows
   that record's lines for the record's length, at the places the list D_002496A0 gives; after the last record it lets
   the last lines stay twice as long, then clears them. unk22D4 1 and 2 are the other way of timing text
   (start_timed_text). MovieSubtitles_Tick runs it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese; not in the USA release. */
void MovieSubtitles_RunFrame(void) {
    SubtitleRec *r = (SubtitleRec *)gCollectionWork->unk22D4;
    u16 time;
    u16 now;
    s32 count;
    s32 i;
    s32 *tab;
    u8 *file;
    s32 **entry;

    /* Timed text: start it once (1), then run it each frame (2). */
    if ((s32)r == 1) {
        func_001C2920();
        gCollectionWork->unk22D4 = 2;
        return;
    }
    if ((s32)r == 2) {
        advance_queued_text_lifetimes();
        TimedText_Update();
        return;
    }
    if (r != NULL) {
        now = gCollectionWork->unk22E0;
        time = r->time;
        /* At the half rate both counts are halved, so they still meet. */
        if (gOptionsHalfRate[0] != 0) {
            time >>= 1;
            now >>= 1;
        }
        if (time == now) {
            file = (u8 *)gCollectionWork->subtitleFile;
            tab = (s32 *)(file + 4);
            memset(gCollectionWork->unk22C0, 0, 0x14);
            /* Show the record's lines (the text file's entry r->line), each a message for the record's length. */
            if (*tab != 0) {
                if (gOptionsHalfRate[0] != 0) {
                    gCollectionWork->noticeFrames = r->frames / 2;
                } else {
                    gCollectionWork->noticeFrames = r->frames;
                }
                gCollectionWork->subtitleLine = r->line;
                gCollectionWork->lineTexts = (s32)(file + tab[gCollectionWork->subtitleLine * 2]);
                count = tab[gCollectionWork->subtitleLine * 2 + 1];
#ifdef VERSION_F2_PAL
                entry = &D_002496A0[count];
#else
                entry = &D_002496A0[count] - 1;
#endif
                for (i = 0; i < count; i++) {
                    create_text_message_unless_suppressed(0, 0, (u8 *)SUB_ENTRY + i * 0x16,
                                                          gCollectionWork->noticeFrames, 0x18,
                                                          file + ((s32 *)gCollectionWork->lineTexts)[i]);
                }
            }
            r++;
            /* The last record: keep its lines twice as long. */
            if (r->time == 0xFFFF) {
                if (gCollectionWork->noticeFrames != 0) {
                    gCollectionWork->noticeFrames *= 2;
                }
                r = NULL;
            }
        }
        gCollectionWork->unk22D4 = (s32)r;
    }
    /* No more records: count down, then clear the lines. */
    if (r == NULL) {
        if (gCollectionWork->noticeFrames != 0) {
            gCollectionWork->noticeFrames--;
        }
        if (gCollectionWork->noticeFrames == 0) {
            clear_message_queue();
            unregister_render_callback(draw_queued_messages);
        }
    } else {
        advance_queued_text_lifetimes();
    }
}
#endif
#ifdef VERSION_F2_PAL
extern u8 gOptionsPictureRate[], D_0034363F[];

/* Once a frame: counts frames (two at 30 fps) and runs the notice's timer, a second time when PAL plays at
   60 Hz.
   PAL File 2 only.
   Games: File 2 only.
   Versions: The PAL release only. */
void MovieSubtitles_Tick(void) {
    u8 *note;

    note = gCollectionWork->unk22C0;
    gCollectionWork->unk22E0 += 1 << gOptions.halfRate;
    MovieSubtitles_RunFrame();
    if (*(s16 *)(note + 8) != 0) {
        --*(s16 *)(note + 8);
        if (*(s16 *)(note + 8) <= 0) {
            *(s16 *)(note + 8) = 0;
            *(s32 *)(note + 0x10) = 0;
        }
    }
    if (gOptionsPictureRate[0] == 1 && D_0034363F[0] == 4) {
        gCollectionWork->unk22E0 += 1 << gOptions.halfRate;
        MovieSubtitles_RunFrame();
        if (*(s16 *)(note + 8) != 0) {
            --*(s16 *)(note + 8);
            if (*(s16 *)(note + 8) <= 0) {
                *(s16 *)(note + 8) = 0;
                *(s32 *)(note + 0x10) = 0;
            }
        }
    }
}
#else

/* Once a frame while a COLLECTION movie plays: counts the movie's frames (two a frame at the half rate, so it counts 60
   a second either way), runs the subtitles, and counts down the frames left on the notice (unk22C0's notice: a line
   shown for a set time, its frames left in noticeFrames). Shop_PlayMovie runs it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese; not in the PAL release. */
void MovieSubtitles_Tick(void) {
    u8 *note;

    if (gOptions.halfRate != 0) {
        gCollectionWork->unk22E0 += 2;
    } else {
        gCollectionWork->unk22E0 += 1;
    }
    MovieSubtitles_RunFrame();
    note = gCollectionWork->unk22C0;
    if (*(s16 *)(note + 8) != 0) {
        if (--*(s16 *)(note + 8) <= 0) {
            *(s16 *)(note + 8) = 0;
            *(s32 *)(note + 0x10) = 0;
        }
    }
}
#endif

/* Draws the card message box, a box on the title menu that shows lines of the quit question's texts: its 15 picture
   pieces (from loaded picture 12, 0xC), then three lines of text at x 100, y 330 in screen pixels (size 20): lines 7 to
   9 of the quit question's texts when the box's kind (unkC) is 0, else lines 10 to 12. Runs every frame while the box
   shows; the title menu's parts draw it (Title_DrawMenuParts).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void CardMessageBox_Draw(CardMsgWork *w) {
    s32 tex;
    SpriteBox s;
    char **msg;
    s32 i;
    SpriteBox *p;

    tex = rescache_lookup_current(0xC);
    if (tex != 0) {
        begin_render_pass_once();
        flSetRenderState(RS_BLEND_OP, 0);
        flSetRenderState(RS_ALPHA_TEST, 5);
        flSetRenderState(RS_ALPHA_REF, 0);
        flSetRenderState(RS_TEX_FILTER, 0);
        flSetRenderState(RS_ZWRITE, 0);
        flReloadTexture(1, &tex);
        flSetRenderState(RS_TEXTURE, tex);
        set_blend_mode(4, 5);
        for (p = D_00568AE0, i = 0; i < 15; i++) {
            s = *p;
            p++;
            s.u1 += s.u0;
            s.v1 += s.v0;
            Sprite2D_DrawTexRectScreen(&s);
        }
    }
    set_font_square_size(0x14);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    set_active_font_cursor_xy(0x64, 0x14A);
    msg = QuitConfirm_GetText();
    if (w->unkC == 0) {
        draw_text_at_cursor(msg[7]);
        draw_text_at_cursor(msg[8]);
        draw_text_at_cursor(msg[9]);
    } else {
        draw_text_at_cursor(msg[10]);
        draw_text_at_cursor(msg[11]);
        draw_text_at_cursor(msg[12]);
    }
}
