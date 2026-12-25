/* FILE 2 ONLY | online > lobby > rooms and floors > plaza_list_f2.c */
/* NETWK.BIN, File 2: the plaza list screen (File 2's title calls the plazas areas): entering the area the player
   picked, the screen's widgets (the pictures and texts on screen, each run by its own small task every frame) and the
   rows that show each area's name, rank and player count.

   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_f2.h"
#include "collection_f2.h"
#include "keyboard_functions.h"
#include "online_lobby_menus_decls.h"
#include "online_lobby_rooms_and_floors_decls.h"
#include "netwk_ranking.h"
#include "plaza_list_f2_decls.h"

typedef struct { u16 pos[10][2]; } F2FloorPos;

extern F2FloorPos D_005D4130, D_005D4160, D_005D4190;
void Lbs_StartPlazaBurst(s32, s32, void *);
NetWidget *allocate_first_free_overlay_callback(void);
void PlazaList_DrawRow();

/* The plaza list's entering step, run every frame once the player has picked an area: reads the area list from the
   server again, checks the player may enter the area picked, enters it and shows the server's message. The player then
   presses the confirm or cancel button to go on. PlazaList_Step runs it.

   Step map (w->step2): 0 clear the lists and ask
   for the areas; 1 wait for the answer; 2 check the entry; 3 and 4 ask to enter; 5 wait for the answer; 6 show the
   server's message; 7 wait for a button, then back to the list.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void PlazaList_StepEnterChosen(NetF2Work *w) {
    s32 i;

    switch (w->step2) {
    case 0:
        /* Step 0: clear the area list and the records, then ask the server for every area's details (all four kinds
           asked for, 0xF). */
        gLobbyArea[0] = 0;
        gLobbyFloor[0] = 0;
        memset(f2_D_0062CAE0, 0, sizeof(f2_D_0062CAE0));
        memset(gLobbyRecords, 0, 0x1464);
        for (i = 9; i >= 0; i--) {
            f2_D_0062CAE0[i].status = 0;
        }
        start_request_timeout();
        w->request = 3;
        Lbs_StartPlazaBurst(0, 0xF, PlazaList_TakeAnswer);
        w->step2++;
        break;
    case 1:
        /* Step 1: wait for the answer; with none in 2 minutes, the connection ends (wait_request_or_leave). */
        wait_request_or_leave();
        break;
    case 2:
        /* Step 2: may the player enter? 1 yes (on to step 3), -1 no (back to the list), 0 still asking. */
        w->unk98A = 0;
        switch (PlazaList_CheckEntry(w, cnLbc_CheckInFloorOrder(0) - 1)) {
        case 0:
            break;
        case 1:
            w->step2++;
            w->step3 = 0;
            w->step4 = 0;
            break;
        case -1:
            w->step = 0;
            w->step2 = 0;
            w->step3 = 0;
            w->step4 = 0;
            break;
        }
        break;
    case 3:
        /* Steps 3 and 4: ask to enter the area (request 1), then wait in step 5. */
    case 4:
        start_request_timeout();
        w->request = 1;
        cnLBS_PlazaEntry(cnLbc_CheckInFloorOrder(0), PlazaList_TakeEntryAnswer);
        w->step2++;
        w->step2++;
        break;
    case 5:
        /* Step 5: wait for the answer. */
        wait_request_or_leave();
        break;
    case 6:
        /* Step 6: show the server's message; buttons count only after 16 frames (about half a second). */
        create_modal_for_tagged_text(0x14, w->message);
        w->step2++;
        w->countdown = 0x10;
        break;
    case 7:
        /* Step 7: on the confirm or cancel button (0x30), a sound and back to the list. */
        if (w->countdown != 0) {
            w->countdown--;
        } else if (input_pressed(0x30) != 0) {
            request_bank12_sound_by_event(1);
            w->step = 0;
            w->step2 = 0;
            w->step3 = 0;
        }
        break;
    }
}

/* Makes the plaza list screen's widgets: the scrolling backdrop, the bar behind the chosen row, the two cursor lines, a
   highlight and a row for each area, the explanation of the area the cursor is on, the two cursor arrows, the title
   ("AREA select") and the clock. Stops early when no widget is free. PlazaList_StepChoose runs it when the list opens.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void PlazaList_Build(void) {
    s32 i;
    NetWidget *t;

    t = allocate_first_free_overlay_callback();
    if (t == NULL) {
        return;
    }
    t->inUse = 1;
    t->drawn = 1;
    t->task = Backdrop_Scroll;
    t->unk30 = 1;
    t = allocate_first_free_overlay_callback();
    if (t == NULL) {
        return;
    }
    t->inUse = 1;
    t->drawn = 1;
    t->task = PlazaList_DrawBar;
    t->unk30 = 1;
    for (i = 0; i < 2; i++) {
        t = allocate_first_free_overlay_callback();
        if (t == NULL) {
            return;
        }
        t->inUse = 1;
        t->drawn = 1;
        t->task = PlazaList_DrawCursorLine;
        t->index = i;
    }
    for (i = 0; i < D_0062D87A[0]; i++) {
        t = allocate_first_free_overlay_callback();
        if (t == NULL) {
            return;
        }
        t->inUse = 1;
        t->drawn = 1;
        t->task = Widget_CbRowHighlight;
        t->index = i;
        t->pic = 0x135;
    }
    t = allocate_first_free_overlay_callback();
    if (t == NULL) {
        return;
    }
    t->inUse = 1;
    t->drawn = 1;
    t->task = PlazaExplain_Draw;
    for (i = 0; i < D_0062D87A[0]; i++) {
        t = allocate_first_free_overlay_callback();
        if (t == NULL) {
            return;
        }
        t->inUse = 1;
        t->drawn = 1;
        /* Rows 0 to 4 use picture 0x131, the rest 0x132. */
        t->task = PlazaList_DrawRow;
        t->index = i;
        t->unk38 = 0;
        if (i < 5) {
            t->pic = 0x131;
        } else {
            t->pic = 0x132;
        }
    }
    t = allocate_first_free_overlay_callback();
    if (t == NULL) {
        return;
    }
    t->inUse = 1;
    t->drawn = 1;
    t->task = func_00546CA0;
    t = allocate_first_free_overlay_callback();
    if (t == NULL) {
        return;
    }
    t->inUse = 1;
    t->drawn = 1;
    t->index = 1;
    t->task = func_00546CA0;
    t = allocate_first_free_overlay_callback();
    if (t == NULL) {
        return;
    }
    t->inUse = 1;
    t->drawn = 1;
    t->pic = 0x25;
    t->task = TextLine_Draw;
    spawn_clock_widget();
}

/* Each frame: draws one area's row: its name, its rank text and how many players are in it (at most 9999). An area that
   is not open (status 3 is open) is drawn in the grey colour. Runs from the widget PlazaList_Build makes for each row.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void PlazaList_DrawRow(NetWidget *w) {
    F2FloorPos at = D_005D4130;
    F2FloorPos names = D_005D4160;
    F2FloorPos counts = D_005D4190;
    char buf[32];
    u16 n[2];
    s32 total;

    switch (w->step) {
    case 0:
        /* The first frame: put the row at its place. Runs on into the drawing (no break). */
        w->x = at.pos[w->index][0];
        w->y = at.pos[w->index][1];
        w->step++;
    case 1:
        /* Grey (colour 0xB) for a closed area, else the normal colour. */
        if (f2_D_0062CAE0[w->index].status != 3) {
            ui_draw_set_color(0xB);
        } else {
            ui_draw_set_color(0);
        }
        ui_draw_set_size(0xE);
        draw_lobby_text(names.pos[w->index][0], names.pos[w->index][1], 0,
                      (char *)f2_D_0062CAE0[w->index].name);
        draw_lobby_text(names.pos[w->index][0], names.pos[w->index][1] + 0xE, 0, PlazaTable_GetName(w->index));
        ui_draw_set_size(0xE);
        /* The players in the area: both counts added, at most 9999. */
        PlazaList_ReadPlayerCounts(w->index + 1, n);
        total = n[0] + n[1];
        if (total > 9999) {
            total = 9999;
        }
        sprintf(buf, f2_D_005EC1E0, total);
        draw_lobby_text(counts.pos[w->index][0], counts.pos[w->index][1], 0, buf);
        ui_draw_set_color(0);
        break;
    }
}
