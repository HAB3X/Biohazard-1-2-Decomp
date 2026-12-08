/* GAME.BIN: online room script ops that disarm zones and switches (both games). */

#include "common.h"
#include "ver.h"
#include "zone.h"
#include "sgl.h"

extern s32 D_0023C008; /* the id of the player the script runs as */
extern s32 D_0023C00C; /* 0: ours, 1: another player's */

/* Op 0x59 online: Disarms the kind-3 zones (sub-kinds 1 and 3) and the kind-4 zones (0x64 1) with id args[0], and the
   matching offline switches. */
s32 script_op_disarm_switch_zones_b(u32 *args) {
    s32 id;
    Zone *z;
    SglSwitch *e;
    s32 i;

    id = args[0];
    if (D_0023C00C == 0) {
        if (D_0023BD88 == 0x80) {
            return 0;
        }
        z = D_0023BD90;
        while (z != NULL) {
            if (z->kind == 3 && (z->unk44 == 1 || z->unk44 == 3)) {
                if (z->u.id == id) {
                    z->on = 0;
                }
                z = z->next;
            } else if (z->kind == 4 && FIELD(z, s32, 0x64) == 1) {
                if (z->u.id == id) {
                    z->on = 0;
                }
                z = z->next;
            } else {
                z = z->next;
            }
        }
    }
    e = D_0084E2B0[D_0023C008].sw;
    for (i = 0; i < D_0084E2B0[D_0023C008].n; i++, e++) {
        if (e->kind == 3 && e->id == id && (e->id2 == 1 || e->id2 == 3)) {
            e->on = 0;
        }
    }
    return 0;
}

/* Online: Arms the kind-1 zones with id args[0] and the matching offline switches. */
s32 script_op_arm_zones_1(u32 *args) {
    s32 id;
    Zone *z;
    s32 i;
    SglSwitch *e;

    id = args[0];
    if (D_0023C00C == 0) {
        if (D_0023BD88 == 0x80) {
            return 0;
        }
        z = D_0023BD90;
        while (z != NULL) {
            if (z->kind == 1) {
                if (z->u.id == id) {
                    z->on = 1;
                }
                z = z->next;
            } else {
                z = z->next;
            }
        }
    }
    e = D_0084E2B0[D_0023C008].sw;
    for (i = 0; i < D_0084E2B0[D_0023C008].n; i++, e++) {
        if (e->kind == 1 && e->id == id) {
            e->on = 1;
        }
    }
    return 0;
}

/* Online: Disarms the kind-1 zones with id args[0] and the matching offline switches. */
s32 script_op_disarm_zones_1(u32 *args) {
    s32 id;
    Zone *z;
    s32 i;
    SglSwitch *e;

    id = args[0];
    if (D_0023C00C == 0) {
        if (D_0023BD88 == 0x80) {
            return 0;
        }
        z = D_0023BD90;
        while (z != NULL) {
            if (z->kind == 1) {
                if (z->u.id == id) {
                    z->on = 0;
                }
                z = z->next;
            } else {
                z = z->next;
            }
        }
    }
    e = D_0084E2B0[D_0023C008].sw;
    for (i = 0; i < D_0084E2B0[D_0023C008].n; i++, e++) {
        if (e->kind == 1 && e->id == id) {
            e->on = 0;
        }
    }
    return 0;
}

/* Online: Arms the kind-0 and kind-2 zones with id args[0] and the matching offline switches. */
s32 script_op_arm_zones_0_2(u32 *args) {
    s32 id;
    Zone *z;
    s32 i;
    SglSwitch *e;

    id = args[0];
    if (D_0023C00C == 0) {
        if (D_0023BD88 == 0x80) {
            return 0;
        }
        z = D_0023BD90;
        while (z != NULL) {
            if (z->kind == 0) {
                if (z->u.id == id) {
                    z->on = 1;
                }
                z = z->next;
            } else if (z->kind == 2) {
                if (z->u.id == id) {
                    z->on = 1;
                }
                z = z->next;
            } else {
                z = z->next;
            }
        }
    }
    e = D_0084E2B0[D_0023C008].sw;
    for (i = 0; i < D_0084E2B0[D_0023C008].n; i++, e++) {
        if ((e->kind == 0 || e->kind == 2) && e->id == id) {
            e->on = 1;
        }
    }
    return 0;
}

/* Online: Disarms the kind-0 and kind-2 zones with id args[0] and the matching offline switches. */
s32 script_op_disarm_zones_0_2(u32 *args) {
    s32 id;
    Zone *z;
    s32 i;
    SglSwitch *e;

    id = args[0];
    if (D_0023C00C == 0) {
        if (D_0023BD88 == 0x80) {
            return 0;
        }
        z = D_0023BD90;
        while (z != NULL) {
            if (z->kind == 0) {
                if (z->u.id == id) {
                    z->on = 0;
                }
                z = z->next;
            } else if (z->kind == 2) {
                if (z->u.id == id) {
                    z->on = 0;
                }
                z = z->next;
            } else {
                z = z->next;
            }
        }
    }
    e = D_0084E2B0[D_0023C008].sw;
    for (i = 0; i < D_0084E2B0[D_0023C008].n; i++, e++) {
        if ((e->kind == 0 || e->kind == 2) && e->id == id) {
            e->on = 0;
        }
    }
    return 0;
}

/* Online: sets the value args[1] and the byte args[2] of the kind-0 zones with id args[0], and the value of the
   matching offline switches that are on. */
s32 script_op_set_zone_value(u32 *args) {
    s32 id;
    s32 v;
    u8 w;
    Zone *z;
    s32 i;
    SglSwitch *e;

    id = args[0];
    v = args[1];
    w = args[2];
    if (D_0023C00C == 0) {
        if (D_0023BD88 == 0x80) {
            return 0;
        }
        z = D_0023BD90;
        while (z != NULL) {
            if (z->kind == 0) {
                if (z->u.id == id) {
                    z->unk6C = v;
                    z->unk72 = w;
                }
                z = z->next;
            } else {
                z = z->next;
            }
        }
    }
    e = D_0084E2B0[D_0023C008].sw;
    for (i = 0; i < D_0084E2B0[D_0023C008].n; i++, e++) {
        if (e->on != 0 && e->kind == 0 && e->id == id) {
            e->val = v;
        }
    }
    return 0;
}

/* Arms the zones of kind args[0] picked by id args[1] (and args[2] for kinds 2 and 3). */
s32 script_op_enable_typed_linked_records(u32 *args) {
    s32 kind;
    s32 id;
    s32 id2;
    Zone *z;

    kind = args[0];
    id = args[1];
    id2 = args[2];
    if (D_0023BD88 == 0x80) {
        return 0;
    }
    z = D_0023BD90;
    while (z != NULL) {
        if (kind != z->kind) {
            z = z->next;
        } else {
            switch (z->kind) {
            case 0:
                if (z->u.id == id) {
                    z->on = 1;
                }
                z = z->next;
                break;
            case 1:
                if (z->u.id == id) {
                    z->on = 1;
                }
                z = z->next;
                break;
            /* match: the original re-tests the kind in case 2 and then leaves the switch */
            case 2:
                if (z->kind == 2) {
                    if (z->u.id == id && FIELD(z, s32, 0x50) == id2) {
                        z->on = 1;
                    }
                    z = z->next;
                    break;
                }
                z = z->next;
                break;
            case 3:
                if (z->u.id == id && (z->unk44 & 1) == id2) {
                    z->on = 1;
                }
                z = z->next;
                break;
            case 4:
                if (z->unk44 == id) {
                    z->on = 1;
                }
                z = z->next;
                break;
            case 6:
                if (FIELD(z, s32, 0x54) == id) {
                    z->on = 1;
                }
                z = z->next;
                break;
            case 7:
                if (FIELD(z, s32, 0x70) == id) {
                    z->on = 1;
                }
                z = z->next;
                break;
            case 11:
                if (z->u.id == id) {
                    z->on = 1;
                }
                z = z->next;
                break;
            case 13:
                if (z->unk44 == id) {
                    z->on = 1;
                }
                z = z->next;
                break;
            default:
                z = z->next;
                break;
            }
        }
    }
    return 0;
}

/* Disarms the zones of kind args[0] picked by id args[1] (and args[2] for kinds 2 and 3). */
s32 script_op_disable_typed_linked_records(u32 *args) {
    s32 kind;
    s32 id;
    s32 id2;
    Zone *z;

    kind = args[0];
    id = args[1];
    id2 = args[2];
    if (D_0023BD88 == 0x80) {
        return 0;
    }
    z = D_0023BD90;
    while (z != NULL) {
        if (kind != z->kind) {
            z = z->next;
        } else {
            switch (z->kind) {
            case 0:
                if (z->u.id == id) {
                    z->on = 0;
                }
                z = z->next;
                break;
            case 1:
                if (z->u.id == id) {
                    z->on = 0;
                }
                z = z->next;
                break;
            /* match: the original re-tests the kind in case 2 and falls through into case 3 */
            case 2:
                if (z->kind == 2) {
                    if (z->u.id == id && FIELD(z, s32, 0x50) == id2) {
                        z->on = 0;
                    }
                    z = z->next;
                    break;
                }
                z = z->next;
            case 3:
                if (z->u.id == id && (z->unk44 & 1) == id2) {
                    z->on = 0;
                }
                z = z->next;
                break;
            case 4:
                if (z->unk44 == id) {
                    z->on = 0;
                }
                z = z->next;
                break;
            case 6:
                if (FIELD(z, s32, 0x54) == id) {
                    z->on = 0;
                }
                z = z->next;
                break;
            case 7:
                if (FIELD(z, s32, 0x70) == id) {
                    z->on = 0;
                }
                z = z->next;
                break;
            case 11:
                if (z->u.id == id) {
                    z->on = 0;
                }
                z = z->next;
                break;
            case 13:
                if (z->unk44 == id) {
                    z->on = 0;
                }
                z = z->next;
                break;
            default:
                z = z->next;
                break;
            }
        }
    }
    return 0;
}
