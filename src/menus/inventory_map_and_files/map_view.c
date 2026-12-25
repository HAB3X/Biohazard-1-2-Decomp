/* BOTH GAMES | menus > inventory map and files > map_view.c */
/* The in-game map: how big the map is drawn and which part of it is on screen. Part of GAME.BIN, the program that
   holds the game proper.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "game.h"
#include "map_view.h"
#include "map_state.h"
#include "caterpillar_init_f1.h"
#include "menus_inventory_map_and_files_decls.h"

extern MapState gMapScreen;

/* center_map_view_on_player: opens the map with the player's own position in the middle of the screen.

   In: view, the map view's notes (which floor is shown, the zoom, the scroll and the centre). It takes the floor's
   record from the map file (gMapScreen.floors) and sets the zoom from it. A floor that is not placed in the level
   (its left, height and top are all -1) is shown from its corner, centred on the screen's middle (320, 224).
   Otherwise the centre is where the player stands: the player's distance from the floor's left and top edges,
   divided by 100 and multiplied by the zoom and the floor's scale. The scroll (how far the map is slid across and
   down) is set the same way from the floor's left and top edges, so the floor's corner lines up. Nothing happens
   while no map is loaded. File 2 also copies one more value of the floor's record to the view (byte 0x43, unk43;
   what it does is not known yet).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void center_map_view_on_player(MapView *view) {
    MapFloor *def;
    MapState *map = &gMapScreen;

    if (gMapScreen.floors != NULL) {
        /* The shown floor's record; its scale and zoom. */
        def = map->floors;
        def += view->floor;
        view->floorScale = read_selected_map_view_float_scale(view->floor);
        view->zoom = def->size;
        /* A floor not placed in the level: no scroll, centred on the screen's middle. */
        if (def->left == -1 && def->height == -1 && def->top == -1) {
            view->scroll[0] = 0;
            view->scroll[1] = 0;
            view->scroll[2] = 0;
            view->scroll[3] = 0;
            view->centreX = 0x140;
            view->centreY = 0xE0;
        } else {
            /* Placed: slide the map by the floor's edges, and centre on the player (pos[0] across, pos[2] the
               depth, which is "down" on a map seen from above). */
            view->scroll[0] = view->floorScale * (def->left / 100.0f * view->zoom);
            view->scroll[1] = view->floorScale * (def->top / 100.0f * view->zoom);
            view->scroll[2] = 0;
            view->scroll[3] = 0;
            view->centreX = view->floorScale * (view->zoom * ((gPlayers[gGame.playerNo].pos[0]
                    - def->left) / 100.0f));
            view->centreY = view->floorScale * (view->zoom * ((gPlayers[gGame.playerNo].pos[2] - def->top) / 100.0f));
        }
        /* Which group of rooms is shown: the floor's level. */
#ifdef VERSION_F2
        view->shownGroup = def->level;
        view->unk6A = def->unk43;
#else
        view->shownGroup = def->level;
#endif
    }
}

#ifdef VERSION_F2
/* MapView_ProjectPlayer: works out where a player's marker goes on the map.

   In: view, the map view's notes; player, which player; out, two numbers to fill in (across and down on the map).
   The sum is the same as in center_map_view_on_player. It also sets the view's zoom from the floor's record. Out: 1
   when filled in; 0 when no map is loaded or the floor is not placed in the level. File 1's copy is in
   item_screen_icons_f1.c.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 MapView_ProjectPlayer(MapView *view, s32 player, f32 *out) {
    MapState *map = &gMapScreen;
    MapFloor *def;
    s16 left;

    if (gMapScreen.floors == NULL) {
        return 0;
    }
    def = map->floors;
    def += view->floor;
    view->zoom = def->size;
    left = def->left;
    if (left == -1 && def->height == -1 && def->top == -1) {
        return 0;
    }
    out[0] = view->floorScale * (view->zoom * ((gPlayers[player].pos[0] - left) / 100.0f));
    out[1] = view->floorScale * (view->zoom * ((gPlayers[player].pos[2] - def->top) / 100.0f));
    return 1;
}
#endif
