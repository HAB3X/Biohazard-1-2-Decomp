// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | menus > collection > collection_f2.c */
/* DEMO.BIN, File 2 only: the Collection menu ("COLLECTION MENU", "DATA CONVERT") and the two screens it opens on a
   picked entry. Start with Collection_RunTask, which sets the menu up (Collection_Start) and then runs the screen the
   mode names: 0 nothing, 1 the list (Shop_CountPoints, in the list files), 2 the pictures (CollectionPictures_Run),
   3 the 3D preview (CollectionPreview_Run) and 4 to 6 three more screens (CollectionScreen4_Run to
   CollectionScreen6_Run).
   CollectionChoice_RunTask is the earlier choice screen. Unlocks and subtitles are in collection_unlocks_f2.c and
   collection_subtitles_f2.c. */
#include "common.h"
#include "capcom/render_state.h"
#include "options.h"
#include "collection.h"
#include "demoui.h"
#include "object.h"
#include "collection_f2.h"
#include "game_setup.h"
#include "mcjob.h"
#include "engine_memory_cards_decls.h"
#include "engine_sound_decls.h"
#include "engine_starting_up_decls.h"
#include "menus_collection_decls.h"
#include "menus_collection_types.h"
#include "src/engine/memory_cards/save_work.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "capcom/mem_util.h"
#include "menus_collection_f2_decls.h"
#include "menus_inventory_map_and_files_decls.h"
#include "shared_decls.h"

/* Used by the US and PAL code below only. */
s32 free_image_buffer(void);
extern char **gMovieHelpByLanguage[];
extern char **gPictureHelpByLanguage[];
extern s32 *gTitleWorkWords[];      /* the title's work; its pictures start at 0x10 */
void load_demo_common_pictures(s32 *tex);
void load_demo_common_texture(void);
void load_eighth_font_into_own_block(s32 n);
void load_overlay_4_or_6(s32 n);
char *localize_file_name(char *name);
void reserve_image_buffer(void);
char *strcpy(char *dst, const char *src);

char D_0056C030[] = "%sdm%03d.bin";       /* a path format */
/* File 2's gOptions (Options) at 0x5C; include/options.h lacks File 2's layout */
extern s32 gShopPoints[];
char D_0056B9C8[] = "COLLECTION";       /* "COLLECTION" */
char D_0056BC60[] = "COLLECTION MENU";       /* "COLLECTION MENU" */
char D_0056BC70[] = "DATA CONVERT";       /* "DATA CONVERT" */

u32 Vram_AllocBlock(u32 size);

void release_assets_by_key_range(s32 id, s32 n);
void stop_three_stream_channels(void);
void release_vram_block(u16 id);
void flPS2ReleaseSystemMemory(void *p);
void CollectionPreview_Draw(void);
void CollectionPictures_Draw(void);
void CollectionFrame_Draw(s32 x, s32 y, s32 w, s32 h);
void CollectionPicture_DrawPackets(void);

/* The unlockable list of the second screen. */
UnlockItem D_00565450[14] = {
    { 1, 0, 0, 0 },
    { 1, 1, 1, 1 },
    { 1, 2, 2, 2 },
    { 1, 3, 3, 3 },
    { 1, 4, 4, 4 },
    { 1, 5, 5, 5 },
    { 1, 6, 6, 6 },
    { 1, 7, 7, 7 },
    { 1, 8, 8, 8 },
    { 1, 9, 9, 9 },
    { 1, 10, 10, 10 },
    { 1, 11, 11, 11 },
    { 1, 12, 12, 12 },
    { 1, 13, 13, 13 },
};





SpriteBox D_00568AE0[15] = {
    { 68, 312, 32, 32, 0xFFFFFFFFU, 64, 192, 32, 32 },
    { 540, 312, 32, 32, 0xFFFFFFFFU, 96, 192, 32, 32 },
    { 68, 376, 32, 32, 0xFFFFFFFFU, 64, 256, 32, 32 },
    { 540, 376, 32, 32, 0xFFFFFFFFU, 96, 256, 32, 32 },
    { 76, 344, 488, 32, 0xFFFFFFFFU, 74, 224, 16, 32 },
    { 100, 312, 440, 32, 0xFFFFFFFFU, 88, 192, 16, 32 },
    { 100, 376, 440, 32, 0xFFFFFFFFU, 88, 256, 16, 32 },
    { 68, 312, 32, 32, 0xFFFFFFFFU, 0, 192, 32, 32 },
    { 540, 312, 32, 32, 0xFFFFFFFFU, 32, 192, 32, 32 },
    { 68, 376, 32, 32, 0xFFFFFFFFU, 0, 256, 32, 32 },
    { 540, 376, 32, 32, 0xFFFFFFFFU, 32, 256, 32, 32 },
    { 68, 344, 32, 32, 0xFFFFFFFFU, 0, 224, 32, 16 },
    { 540, 344, 32, 32, 0xFFFFFFFFU, 32, 224, 32, 16 },
    { 100, 312, 440, 32, 0xFFFFFFFFU, 24, 192, 16, 32 },
    { 100, 376, 440, 32, 0xFFFFFFFFU, 24, 256, 16, 32 },
};
char D_0056C050[] = "dm%02d%02d%c.bin";       /* the subtitle file's path format */
/* A packed table being appended to (24-byte records, their offsets relative to its base). */

void CollectionPreview_Leave(void *w);
void CollectionPictures_Leave();
extern u32 flPs2VIF1Control[];
s32 flPS2DmaAddQueue(u32 entry, void *q);
s32 flPS2DmaWait(void);
s32 measure_text_width(char *s);
void *open_archive_member_by_name(char *name, s32 mode);
s32 ADXF_GetFsizeSct(void *adxf);
s32 ADXF_ReadNw(void *adxf, s32 sectors, void *buf);
s32 ADXF_GetStat(void *adxf);
void ADXF_Close(void *adxf);

char D_0056BC50[] = "GALLERY.DAT";
u32 flPS2GetSystemBuffAdrs(void *handle);

/* Starts File 2's COLLECTION menu in the task's memory: first the shop's pictures and work area, then the COLLECTION's
   own (gCollectionWork) with its areas of drawing orders, then the list file (the list of entries, pictures and files
   the menu offers), with the lists its header asks for laid out after it; then the file loads. First it sets the game
   to 60 frames a second (Options_SetFrameWait(0)); the rest of the game runs at 30. Collection_RunTask runs it when the
   player opens the COLLECTION.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Collection_Start(u8 *w) {
    u8 *buf;
    u32 queue;
    s32 size;
#ifdef VERSION_F2_PAL
    char *name;
#endif

    Options_SetFrameWait(0);
    /* The shop's pictures, then the shop's work and the COLLECTION's own. */
    Collection_LoadPictures();
    gShopWork = (ShopWork *)w;
    memset(gShopWork, 0, sizeof(ShopWork));
    gCollectionWork = (CollectionWork *)(w + 0xB40);
    memset(gCollectionWork, 0, sizeof(CollectionWork));
    gCollectionWork->memory = flPS2GetSystemMemoryHandle(0x38283F, 1);
    gCollectionWork->pics = (CollectionPic *)((flPS2GetSystemBuffAdrs(gCollectionWork->memory) + 0x3F) & ~0x3F);
    /* Seven picture places in. Code note: added as a number, as in the original. */
    gCollectionWork->readBuffer = (u8 *)((u32)gCollectionWork->pics + 7 * sizeof(CollectionPic));
    queue = (u32)(w + 0xB40 + sizeof(CollectionWork) + 0x3F) & ~0x3F;
#ifdef VERSION_F2_PAL
    gCollectionWork->queue[0] = queue;
    gCollectionWork->queue[1] = queue + 0x240;
    name = localize_file_name(D_0056BC50);
    buf = (u8 *)((queue + 0x4BF) & ~0x3F);
    gCollectionWork->listFile = (u32 *)buf;
    size = gfx_decode_image_dispatch(name, gCollectionWork->listFile, 0x10001, 0);
#else
    buf = (u8 *)((queue + 0x4BF) & ~0x3F);
    gCollectionWork->queue[0] = queue;
    gCollectionWork->queue[1] = queue + 0x240;
    gCollectionWork->listFile = (u32 *)buf;
    size = gfx_decode_image_dispatch(D_0056BC50, gCollectionWork->listFile, 0x10001, 0);
#endif
    if (size != 0) {
        u8 *p = (u8 *)gCollectionWork->listFile;   /* the header, then the lists */

        gCollectionWork->unk2248 = (CollectionEntry *)(p + ((u32 *)p)[0]);
        gCollectionWork->entryCount = ((u32 *)p)[1];
        gCollectionWork->unk2250 = (CollectionFile *)((u8 *)gCollectionWork->listFile + ((u32 *)p)[2]);
        gCollectionWork->unk2254 = ((u32 *)p)[3];
        gCollectionWork->unk2258 = (CollectionRow *)((u8 *)gCollectionWork->listFile + ((u32 *)p)[4]);
        gCollectionWork->unk225C = ((u32 *)p)[5];
        gCollectionWork->unk2260 = (CollectionRow *)((u8 *)gCollectionWork->listFile + ((u32 *)p)[6]);
        gCollectionWork->unk2264 = ((u32 *)p)[7];
        gCollectionWork->unk2268 = (CollectionRow *)((u8 *)gCollectionWork->listFile + ((u32 *)p)[8]);
        gCollectionWork->unk226C = ((u32 *)p)[9];
        p = (u8 *)gCollectionWork->listFile + size;
        gCollectionWork->unk2274 = p;
        p += gCollectionWork->entryCount;
        gCollectionWork->unk2278 = p;
        p += gCollectionWork->unk2254;
        gCollectionWork->unk2288 = p;
        p += gCollectionWork->entryCount;
        gCollectionWork->unk228C = p;
        p += gCollectionWork->unk2254;
        gCollectionWork->unk229C = p;
        p += gCollectionWork->entryCount;
        gCollectionWork->unk22A0 = p;
        p += gCollectionWork->unk2254;
        buf = (u8 *)(((u32)p + 0x3F) & ~0x3F);
        gCollectionWork->loadBuffer = buf;
        buf += 0x100000;        /* the load buffer's size */
        Collection_BuffersReadyHook();
    }
    gCollectionWork->subtitleRecords = gCollectionWork->loadBuffer;
    gCollectionWork->subtitleFile = (s32 *)((u32)gCollectionWork->subtitleRecords + 0x8000);
    gCollectionWork->workEnd = buf - (w + 0xB40);
    initialize_model_part_record_arena(0x400);
    gCollectionWork->motionLoaded = 0;
    Viewer_Start(0);
    load_font_and_start_text_list(7);
    start_message_queue();
}

SpriteBox D_005685E0[15] = {
    { 68, 276, 32, 32, 0xFFFFFFFFU, 64, 192, 32, 32 },
    { 540, 276, 32, 32, 0xFFFFFFFFU, 96, 192, 32, 32 },
    { 68, 340, 32, 32, 0xFFFFFFFFU, 64, 256, 32, 32 },
    { 540, 340, 32, 32, 0xFFFFFFFFU, 96, 256, 32, 32 },
    { 76, 308, 488, 32, 0xFFFFFFFFU, 74, 224, 16, 32 },
    { 100, 276, 440, 32, 0xFFFFFFFFU, 88, 192, 16, 32 },
    { 100, 340, 440, 32, 0xFFFFFFFFU, 88, 256, 16, 32 },
    { 68, 276, 32, 32, 0xFFFFFFFFU, 0, 192, 32, 32 },
    { 540, 276, 32, 32, 0xFFFFFFFFU, 32, 192, 32, 32 },
    { 68, 340, 32, 32, 0xFFFFFFFFU, 0, 256, 32, 32 },
    { 540, 340, 32, 32, 0xFFFFFFFFU, 32, 256, 32, 32 },
    { 68, 308, 32, 32, 0xFFFFFFFFU, 0, 224, 32, 16 },
    { 540, 308, 32, 32, 0xFFFFFFFFU, 32, 224, 32, 16 },
    { 100, 276, 440, 32, 0xFFFFFFFFU, 24, 192, 16, 32 },
    { 100, 340, 440, 32, 0xFFFFFFFFU, 24, 256, 16, 32 },
};
char **SaveConfirm_GetText(void);
void Layout_DrawSpritesOwnTex(void *items, void *font, s32 n, u32 color);

/* The COLLECTION choice screen: its title and two entries (the one not picked is greyed), the frame and the centred
   heading, then the four lines about the picked entry. In the task's card steps (4 and 5, while the memory card screens
   are up) it leaves out the frame and the lines. Runs every frame of the choice screen.
   Name: worked out from what it does.

   Code note: the order of the locals follows the original.
   Games: File 2 only.
   Versions: Japanese. */
void CollectionChoice_Draw(void) {
    /* Code note: the order of the locals follows the original. */
    s32 y;
    s8 *o;
    s32 i;
    s32 tex;
    char **lines;
    CollectionWork *w;
    char **msg;
    SpriteBox *p;
    SpriteBox s;

    Layout_DrawSpritesOwnTex(D_00568570, D_00568530, 5, -1);
    w = gCollectionWork;
    o = w->unk22B0;
    if (o == NULL || !((u32)(o[2] - 4) <= 1)) {
        if (w->sel == 0) {
            Layout_DrawSpritesOwnTex(D_005685B6, D_00568530, 1, -1);
            Layout_DrawSpritesOwnTex(D_005685C4, D_00568530, 1, 0xFF505050);
        } else {
            Layout_DrawSpritesOwnTex(D_005685B6, D_00568530, 1, 0xFF505050);
            Layout_DrawSpritesOwnTex(D_005685C4, D_00568530, 1, -1);
        }
        tex = rescache_lookup_current(0xC);
        if (tex != 0) {
            flSetRenderState(RS_BLEND_OP, 0);
            flSetRenderState(RS_ALPHA_TEST, 5);
            flSetRenderState(RS_ALPHA_REF, 0);
            flSetRenderState(RS_TEX_FILTER, 0);
            flSetRenderState(RS_ZWRITE, 0);
            flReloadTexture(1, &tex);
            flSetRenderState(RS_TEXTURE, tex);
            set_blend_mode(4, 5);
            for (p = D_005685E0, i = 0; i < 15; i++) {
                s = *p;
                p++;
                s.u1 += s.u0;
                s.v1 += s.v0;
                Sprite2D_DrawTexRectScreen(&s);
            }
        }
    }
    msg = SaveConfirm_GetText();
    set_active_font_draw_order(-2);
    set_font_square_size(0x18);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    {
        s32 chars = measure_text_width(msg[4]);     /* Code note: kept in a local, as in the original */

        set_active_font_cursor_xy((0x280 - chars * 12) / 2, 0x32);
    }
    draw_text_at_cursor(msg[4]);
    o = gCollectionWork->unk22B0;
    if (o != NULL && (o[2] == 4 || o[2] == 5)) {
        return;
    }
    y = JP_WEST_F2(0x130, 0x125);
    set_active_font_packed_rgba(0x80008080);
    set_font_square_size(0x14);
    lines = gCollectionWork->sel == 0 ? &msg[5] : &msg[9];
    for (i = 0; i < 4; i++, y += 0x16) {
        set_active_font_cursor_xy(JP_WEST_F2(0x74, 0x88), y);
        draw_text_at_cursor(*lines++);
    }
}

extern f32 gMenuBgScrollX, gMenuBgScrollY;      /* the background's scroll */
extern f32 D_00249198, D_002491EC;      /* its speeds */
s32 SaveScreen_RunF2(void);
void Collection_ReturnToMainMenu(s32 w);      /* (title_screen/own1_f2.c; the task's address) */
void CollectionChoice_Draw(void);

/* The task of the choice screen (COLLECTION or DATA CONVERT): fades in and waits for a choice. Up and down (the menu
   bits 0x1 and 0x2) move between the two; confirm opens the memory card screens for the choice and then comes back to
   the choice; cancel fades out (20 frames, a third of a second at the COLLECTION's 60 a second) and goes back to the
   main menu. For DATA CONVERT, a card that checks out also opens the save screen before coming back. The background
   scrolls once set up. The main menu starts it when the player picks COLLECTION.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void CollectionChoice_RunTask(s8 *w) {
    if (w[2] != 0) {
        gCollectionWork->unk22B0 = w;
        gMenuBgScrollX += D_00249198;
        if (gMenuBgScrollX >= 512.0f) {
            gMenuBgScrollX -= 512.0f;
        }
        gMenuBgScrollY += D_002491EC;
        if (gMenuBgScrollY >= 512.0f) {
            gMenuBgScrollY -= 512.0f;
        }
    }
    switch (w[2]) {
    case 0:
        /* Step 0: load the font, clear the work and fade in. */
        load_font_and_start_text_list(7);
        gCollectionWork = (CollectionWork *)(w + 0x228);
        memset(gCollectionWork, 0, sizeof(CollectionWork));
        register_unique_render_callback_up(draw_scrolling_menu_background);
        register_unique_render_callback_up(CollectionChoice_Draw);
        AreaFade_Start(8);
        gCollectionWork->unk22B0 = w;
        gCollectionWork->waitFrames = 0x14;
        w[2]++;
        break;
    case 1:
        if (--gCollectionWork->waitFrames == 0) {
            w[2]++;
        }
        break;
    case 2: {
        /* Step 2: up and down pick; confirm goes on to the card screens; cancel fades out and leaves. */
        u16 pad = *(u16 *)(w + 0x58);

        if ((pad & 1) && gCollectionWork->sel != 0) {
            request_bank_twelve_sound_by_event(2);
            gCollectionWork->sel = 0;
        } else if ((pad & 2) && gCollectionWork->sel == 0) {
            request_bank_twelve_sound_by_event(2);
            gCollectionWork->sel = 1;
        } else {
            u16 hit = *(u16 *)(w + 0x52);

            if (hit & PAD_OK) {
                request_bank_twelve_sound_by_event(4);
                w[2]++;
            } else if (hit & PAD_BACK) {
                request_bank_twelve_sound_by_event(1);
                AreaFade_Start(7);
                gCollectionWork->waitFrames = 0x14;
                w[2] = JP_PAL_F2(0x63, 0x5A);
            }
        }
        break;
    }
    case 3:
        /* Steps 3-5: the memory card screen; for DATA CONVERT a good card then opens the save; then back to the
           choice. */
        if (gCollectionWork->sel == 0) {
            Card_SetUpScreenF2(5, 1);
        } else {
            Card_SetUpScreenF2(5, 2);
        }
        w[2]++;
        break;
    case 4:
        if (SaveScreen_RunF2() == 0) {
            if (gCollectionWork->sel == 1 && McActResult() >= 0) {
                Card_SetUpScreenF2(1, 1);
                w[2]++;
            } else {
                gCollectionWork->waitFrames = 5;
                w[2] = 1;
            }
        }
        break;
    case 5:
        if (SaveScreen_RunF2() == 0) {
            gCollectionWork->waitFrames = 5;
            w[2] = 1;
        }
        break;
#ifdef VERSION_F2_PAL
    case 0x5A:
        if (--gCollectionWork->waitFrames <= 0) {
            gCollectionWork->waitFrames = 5;
            w[2] = 0x63;
            unregister_render_callback(draw_scrolling_menu_background);
            unregister_render_callback(CollectionChoice_Draw);
        }
        break;
#endif
    case 0x63:
        /* Step 0x63: back to the main menu. */
        if (--gCollectionWork->waitFrames == 0) {
            Collection_ReturnToMainMenu((s32)w);
        }
        break;
    }
}

void Collection_PumpFileRequest(void);
void Collection_Close(void);
void Collection_ReturnToList(u8 *w);
void Collection_Start(u8 *w);
void Shop_CountPoints(s8 *w);      /* (the screens: some take no argument) */
void CollectionPictures_Run(s8 *w);
void CollectionPreview_Run(s8 *w);
void CollectionScreen4_Run(s8 *w);
void CollectionScreen5_Run(s8 *w);
void CollectionScreen6_Run(s8 *w);

/* The COLLECTION's task: loads the shop's sound bank (func_001DAC90) and sets the menu's work up, waits until the task
   is ready before going to the list (Collection_ReturnToList), then runs the screen the mode picks with the pad's
   buttons; on leaving it puts the front end's sound bank back (func_001DAC60) and returns to the main menu. The
   background scrolls once set up. It runs every frame while the COLLECTION is open.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Collection_RunTask(s8 *w) {
    if (w[2] != 0) {
        gCollectionWork->unk22B0 = w;
        gMenuBgScrollX += D_00249198;
        if (gMenuBgScrollX >= 512.0f) {
            gMenuBgScrollX -= 512.0f;
        }
        gMenuBgScrollY += D_002491EC;
        if (gMenuBgScrollY >= 512.0f) {
            gMenuBgScrollY -= 512.0f;
        }
    }
    switch (w[2]) {
#ifndef VERSION_F2_PAL
    default:
        return;
#endif
    case 0:
#ifdef VERSION_F2_PAL
        free_image_buffer();
#endif
        /* Step 0: set the menu up. */
        func_001DAC90();
        clear_voice_archive_slot_bytes();
        Collection_Start((u8 *)w + 0x228);
        register_unique_render_callback_up(draw_scrolling_menu_background);
        w[2]++;
        break;
    case 1:
        /* Step 1: wait until the task is ready, then open the list. */
        gCollectionWork->pressed = *(u16 *)(w + 0x58);
        gCollectionWork->held = *(u16 *)(w + 0x56);
        gCollectionWork->unk38 = *(u16 *)(w + 0x5A);
        if (*(s32 *)(w + 0x68) == 0) {
            Collection_ReturnToList((u8 *)w);
        }
        break;
    case 2:
        /* Step 2: run the screen the mode names: 1 the shop's list, 2 the pictures, 3 the 3D preview, 4-6 the other
           screens. */
        gCollectionWork->pressed = *(u16 *)(w + 0x58);
        gCollectionWork->held = *(u16 *)(w + 0x56);
        gCollectionWork->unk38 = *(u16 *)(w + 0x5A);
        switch (gCollectionWork->mode) {
        case 0:
            break;
        case 1:
            Shop_CountPoints(w);
            break;
        case 2:
            CollectionPictures_Run(w);
            break;
        case 3:
            CollectionPreview_Run(w);
            break;
        case 4:
            CollectionScreen4_Run(w);
            break;
        case 5:
            CollectionScreen5_Run(w);
            break;
        case 6:
            CollectionScreen6_Run(w);
            break;
        }
        Collection_PumpFileRequest();
        break;
    case 3:
        break;
#ifdef VERSION_F2_PAL
    case 4:
    case 5:
        w[2]++;
        break;
    case 6:
        clear_frame_callbacks();
        unregister_render_callback(draw_scrolling_menu_background);
        w[2]++;
        break;
    case 7:
        w[2]++;
        break;
    case 8:
        load_eighth_font_into_own_block(6);
        func_001DAC60();
        Collection_Close();
        release_common_ui_keys_1_to_6();
        reserve_image_buffer();
        load_overlay_4_or_6(1);
        load_demo_common_texture();
        load_demo_common_pictures(gTitleWorkWords[0] + 4);
#else
    case 4:
        /* Step 4: leave: back to font 6, close the menu and go back to the main menu. */
        load_font_and_start_text_list(6);
        func_001DAC60();
        unregister_render_callback(draw_scrolling_menu_background);
        Collection_Close();
#endif
        return_to_main_menu(w);
        break;
    }
}

/* Asks the COLLECTION to shut down: clears the per-frame drawing jobs (clear_frame_callbacks), moves the task on to its
   leaving step (4) and loads font 6. Runs when the player leaves the shop list (Shop_ApplyAndLeave).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Collection_RequestExit(void) {
    clear_frame_callbacks();
    ((s8 *)gCollectionWork->unk22B0)[2] = 4;
    load_font_and_start_text_list(6);
}

/* Moves the COLLECTION to its picture screen (mode 2) with the given entry and takes the list's two drawing jobs off
   the jobs run each frame. Runs when the player picks a picture entry in the shop list.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void CollectionPictures_Enter(s32 sel) {
    gCollectionWork->mode = 2;
    gCollectionWork->step = 0;
    gCollectionWork->sel = sel;
    unregister_render_callback(draw_scrolling_menu_background);
    unregister_render_callback(Shop_DrawScreen);
}

/* Moves the collection menu to mode 3 with the given selection.
   Runs when the player picks an entry with a 3D preview in the shop list.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void CollectionPreview_Enter(s32 sel) {
    gCollectionWork->mode = 3;
    gCollectionWork->step = 0;
    gCollectionWork->sel = sel;
}

/* Goes back to the list screen (mode 1, nothing picked) and moves the task back to its screen-running step (2). Runs
   when the player leaves the picture or preview screen.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Collection_ReturnToList(u8 *w) {
    w[2] = 2;
    gCollectionWork->mode = 1;
    gCollectionWork->step = 0;
    gCollectionWork->sel = 0;
}

/* Draws the small title above the two choices (D_0056BC60 picks its text) and the two plain lines COLLECTION and DATA
   CONVERT, the picked one lit; CollectionChoice_Draw draws the full choice screen with its pictures. Called by the shop
   list as it closes.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void CollectionChoice_DrawText(void) {
    set_active_font_draw_order(-2);
    set_font_square_size(0x18);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808000);
    set_active_font_cursor_xy(0x40, 0x20);
    draw_text_at_cursor(D_0056BC60);
    set_font_square_size(0x10);
    set_active_font_cursor_xy(0x40, 0x38);
    if (gCollectionWork->sel == 0) {
        set_active_font_packed_rgba(0x80008080);
    } else {
        set_active_font_packed_rgba(0x80808080);
    }
    draw_text_at_cursor(D_0056B9C8);
    set_active_font_cursor_xy(0x40, 0x48);
    if (gCollectionWork->sel == 1) {
        set_active_font_packed_rgba(0x80008080);
    } else {
        set_active_font_packed_rgba(0x80808080);
    }
    draw_text_at_cursor(D_0056BC70);
}

/* Sets up the picture screen's work area: clears its counters and takes about 520 KB (0x82000 bytes) of graphics memory
   for the picture. Runs when the picture screen opens.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void CollectionPictures_Setup(void) {
    gCollectionWork->unk54 = 0;
    gCollectionWork->unk50 = gCollectionWork->unk54;
    gCollectionWork->unk58 = gCollectionWork->unk54;
    gCollectionWork->unk5C = 7;
    gCollectionWork->gsMem = (u16)Vram_AllocBlock(0x82000);
    gCollectionWork->unk221C = gCollectionWork->gsMem;
    gCollectionWork->unk2220 = gCollectionWork->unk221C + 0x800;
    gCollectionWork->entries = (CollectionEntry *)gCollectionWork->unk2250;
    gCollectionWork->unk4C = gCollectionWork->unk2254;
    gCollectionWork->unk9C = 1;
    gCollectionWork->unkA0 = 0;
    gCollectionWork->zoom = 1.0f;
    gCollectionWork->shown = 1.0f;
    gCollectionWork->unk3D = 0;
    gCollectionWork->unk3C = 0;
    register_unique_render_callback_up(CollectionPictures_Draw);
}

/* L1 goes to the previous screen number and R1 to the next one; R1 wraps from 6 to 2, and L1 from 2 goes to the list
   (1). The old screen's leave routine runs first. Returns 1 when the screen changed. The picture and preview screens
   ask it every frame.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Collection_SwitchScreen(void *w) {
    s32 mode;

    if (gCollectionWork->pressed & 0x800) {
        mode = gCollectionWork->mode - 1;
        if (mode <= 0) {
            mode = 6;
        }
    } else if (gCollectionWork->pressed & 0x400) {
        mode = gCollectionWork->mode + 1;
        if (mode >= 7) {
            mode = 2;
        }
    } else {
        return 0;
    }
    switch (gCollectionWork->mode) {
    case 0:
    case 1:
        break;
    case 2:
        CollectionPictures_Leave(w);
        break;
    case 3:
        CollectionPreview_Leave(w);
        break;
    case 4:
        CollectionScreen4_Leave(w);
        break;
    case 5:
        CollectionScreen5_Leave(w);
        break;
    case 6:
        CollectionScreen6_Leave(w);
        break;
    }
    gCollectionWork->step = 0;
    gCollectionWork->mode = mode;
    return 1;
}

/* Builds the file name of entry i's picture from its name, or leaves it empty.
   Runs when the picture screen loads an entry's picture.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Collection_BuildPictureFileName(s32 i) {
    char buf[64];
    CollectionFile *e;

    gCollectionWork->name[0] = 0;
    if (i < gCollectionWork->unk4C) {
        e = (CollectionFile *)gCollectionWork->entries;
        e += i;
        if (e->name[0] != 0) {
            decode_ff_xor_message_string(e->name, buf);
            sprintf(gCollectionWork->name, D_0056BC80, buf);
#ifdef VERSION_F2_PAL
            /* pictures 97 to 116 show text */
            if (i + 1 >= 97 && i + 1 < 117) {
                strcpy(gCollectionWork->name, localize_file_name(gCollectionWork->name));
            }
#endif
        }
    }
}

/* Turns the left stick into the four direction marks the d-pad (the cross of direction buttons) uses: right 8, left 4,
   down 2, up 1, kept in gCollectionWork->stick. Called every frame by the picture and preview screens.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Collection_ReadStick(void) {
    gCollectionWork->stick = 0;
    if (D_003064FC[0][0] > 0) {
        gCollectionWork->stick |= 8;
    }
    if (D_003064FC[0][0] < 0) {
        gCollectionWork->stick |= 4;
    }
    if (D_003064FE[0][0] > 0) {
        gCollectionWork->stick |= 2;
    }
    if (D_003064FE[0][0] < 0) {
        gCollectionWork->stick |= 1;
    }
}

/* Keeps the value at v from going past max. Called every frame while the player zooms or scrolls a picture.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline void LimitHigh(f32 *v, f32 max) {
    if (!(*v <= max)) {
        *v = max;
    }
}

/* Stores x in the value v points at, but never more than max. Called every frame while the player zooms or scrolls a
   picture.
   Name: worked out from what it does.
   Code note: the helpers take the member's address, which gives the original's stores.
   Games: File 2 only.
   Versions: Japanese. */
static inline void SetCapped(f32 *v, f32 x, f32 max) {
    if (!(max <= x)) {
        *v = x;
    } else {
        *v = max;
    }
}

/* Stores x in the value v points at, but never less than min. Called every frame while the player zooms or scrolls a
   picture.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline void SetFloored(f32 *v, f32 x, f32 min) {
    if (min < x) {
        *v = x;
    } else {
        *v = min;
    }
}

/* Moves a picture's place (the value v points at) so that the picture, size dots long, still reaches edge, and no empty
   screen shows past it. Called every frame while the player zooms or scrolls a picture.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline void KeepCovered(f32 *v, f32 size, f32 edge) {
    if (size + *v < edge) {
        *v = edge - size;
    }
}

/* Takes by away from the value v points at. Called every frame while the player zooms a picture.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline void PullBack(f32 *v, f32 by) {
    *v -= by;
}

/* Zooms the picture (640 by 402 dots) from shown toward zoom about its middle, keeping it over the screen. Runs every
   frame while the player zooms a picture (the COLLECTION runs at 60 frames a second).
   Name: worked out from what it does.
   Code note: the zoom-in half ends with `return;` (not an else), which keeps the original's instruction order.
   Games: File 2 only.
   Versions: Japanese. */
void CollectionPicture_ZoomAboutCentre(void) {
    f32 d;
    f32 right;
    f32 bottom;

    if (gCollectionWork->shown < gCollectionWork->zoom) {
        d = gCollectionWork->zoom - gCollectionWork->shown;
        gCollectionWork->x += 640.0f * d / 2.0f;
        gCollectionWork->y += 402.0f * d / 2.0f;
        LimitHigh(&gCollectionWork->x, 0.0f);
        LimitHigh(&gCollectionWork->y, 22.0f);
        right = 640.0f * gCollectionWork->shown + gCollectionWork->x;
        bottom = 402.0f * gCollectionWork->shown + gCollectionWork->y;
        if (right < 640.0f) {
            PullBack(&gCollectionWork->x, right - 640.0f);
        }
        if (bottom < 425) {
            gCollectionWork->y -= bottom - 425;
        }
        return;
    }
    if (!(gCollectionWork->shown <= gCollectionWork->zoom)) {
        d = gCollectionWork->shown - gCollectionWork->zoom;
        gCollectionWork->x -= 640.0f * d / 2.0f;
        gCollectionWork->y -= 402.0f * d / 2.0f;
        KeepCovered(&gCollectionWork->x, 640.0f * gCollectionWork->shown, 640.0f);
        KeepCovered(&gCollectionWork->y, 402.0f * gCollectionWork->shown, 425);
    }
}

/* The alpha byte of a packed colour. */
#define COLOR_ALPHA(c) (((c) >> 24) & 0xFF)
#define SET_COLOR_ALPHA(c, a) ((c) = ((c) & 0xFFFFFF) | ((((a) & 0xFF) << 24) & 0xFF000000))
void CollectionPictures_Setup(void);
void Collection_BuildPictureFileName(s32 i);
void Collection_ReadStick(void);
s32 Collection_RequestFile(s32 a, s32 slot, s32 c);
s32 Collection_FileStatus(s32 slot);
s32 Collection_CancelPressed(void);
void CollectionPicture_BuildPackets(void);
void CollectionPicture_SetTint(u32 color);
void CollectionPicture_ZoomAboutCentre(void);

/* The COLLECTION's picture screen: loads the picked entry's picture and fades it in, then lets the player zoom and
   scroll it, show or hide the help (triangle, 0x200), move to the previous (L1, 0x800) or next (R1, 0x400) unlocked
   entry, or leave. Runs every frame while the picture screen is open (60 a second).
   Name: worked out from what it does.
   Code note: the two search loops share their exits by goto, as in the original.
   Games: File 2 only.
   Versions: Japanese. */
void CollectionPictures_Run(s8 *w) {
    u8 *step;

    Collection_ReadStick();
    step = &gCollectionWork->step;
    switch (*step) {
    case 0:
        /* Steps 0-2: set up and make the picked entry's picture file name (with none, start again at step 1). */
        CollectionPictures_Setup();
        gCollectionWork->step++;
        /* fallthrough */
    case 1:
        gCollectionWork->unkA0 = gCollectionWork->sel;
        gCollectionWork->step++;
        /* fallthrough */
    case 2:
        Collection_BuildPictureFileName(gCollectionWork->unkA0);
        if (gCollectionWork->name[0] == 0) {
            gCollectionWork->sel = (s16)gCollectionWork->unkA0;
            gCollectionWork->step = 1;
            break;
        }
        gCollectionWork->step++;
        /* fallthrough */
    case 3:
        /* Step 3: ask for the picture file. */
        if (Collection_RequestFile(gCollectionWork->unkA0, gCollectionWork->unk54, 0) != 0) {
            break;
        }
        gCollectionWork->step++;
        /* fallthrough */
    case 4:
        /* Step 4: wait for it, unpack it, build its draw packets, then fade it in (step 10). */
        if (Collection_FileStatus(gCollectionWork->unk54) == 0) {
            break;
        }
        lz_decompress_halfwords(gCollectionWork->dest, &gCollectionWork->pics[gCollectionWork->unk54]);
        gCollectionWork->unk3C = 0;
        CollectionPicture_BuildPackets();
        gCollectionWork->zoom = 1.0f;
        gCollectionWork->shown = 1.0f;
        gCollectionWork->x = 0.0f;
        gCollectionWork->y = 22.0f;
        gCollectionWork->step = 10;
        gCollectionWork->tint = 0x808080;
        break;
    case 5: {
        /* Step 5: looking. Cancel leaves; 0x200 hides or shows the help; the page buttons step to the previous or next
           unlocked entry; the stick zooms and scrolls. */
        s32 sel;

        if (Collection_CancelPressed() != 0) {
            request_bank_twelve_sound_by_event(7);
            CollectionPictures_Leave(w);
            Collection_ReturnToList((u8 *)w);
            break;
        }
        if (gCollectionWork->pressed & PAD_THIRD) {
            request_bank_twelve_sound_by_event(0);
            gCollectionWork->unk3D ^= 1;
        }
        sel = gCollectionWork->sel;
        if (gCollectionWork->pressed & 0x800) {
            do {
                if (sel != 0) {
                    sel--;
                } else {
                    sel = gCollectionWork->unk4C - 1;
                }
                if (sel == gCollectionWork->sel) {
                    goto check_leave;
                }
            } while (Collection_IsFlagSet(0, sel) == 0);
            gCollectionWork->unk3C = 2;
            goto load_picked;
        } else if (gCollectionWork->pressed & 0x400) {
            do {
                if (sel != gCollectionWork->unk4C - 1) {
                    sel++;
                } else {
                    sel = 0;
                }
                if (sel == gCollectionWork->sel) {
                    goto check_leave;
                }
            } while (Collection_IsFlagSet(0, sel) == 0);
            gCollectionWork->unk3C = 1;
        load_picked:
            request_bank_twelve_sound_by_event(4);
            gCollectionWork->unkA0 = sel;
            Collection_BuildPictureFileName(gCollectionWork->unkA0);
            if (gCollectionWork->name[0] == 0) {
                gCollectionWork->unk3C = 0;
                gCollectionWork->unkA0 = gCollectionWork->sel;
                goto draw;
            }
            gCollectionWork->sel = (s16)gCollectionWork->unkA0;
            gCollectionWork->step = 11;
            break;
        }
    check_leave:
        if (Collection_CancelPressed() != 0) {
            request_bank_twelve_sound_by_event(7);
            gCollectionWork->sel = (s16)gCollectionWork->unkA0;
            gCollectionWork->step = 1;
            break;
        }
        gCollectionWork->zoom = gCollectionWork->shown;
        if (gCollectionWork->stick & 1) {
            SetCapped(&gCollectionWork->shown, D_00249210 + gCollectionWork->shown, 2.0f);
            CollectionPicture_ZoomAboutCentre();
        } else if (gCollectionWork->stick & 2) {
            SetFloored(&gCollectionWork->shown, gCollectionWork->shown - D_00249210, 1.0f);
            CollectionPicture_ZoomAboutCentre();
        } else if (!(gCollectionWork->shown <= 1.0f)) {
            if (gCollectionWork->held & 8) {
                gCollectionWork->x -= 4.0f * gCollectionWork->shown;
                KeepCovered(&gCollectionWork->x, 640.0f * gCollectionWork->shown, 640.0f);
            }
            if (gCollectionWork->held & 4) {
                gCollectionWork->x += 4.0f * gCollectionWork->shown;
                LimitHigh(&gCollectionWork->x, 0.0f);
            }
            if (gCollectionWork->held & 2) {
                gCollectionWork->y -= 4.0f * gCollectionWork->shown;
                KeepCovered(&gCollectionWork->y, 402.0f * gCollectionWork->shown, 425);
            }
            if (gCollectionWork->held & 1) {
                gCollectionWork->y += 4.0f * gCollectionWork->shown;
                LimitHigh(&gCollectionWork->y, 22.0f);
            }
        }
    draw:
        CollectionPicture_SetTint(0x80808080);
        break;
    }
    case 10: {
        /* Step 10: fade the picture in. */
        u32 *color = &gCollectionWork->tint;
        u32 alpha = COLOR_ALPHA(*color);

        if (alpha == 0x80) {
            *step = 5;
        } else {
            SET_COLOR_ALPHA(*color, alpha + 8);
        }
        CollectionPicture_SetTint(gCollectionWork->tint);
        break;
    }
    case 11: {
        /* Step 11: fade it out (going to another entry, or leaving). */
        u32 *color = &gCollectionWork->tint;
        u32 alpha = COLOR_ALPHA(*color);

        if (alpha == 0) {
            *step = 3;
        } else {
            SET_COLOR_ALPHA(*color, alpha - 8);
        }
        CollectionPicture_SetTint(gCollectionWork->tint);
        break;
    }
    case 0x63:
        /* Step 0x63: leave to the list. */
        CollectionPictures_Leave(w);
        w[2] = 1;
        break;
    }
}

/* Hands the picked entry back to the list screen (the shop list shows it again), puts the list's drawing jobs back on
   the jobs run each frame and frees the picture's graphics memory. Runs when the player leaves the picture screen.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void CollectionPictures_Leave(void) {
    gShopWork->sel = gCollectionWork->sel;
    gShopWork->top = gShopWork->sel / 16 * 16;
    Shop_ReadPickedEntry(gShopWork);
    unregister_render_callback(CollectionPictures_Draw);
    register_unique_render_callback_up(draw_scrolling_menu_background);
    register_unique_render_callback_up(Shop_DrawScreen);
    gCollectionWork->step = 0;
    release_vram_block(gCollectionWork->gsMem);
    gCollectionWork->gsMem = 0;
}

/* The picture screen's drawing job (run each frame while drawing): in its steps 5, 10 and 11 it draws the picture, then
   the frame unless it is hidden (unk3D 1, the player hid the help with triangle, or 2). Runs every frame while the
   picture screen is open (60 a second).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void CollectionPictures_Draw(void) {
    switch (gCollectionWork->step) {
    case 1:
        break;
    case 5:
    case 10:
    case 11:
        CollectionPicture_DrawPackets();
        break;
    }
    if (gCollectionWork->unk3D != 2 && gCollectionWork->unk3D != 1) {
        CollectionFrame_Draw(JP_PAL_F2(0, -0x10), 0, JP_PAL_F2(0xF2, 0x102), 0x80);
    }
}

MenuBox D_005673A0[8] = {
    { { 5, 0, 1 }, 388, 278, 242, 128 },
    { { 10, 0, 1 }, 399, 291, 68, 16 },
    { { 11, 0, 1 }, 420, 311, 22, 20 },
    { { 12, 0, 1 }, 404, 333, 22, 20 },
    { { 16, 0, 1 }, 432, 333, 22, 20 },
    { { 8, 0, 1 }, 420, 357, 18, 16 },
    { { 9, 0, 1 }, 420, 379, 18, 16 },
    { { 0, 0, 0 }, 0, 0, 0, 0 },
};
MenuBox D_00567410[8] = {
    { { 5, 0, 1 }, 388, 278, 242, 128 },
    { { 10, 0, 1 }, 399, 291, 68, 16 },
    { { 15, 0, 1 }, 399, 313, 68, 16 },
    { { 11, 0, 1 }, 420, 333, 22, 20 },
    { { 12, 0, 1 }, 404, 355, 22, 20 },
    { { 16, 0, 1 }, 432, 355, 22, 20 },
    { { 8, 0, 1 }, 420, 379, 18, 16 },
    { { 9, 0, 1 }, 420, 401, 18, 16 },
};
void draw_collection_layout_spritesF2(void *items, void *font, s32 n, u32 color);

/* Draws a list of lines (it ends with an empty place, NULL) from (x, y), 22 pixels (0x16) apart. CollectionFrame_Draw
   uses it for the frame's help lines.
   Name: worked out from what it does.
   Code note: y comes before x in the list of inputs, as the original's call needs.
   Games: File 2 only.
   Versions: Japanese. */
static inline void DrawMenuLines(char **lines, s32 y, s32 x) {
    for (; *lines != NULL; lines++, y += 0x16) {
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(*lines);
    }
}

/* Draws the menu's frame at (x, y): its boxes, the background box w by h, then its help lines. Called every frame by
   the picture and preview screens.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void CollectionFrame_Draw(s32 x, s32 y, s32 w, s32 h) {
    s32 i;
    s32 n;
    char **lines;
    MenuBox *boxes;
    MenuBox b;

    if (gCollectionWork->mode == 2) {
#ifdef VERSION_F2_PAL
        lines = gPictureHelpByLanguage[gOptions.language];
#else
        lines = D_005684D0;
#endif
        boxes = D_005673A0;
        n = 7;
    } else {
#ifdef VERSION_F2_PAL
        lines = gMovieHelpByLanguage[gOptions.language];
#else
        lines = D_005684F0;
#endif
        boxes = D_00567410;
        n = 8;
    }
    for (i = 0; i < n; i++) {
        u32 color = i == 0 ? 0xB0FFFFFF : -1;

        b = *boxes++;
        b.x += x;
        b.y += y;
        if (i == 0) {
            b.w = w;
            b.h = h;
        }
        draw_collection_layout_spritesF2(&b, D_00567250, 1, color);
    }
    set_active_font_draw_order(-2);
    set_font_square_size(0x10);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    DrawMenuLines(lines, y += 0x120, x += 0x1D6);
}

MenuBox D_00567480[4] = {
    { { 0, 2, 0 }, 0, 0, 640, 100 },
    { { 0, 2, 0 }, 0, 0, 70, 448 },
    { { 0, 2, 0 }, 400, 0, 240, 448 },
    { { 0, 2, 0 }, 0, 388, 640, 60 },
};
void CollectionEntry_DrawText(void);

/* The preview screen's drawing job (CollectionPreview_Setup adds it to the jobs run each frame): the list behind it,
   black bars, in step 4 the entry's 3D parts, the arrows and, while no arrow step runs (unk3C 0), the entry's text, and
   unless hidden the frame. Runs every frame while the preview screen is open.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void CollectionPreview_Draw(void) {
    flSetRenderState(RS_ZWRITE, 0);
    draw_collection_layout_spritesF2(D_0056734A, D_00567250, 1, 0x40FFFFFF);
    Shop_DrawTitle(gShopWork);
    flSetRenderState(RS_ZWRITE, 1);
    draw_collection_layout_spritesF2(D_00567480, D_00567250, 4, 0xFF000000);
    if (gCollectionWork->step == 4) {
        Viewer_DrawCharacters();
    }
    flSetRenderState(RS_ZWRITE, 1);
    Sprite2D_FillScreenRect(0, 0);
    flSetRenderState(RS_ZWRITE, 0);
    if (gCollectionWork->unk3D != 2) {
        draw_collection_layout_spritesF2(D_00567320, D_00567250, 3, -1);
        switch (gCollectionWork->unk3C) {
        case 0:
            draw_collection_layout_spritesF2(D_00567360, D_00567250, 1, -1);
            draw_collection_layout_spritesF2(D_0056736E, D_00567250, 1, -1);
            CollectionEntry_DrawText();
            break;
        case 1:
            draw_collection_layout_spritesF2(D_00567360, D_00567250, 1, -1);
            draw_collection_layout_spritesF2(D_0056738E, D_00567250, 1, -1);
            break;
        case 2:
            draw_collection_layout_spritesF2(D_00567380, D_00567250, 1, -1);
            draw_collection_layout_spritesF2(D_0056736E, D_00567250, 1, -1);
            break;
        }
        if (gCollectionWork->unk3D != 1) {
            CollectionFrame_Draw(JP_PAL_F2(0, -0x10), 0, JP_PAL_F2(0xF2, 0x102), 0x94);
        }
    }
}

/* Sets up the preview screen's list of entries and adds its drawing job to the jobs run each frame. Runs when the
   preview screen opens.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void CollectionPreview_Setup(void) {
    gCollectionWork->entries = gCollectionWork->unk2248;
    gCollectionWork->unk4C = gCollectionWork->entryCount;
    gCollectionWork->unk9C = 1;
    gCollectionWork->unkA0 = 0;
    gCollectionWork->motion = 100;
    gCollectionWork->unk3C = 0;
    gCollectionWork->unk3D = 0;
    register_unique_render_callback_up(CollectionPreview_Draw);
}

/* CollectionPreview_Leave: closes the preview and goes back to the list it was opened from.

   What the player sees: in the Collection (the gallery of unlocked extras), the 3D preview of an entry goes away
   and the list is back, with the cursor on the entry that was last previewed.
   When the game runs it: once, when the player leaves the preview.
   In: w, not used. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void CollectionPreview_Leave(void *w) {
    /* Put the list's cursor on the entry the preview ended on (the player may have stepped to another entry). */
    gShopWork->sel = gCollectionWork->sel;
    /* The list shows 16 rows a page. Dividing by 16 drops the remainder, so this is the first row of the page the
       entry is on: 37 gives 32. */
    gShopWork->top = gShopWork->sel / 16 * 16;
    Shop_ReadPickedEntry(gShopWork);
    /* Stop drawing the preview, free its 3D models, put the background colour back, and reset the preview's step
       for next time. */
    unregister_render_callback(Viewer_DrawCharacters);
    unregister_render_callback(CollectionPreview_Draw);
    Collection_FreeModels(1);
    set_background_colour(0);
    gCollectionWork->step = 0;
}

/* CollectionPreview_LoadItems: notes which 3D models the picked Collection entry is made of.

   What the player sees: nothing yet. A Collection entry can show up to 8 models together (the preview loads them
   one at a time afterwards). The entry's row in the table gives four numbers for each model; this copies them into
   the preview's notes, one list per number (unkAC, unkB4, unkBC, unkC4; what each number is has not been worked
   out, so the lists keep their address names).
   When the game runs it: when the preview opens and each time the player steps to another entry.
   In: nothing (it reads the entry under the cursor, gCollectionWork->sel).
   Out: how many models the entry has; 0 for an entry with nothing to show.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 CollectionPreview_LoadItems(void) {
    CollectionEntry *e;     /* the picked entry's row */
    u8 *p;                  /* walks the row's numbers, four at a time */
    s32 i;
    s32 n;

    e = gCollectionWork->unk2248;
    e += gCollectionWork->sel;
    /* Empty all 8 places first (0xFF is "no model"). */
    for (i = 0; i < 8; i++) {
        gCollectionWork->unkAC[i] = 0xFF;
        gCollectionWork->unkB4[i] = 0;
        gCollectionWork->unkBC[i] = 0;
        gCollectionWork->unkC4[i] = 0;
    }
    gCollectionWork->unkA8 = 0xFF;
    /* Copy the four numbers of each of the entry's models. */
    p = e->items;
    n = e->n;
    for (i = 0; i < n; i++, p += 4) {
        gCollectionWork->unkAC[i] = p[0];
        gCollectionWork->unkB4[i] = p[1];
        gCollectionWork->unkBC[i] = p[2];
        gCollectionWork->unkC4[i] = p[3];
    }
    /* If there is anything to show: keep the count and start the one-at-a-time loading from the first model. */
    if (n != 0) {
        gCollectionWork->unk3E = n;
        gCollectionWork->unk3F = 0;
        gCollectionWork->unk10 = 0;
    }
    return n;
}

s32 CollectionPreview_LoadItems(void);
void CollectionPreview_Setup(void);
s32 Collection_CancelPressed(void);

/* The COLLECTION's preview screen: shows the picked entry's items, loading them one model at a time, then lets the
   player turn them (R2 0x40 one way, L2 0x80 the other, 0x80 of a turn each frame), show or hide the help (triangle
   0x200), move to the previous (L1) or next (R1) unlocked entry, or leave. Runs every frame while the preview screen is
   open.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void CollectionPreview_Run(s8 *w) {
    Collection_ReadStick();
    switch (gCollectionWork->step) {
    case 0:
        /* Steps 0-2: set up, wait 3 frames, and note the picked entry's models (none: step 5). */
        CollectionPreview_Setup();
        gCollectionWork->step++;
        /* fallthrough */
    case 1:
        gCollectionWork->unkA0 = gCollectionWork->sel;
        gCollectionWork->step++;
        gCollectionWork->waitFrames = 3;
        break;
    case 2:
        if (--gCollectionWork->waitFrames != 0) {
            break;
        }
        gCollectionWork->step++;
        if (CollectionPreview_LoadItems() == 0) {
            gCollectionWork->step = 5;
            break;
        }
        Viewer_Start(1);
        Collection_ResetView();
        /* fallthrough */
    case 3: {
        /* Step 3: set up its models one a frame (one not ready yet: start again at step 1). */
        /* The model being loaded. Code note: its place added as a number, as in the original. */
        DrawObjFull *o = (DrawObjFull *)((u32)gCollectionWork->objs + gCollectionWork->unk3F * sizeof(DrawObjFull));

        if (gCollectionWork->unk3F != gCollectionWork->unk3E) {
            gCollectionWork->unkA8 = gCollectionWork->unkAC[gCollectionWork->unk3F];
            gCollectionWork->unkA9[0] = gCollectionWork->unkB4[gCollectionWork->unk3F];
            gCollectionWork->unkA9[1] = gCollectionWork->unkBC[gCollectionWork->unk3F];
            gCollectionWork->unkA9[2] = gCollectionWork->unkC4[gCollectionWork->unk3F];
            if (Viewer_SetUpCharacter(o) != 0) {
                gCollectionWork->step = 1;
            } else {
                Viewer_ResetCharacter(gCollectionWork->objs);
                Viewer_PoseSkeleton(gCollectionWork->objs);
                gCollectionWork->unk3F++;
            }
            break;
        }
        gCollectionWork->step = 4;
        set_background_colour(0);
        gCollectionWork->unk3C = 0;
    }
        /* fallthrough */
    case 4: {
        /* Step 4: looking. Cancel leaves; buttons 0x40 and 0x80 turn the models; 0x200 hides or shows the help; the
           page buttons step to another unlocked entry. */
        DrawObjFull *o;
        s32 i;
        s32 sel;

        if (Collection_CancelPressed() != 0) {
            request_bank_twelve_sound_by_event(7);
            CollectionPreview_Leave(w);
            Collection_ReturnToList((u8 *)w);
            break;
        }
        o = gCollectionWork->objs;
        Viewer_UpdateCamera();
        for (i = 0; i < gCollectionWork->unk3E; i++, o++) {
            if (gCollectionWork->held & 0x40) {
                o->unk92 += 0x80;
            }
            if (gCollectionWork->held & 0x80) {
                o->unk92 -= 0x80;
            }
            Viewer_ResetCharacter(o);
            Viewer_PoseSkeleton(o);
        }
        if (gCollectionWork->pressed & PAD_THIRD) {
            gCollectionWork->unk3D ^= 1;
            request_bank_twelve_sound_by_event(0);
        }
        sel = gCollectionWork->sel;
        if (gCollectionWork->pressed & 0x800) {
            do {
                s32 *p = &gCollectionWork->sel;      /* Code note: kept over the test, as in the original */

                if (*p == 0) {
                    *p = gCollectionWork->entryCount - 1;
                } else {
                    (*p)--;
                }
                if (sel == gCollectionWork->sel) {
                    return;
                }
            } while (Collection_IsFlagSet(1, gCollectionWork->sel) == 0);
            gCollectionWork->unk3C = 2;
        }
        if (gCollectionWork->pressed & 0x400) {
            do {
                gCollectionWork->sel++;
                if (gCollectionWork->sel == gCollectionWork->entryCount) {
                    gCollectionWork->sel = 0;
                }
                if (sel == gCollectionWork->sel) {
                    return;
                }
            } while (Collection_IsFlagSet(1, gCollectionWork->sel) == 0);
            gCollectionWork->unk3C = 1;
        }
        if (sel != gCollectionWork->sel) {
            gCollectionWork->step = 1;
            Collection_FreeModels(1);
            set_background_colour(0);
            request_bank_twelve_sound_by_event(4);
        }
        break;
    }
    case 0x63:
        /* Step 0x63: leave to the list. */
        CollectionPreview_Leave(w);
        w[1] = 1;
        break;
    }
}

/* Prints the picked entry's text: it decodes the hidden (inverted) text first, and draws nothing for an empty one.
   Called every frame by the preview screen.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void CollectionEntry_DrawText(void) {
    char buf[256];
    CollectionEntry *e = gCollectionWork->entries;

    e += gCollectionWork->sel;

    if (measure_text_width(e->text) != 0) {
        set_active_font_draw_order(-2);
        set_font_square_size(0x10);
        set_active_font_palette_index(0);
        set_active_font_packed_rgba(0x80808080);
        set_active_font_cursor_xy(JP_PAL_F2(0x1A4, 0x198), 0xA0);
        decode_ff_xor_message_string(e->text, buf);
        draw_text_at_cursor(buf);
    }
}

/* Moves the waiting file request on: opens the file, reads it while the game goes on, and copies it when done; state 3
   cancels it and closes the file. Runs every frame the COLLECTION is open, so a file loads while the player looks.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Collection_PumpFileRequest(void) {
    if (gCollectionWork == NULL) {
        return;
    }
    switch (gCollectionWork->requestQueued) {
    case 0:
        break;
    case 1:
        if ((gCollectionWork->adxf = open_archive_member_by_name(gCollectionWork->name, 1)) == NULL) {
            gCollectionWork->requestQueued = 0;
            gCollectionWork->slotState[gCollectionWork->requestSlot] = 0;
            break;
        }
        gCollectionWork->sectors = ADXF_GetFsizeSct(gCollectionWork->adxf);
        ADXF_ReadNw(gCollectionWork->adxf, gCollectionWork->sectors, gCollectionWork->readBuffer);
        gCollectionWork->requestQueued = 2;
    case 2:
        if (ADXF_GetStat(gCollectionWork->adxf) == 3) {
            if (gCollectionWork->unk20F4 == 0) {
                memcpy(gCollectionWork->dest, gCollectionWork->readBuffer, gCollectionWork->sectors << 11);
            }
            gCollectionWork->slotState[gCollectionWork->requestSlot] = 2;
            gCollectionWork->requestQueued = 0;
            ADXF_Close(gCollectionWork->adxf);
            gCollectionWork->adxf = NULL;
        }
        break;
    case 3:
        if (gCollectionWork->adxf != NULL) {
            ADXF_Close(gCollectionWork->adxf);
            gCollectionWork->adxf = NULL;
            gCollectionWork->slotState[gCollectionWork->requestSlot] = 0;
        }
        gCollectionWork->requestQueued = 0;
        break;
    }
}

/* Takes the loaded picture of request place slot: its size and dots, and halves its colour list's see-through values
   (the graphics chip counts full as 128, the file as 255). Runs once a picture has loaded.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static void CollectionPicture_PrepareSlot(s32 slot) {
    CollectionPic *pic;
    u8 *p;
    s32 i;
    s32 n;

    gCollectionWork->w[slot] = 0;
    gCollectionWork->h[slot] = 0;
    gCollectionWork->pixels = NULL;
    gCollectionWork->clut = NULL;
    if (gCollectionWork->slotState[slot] == 2) {
        pic = &gCollectionWork->pics[slot];
        gCollectionWork->w[slot] = pic->w;
        gCollectionWork->h[slot] = pic->h;
        n = gCollectionWork->w[slot] * gCollectionWork->h[slot];     /* dot count; read first */
        gCollectionWork->pixels = pic->data;
        gCollectionWork->clut = gCollectionWork->pixels + n;
        p = gCollectionWork->clut;
        p += 3;                             /* Code note: written so, as in the original */
        for (i = 0; i < 256; i++, p += 4) {
            if (*p != 0) {
                if (*p == 0xFF) {
                    *p = 0x80;
                } else {
                    *p = *p >> 1;
                    if (*p == 0) {
                        *p = 1;
                    }
                }
            }
        }
    }
}

/* Sends the picture's drawing orders to the graphics chip (one of its two lists, in turn) when there are any. Runs
   every frame while a picture is shown.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void CollectionPicture_DrawPackets(void) {
    if (gCollectionWork->unk2240 != 0) {
        begin_render_pass_once();
        flSetRenderState(RS_TEX_FILTER, 0);
        flSetRenderState(RS_ALPHA_TEST, 5);
        flSetRenderState(RS_ALPHA_REF, 0);
        flSetRenderState(RS_ZWRITE, 0);
        flSetRenderState(RS_BLEND_OP, 0);
        set_blend_mode(4, 5);
        flPS2DmaAddQueue(gCollectionWork->queue[gCollectionWork->queueSide] & 0x0FFFFFFF, flPs2VIF1Control);
        flSetRenderState(RS_ZWRITE, 1);
        gCollectionWork->queueSide ^= 1;
        flPS2DmaWait();
    }
}

/* Starts a file request for request place slot (one of the places a loaded file is kept), unless one is already
   running. c 0 copies the file to the work memory when it is in, else it stays in the read area; a is kept with the
   request. Answers 0 when it started, 1 when another request is running (or the COLLECTION is not open). The picture
   and preview screens call it when they need a file.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Collection_RequestFile(s32 a, s32 slot, s32 c) {
    if (gCollectionWork == NULL) {
        return 1;
    }
    if (gCollectionWork->requestQueued != 0) {
        return 1;
    }
    gCollectionWork->dest = (u8 *)gOptionsWorkMemory[0];
    gCollectionWork->unk20F4 = c;
    gCollectionWork->unk20F8 = a;
    gCollectionWork->requestSlot = slot;
    gCollectionWork->requestQueued = 1;
    gCollectionWork->slotState[slot] = 1;
    return 0;
}

/* Returns the state of a request place's file (slot: one of the places a loaded file is kept): 0 loading, 1 loaded and
   -1 for none or unknown. Called every frame while the picture screen waits for a picture.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Collection_FileStatus(s32 slot) {
    u8 s;

    if (gCollectionWork == NULL) {
        return -1;
    }
    s = gCollectionWork->slotState[slot];
    if (s == 1) {
        return 0;
    } else if (s == 2) {
        return 1;
    } else {
        return -1;
    }
}

/* Tells whether the cancel button (the one that leaves a Collection screen) was pressed.
   Called every frame by the picture and preview screens.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Collection_CancelPressed(void) {
    if (gCollectionWork == NULL) {
        return 0;
    }
    return (gCollectionWork->pressed & PAD_BACK) != 0;
}

/* Closes the COLLECTION menu: saves the shop's points, frees its memory, the models and the pictures (from place
   0x2600, 9,728, on), stops the music streams, marks the COLLECTION closed (gCollectionWork back to none) and sets the
   game back to 30 frames a second (Options_SetFrameWait(1)). Runs when the player leaves the COLLECTION.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Collection_Close(void) {
    gShopPoints[0] = gShopWork->points;
    Collection_FreeModels(0);
    release_assets_by_key_range(0x2600, 0x10);
    if (gCollectionWork->memory != NULL) {
        flPS2ReleaseSystemMemory(gCollectionWork->memory);
    }
    gCollectionWork = NULL;
    stop_three_stream_channels();
    Options_SetFrameWait(1);
}

/* Hands back v unchanged; it changes nothing in the game. CollectionPicture_AddClutPacket passes the colour list's
   place in graphics memory through it when it sends the picture's colours.
   Code note: the call is kept because the original makes it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline s32 Identity(s32 v) {
    return v;
}

/* Writes the order for the graphics chip that sends the picture's colour list (its CLUT: 256 colours, one byte of each
   dot picks one). Runs once a picture has loaded.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
u32 *CollectionPicture_AddClutPacket(u32 *p) {
    return append_gs_image_upload_dma_packet(p, gCollectionWork->clut, Identity(gCollectionWork->unk2220), 1, 0, 0, 0,
            16, 16);
}

/* Writes the order for the graphics chip that sends the picture's dots (one byte each, a number into its colour list).
   Runs once a picture has loaded.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
u32 *CollectionPicture_AddPixelsPacket(u32 *p) {
    u32 w = gCollectionWork->w[gCollectionWork->unk54];

    return append_gs_image_upload_dma_packet(p, gCollectionWork->pixels, gCollectionWork->unk221C, w >> 6, 0x13, 0, 0,
            w,
                         gCollectionWork->h[gCollectionWork->unk54]);
}

/* Writes the picture's drawing order at p: the picture settings and one flat picture (a sprite) of it, scaled to the
   screen width, placed from the picture's own x and y and sized by its zoom, in the given colour. Returns the end of
   the order. Runs once a picture has loaded, and every frame while the player looks at it, zooms or fades it (through
   CollectionPicture_SetTint).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
u32 *CollectionPicture_AddDrawPacket(u32 *p, u32 color) {
    s32 y0;
    s32 widthBits;
    s32 n;
    f32 scale;
    s32 offY;
    s32 x;
    s32 y;
    s32 oddHeight;
    s32 x1;
    u32 height;
    s32 y1;
    s32 offX;
    u32 w;
    s32 x0;
    u32 width;
    s32 odd;
    u32 h;
    s32 heightBits;

    scale = (f32)D_00281DBC[0] / 640.0f;
    x = ((0x1000 - D_00281DBC[0]) / 2) << 4;
    y = ((0x1000 - D_00281DC0[0]) / 2) << 4;
    w = gCollectionWork->w[gCollectionWork->unk54];
    h = gCollectionWork->h[gCollectionWork->unk54];
    widthBits = 0;
    odd = 0;
    for (n = w; n >= 2; widthBits++) {
        if (odd == 0) {
            odd = n % 2;
        }
        n /= 2;
    }
    n = h;
    if (odd != 0) {
        widthBits++;
    }
    heightBits = 0;
    oddHeight = 0;
    for (; n >= 2; heightBits++) {
        if (oddHeight == 0) {
            oddHeight = n % 2;
        }
        n /= 2;
    }
    if (oddHeight != 0) {
        heightBits++;
    }
    offY = (u32)gCollectionWork->y << 4;
    height = (u32)(0.9f * ((f32)h * gCollectionWork->shown)) << 4;
    offX = (s32)((f32)(s32)((u32)gCollectionWork->x << 4) * scale);
    width = (u32)((f32)w * gCollectionWork->shown) << 4;
    width = width * scale;
    if (D_00281DB4[0] == 0) {
        offY >>= 1;
        height >>= 1;
    }
    x0 = x + offX;
    y0 = y + offY;
    x1 = x0 + width;
    y1 = y0 + height;
#ifdef VERSION_F2_PAL      /* match: PAL steps through the packet's words */
    *p++ = 0x10000008;
    *p++ = 0;
    *p++ = 0;
    *p++ = 0x51000008;
    *((u64 *)p)++ = 3 | ((u64)0x10000000 << 32);
    *((u64 *)p)++ = 0xE;
    *((u64 *)p)++ = 0;
    *((u64 *)p)++ = 0x3F;
    *((u64 *)p)++ = (u64)(u32)gCollectionWork->unk221C | ((u64)(w >> 6) << 14) | 0x1300000 |
                    ((u64)(u32)widthBits << 26) |
                    ((u64)(u32)heightBits << 30) | ((u64)4 << 32) | ((u64)(u32)gCollectionWork->unk2220 << 37) |
                    ((u64)0x20000000 << 32);
    *((u64 *)p)++ = 6;
    *((u64 *)p)++ = 0x60;
    *((u64 *)p)++ = 0x14;
    *((u64 *)p)++ = 0x8001 | ((u64)0x64000000 << 32);
    *((u64 *)p)++ = 0x535310;
    *((u64 *)p)++ = 0x156;
    *((u64 *)p)++ = color;
    *((u64 *)p)++ = 0;
    *((u64 *)p)++ = ((s64)x0 | ((s64)y0 << 16)) | ((u64)0xFFFFFFF0 << 32);
    *((u64 *)p)++ = (u64)((w << 4) - 8) | ((u64)((h << 4) - 8) << 16);
    *((u64 *)p)++ = ((s64)x1 | ((s64)y1 << 16)) | ((u64)0xFFFFFFF0 << 32);
    *p++ = 0xF0000000;
    *p++ = 0;
    *p++ = 0;
    *p++ = 0;
    return p;
#else
    p[0] = 0x10000008;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x51000008;
    ((u64 *)p)[2] = 3 | ((u64)0x10000000 << 32);
    ((u64 *)p)[3] = 0xE;
    ((u64 *)p)[4] = 0;
    ((u64 *)p)[5] = 0x3F;
    ((u64 *)p)[6] = (u64)(u32)gCollectionWork->unk221C | ((u64)(w >> 6) << 14) | 0x1300000 |
                    ((u64)(u32)widthBits << 26) |
                    ((u64)(u32)heightBits << 30) | ((u64)4 << 32) | ((u64)(u32)gCollectionWork->unk2220 << 37) |
                    ((u64)0x20000000 << 32);
    ((u64 *)p)[7] = 6;
    ((u64 *)p)[8] = 0x60;
    ((u64 *)p)[9] = 0x14;
    ((u64 *)p)[10] = 0x8001 | ((u64)0x64000000 << 32);
    ((u64 *)p)[11] = 0x535310;
    ((u64 *)p)[12] = 0x156;
    ((u64 *)p)[13] = color;
    ((u64 *)p)[14] = 0;
    ((u64 *)p)[15] = ((s64)x0 | ((s64)y0 << 16)) | ((u64)0xFFFFFFF0 << 32);
    ((u64 *)p)[16] = (u64)((w << 4) - 8) | ((u64)((h << 4) - 8) << 16);
    ((u64 *)p)[17] = ((s64)x1 | ((s64)y1 << 16)) | ((u64)0xFFFFFFF0 << 32);
    p[36] = 0xF0000000;
    p[37] = 0;
    p[38] = 0;
    p[39] = 0;
    return p + 40;
#endif
}

/* Builds the two lists of orders for the graphics chip (draw packets) that show the loaded picture: its colour table,
   its pixels and the drawing of it, one list for each of the two screens the game draws in turn. It also sets the
   zoom back to 1 (the whole picture). Nothing is built for a picture with no width or height.
   Runs once, in the picture viewer's step 4, when a picture has loaded and been unpacked.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void CollectionPicture_BuildPackets(void) {
    u32 *p;
    u64 *gif;
    s32 slot;
    s32 i;

    gCollectionWork->unk2240 = 0;
    slot = gCollectionWork->unk54;
    CollectionPicture_PrepareSlot(slot);
    if (gCollectionWork->w[slot] == 0 || gCollectionWork->h[slot] == 0) {
        return;
    }
    gCollectionWork->unk98 = 1.0f;
    gCollectionWork->shown = gCollectionWork->unk98;
    for (i = 0; i < 2; i++) {
        /* Each list starts with three drawing settings: skip fully clear pixels (register 0x47), blend with what is
           behind (0x42) and do not repeat the picture past its edges (0x08). */
        p = (u32 *)gCollectionWork->queue[i];
        p[0] = 0x10000004;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0x51000004;
        gif = (u64 *)p;
        gif[2] = 3 | ((u64)0x10000000 << 32);
        gif[3] = 0xE;
        gif[4] = 0x3000F;
        gif[5] = 0x47;
        gif[6] = 0x44;
        gif[7] = 0x42;
        gif[8] = 5;
        gif[9] = 8;
        /* Then the colour table, the pixels, and the drawing order (tint 0, dark, until the fade-in sets it). */
        CollectionPicture_AddDrawPacket(gCollectionWork->drawStart[i] =
                          CollectionPicture_AddPixelsPacket(CollectionPicture_AddClutPacket(p + 0x14)),
                      0);
    }
    gCollectionWork->queueSide = 0;
    gCollectionWork->unk2240 = 1;
}

/* Sets the tint colour of the picture in both of its drawing-order lists. Called every frame while a picture fades in
   or out, and every frame while the player looks at it (step 5), which is how a zoom shows.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void CollectionPicture_SetTint(u32 color) {
    CollectionPicture_AddDrawPacket(gCollectionWork->drawStart[0], color);
    CollectionPicture_AddDrawPacket(gCollectionWork->drawStart[1], color);
}
