/* Loading the code overlays (PROG/*.BIN). Each starts with a Metrowerks "MWo3" header and is linked
   to run at a fixed address; three ranges are shared: 0x540000 (DEMO, GAME, NETWK), 0x6C0000
   (NETDNAS, NETHTTP) and 0x820000 (EDITOR, NETAQ, SINGLE). GAME is big enough to cover 0x6C0000 too. */
#include "cri.h"
#include "sce.h"
#include "ps2mem.h"

typedef struct {
    u32 magic;          /* 0x00: "MWo3" */
    u32 id;             /* 0x04 */
    u32 load;           /* 0x08: where it runs (the header is part of the image) */
    u32 textSize;       /* 0x0C */
    u32 dataSize;       /* 0x10 */
    u32 bssSize;        /* 0x14 */
    u32 end;            /* 0x18: end of text and data */
    u32 sinitEnd;       /* 0x1C */
    char name[0x20];    /* 0x20 */
} OvlHeader;

void MWo3_Init(void *image, s32 size);   /* Metrowerks runtime: clears bss, runs static initialisers */

#ifdef VERSION_F2
#define D_00239F30 D_002493B0
#define D_00239F34 D_002493B4
#define D_00239F38 D_002493B8
#define D_002136F0 D_00217740
extern const char D_0022A798[];    /* "BIN\\%d.DAT": File 2 names its overlays by number */
int sprintf(char *buf, const char *format, ...);
#endif
extern const char *D_002136C0[];   /* overlay file names */
extern u32 D_002136F0[];           /* where each is read to */
extern s8 D_00239F30;              /* overlay at 0x540000, -1 none */
extern s8 D_00239F34;              /* overlay at 0x820000 */
extern s8 D_00239F38;              /* overlay at 0x6C0000 */
void apply_overlay_patch(s32 id);        /* apply the patches downloaded for overlay `id` */
extern u8 D_0030665A[];     /* (Options) overlay to come back to */

/* Copy a loaded overlay to where it runs and start it. */
s32 load_mwo_image_and_init(OvlHeader *h) {
    s32 size;
    u32 load;

    if ((h->magic & 0xFFFFFF) != 0x6F574D) {   /* "MWo" */
        return 0;
    }
    load = h->load;
    size = h->end - load;
    if (size <= 0) {
        return 0;
    }
    memcpy(PS2_RAM(load), h, size);
    MWo3_Init(PS2_RAM(load), size);
    return 1;
}

/* Read a whole file from the disc into buf. */
s32 read_whole_file_polled(const char *name, void *buf) {
    char path[0x800];
    ADXF adxf;

    strcpy(path, name);
    while ((adxf = ADXF_Open(path, NULL)) == NULL) {
    }
    ADXF_ReadNw(adxf, ADXF_GetFsizeSct(adxf), buf);
    while (ADXF_GetStat(adxf) != 3) {
    }
    ADXF_Close(adxf);
    return 1;
}

#ifdef VERSION_F2
/* Loads the program overlay with the given number into its slot, or clears the slot records for 0. */
void load_overlay(u32 ovl) {
    s8 *slot;
    void *buf;
    s32 ok;
    char path[0x20];

    switch (ovl) {
    case 0:
        D_00239F30 = -1;
        D_00239F34 = -1;
        D_00239F38 = -1;
        break;
    case 1:
    case 2:
    case 3:
        slot = &D_00239F30;
        if (ovl == D_00239F30) {
            return;
        }
        if (ovl == 2) {
            D_00239F38 = -1;
        }
        break;
    case 4:
    case 6:
        /* not while GAME covers its range */
        if (D_00239F30 != 3 && D_00239F30 != 1 && D_00239F30 != -1) {
            return;
        }
        slot = &D_00239F38;
        break;
    case 5:
        /* NETHTTP: only with NETWK */
        if (D_00239F30 != 3) {
            return;
        }
        slot = &D_00239F38;
        break;
    case 7:
    case 8:
    case 9:
        slot = &D_00239F34;
        if (ovl == D_00239F34) {
            return;
        }
        break;
    }
    buf = PS2_RAM(D_002136F0[ovl]);
    sprintf(path, D_0022A798, ovl);
    if (read_whole_file_polled(path, buf) != 0) {
        ok = load_mwo_image_and_init(buf);
        apply_overlay_patch(ovl + 1);
        if (ovl != 0 && ok == 1) {
            *slot = ovl;
        }
    }
}
#else
/* Loads the program overlay with the given number into its slot, or clears the slot records for 0. */
void load_overlay(u32 ovl) {
    s8 *slot;
    void *buf;
    s32 ok;

    switch (ovl) {
    case 0:
        D_00239F30 = -1;
        D_00239F34 = -1;
        D_00239F38 = -1;
        break;
    case 1:
    case 2:
    case 3:
        slot = &D_00239F30;
        if (ovl == D_00239F30) {
            return;
        }
        if (ovl == 2) {
            D_00239F38 = -1;
        }
        break;
    case 4:
        /* NETDNAS: not while GAME covers its range */
        if (D_00239F30 != 3 && D_00239F30 != 1 && D_00239F30 != -1) {
            return;
        }
        slot = &D_00239F38;
        break;
    case 5:
        /* NETHTTP: only with NETWK */
        if (D_00239F30 != 3) {
            return;
        }
        slot = &D_00239F38;
        break;
    case 6:
    case 7:
    case 8:
        slot = &D_00239F34;
        if (ovl == D_00239F34) {
            return;
        }
        break;
    }
    buf = PS2_RAM(D_002136F0[ovl]);
    if (read_whole_file_polled(D_002136C0[ovl], buf) != 0) {
        ok = load_mwo_image_and_init(buf);
        apply_overlay_patch(ovl + 1);
        if (ovl != 0 && ok == 1) {
            *slot = ovl;
        }
    }
}
#endif

/* Loads SINGLE.BIN/NETAQ.BIN's slot (overlay 4). */
void load_overlay_4_and_record(void) {
    load_overlay(4);
    D_0030665A[0] = 4;
}

/* Loads overlay 5 and records it as the current one. */
void load_overlay_5_and_record(void) {
    load_overlay(5);
    D_0030665A[0] = 5;
}
