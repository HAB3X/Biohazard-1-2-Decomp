// cc: mwcps2-3.0b38-030307 -O3 -str readonly
#include "common.h"
#include "options.h"
#include "task.h"
#include "game.h"
#include "object.h"
#include "message.h"
#include "gamedecl.h"

static s8 *find_route_graph_node_list_by_signed_id_candidate(s8 from, s8 *tbl);

/* Returns the node list of the route graph entry with the given id, or NULL. */
static s8 *find_route_graph_node_list_by_signed_id_candidate(s8 v, s8 *strings) {
    s8 **list = (s8 **)strings;
    s8 *p;

    for (p = *list++; p != NULL; p = *list++) {
        if (*p++ == v) {
            return p;
        }
    }
    return NULL;
}
