/* GAME.BIN (File 1 only): the upload buffers of the item icons and of the file icons. */

#include "common.h"

/* The item icon upload buffer: the icons' colour tables and two packet lists that send them to the GS. */
typedef struct {
    u8 pad0[4];
    s32 unk4;
    u8 pad8[0x14 - 8];
    u32 clutCount;          /* 0x14: how many 256-colour tables */
    s32 start;              /* 0x18: where the buffer begins */
    u8 *clut;               /* 0x1C: the tables, 4 bytes per colour (alpha last) */
    u8 *packets[2];         /* 0x20: the two upload packet lists */
    u8 *packetEnd[2];       /* 0x28: where each list ends */
    s32 unk30;
    s32 unk34;
    s32 clutBase;           /* 0x38 */
    s32 unk3C;
    s32 used;               /* 0x40: bytes of the buffer in use */
    s32 unk44;
    u8 pad48[0x50 - 0x48];
    s32 unk50;
    u8 pad54[4];
    s32 unk58;
    s32 unk5C;
    s32 unk60;
    s32 unk64;
    s32 unk68;
} ItemIconBuf;

/* The file icon upload buffer; it sits in the same object, 0xA0 bytes on. */
typedef struct {
    u8 pad0[0xA0];
    u32 clutCount;          /* 0xA0: how many 256-colour tables */
    s32 start;              /* 0xA4: where the buffer begins */
    u8 *clut;               /* 0xA8: the tables, 4 bytes per colour (alpha last) */
    u8 *packets[2];         /* 0xAC: the two upload packet lists */
    u8 *packetEnd[2];       /* 0xB4: where each list ends */
    s32 unkBC;
    s32 unkC0;
    s32 clutBase;           /* 0xC4 */
    s32 unkC8;
    s32 used;               /* 0xCC: bytes of the buffer in use */
    s32 unkD0;
} FileIconBuf;

extern ItemIconBuf D_00720AA0;
extern s32 D_00720AA4[];
extern s32 D_00720AAC[];
extern s32 D_00720AB0[];
extern s32 D_00720AB4[];
extern s32 D_00720AB8[];
extern s32 D_00720ABC[];
extern s32 D_00720AE4[];
extern s32 D_00720B34[];
extern s32 D_00720B38[];
extern s32 D_00720B3C[];
extern s32 D_00720B40[];
extern s32 D_00720B44[];
extern s32 D_00720B48[];
extern u8 D_0048C00C[];

/* match: the callee reads only its first two arguments; passing the packet start as a third one puts it in a2, as the
   original has it, and makes the `addiu a1,a2,0x50` come early. */
u32 *append_item_icon_clut_upload_reference(u8 *o, u32 *p, u8 *start);
u32 *append_file_clut_upload_reference(u8 *o, u32 *p, u8 *start);

/* Lays out the item icon upload buffer from `base` and fills in the two packet lists that upload the icon colour
   tables (their alpha is halved first unless the display mode says otherwise); returns the first free address after
   the buffer. `clutBase` is the GS address the colour tables go to. */
s32 setup_image_packet_buffers(s32 unused0, s32 base, s32 unused2, s32 clutBase) {
    s32 n;
    u8 *alpha;
    u8 a;
    s32 aligned;
    s32 listSize;
    ItemIconBuf *buf = &D_00720AA0;
    u8 *slot;
    u8 *end;
    s32 i;

    D_00720AB8[0] = base;
    D_00720AA4[0] = 0x30;
    D_00720AAC[0] = 0x75;
    D_00720AB0[0] = 0x900;
    D_00720AB4[0] = 2;
    D_00720AE4[0] = 0x28;
    aligned = (base + D_00720AB0[0] * D_00720AAC[0] + 0x3F) & ~0x3F;
    D_00720ABC[0] = aligned;
    end = (u8 *)((aligned + (D_00720AB4[0] << 10) + 0x3F) & ~0x3F);
    if (D_0048C00C[0] == 0) {
        for (alpha = buf->clut, alpha += 3, n = 0; n < (s32)(buf->clutCount << 8); n++, alpha += 4) {
            a = *alpha;
            if (a != 0) {
                if (a == 0xFF) {
                    *alpha = 0x80;
                } else {
                    *alpha = a >> 1;
                    if (*alpha == 0) {
                        *alpha = 1;
                    }
                }
            }
        }
    }
    listSize = (buf->clutCount * 0x90 + 0x9F + buf->unk44 * 0x120) & ~0x3F;
    buf->clutBase = clutBase;
    buf->unk3C = clutBase + 0x20;
    for (i = 0; i < 2; i++) {
        u8 *list = end;

        slot = (u8 *)buf + i * 4;
        *(s32 *)(slot + 0x20) = (s32)end;
        end += listSize;
        *(s32 *)(list + 0) = 0x10000004;
        *(s32 *)(list + 4) = 0;
        *(s32 *)(list + 8) = 0;
        *(s32 *)(list + 12) = 0x51000004;
        *(s64 *)(list + 0x10) = 3 | ((s64)0x10000000 << 32);
        *(s64 *)(list + 0x18) = 0xE;
        *(s64 *)(list + 0x20) = 0x3000F;
        *(s64 *)(list + 0x28) = 0x47;
        *(s64 *)(list + 0x30) = 0x44;
        *(s64 *)(list + 0x38) = 0x42;
        *(s64 *)(list + 0x40) = 5;
        *(s64 *)(list + 0x48) = 8;
        *(s32 *)(slot + 0x28) = (s32)append_item_icon_clut_upload_reference((u8 *)buf, (u32 *)(list + 0x50), list);
    }
    buf->unk30 = 0;
    buf->unk34 = (s32)buf->packetEnd[0];
    buf->used = (s32)end - buf->start;
    buf->unk50 = buf->unk4;
    buf->unk58 = 0;
    buf->unk5C = 0;
    buf->unk60 = -2;
    buf->unk64 = 0;
    buf->unk68 = 0x80808080;
    return (s32)end;
}

/* The same for the file icon upload buffer: its sizes, the halved palette alpha and the two packet lists; returns the
   first free address after the buffer. */
s32 setup_file_image_packet_buffers(s32 unused0, s32 base, s32 unused2, s32 clutBase) {
    s32 n;
    u8 *alpha;
    u8 a;
    s32 aligned;
    s32 listSize;
    FileIconBuf *buf = (FileIconBuf *)&D_00720AA0;
    u8 *slot;
    u8 *end;
    s32 i;

    D_00720B44[0] = base;
    D_00720B34[0] = 0x80;
    D_00720B38[0] = 7;
    D_00720B3C[0] = 0x4000;
    D_00720B40[0] = 7;
    aligned = (base + D_00720B3C[0] * D_00720B38[0] + 0x3F) & ~0x3F;
    D_00720B48[0] = aligned;
    end = (u8 *)((aligned + (D_00720B40[0] << 10) + 0x3F) & ~0x3F);
    if (D_0048C00C[0] == 0) {
        for (alpha = buf->clut, alpha += 3, n = 0; n < (s32)(buf->clutCount << 8); n++, alpha += 4) {
            a = *alpha;
            if (a != 0) {
                if (a == 0xFF) {
                    *alpha = 0x80;
                } else {
                    *alpha = a >> 1;
                    if (*alpha == 0) {
                        *alpha = 1;
                    }
                }
            }
        }
    }
    listSize = (buf->clutCount * 0x90 + 0x1BF) & ~0x3F;
    buf->clutBase = clutBase;
    buf->unkC8 = clutBase + 0x40;
    for (i = 0; i < 2; i++) {
        u8 *list = end;

        slot = (u8 *)buf + i * 4;
        *(s32 *)(slot + 0xAC) = (s32)end;
        end += listSize;
        *(s32 *)(list + 0) = 0x10000004;
        *(s32 *)(list + 4) = 0;
        *(s32 *)(list + 8) = 0;
        *(s32 *)(list + 12) = 0x51000004;
        *(s64 *)(list + 0x10) = 3 | ((s64)0x10000000 << 32);
        *(s64 *)(list + 0x18) = 0xE;
        *(s64 *)(list + 0x20) = 0x3000F;
        *(s64 *)(list + 0x28) = 0x47;
        *(s64 *)(list + 0x30) = 0x44;
        *(s64 *)(list + 0x38) = 0x42;
        *(s64 *)(list + 0x40) = 5;
        *(s64 *)(list + 0x48) = 8;
        *(s32 *)(slot + 0xB4) = (s32)append_file_clut_upload_reference((u8 *)buf, (u32 *)(list + 0x50), list);
    }
    buf->unkD0 = 0;
    buf->unkBC = 0;
    buf->unkC0 = (s32)buf->packetEnd[0];
    buf->used = (s32)end - buf->start;
    return (s32)end;
}

typedef struct {
    u8 pad0[0x48];
    s16 x;
    s16 left;
    s16 unk4C;
    s16 z;
    u8 pad50[0x5C - 0x50];
} MapEnt;
typedef struct {
    u8 pad0[0x78];
    MapEnt *tbl;
} MapView;
typedef struct {
    u8 pad0[0x14];
    u8 map;
    u8 pad15[7];
    f32 scale;
    f32 zoom;
} MapActor;
extern s32 D_00720B18[];
extern u8 D_00476E08[];
extern u8 D_00476E10[];

/* Projects an actor's x and z into the selected map's coordinates; returns 0 when the map view is off or unset. */
s32 project_actor_xz_to_selected_map_coordinates_candidate(MapActor *a, s32 map, f32 *out);
#ifdef NON_MATCHING   /* register allocation differs: the -1 constant is loaded before the table pointer in the original, so the map entry offset uses other registers (about 30 words differ, same instruction count) */
s32 project_actor_xz_to_selected_map_coordinates_candidate(MapActor *a, s32 map, f32 *out) {
    MapView *m = (MapView *)&D_00720AA0;
    s16 t;
    MapEnt *e;

    if (D_00720B18[0] == 0) {
        return 0;
    }
    e = m->tbl + a->map;
    a->scale = (f32)e->x;
    t = e->left;
    if (t == -1 && e->unk4C == -1 && e->z == -1) {
        return 0;
    }
    out[0] = a->zoom * (a->scale * ((*(f32 *)(D_00476E08 + map * 0x10E0) - (f32)t) / 100.0f));
    out[1] = a->zoom * (a->scale * ((*(f32 *)(D_00476E10 + map * 0x10E0) - (f32)e->z) / 100.0f));
    return 1;
}
#endif
