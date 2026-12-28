/* FILE 2 ONLY | online > lobby > rooms and floors > room_slots_f2.c */
/* NETWK.BIN, File 2: pieces of the lobby's room screen (the screen of one game room, where players gather before a
   game), as the automatic room choice shows it: the line naming the player's pick, the three slot pictures (two
   choices and the cursor over them), the free place mark and the player count, and the blinking. Each piece is a
   widget: a small record in the lobby's pool of on-screen helpers whose function (its task) the screen runs every
   frame (30 a second) while it is up. Places are in screen dots from the top left. Colours are written 0xAABBGGRR,
   how solid first.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_f2.h"
#include "collection_f2.h"
#include "engine_maths_decls.h"
#include "online_lobby_menus_decls.h"
#include "gamedecl.h"
#include "lobby_rooms_and_floors_f2_decls.h"
#include "room_slots_f2_decls.h"
#define NULL 0

void release_overlay_callback_record(void);
void RoomSlots_Blink(NetWidget *w);

/* Widget task: draws a heading at (160, 176) and, at (284, 196), the name of the entry the player picked from the
   pick list (CharChoice_Build's list of characters): for a main character (kind 0) its name (from get_scenario_name,
   a name that fits poorly here), with the name of its version after it when it is not the first; for an extra
   character (kind 1) that character's name. Ends itself (frees its record) once the screen sets its
   switch to 0 (the place it was handed, the screen's step3). Room_UiBuildTasks makes it when the automatic room
   choice opens; it runs every frame after that.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RoomSlots_DrawMember(NetWidget *w) {
    char buf[128];

    /* While the screen wants it: the heading, then the name by the member's kind. */
    if (*(u8 *)w->unk10 != 0) {
        ui_draw_set_size(0x12);
        ui_draw_set_color(0);
        draw_lobby_text(0xA0, 0xB0, 3, *D_005DCED8[0]);
        if (D_0062E24A[D_0062E234[0]][0] == 0) {
            char *name;

            if ((name = get_scenario_name(D_0062E24C[D_0062E234[0]][0])) != NULL) {
                s8 n = D_0062E24B[D_0062E234[0]][0];

                if (n != 0) {
                    sprintf(buf, D_005FD340, name, D_005DE358[(s8)(s32)n]);
                    draw_lobby_text(0x11C, 0xC4, 3, buf);
                } else {
                    draw_lobby_text(0x11C, 0xC4, 3, name);
                }
            }
        } else {
            s32 i = (u16)lookup_id_to_index(D_0062E24C[D_0062E234[0]][0]);

            if (i >= 0) {
                char *s;

                if ((s = get_alternate_character_name(i)) != NULL) {
                    draw_lobby_text(0x11C, 0xC4, 3, s);
                }
            }
        }
    } else {
        /* The screen is done with it: free the widget. */
        release_overlay_callback_record();
    }
}

/* Widget task: a mark that blinks, at (256, 192) on channel 0 or (360, 192) on the other. Its see-through level
   follows a sine wave, from 0 up to 255 and back in 32 frames (about a second); setting its restart mark starts it
   again at full. Ends itself once the screen sets its switch to 0. Room_UiBuildTasks makes it; it runs every frame.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RoomSlots_DrawBlinkMark(NetWidget *w) {
    f32 a;

    if (*(u8 *)w->unk10 == 0) {
        release_overlay_callback_record();
        return;
    }
    switch (w->step) {
    case 0:
        /* Step 0: set the mark up, then run on into step 1. */
        w->step++;
        w->unk8 = 0x14;
        w->unk9 = 0;
        *(s8 *)&w->unkA = -1;
        w->fadeSpeed = 0;
        w->colour = -1;
        /* Flag 0x80: draw with the colour's see-through part (without it the mark is fully solid). */
        w->flags |= 0x80;
        if (w->channel == 0) {
            w->x = 0x100;
        } else {
            w->x = 0x168;
        }
        w->y = 0xC0;
    case 1:
        /* Step 1, every frame: move along the wave (0x400 of the 0x8000 that make half a turn) and set the colour's top
           byte (its alpha) from it. */
        w->fadeSpeed = (u16)w->fadeSpeed + 0x400;
        w->fadeSpeed = (u16)w->fadeSpeed & 0x7FFF;
        if (w->unk9 != 0) {
            w->fadeSpeed = 0x4000;
            w->unk9 = 0;
        }
        a = 255.0f * flSin(kTwoPi * (f32)(s32)(u16)w->fadeSpeed / 65536.0f);
        w->colour &= 0xFFFFFF;
        w->colour |= (u32)a << 24;
        break;
    }
}

void RoomSlots_DrawSlot(NetWidget *w);
void RoomSlots_DrawCount(NetWidget *w);

/* Makes the room screen's three slot widgets (their pictures and places from two small tables) and then its two count
   widgets, once per visit (a "room slots made" mark in the front end's work notes it is done). Stops early when the
   widget pool is full. Room_StepStartChoice runs it when its choice starts.
   Name: worked out from what it does.

   Code note: the picture's place in the table is worked out in its own line (pic = i * 2) and the same local then
   holds the picture's number, as the original's code does.

   Games: File 2 only.
   Versions: Japanese. */
void RoomSlots_Build(void) {
    F2SlotPics pics = f2_D_0024AB18;
    s32 i;
    s32 j;
    NetWidget *w;
    u16 *row;
    s32 pic;

    if (D_0062EE35[0] == 0) {
        D_0062EE35[0] = 1;
        /* The three slots. */
        for (i = 0; i < 3; i++) {
            w = (NetWidget *)allocate_first_free_overlay_callback();
            if (w == NULL) {
                return;
            }
            w->inUse = 1;
            w->drawn = 1;
            w->task = RoomSlots_DrawSlot;
            pic = i * 2;
            pic = *(u16 *)((u8 *)pics.unk + pic);
            w->pic = pic;
            row = f2_D_005EBF90[i];
            w->x = row[0];
            w->y = row[1];
            w->index = i;
        }
        /* The two counts. */
        for (j = 0; j < 2; j++) {
            w = (NetWidget *)allocate_first_free_overlay_callback();
            if (w == NULL) {
                return;
            }
            w->inUse = 1;
            w->drawn = 1;
            w->task = RoomSlots_DrawCount;
            w->index = j;
        }
    }
}

/* Widget task of one of the three slots. Slots 0 and 1 are the two choices of the room's start choice; the third
   slot (index 2) is the cursor: it blinks and moves onto the choice the cursor is on. Ends itself once the player has
   confirmed the choice (the "choice made" mark is set). Runs every frame while the choice is up.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RoomSlots_DrawSlot(NetWidget *w) {
    NetFrontWork *front = (NetFrontWork *)gNetFront;

    if (D_0062E235[0] != 0) {
        release_overlay_callback_record();
        return;
    }
    switch (w->step) {
    case 0:
        /* Step 0: show it (the third slot starts its blink), then run on into step 1. */
        w->drawn = 1;
        w->step++;
        if (w->index == 2) {
            ui_task_anim_reset(w);
        }
    case 1:
        /* Step 1, every frame: the third slot blinks and follows the cursor's row. */
        if (w->index == 2) {
            RoomSlots_Blink(w);
            w->unk30 = 1;
            w->x = f2_D_005EBF90[front->unk444F2[0]][0];
            w->y = D_005EBF92[front->unk444F2[0]][0];
        }
        break;
    }
}

/* Widget task of the counts: widget 0 is a blinking mark on the next free place, 70 dots apart (hidden once 4 or
   more players have entered for the match; its picture is picked by that count); widget 1 prints the count (the
   first match entry count) under the slots. Ends itself, and lets RoomSlots_Build run again, once the player has
   confirmed the choice (the "choice made" mark is set). Runs every frame while the choice is up.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RoomSlots_DrawCount(NetWidget *w) {
    char buf[128];

    if (D_0062E235[0] != 0) {
        D_0062EE35[0] = 0;
        release_overlay_callback_record();
        return;
    }
    switch (w->step) {
    case 0:
        /* Step 0: show it (the mark starts its blink, picture 0x123), then run on into step 1. */
        w->step++;
        w->drawn = 1;
        if (w->index == 0) {
            ui_task_anim_reset(w);
            w->pic = 0x123;
        }
    case 1:
        /* Step 1, every frame: the mark blinks at the next free place, 0x46 dots a place; or the count is printed. */
        if (w->index == 0) {
            RoomSlots_Blink(w);
            if (D_0062E682[0] >= 4) {
                w->drawn = 0;
            } else {
                w->drawn = 1;
            }
            w->x = (D_0062E322[0] - 1) * 0x46 + 0xBA;
            w->y = 0x138;
            /* Code note: the count is read again through the front end's work, as the original does. */
            w->pic = D_005EBFA0[((NetF2Work *)gNetFront)->unk456];
        } else {
            w->pic = 0x11F;
            w->x = D_005EBFAE[D_0062E322[0]] - 0x10;
            w->y = 0x170;
            ui_draw_set_size(0x12);
            ui_draw_set_color(0);
            sprintf(buf, D_005FD348, D_0062E682[0]);
            draw_lobby_text(D_005EBFAE[D_0062E322[0]], 0x178, 0, buf);
        }
        break;
    }
}

/* Moves a widget's blink on one frame: its see-through level follows a sine wave from 0 up to 255 and back in 32
   frames (about a second); setting the widget's restart mark starts it again at full (a quarter of the way round
   the wave). The slot and count widgets use it every frame.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RoomSlots_Blink(NetWidget *w) {
    f32 a;

    w->fadeSpeed = (u16)w->fadeSpeed + 0x400;
    w->fadeSpeed = (u16)w->fadeSpeed & 0x7FFF;
    if (w->unk9 != 0) {
        w->fadeSpeed = 0x4000;
        w->unk9 = 0;
    }
    a = 255.0f * flSin(kTwoPi * (f32)(s32)(u16)w->fadeSpeed / 65536.0f);
    w->colour &= 0xFFFFFF;
    w->colour |= (u32)a << 24;
}

/* Texts this file uses. */
char D_005FD340[] = "%s%s";
char D_005FD348[] = "\207]%02d";   /* Ⅹ%02d: number sign and two digits */
