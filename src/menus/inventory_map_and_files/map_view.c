/* BOTH GAMES | menus > inventory map and files > map_view.c */
/* GAME.BIN: the map screen's view of one map: its scale and origin, and a player's place on it. */

#include "common.h"
#include "object.h"
#include "game.h"
#include "map_view.h"
#include "caterpillar_init_f1.h"
#include "menus_inventory_map_and_files_decls.h"

/* A map's entry (0x5C bytes). Left and top are -1, with unk4C, for a map that is not placed in the world. */
typedef struct {
    u8 unk0[0x40];
    u8 unk40;           /* 0x40 */
    u8 unk41[2];
    u8 unk43;           /* 0x43 */
    u8 unk44[4];
    s16 size;           /* 0x48 */
    s16 left;           /* 0x4A */
    s16 unk4C;
    s16 top;            /* 0x4E */
    u8 unk50[0xC];
} MapViewDef;

typedef struct {
    u8 unk0[0x78];
    MapViewDef *defs;       /* 0x78 */
} MapViewData;

extern MapViewData gMapScreen;

/* Sets the view's scale from its map and centres it on our player.
   Both games. */
void center_map_view_on_player(MapView *view) {
    MapViewDef *def;
    MapViewData *map = &gMapScreen;

    if (gMapScreen.defs != NULL) {
        def = map->defs;
        def += view->floor;
        view->floorScale = read_selected_map_view_float_scale(view->floor);
        view->zoom = def->size;
        if (def->left == -1 && def->unk4C == -1 && def->top == -1) {
            view->scroll[0] = 0;
            view->scroll[1] = 0;
            view->scroll[2] = 0;
            view->scroll[3] = 0;
            view->centreX = 0x140;
            view->centreY = 0xE0;
        } else {
            view->scroll[0] = view->floorScale * (def->left / 100.0f * view->zoom);
            view->scroll[1] = view->floorScale * (def->top / 100.0f * view->zoom);
            view->scroll[2] = 0;
            view->scroll[3] = 0;
            view->centreX = view->floorScale * (view->zoom * ((gPlayers[gGame.playerNo].pos[0]
                    - def->left) / 100.0f));
            view->centreY = view->floorScale * (view->zoom * ((gPlayers[gGame.playerNo].pos[2] - def->top) / 100.0f));
        }
#ifdef VERSION_F2
        view->shownGroup = def->unk40;
        view->unk6A = def->unk43;
#else
        view->shownGroup = def->unk40;
#endif
    }
}

#ifdef VERSION_F2
/* Puts player's place on the view's map in out (x, y); 0 when no map is loaded or the map is not placed. File 1's
   MapView_ProjectPlayer.
   File 2 only. */
s32 MapView_ProjectPlayer(MapView *view, s32 player, f32 *out) {
    MapViewData *map = &gMapScreen;
    MapViewDef *def;
    s16 left;

    if (gMapScreen.defs == NULL) {
        return 0;
    }
    def = map->defs;
    def += view->floor;
    view->zoom = def->size;
    left = def->left;
    if (left == -1 && def->unk4C == -1 && def->top == -1) {
        return 0;
    }
    out[0] = view->floorScale * (view->zoom * ((gPlayers[player].pos[0] - left) / 100.0f));
    out[1] = view->floorScale * (view->zoom * ((gPlayers[player].pos[2] - def->top) / 100.0f));
    return 1;
}
#endif
