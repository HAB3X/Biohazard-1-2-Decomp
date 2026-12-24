/* BOTH GAMES | include > menus_inventory_map_and_files_types.h */
#ifndef MENUS_INVENTORY_MAP_AND_FILES_TYPES_H
#define MENUS_INVENTORY_MAP_AND_FILES_TYPES_H

#include "common.h"
#include "ver.h"

/* A picture of the menu's textures. */
typedef struct {
    s32 page;           /* 0x00: which texture */
    u8 u;               /* 0x04: its place there and its size */
    u8 v;               /* 0x05 */
    u8 w;               /* 0x06 */
    u8 h;               /* 0x07 */
} AtlasEntry;

typedef struct {
    u8 unk0;
    u8 item;
    u16 id;
} Choice;

typedef struct {
    u8 *buf;            /* 0x00 */
    u8 *unk4;           /* 0x04 */
    u8 *body;           /* 0x08: the file's body (after a 0x10 header) */
    s32 unkC;           /* 0x0C */
    s32 unk10;
    s32 size;           /* 0x14 */
    u8 *end;            /* 0x18: 0x80 bytes cleared after the file */
} DoorData;

typedef struct {
    u8 unk0[0x78];
    s32 scroll;     /* 0x78 */
} ItemMsgBg;

typedef struct {
    u16 base;
    u16 count;
} NameRange;

typedef struct {
    s8 used;
    u8 pad[0x3B];
} Slot3C;

typedef struct {
    s16 id;
    s8 kind;
    s8 flip;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} UiSprite;

/* The files screen state (gMapScreen): the icon texture's stride and pixels and the packet cursor. */
typedef struct {
    u8 pad0[0x9C];
    s32 stride; /* 0x9C */
    u8 padA0[4];
    u8 *pixels; /* 0xA4 */
    u8 padA8[0xC0 - 0xA8];
    u32 *cursor; /* 0xC0 */
    u8 padC4[0xD0 - 0xC4];
    s32 ready; /* 0xD0 */
} FileWin;

/* One player's record (stride 0x10E0), seen at its flags word. */
typedef struct {
    u32 flags;
    u8 pad4[0x10E0 - 4];
} FlagsView;

/* A position on the screen. */
typedef struct {
    s16 x;
    s16 y;
} Pos16;

typedef struct {
    u8 pad0[0x14];
    u8 cur;
    u8 pad15[0x37 - 0x15];
    u8 curId;
    u8 pad38[0x58 - 0x38];
    u8 ids[0x10];
} MapViews;

/* A record of gPositionRecords (8 bytes): its top bit marks it in use, then an id and three halfwords. */
typedef struct {
    u8 flags;
    u8 id;
    s16 a;
    s16 b;
    s16 c;
} PositionRecord;

/* One marker entry (8 bytes); the map screen shows it once marked. */
typedef struct {
    u8 pad0[6];
    u8 marked; /* 0x06 */
    u8 pad7;
} MarkerEntry;

/* A group of marker entries: the number of entries and then the entries themselves. */
typedef struct {
    s32 count;
    MarkerEntry entries[1];
} MarkerGroup;

/* The loaded marker records: where the groups start and end. */
typedef struct {
    s32 loaded;
    MarkerGroup *end;    /* 0x04 */
    MarkerGroup *groups; /* 0x08 */
    u8 padC[0x0C];
    u8 *admitted;        /* 0x18 */
} MarkerTable;

/* The subtitle window: how long it is still shown, the glyph buffers of its two lines and their texts. */
typedef struct {
    s32 active;         /* 0x00 */
    u8 pad4[4];
    s32 timer;          /* 0x08 */
    u8 padC[0x20 - 0xC];
    s32 speakerGlyphs;  /* 0x20 */
    s32 textGlyphs;     /* 0x24 */
    char speaker[0x40]; /* 0x28 */
    char text[0x80];    /* 0x68 */
} TextWindowState;

/* One cell of the extra storage panel (stride 0x98). */
typedef struct {
    u8 flags;           /* 0x00: bit 0 filled, bit 7 marked */
    u8 pad1[0x48 - 1];
    u32 info;           /* 0x48 */
    u8 itemId;          /* 0x4C */
    u8 pad4D;
    s8 unk4E;
    s8 unk4F;
    u8 pad50[0x94 - 0x50];
    u8 *mark;           /* 0x94: bit 0 of its third byte marks the cell */
} StorageCell;

typedef struct {
    s16 head;
    s16 x;
    s16 y;
    s16 z;
} PosRecord;

typedef struct {
    u8 v;
    u8 pad[0x10DF];
} Byte10E0;

typedef struct {
    s32 loaded;
    u8 unk4[0x14];
    u8 *seen;
} MapSeen;

/* The header of the scene sound table: its entries start at the offset stored at 8. */
typedef struct {
    u8 pad0[8];
    s32 entries; /* 0x08 */
} SoundTable;

/* The item message window's background block (gFilesBackground). */
typedef struct {
    u8 pad0[0x30];
    s32 uvSlot;             /* 0x30: which of the slots is in use */
    u8 pad34[0x58 - 0x34];
    s32 slots[8];           /* 0x58 */
} BgBlock;

typedef struct {
    s32 active;       /* 0x00 */
    u8 pad04[0x1C];
    u32 tagA[2];      /* 0x20 */
    u32 *bufA[2];     /* 0x28 */
    s32 sideA;        /* 0x30 */
    u32 *curA;        /* 0x34 */
    u8 pad38[0x10];
    s32 pendingA;     /* 0x48 */
    s32 prevPendingA; /* 0x4C */
    u8 pad50[0x5C];
    u32 tagB[2];      /* 0xAC */
    u32 *bufB[2];     /* 0xB4 */
    s32 sideB;        /* 0xBC */
    u32 *curB;        /* 0xC0 */
    u8 padC4[0xC];
    s32 pendingB;     /* 0xD0 */
} MapDraw;

typedef struct {
    union {
        struct {
            u8 type;
            u8 id;
        };
        s16 head;
    };
    s16 x;
    s16 y;
    s16 z;
} PosPoolEntry;

typedef struct {
    u8 pad0[0x1C];
    u32 *clut;          /* 0x1C: the palettes after the image */
    u8 pad20[0x84 - 0x20];
    s32 sparkFrame;     /* 0x84 */
    u8 pad88[0x58C - 0x88];
    s32 tintSteps;      /* 0x58C: how many steps the tint takes, from the virus level */
    s32 virusLevel;     /* 0x590 */
} FileBgTint;

/* The item message window's work block (File 2 layout), named by offset. */
typedef struct ItemMsgWork {
    u8 pad000[0x30];
    s32 selected; /* 0x30: index into the table at 0x58 */
    u8 pad034[0x58 - 0x34];
    void *table[1]; /* 0x58 */
} ItemMsgWork;

/* One piece of the message window's frame handed to append_background_sprite (36 bytes). */
typedef struct ItemMsgPiece {
    s16 x; /* 0x00 */
    s16 y; /* 0x02 */
    u8 pad04[0x20 - 0x4];
    void *data; /* 0x20 */
} ItemMsgPiece;

/* A 12-byte draw record for the sprite and rectangle drawer; the popup sets only its position. */
typedef struct UiRect {
    s16 unk0; /* 0x00 */
    s16 unk2; /* 0x02 */
    s16 x; /* 0x04 */
    s16 y; /* 0x06 */
    f32 unk8; /* 0x08 */
} UiRect;

typedef struct UiPoint {
    s16 x;
    s16 y;
} UiPoint;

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

/* The map screen's image packet buffers (File 2 layout), named by offset. */
typedef struct {
    u8 pad0[4];
    s32 unk4;
    u8 pad8[0x14 - 8];
    s32 unk14;
    s32 unk18;
    u8 *unk1C;
    s32 unk20[2];
    s32 unk28[2];
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    s32 unk40;
    s32 unk44;
    u8 pad48[0x50 - 0x48];
    s32 unk50;
    u8 pad54[4];
    s32 unk58;
    s32 unk5C;
    s32 unk60;
    s32 unk64;
    s32 unk68;
} GsBuf;

/* A picture: its texture (gMenu's table at 0x32D4) and where in it. */
typedef struct {
    s32 tex;
    u8 u;
    u8 v;
    u8 w;
    u8 h;
} SpritePic;

typedef struct {
    u8 pad0[0x1E2];
    u16 room;           /* 0x1E2: the room the player is in */
    u8 pad1E4[VER(0xBA0, 0xBB8) - 0x1E4];
    u32 status;         /* 0xBA0 / 0xBB8: the actor's status bits */
    u8 padBA4[VER(0x10E0, 0x1100) - VER(0xBA4, 0xBBC)];
} PlayerRecord;


/* The item message window's state (gMapScreen). */
typedef struct {
    u8 pad0[0x10];
    s32 stride;         /* 0x10 */
    u8 pad14[0x18 - 0x14];
    u8 *pixels;         /* 0x18 */
    u8 pad1C[0x34 - 0x1C];
    u32 *cursor;        /* 0x34 */
    u8 pad38[0x48 - 0x38];
    s32 count;          /* 0x48 */
    u8 pad4C[0x50 - 0x4C];
    s32 yStep;          /* 0x50 */
    u8 pad54[0x58 - 0x54];
    s32 y;              /* 0x58 */
} ItemMsg;

/* A saved snapshot to copy back into gMapData's table, the 0x80-byte table at D_007209A8 and the position records. */
typedef struct {
    u32 len;
    void *src0;
    void *src1;
    void *src2;
} Restore;

#endif
