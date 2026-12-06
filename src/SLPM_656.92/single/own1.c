/* File 2's own functions (no File 1 twin), first drafted with m2c, matching. Names and types are placeholders until
   someone works out what they do. */
#include "common.h"
#include "object.h"
#include "item.h"
#include "zone.h"

typedef struct {
    f32 x, y, z;
} Point3;

extern u8 *D_0024B518;
extern u8 D_003FFCA0[][0xDB0];
extern s16 *D_00725530[];
extern u8 D_0049135A[];
extern u8 D_003967F4[][0x3C];   /* ItemSlot 0x24 on */
extern ItemSlot D_003967D0[];
extern DrawObjFull D_00476DD0[];
extern f32 D_002492A4;
void func_007D4900(void);
void func_007D50F0(void);
void func_00838070(void);
Zone *func_007E37F0(f32 *pos);
u16 func_001ADEF0(s32 a);
void func_0082A690(DrawObjFull *o, u16 v);
s32 func_00823780(DrawObjFull *o);
void func_00823340(DrawObjFull *o, s32 a);
s32 Char_FindItemSlot(DrawObjFull *o, u16 id);
u8 func_00836150(DrawObjFull *o, u8 item);
s32 func_008360C0(DrawObjFull *o, u16 id);
void func_00834E60(DrawObjFull *o, u8 item, u8 v);
void func_007E5A60(DrawObjFull *o);

extern s32 D_008534C0[];
s32 func_007E9AD0(u8 *, s32);
s32 func_008232F0(u8 *);
s32 func_0082A6D0(u8 *);
s32 func_0082BE60(u8 *);

s32 func_007D5ED0(void);
void func_007E99D0(u8 *arg0);

typedef struct {
    u8 unk0[2];
    u8 unk2;                /* 0x2: its kind (ItemSlot_GetInfo) */
    s8 unk3;
    u16 unk4;
    u8 unk6[0x22];
    u16 unk28;
} ItemEnt;

typedef struct {
    u8 unk0[0x15];
    u8 unk15;
    u8 unk16;
} ItemKind;

/* By stage (-1 ends): a table of rows and their count (func_007E97D0). */
typedef struct {
    s32 stage;
    u8 *rows;
    u32 count;
} StageRows;

/* By stage (-1 ends): seven-byte rows (0xFF ends): the area, its room and the mode there. */
typedef struct {
    s32 stage;
    u8 *rows;
} StageAreas;

typedef struct {
    u8 b[0x38];
} ModeEntry;

typedef struct {
    s32 off;
    s32 size;
} PackPair;

extern StageRows D_007F23C0[];
extern StageAreas D_008391A0[];
extern ModeEntry D_007F0000[];  /* the partner's mode entries */
extern u16 D_003137BA[];
extern u16 D_003137BC[];
extern u16 D_003137BE[];
extern s32 D_003137FC[];
extern char D_007F2650[];
ItemKind *ItemSlot_GetInfo(u8 kind);
void *memcpy(void *d, const void *s, u32 n);
void *memset(void *p, s32 c, u32 n);
char *strcpy(char *d, const char *s);
s32 gfx_decode_image_dispatch(char *name, void *buf, s32 flags, s32 unused);
void lz_decompress_halfwords(void *src, void *dst);
void rescache_alloc_load_variantA(s32 id, void *data);
s32 rescache_lookup_current(s32 id);
void func_001D0440(s32 id);
void func_006BA8C0(void);
void func_006AB4E0(s32 a);

/* Loads the offline mode's textures (rescache 0x2600 on, kept at D_0024B518 + 0xC) from D_007F2650. */
void func_007D40A0(void) {
    s32 *tex;
    s32 i;
    u8 *file;
    u8 *out;
    char path[0x100];
    PackPair *entry;
    s32 n;

    func_001D0440(0x2600);
    file = (u8 *)D_003137FC[0];
    out = (u8 *)(D_003137FC[0] + 0x100000);
    strcpy(path, D_007F2650);
    if (gfx_decode_image_dispatch(path, file, 1, 0) != 0) {
        n = ((s32 *)file)[1];
        entry = (PackPair *)(file + 8);
        for (tex = (s32 *)(D_0024B518 + 0xC), i = 0; i < n; i++, tex++) {
            lz_decompress_halfwords(file + (entry++)->off, out);
            rescache_alloc_load_variantA(i + 0x2600, out);
            *tex = rescache_lookup_current(i + 0x2600);
        }
        func_006BA8C0();
        func_006AB4E0(-1);
    }
}

extern s32 D_00313814[];
extern s32 D_0031381C[];
extern char D_007F2680[];
extern char D_007F26B0[];
void func_001DAC80(void);
void func_007D40A0(void);
s32 func_006BA8B0(void);
void func_0034F0B0(s32 a);

/* The offline mode's work at D_0024B518, as far as func_007D4190 sets it up. */
typedef struct {
    u8 unk0[0x4C];
    s32 unk4C;              /* 0x4C: a buffer */
    u8 unk50[0x90 - 0x50];
    s32 unk90;
    u8 unk94[0xB4 - 0x94];
    s32 unkB4;              /* 0xB4: the next free byte of that buffer */
} SingleWork;

#define SW ((SingleWork *)D_0024B518)

/* Clears the offline mode's work and loads its images and textures. */
void func_007D4190(void) {
    s32 n;

    D_0024B518 = (u8 *)D_00313814[0];
    memset(D_0024B518, 0, 0x320);
    SW->unk4C = D_0031381C[0];
    n = gfx_decode_image_dispatch(D_007F2680, (void *)SW->unk4C, 1, 0);
    SW->unkB4 = SW->unk4C + n;
    gfx_decode_image_dispatch(D_007F26B0, (void *)SW->unkB4, 1, 0);
    func_001DAC80();
    func_007D40A0();
    SW->unk90 = func_006BA8B0();
    func_0034F0B0(1);
}

/* What makes a partner speak, by its own and the lead's characters (D_007F1370) and by itself
   (D_007F1320): by unk1078, by unk107A, and by the lead's or its own bad status. */
typedef struct {
    u8 by1078[4];
    u8 by107A[4];
    u8 hurt;
} RemarkRule;

extern RemarkRule D_007F1370[][8];
extern RemarkRule D_007F1320[];
extern u8 D_003967D6[][0x3C];   /* ItemSlot's item id */
extern u32 D_00728500[];
extern f32 D_00249154;
u8 Player_GetHealthLevel(s32 i);
u8 Player_GetVirusLevel(s32 i);

s32 func_00836BD0(DrawObjFull *o, u8 *slots, s32 n);
u8 func_007E7060(DrawObjFull *o, u8 *slots, s32 n);
s16 Char_GetItemRoom(DrawObjFull *o);
s32 func_005C1CD0(DrawObjFull *o, u8 kind);
s32 func_005C1430(DrawObjFull *o, u8 item);
void func_005860C0(u8 item);
void func_005C63C0(DrawObjFull *o, s32 kind);
void func_005C6420(DrawObjFull *o, s32 kind);
void func_00566860(s16 id);

/* Runs the step D_0024B518 asks for: 1 func_007D4900 or func_007D50F0, 2 func_00838070. */
void func_007D4890(void) {
    if (D_0024B518 != NULL) {
        if (D_0024B518[0] == 1) {
            if (D_0024B518[1] == 0) {
                func_007D4900();
            } else {
                func_007D50F0();
            }
            return;
        }
        if (D_0024B518[0] == 2) {
            func_00838070();
        }
    }
}

s32 func_007D5ED0(void) {
    return D_008534C0[0] != 0;
}

/* Flags the partner (unk1048 & 2) when its watched character isn't the enemy unk106E names. */
void func_007E2270(DrawObjFull *o) {
    if ((u8)o->unk106E == 0xFF) {
        o->unk1048 |= 2;
    } else if (D_003FFCA0[(u8)o->unk106E] != (u8 *)o->unk1068) {
        o->unk1048 |= 2;
    }
}

/* Without a target (0x106E) and with func_007E37F0 at its place: half the time. */
s32 func_007E3A20(DrawObjFull *o) {
    f32 p[4];

    *(Point3 *)p = *(Point3 *)o->unk38;
    if (FIELD(o, u16, 0x106E) != 0) {    /* (File 2; object.h has no field there) */
        return 0;
    }
    if (func_007E37F0(p) == NULL) {
        return 0;
    }
    return func_001ADEF0(1) % 100 < 50;
}

/* Whether item entry e can be used here: not a kind with unk16 while unk28 is 0, nor entry 0x54 in
   stage 6. */
s32 func_007E4B20(void *o, ItemEnt *e) {
    if (e->unk28 == 0) {
        if (ItemSlot_GetInfo(e->unk2)->unk16 != 0) {
            return 0;
        }
    }
    if (D_003137BA[0] == 6) {
        if (e->unk28 == 0 && e->unk3 != 0 && e->unk4 == 0x54) {
            return 0;
        }
    }
    return 1;
}

/* For each of the four items on the partner (unkC84) other than the one in hand: loads the first of
   0x101-0x105 its kind (0x18-0x1B) allows. */
void func_007E5A60(DrawObjFull *o) {
    s32 i;
    u8 it;
    s16 kind;
    s32 j;
    s32 n;
    u8 r;

    for (i = 0; i < 4; i++) {
        it = o->unkC84[i];
        if (it != 0 && it != o->unkC7C) {
            kind = D_003967D0[it].unk6;
            if (kind >= 0x17 && kind < 0x1C && kind != 0x17) {
                n = kind - 0x17;
                for (j = 0; j < 5; j++) {
                    r = func_008360C0(o, j + 0x101);
                    if (j < n) {
                        func_00834E60(o, it, r);
                        break;
                    }
                }
            }
        }
    }
}

/* Of list's items 0x1A2-0x1A4, the one with the least func_00836150; -1 without. */
s8 func_007E85E0(DrawObjFull *o, u8 *list, s32 n) {
    s32 i;
    s8 best = -1;
    u8 low = 0xFF;
    u8 it;
    u16 kind;
    u8 v;

    for (i = 0; i < n; i++) {
        it = list[i];
        if (it != 0) {
            kind = D_003967D0[it].unk6;
            if ((u32)(kind - 0x1A2) <= 1 || kind == 0x1A4) {
                v = func_00836150(o, it);
                if (v < low) {
                    low = v;
                    best = i;
                }
            }
        }
    }
    return best;
}

/* Which of list's n room items with ids 0xF to 0x12 func_00836150 rates lowest for obj (-1: none). */
s8 func_007E8790(DrawObjFull *obj, u8 *list, s32 n) {
    s32 i;
    s8 best;
    u8 low;
    u8 rate;

    best = -1;
    low = 0xFF;
    for (i = 0; i < n; i++) {
        if (list[i] != 0 && D_003967D0[list[i]].unk6 >= 0xF && D_003967D0[list[i]].unk6 < 0x13) {
            rate = func_00836150(obj, list[i]);
            if (rate < low) {
                best = i;
                low = rate;
            }
        }
    }
    return best;
}

/* How a partner reacts to the lead's item (0xFF: not): 0xF at low health, 0x10-0x11 by status, 0x12
   by unkBAC against the lead's D_00728500. */
u8 func_007E8930(DrawObjFull *o, s32 item) {
    f32 hp;
    u8 r = 0xFF;

    if (*(s16 *)D_003967F4[(u8)item] <= 0) {
        return r;
    }
    switch (*(u16 *)D_003967D6[(u8)item]) {
    case 0xF:
        hp = (f32)D_00476DD0[0].unk544 / (f32)D_00476DD0[0].unk546;
        if (hp <= D_002492A4) {
            r = 8;
        }
        break;
    case 0x10:
        if (D_00476DD0[0].unkBA0 & 2) {
            r = 7;
        }
        break;
    case 0x11:
        if (D_00476DD0[0].unkBA0 & 1) {
            r = 9;
        }
        break;
    case 0x12:
        if (!((f32)(u32)D_00476DD0[0].unkBAC / (f32)(u32)D_00728500[D_00476DD0[0].unkB98] <= D_00249154)) {
            r = 0xA;
        }
        break;
    }
    return r;
}

/* The item the partner should load: func_007E7060's (while talk state 2) or the one of its own
   (below 0x190) with the most func_00836150. */
u8 func_007E6EF0(DrawObjFull *o) {
    u8 r = 0;
    s32 n;
    u8 it;
    u8 slots[8];
    u8 v;
    s32 i;
    s32 best = -1;
    u8 most = 0;
    s32 j;

    if (o->unkBA4 & 0x2000000) {
        return 0;
    }
    if (o->f2_unk10BA & 0x20) {
        return 0;
    }
    n = func_00836BD0(o, slots, 8);
    for (i = 0; i < n; i++) {
        if (slots[i] == o->unkC7C) {
            slots[i] = 0;
        }
    }
    if (o->unk1077 == 2) {
        r = func_007E7060(o, slots, n);
    }
    if (r == 0) {
        for (j = 0; j < n; j++) {
            it = slots[j];
            if (it != 0 && D_003967D0[it].unk6 < 0x190) {
                v = func_00836150(o, it);
                if (v >= most) {
                    most = v;
                    best = j;
                }
            }
        }
        if (best >= 0) {
            r = slots[best];
        }
    }
    return r;
}

/* The partner says kind's line (unkB98 6 has a second set): with none left, first reloads the
   item that gives it; sound, when set, plays after. */
s32 func_007E9040(DrawObjFull *o, s32 kind, s16 sound) {
    s8 how = 0;
    s16 a;
    s16 b;
    s8 from;
    u8 item;
    s32 i;

    a = Char_GetItemRoom(o);
    b = o->unkB98 == 6 ? (s16)func_005C1CD0(o, (u8)kind) : 0;
    if ((u8)kind == 0) {
        return 0;
    }
    if (a + b <= 0) {
        from = 0;
        item = 0;
        for (i = 0; i < 4; i++) {
            if (o->unkC84[i] != 0 && ItemSlot_GetInfo(o->unkC84[i])->unk15 <= 0 && func_00836150(o, o->unkC84[i]) > 0) {
                item = o->unkC84[i];
                from = 1;
            }
        }
        if (o->unkB98 == 6) {
            for (i = 0; i < 4; i++) {
                if (o->unkC88[i + 1] != 0 && ItemSlot_GetInfo(o->unkC88[i + 1])->unk15 <= 0 &&
                    func_00836150(o, o->unkC88[i + 1]) > 0) {
                    item = o->unkC88[i + 1];
                    from = 2;
                }
            }
        }
        if (from != 0 && func_005C1430(o, item) == 0) {
            func_005860C0(item);
            how = from;
        }
    } else if (a > 0) {
        how = 1;
    } else if (b > 0) {
        how = 2;
    }
    switch (how) {
    case 1:
        func_005C63C0(o, kind);
        break;
    case 2:
        func_005C6420(o, kind);
        break;
    default:
        return 0;
    }
    if (sound > 0) {
        func_00566860(sound);
    }
    return 1;
}

/* What the first player is told about item (its D_003967F4 count 0 or less) by status and health. */
u8 func_007E8AD0(DrawObjFull *o, u8 item) {
    f32 hp;
    s32 status;
    u8 r = 0;

    if (*(s16 *)D_003967F4[item] > 0) {
        return 0;
    }
    hp = (f32)D_00476DD0[0].unk544 / (f32)D_00476DD0[0].unk546;
    status = D_00476DD0[0].unkBA0;
    if (status & 2) {
        r = Char_FindItemSlot(o, 0x137);
    } else if (hp <= D_002492A4) {
        r = Char_FindItemSlot(o, 0x136);
    } else if (status & 1) {
        r = Char_FindItemSlot(o, 0x13A);
    }
    return r;
}


/* Puts partner o in mode n of the stage's table (by the lead's and its own character), with the
   mode's entry. */
/* (File 2's 0x10D8-0x10F3; object.h has no fields there.) */
void func_007E97D0(DrawObjFull *o, u32 n) {
    s32 mode = 0x309;
    u32 count;
    StageRows *s;
    u8 *rows;
    DrawObjFull *lead = D_00476DD0;

    for (s = D_007F23C0, rows = NULL; s->stage != -1; s++) {
        if (s->stage == D_003137BA[0]) {
            rows = s->rows;
            count = s->count;
            break;
        }
    }
    if (rows == NULL) {
        mode = 0;
    }
    if (n >= count) {
        mode = 0;
    }
    if (mode == 0x309) {
        mode = rows[lead->unkB98 + n * 0x40 + o->unkB98 * 8];
        if (mode >= 0x57U) {
            mode = 0;
        }
    }
    o->mode = n;
    o->f2_unk100C = mode;
    FIELD(o, ModeEntry *, 0x10D8) = &D_007F0000[mode];
    memcpy((u8 *)o + 0x10DC, &D_007F0000[mode], 8);
    memset((u8 *)o + 0x10E4, 0, 8);
    memset((u8 *)o + 0x10EC, 0, 8);
}

/* Gives the three players the area's mode (D_008391A0). */
void func_007E98E0(void) {
    StageAreas *s;
    u8 *rows;
    s32 mode = 0;
    u32 i;

    for (s = D_008391A0, rows = NULL; s->stage != -1; s++) {
        if (s->stage == D_003137BA[0]) {
            rows = s->rows;
            break;
        }
    }
    if (rows != NULL) {
        for (; rows[0] != 0xFF; rows += 7) {
            if (rows[0] == D_003137BC[0] && rows[1] == D_003137BE[0]) {
                mode = rows[2];
                break;
            }
        }
    }
    for (i = 0; i < 3; i++) {
        func_007E97D0(&D_00476DD0[i], mode);
    }
}

/* Once a frame, every player: remembers its states and sets what it has to say (f2_unk1094). */
void func_007E9620(void) {
    s32 i;
    DrawObjFull *p;
    DrawObjFull *lead = D_00476DD0;
    RemarkRule *r;

    for (i = 0; i < 8; i++) {
        p = &D_00476DD0[i];
        p->unk1082 = 0;
        p->f2_unk1094[1] = 0;
        p->f2_unk1094[0] = 0;
        if (p->unk1076 != p->unk1075) {
            p->unk1082 = 1;
        }
        p->unk1076 = p->unk1075;
        p->unk106F = p->unk54F;
        p->unk1079 = p->unk1078;
        p->unk107B = p->unk107A;
        p->unk1078 = Player_GetHealthLevel(i);
        p->unk107A = Player_GetVirusLevel(i);
        /* match: the index in this order. */
        r = (RemarkRule *)((u8 *)D_007F1370 + (lead->unkB98 * 9 + p->unkB98 * 72));
        if (r->by1078[lead->unk1078] != 0) {
            p->f2_unk1094[0] = 1;
        }
        if (r->by107A[lead->unk107A] != 0) {
            p->f2_unk1094[0] = 1;
        }
        if (((lead->unkBA0 & 1) || (lead->unkBA0 & 2)) && r->hurt != 0) {
            p->f2_unk1094[0] = 1;
        }
        r = &D_007F1320[p->unkB98];
        if (r->by1078[p->unk1078] != 0) {
            p->f2_unk1094[1] = 1;
        }
        if (r->by107A[p->unk107A] != 0) {
            p->f2_unk1094[1] = 1;
        }
        if (((p->unkBA0 & 1) || (p->unkBA0 & 2)) && r->hurt != 0) {
            p->f2_unk1094[1] = 1;
        }
    }
}

void func_007E99D0(u8 *arg0) {
    s32 var_a1;
    u8 *temp_a0;

    var_a1 = 0;
    *(s32 *)((u8 *)arg0 + 0xF90) = 0;
    *(s32 *)((u8 *)arg0 + 0xF88) = 0;
    *(s32 *)((u8 *)arg0 + 0xF94) = 0;
    do {
        temp_a0 = arg0 + (var_a1 * 8);
        var_a1 += 1;
        *(s16 *)((u8 *)temp_a0 + 0xFA8) = 0;
        *(s16 *)((u8 *)temp_a0 + 0xFAA) = 0;
        *(s16 *)((u8 *)temp_a0 + 0xFAC) = 0;
        *(s16 *)((u8 *)temp_a0 + 0xFAE) = 0;
    } while (var_a1 < 2);
    *(s8 *)((u8 *)arg0 + 0x100E) = 1;
    *(s8 *)((u8 *)arg0 + 0x100F) = 0;
    *(s8 *)((u8 *)arg0 + 0x10BC) = 0;
    if ((*(u8 *)0x3137B2 == 0) && (*(u8 *)((u8 *)arg0 + 0x100D) == 0) && (*(u8 *)((u8 *)arg0 + 0xBE8) == 0) && (*(u8 *)0x49135D == 0) && !(*(s32 *)((u8 *)arg0 + 0xBB8) & 0x40)) {
        func_007E9AD0(arg0, var_a1);
        if (*(u16 *)((u8 *)arg0 + 0x10BA) & 0x800) {
            *(u16 *)((u8 *)arg0 + 0x546) = (u16) (*(u16 *)((u8 *)arg0 + 0x546) | 4);
        }
        func_008232F0(arg0);
        if (*(u8 *)((u8 *)arg0 + 0x1077) != 0) {
            func_0082BE60(arg0);
            return;
        }
        func_0082A6D0(arg0);
    }
}

/* The partner's thinking step 0xB: waits for unkFF8 to clear, then picks by 0xCBE. */
s32 func_007EDB70(DrawObjFull *o) {
    if (o->unkFFC[0] == 0) {
        o->unkFFC[0]++;
        func_0082A690(o, 0xB);
    }
    if (o->unkFF8 == 0) {
        if (o->unk1096 != 0 && func_00823780(o) != 0) {
            return 1;
        }
        switch (FIELD(o, u16, 0xCBE)) {    /* (File 2) */
        case 0x3201:
        case 0x2B02:
        case 0xA0:
            func_00823340(o, 3);
            break;
        case 0x2CF4:
        default:
            func_00823340(o, 0);
            break;
        }
    }
    return 0;
}

/* Of D_00725530's row, which of four columns is greatest for p's id (Char_FindItemSlot 0x19E on). */
s32 func_007EE0E0(DrawObjFull *o, u8 *p) {
    u32 i;
    s32 who;
    s16 *tbl = D_00725530[D_0049135A[0] & 3];
    s16 best;
    s32 n;

    if (p == NULL) {
        return 0;
    }
    n = FIELD(p, s16, 0x62);
    best = tbl[n];
    who = 0;
    for (i = 0; i < 4; i++) {
        if (best < tbl[i * 8 + n]) {
            best = tbl[i * 8 + n];
            who = i;
        }
    }
    return Char_FindItemSlot(o, who + 0x19E);
}

extern Zone *D_0023BD90;        /* the room's zones */
f32 flvecCalcDistance(const f32 *a, const f32 *b);

#ifdef NON_MATCHING   /* the 10000 range is converted at run time and the walk is entered at its test (15) */
/* Whether height y is within zone z (200 under it at most). */
static inline s32 ZoneAtHeight(Zone *z, f32 y) {
    s32 r = 0;

    if (z->top > y) {
        if (z->top <= 200.0f + y) {
            r = 1;
        }
    } else if (z->top < y) {
        if (!(z->bottom < y)) {
            r = 1;
        }
    } else {
        r = 1;
    }
    return r;
}

/* The nearest on kind 7 zone of id 4 at pos's height (within 10000); pos moves to its centre. */
#pragma push
#pragma optimize_for_size off
Zone *func_007E37F0(f32 *pos) {
    Zone *z;
    Zone *found = NULL;
    f32 min = 10000;
    Vec3 at;
    Vec3 best;
    f32 d;

    best = *(Vec3 *)pos;
    z = D_0023BD90;
    while (z != NULL) {
        if (z->on == 0) {
            z = z->next;
            continue;
        }
        if (z->unk3D != 0) {
            z = z->next;
            continue;
        }
        if (z->kind != 7) {
            z = z->next;
            continue;
        }
        if (z->unk4C != 4) {
            z = z->next;
            continue;
        }
        if (ZoneAtHeight(z, pos[1])) {
            at.x = (z->corner[0][0] + z->corner[1][0] + z->corner[2][0] + z->corner[3][0]) / 4;
            at.y = z->top;
            at.z = (z->corner[0][1] + z->corner[1][1] + z->corner[2][1] + z->corner[3][1]) / 4;
            d = flvecCalcDistance(pos, &at.x);
            if (d <= min) {
                min = d;
                found = z;
                best = at;
            }
        }
        z = z->next;
    }
    *(Vec3 *)pos = best;
    return found;
}
#pragma pop
#endif

/* A partner's remark table entry (D_007F1640, 0x23 bytes): by danger level three remarks and the chance of one
   for each character. */
typedef struct {
    s8 kind;                /* 0x00: 1: half the time with a gesture, 2: always */
    s8 unk1;                /* 0x01 */
    u8 say[3][3];           /* 0x02: per danger level (0 ends) */
    s8 chance[3][8];        /* 0x0B: percent, per level and character */
} Remark2;

/* The partner's remark fields as this sets them (File 2's layout). */
typedef struct {
    u8 unk0[0x10BD];
    u8 unk10BD;             /* 0x10BD */
    u8 unk10BE;             /* 0x10BE */
    u8 unk10BF;
    s16 unk10C0;            /* 0x10C0 */
    s16 unk10C2;            /* 0x10C2 */
} RemarkOrder;

extern Remark2 D_007F1640[];
extern u8 D_003137AC[];         /* (File 2's options, +0xC) 1: 30 frames a second */

/* Has the partner make remark id (bit 0x80: remark 9 straight away), by chance for its character and danger
   level; with a gesture (7) when the entry's kind asks. */
void func_007EDED0(DrawObjFull *obj, s32 id) {
    RemarkOrder *o = (RemarkOrder *)obj;
    s32 gesture;
    Remark2 *r = &D_007F1640[id & 0x7F];
    u8 say = 0;
    s32 next;

    /* match: the chance read summed in this order; chance[unk1077][unkB98] adds the row first */
    if (func_001ADEF0(1) % 100 < *(r->chance[0] + obj->unkB98 + obj->unk1077 * 8)) {
        switch (r->kind) {
        default:
            gesture = 0;
            break;
        case 1:
            gesture = func_001ADEF0(1) & 1;
            break;
        case 2:
            gesture = 1;
            break;
        }
        if (id & 0x80) {
            say = 9;
        } else if ((next = r->say[obj->unk1077][0]) != 0) {
            say = next;
            if (func_001ADEF0(1) % 100 >= 70) {
                if ((next = r->say[obj->unk1077][1]) != 0) {
                    say = next;
                    if (func_001ADEF0(1) % 100 >= 70) {
                        next = r->say[obj->unk1077][2];
                        if (next == 0) {
                            say = r->say[obj->unk1077][0];
                        } else {
                            say = next;
                        }
                    }
                }
            }
        }
        if (say != 0) {
            if (gesture != 0) {
                o->unk10BD = 7;
                o->unk10C0 = r->unk1;
                o->unk10BE = say;
                o->unk10C2 = D_003137AC[0] != 0 ? 0x1F : 0x3E;
            } else {
                o->unk10BD = say;
                o->unk10C0 = r->unk1;
                o->unk10BE = 0;
                o->unk10C2 = 0;
            }
        }
    }
}
