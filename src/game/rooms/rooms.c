// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* BOTH GAMES | game > rooms > rooms.c */
/* How characters find their way across a room: the room's route nodes.

   A route node is a spot on the floor that characters walk between (32 at most per room, read from the room's
   file). Each node has up to four neighbours it joins to directly, and a group number. A table of n by n bytes (one
   row per starting node, one column per goal node) gives the next node to walk to on the way from one node to
   another (0xFF: no way).

   How the games differ: File 2 also skips a neighbour number past the last node when it reads the nodes.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "gamedecl.h"
#include "vu0.h"
#include "collection_f2.h"
#include "leechman.h"
#include "rooms_decls.h"

/* One route node, as the game keeps it. */
typedef struct {
    u8 used;            /* 0x00: 1 the room has this node */
    u8 nlinks;          /* 0x01: how many neighbours */
    s16 group;          /* 0x02: its group number */
    f32 pos[3];         /* 0x04: its spot */
    u8 unk10[4];
    s8 links[4];        /* 0x14: its neighbours (-1: none) */
    u8 unk18[0x40 - 0x18];
} NavNode;              /* 0x40 */

/* One route node, as the room's file holds it. */
typedef struct {
    s32 used;           /* 0x00: not 0: the node is there */
    f32 pos[3];         /* 0x04 */
    s32 links[4];       /* 0x10: its neighbours (-1: none) */
    s32 unk20;
    s32 group;          /* 0x24 */
} NavNodeDef;

extern NavNode gRoomNavNodes[32];

s8 Nav_NearestNodeFiltered(const f32 *pos, s8 group, s16 ang, s32 flags);
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s8 flGetHierarchySI(const f32 *pos, s8 group);
s8 Nav_CountDistinctNeighbours(NavNode *n);

/* Reads the route nodes out of the room's file.

   In: f, the nodes part of the room's file (a count, then where each node is in the part, then the next-node table);
   unused (not read); nodes, where the nodes go; n, the table's size (32); mat, where the next-node table goes.
   Out: how many nodes the file has (0: none, and nothing is read).

   How the games differ: File 2 also skips a neighbour number past the last node.

   Games: Both games.
   Versions: Japanese. */
s32 Nav_ReadNodes(s32 *f, s32 unused, NavNode *nodes, s32 n, u8 *mat) {
    s32 cnt;
    s32 *off;
    u8 *base;
    u8 *m;
    u32 i;
    u32 j;
    s32 k;
    NavNodeDef *d;

    m = mat;
    off = f;
    cnt = *off++;
    if (cnt == 0) {
        return 0;
    }
    base = (u8 *)f;
    for (i = 0; i < cnt; i++, nodes++) {
        /* The node's place in the file, then its spot, group and real neighbours (gaps closed up). */
        d = (NavNodeDef *)(base + *off++);
        if (d->used != 0) {
            nodes->used = 1;
            *(Vec3 *)nodes->pos = *(Vec3 *)d->pos;
            nodes->group = d->group;
            for (j = 0, k = 0; j < 4; j++) {
#ifdef VERSION_F2
                if (d->links[j] >= 0 && (u32)d->links[j] < cnt) {
#else
                if (d->links[j] >= 0) {
#endif
                    nodes->links[k] = d->links[j];
                    k++;
                }
            }
            nodes->nlinks = k;
        }
    }
    /* The next-node table follows the last node's offset. */
    memset(m, 0xFF, n * n);
    memcpy(m, base + *off, n * n);
    return cnt;
}

/* Empties the room's route nodes: all 32 cleared, with no neighbours (-1) and a count of 0.

   Games: Both games.
   Versions: Japanese. */
void Nav_ResetNodes(void) {
    s8 i;

    memset(gRoomNavNodes, 0, sizeof(gRoomNavNodes));
    for (i = 0; i < 32; i++) {
        memset(gRoomNavNodes[i].links, -1, 4);
    }
    gNavNodeCount = 0;
}

/* Sets the room's route nodes up from the nodes part f of the room's file (x is passed on, not read).

   Games: Both games.
   Versions: Japanese. */
void Nav_SetUp(s32 *f, s32 x) {
    Nav_ResetNodes();
    gNavNodeCount = Nav_ReadNodes(f, x, gRoomNavNodes, 32, D_0070F140);
}

/* How many route nodes the room has.

   Games: Both games.
   Versions: Japanese. */
static s32 Nav_GetCount(void) {
    return gNavNodeCount;
}

/* The room's route nodes.

   Games: Both games.
   Versions: Japanese. */
static NavNode *Nav_GetNodes(void) {
    return gRoomNavNodes;
}

/* Nav_GetNextNode: Nav_ stands for route nodes.
   The next node to walk to on the way from node from to node to, from the next-node table (0xFF: no way).

   Games: Both games.
   Versions: Japanese. */
static s8 Nav_GetNextNode(s32 from, s32 to) {
    return *(s8 *)(from + (s32)&D_0070F140[to * 32]);
}

/* Writes route node i's spot into out.

   Games: Both games.
   Versions: Japanese. */
void Nav_GetNodePos(f32 *out, s32 i) {
    NavNode *nodes = Nav_GetNodes();

    *(Vec3 *)out = *(Vec3 *)((NavNode *)((i << 6) + (s32)nodes))->pos;
}

/* How many different neighbours route node n has (a neighbour listed twice counts once).

   Games: Both games.
   Versions: Japanese. */
s8 Nav_CountDistinctNeighbours(NavNode *n) {
    s8 cnt;
    s8 i;
    s8 j;
    s8 dup;

    cnt = 0;
    for (i = 0; i < (s8)n->nlinks; i++) {
        for (j = 0, dup = 0; j < i; j++) {
            if (n->links[i] == n->links[j]) {
                dup = 1;
                break;
            }
        }
        if (dup == 0) {
            cnt++;
        }
    }
    return cnt;
}

/* The route node nearest the spot pos, of any group (-1: none).

   Games: Both games.
   Versions: Japanese. */
s8 Nav_NearestNode(const f32 *pos) {
    return Nav_NearestNodeFiltered(pos, -1, 0, 0);
}

/* The route node nearest the spot pos among those of one group (any group when group is negative; -1: none).

   The name is from Monster Hunter's disc, whose symbol table names a wrapper with the same code; it says nothing
   about what this one does here.

   Games: Both games.
   Versions: Japanese. */
s8 flGetHierarchySI(const f32 *pos, s8 group) {
    return Nav_NearestNodeFiltered(pos, group, 0, 0);
}

/* Finds the route node nearest the spot pos, with choices.

   In: pos; group (only nodes of this group; any group when negative); ang, a heading (the game's angle units, 0x10000
   a full turn); flags: 2 only nodes with a clear line to pos (nothing on floor grid 0 in the way); 1 rather the
   nearest node within 45 degrees either side of heading ang, when there is one. Out: the node (-1: none). Nodes
   with no neighbours are skipped.
   Nodes are only counted when nearer than 10000.

   Games: Both games.
   Versions: Japanese. */
s8 Nav_NearestNodeFiltered(const f32 *pos, s8 group, s16 ang, s32 flags) {
    f32 d;
    s8 i;
    s8 best;
    s16 a;
    f32 bestd;
    f32 best2d;
    s8 best2;
    s32 cnt;
    s32 hit;
    NavNode *n;

    best = -1;
    best2 = -1;
    bestd = 10000;
    best2d = bestd;
    n = Nav_GetNodes();
    cnt = Nav_GetCount();
    for (i = 0; i < cnt; i++, n++) {
        if (n->used == 0) {
            continue;
        }
        if ((s8)n->nlinks <= 0) {
            continue;
        }
        if (group >= 0 && (u16)n->group != group) {
            continue;
        }
        /* The nearest so far (with flags 2: only one with a clear line). */
        d = flvecCalcDistance(n->pos, pos);
        if (d < bestd) {
            if ((flags & 2) && Coll_IsBlockedOnGrid0(n->pos, pos, -1, 0, &hit) != 0) {
                continue;
            }
            best = i;
            bestd = d;
        }
        /* With flags 1: also the nearest within 45 degrees (0x2000) of ang. */
        if ((flags & 1) && d < best2d) {
            a = (s16)Geom_HeadingTo(pos, n->pos) - ang;
            if (a > -0x2000 && a <= 0x1FFF) {
                best2d = d;
                best2 = i;
            }
        }
    }
    /* The one within 45 degrees wins when there is one (node 0 does not count: the original tests "above 0"). */
    if (best2 > 0) {
        return best2;
    }
    best2 = best;
    return best2;
}

/* Picks the next route node for a wandering character to walk to, heading roughly one way.

   In: out, where the chosen node's spot goes; pos, where the character is; from, the node it came from (-1: none);
   limit, how ready it is to go back the way it came (a pick that goes back stands only when a random 0 to 3 is under
   limit, or when going back is the only way); group (only neighbours of this group; any when negative); ang, the
   heading it would like. Out: the chosen node; -1 (and pos into out) when there is no node near. It picks among the
   neighbours of the node nearest pos, preferring those within 90 degrees either side of ang (0x4000), at random.

   Games: Both games.
   Versions: Japanese. */
s8 Nav_NeighbourToward(f32 *out, const f32 *pos, s8 from, s32 limit, s8 group, s16 ang) {
    s8 cnt2;
    s8 cand[4];
    s8 i;
    s8 r;
    s8 cand2[4];
    NavNode *n;
    s8 k;
    s16 a;
    NavNode *nodes;
    s8 cnt;

    cnt2 = 0;
    cnt = 0;
    k = flGetHierarchySI(pos, group);
    if (k >= 0) {
        nodes = Nav_GetNodes();
        n = &nodes[(s8)(s32)k];
        /* The neighbours it may go to (cand): those of the group, or all. */
        if (group >= 0) {
            memset(cand, 0xFF, 4);
            for (i = 0; i < (s8)n->nlinks; i++) {
                if ((u16)nodes[n->links[i]].group == group) {
                    cand[cnt++] = n->links[i];
                }
            }
        } else {
            memset(cand, 0xFF, 4);
            cnt = n->nlinks;
            memcpy(cand, n->links, cnt);
        }
        /* Those roughly the way it would like to go (cand2). */
        for (i = 0; i < cnt; i++) {
            if (cand[i] >= 0) {
                a = (s16)Geom_HeadingTo(n->pos, nodes[cand[i]].pos) - ang;
                if (a > -0x4000 && a <= 0x3FFF) {
                    cand2[cnt2++] = cand[i];
                }
            }
        }
        /* Pick one at random, the right way first. With a node it came from: a node with one neighbour sends it
           back; otherwise pick again while the pick is the way back and a random 0 to 3 is not under limit. */
        if (from < 0) {
            if (cnt2 > 1) {
                r = cand2[(s8)((random_number(1) & 0xFFFF) % cnt2)];
            } else if (cnt2 == 1) {
                r = cand2[0];
            } else {
                r = cand[(s8)((random_number(1) & 0xFFFF) % cnt)];
            }
        } else if (Nav_CountDistinctNeighbours(n) == 1) {
            r = n->links[0];
        } else {
            do {
                if (cnt == 1) {
                    r = cand[0];
                    break;
                }
                if (cnt > 1) {
                    if (cnt2 > 1) {
                        r = cand2[(s8)((random_number(1) & 0xFFFF) % cnt2)];
                    } else if (cnt2 == 1) {
                        r = cand2[0];
                        break;
                    } else {
                        r = cand[(s8)((random_number(1) & 0xFFFF) % cnt)];
                    }
                }
            } while (r == from && (s8)((random_number(1) & 0xFFFF) % 4) >= limit);
        }
        *(Vec3 *)out = *(Vec3 *)((NavNode *)((r << 6) + (s32)nodes))->pos;
    } else {
        *(Vec3 *)out = *(Vec3 *)pos;
        r = -1;
    }
    return r;
}

/* Picks the next route node for a wandering character to walk to, at random.

   In: out, where the chosen node's spot goes; pos, where the character is; from, the node it came from (-1: none);
   limit, how ready it is to go back (a pick that goes back stands only when a random 0 to 3 is under limit, or when
   going back is the only way). Out: a neighbour of the node nearest pos; -1 (and pos into out) when there is no node
   near.

   Games: Both games.
   Versions: Japanese. */
s8 Nav_RandomNeighbour(f32 *out, const f32 *pos, s8 from, s32 limit) {
    s8 r;
    NavNode *n;
    NavNode *nodes;
    s8 k;

    k = Nav_NearestNode(pos);
    if (k >= 0) {
        nodes = Nav_GetNodes();
        n = &nodes[(s8)(s32)k];
        if (from < 0) {
            r = n->links[(s8)((random_number(1) & 0xFFFF) % (s8)n->nlinks)];
        } else if (Nav_CountDistinctNeighbours(n) == 1) {
            r = n->links[0];
        } else {
            do {
                r = n->links[(s8)((random_number(1) & 0xFFFF) % (s8)n->nlinks)];
            } while (r == from && (s8)((random_number(1) & 0xFFFF) % 4) >= limit);
        }
        *(Vec3 *)out = *(Vec3 *)((NavNode *)((r << 6) + (s32)nodes))->pos;
    } else {
        *(Vec3 *)out = *(Vec3 *)pos;
        r = -1;
    }
    return r;
}

/* Finds where to walk next on the way from spot b to spot a, through the room's route nodes.

   In: out, where the next spot goes; a, the goal; b, where the character is. Out: the next node, written as its spot
   into out. When b and a are nearest the same node, the answer is that node and out is a itself. With no node near
   either spot, or no way between them, the answer is -1 and out is a.

   Games: Both games.
   Versions: Japanese. */
s8 Nav_NextPoint(f32 *out, f32 *a, f32 *b) {
    s8 from;
    NavNode *nodes = Nav_GetNodes();
    s8 to;
    u8 next;

    from = Nav_NearestNode(b);
    to = Nav_NearestNode(a);

    if (from < 0 || to < 0) {
        *(Vec3 *)out = *(Vec3 *)a;
        return -1;
    }
    if (from == to) {
        *(Vec3 *)out = *(Vec3 *)a;
        return to;
    }
    next = Nav_GetNextNode(from, to);
    if (next == 0xFF) {
        *(Vec3 *)out = *(Vec3 *)a;
        return -1;
    }
    *(Vec3 *)out = *(Vec3 *)((NavNode *)((next << 6) + (s32)nodes))->pos;
    return (s8)next;
}

/* As Nav_NextPoint, for a character o that must have a clear line to where it walks.

   In: o, the character (its spot is at 0x38); unused (not read); out, a and b as for Nav_NextPoint.
   When a and b are nearest the same node, out is a when o has a clear line to it, else that node's spot. Otherwise,
   when something stands between o and the next node, it walks to the node it is at first. "A clear line": nothing
   on floor grid 0 in the way (Coll_IsBlockedOnGrid0, mask 0x20FFFF).

   Games: Both games.
   Versions: Japanese. */
s8 Nav_NextPointInSight(u8 *o, s32 unused, f32 *out, f32 *a, f32 *b) {
    f32 p[3];
    s32 hit;
    s8 from;
    s8 to;
    u8 next;
    NavNode *nodes = Nav_GetNodes();

    from = Nav_NearestNode(b);
    to = Nav_NearestNode(a);

    if (from < 0 || to < 0) {
        *(Vec3 *)out = *(Vec3 *)a;
        return -1;
    }
    if (from == to) {
        if (Coll_IsBlockedOnGrid0((f32 *)(o + 0x38), a, 0x20FFFF, 0, &hit) == 0) {
            *(Vec3 *)out = *(Vec3 *)a;
        } else {
            Nav_GetNodePos(out, to);
        }
        return to;
    }
    next = Nav_GetNextNode(from, to);
    Nav_GetNodePos(p, next);
    if (Coll_IsBlockedOnGrid0((f32 *)(o + 0x38), p, 0x20FFFF, 0, &hit) != 0) {
        next = from;
    }
    if (next == 0xFF) {
        *(Vec3 *)out = *(Vec3 *)a;
        return -1;
    }
    *(Vec3 *)out = *(Vec3 *)((NavNode *)((next << 6) + (s32)nodes))->pos;
    return (s8)next;
}

/* The same as Nav_NextPointInSight, without its unused second argument.

   Games: Both games.
   Versions: Japanese. */
s8 Nav_NextPointInSightNoArg(u8 *o, f32 *out, f32 *a, f32 *b) {
    f32 p[3];
    s32 hit;
    s8 from;
    s8 to;
    u8 next;
    NavNode *nodes = Nav_GetNodes();

    from = Nav_NearestNode(b);
    to = Nav_NearestNode(a);

    if (from < 0 || to < 0) {
        *(Vec3 *)out = *(Vec3 *)a;
        return -1;
    }
    if (from == to) {
        if (Coll_IsBlockedOnGrid0((f32 *)(o + 0x38), a, 0x20FFFF, 0, &hit) == 0) {
            *(Vec3 *)out = *(Vec3 *)a;
        } else {
            Nav_GetNodePos(out, to);
        }
        return to;
    }
    next = Nav_GetNextNode(from, to);
    Nav_GetNodePos(p, next);
    if (Coll_IsBlockedOnGrid0((f32 *)(o + 0x38), p, 0x20FFFF, 0, &hit) != 0) {
        next = from;
    }
    if (next == 0xFF) {
        *(Vec3 *)out = *(Vec3 *)a;
        return -1;
    }
    *(Vec3 *)out = *(Vec3 *)((NavNode *)((next << 6) + (s32)nodes))->pos;
    return (s8)next;
}
