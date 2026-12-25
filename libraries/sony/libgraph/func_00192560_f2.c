// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libgraph > func_00192560_f2.c */
/* Sony's graphics library (libgraph): where and how large the picture is on the screen.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission):
   src/overlays/ntgui2eu/sdk/libcdvd/func_00192560.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef signed long long s64;
typedef unsigned long long u64;

struct sceGsDispEnv {
    u64 pmode;
    u64 smode2;
    u64 dispfb;
    u64 display;
    u64 bgcolor;
};

typedef struct {
    s16 nSInterlace;
    u16 wMode;
    s16 nSFrame_mode;
    s16 pad06;
    s32 pad08[2];
} GsVideoModeState;

extern const char D_0021A248[];

extern void *sceGsGetGParam(void);
extern int scePrintf(const char *, ...);
extern s32 checkModelVersion(void);
extern void _GetGsDxDyOffset(s32 mode, s32 *horizontal, s32 *vertical, s32 *display_width, s32 *display_height);

/* Fills in the settings that tell the graphics chip how to put a picture on the TV: its size, where it sits on the
   screen and how it is stretched. The game's screen set-up calls it through sceGsSetDefDBuff, once at start-up.
   In: `output`, the settings to fill; `pixel_storage_format`, the colour format; `width`, `height`, the picture's
   size; `horizontal_offset`, `vertical_offset`, a shift of the picture on the screen.
   Step map: (1) read the TV mode and the screen-position setting the console's owner chose; (2) set the common values;
   (3) work out the picture's place for NTSC, PAL or the 480-line progressive mode.
   Name: Sony's, from Pro Evolution Soccer 6's decomp.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libcdvd/func_00192560.c func_00192560
void sceGsSetDefDispEnv(struct sceGsDispEnv *output, s16 pixel_storage_format, s16 width, s16 height,
                        s16 horizontal_offset, s16 vertical_offset) {
    enum { GS_FRAME_MODE_FIELD = 0 };
    GsVideoModeState *video_mode_state;
    s32 kernel_horizontal;
    s32 kernel_vertical;
    s32 kernel_width;
    s32 kernel_height;
    s32 display_mode;
    s32 scale;
    s64 scaled_horizontal;
    u64 display_width;
    u16 interlace;
    u64 display_vertical;
    u64 progressive_width;
    /* Step 1. Get the current TV mode. For modes other than NTSC and PAL on a newer console, also read the
       screen-position adjustment kept in the console's settings; otherwise use none. */
    video_mode_state = sceGsGetGParam();
    if ((!(((u32)(video_mode_state->wMode - 2)) < 2)) && (checkModelVersion() != 0)) {
        _GetGsDxDyOffset((s16)video_mode_state->wMode, &kernel_horizontal, &kernel_vertical, &kernel_width,
                         &kernel_height);
    } else {
        kernel_height = 0;
        kernel_width = 0;
        kernel_vertical = 0;
        kernel_horizontal = 0;
    }
    /* Step 2. Common values. The graphics chip has two picture readers (display circuits) whose pictures can be
       blended; the setting 0x66 switches on only the second (its on-off bit 1 set, bit 0 for the first clear). Then
       the scan type: interlaced (the TV draws every other line on one pass and the lines between on the next) by
       field or by frame, or not interlaced. */
    display_mode = video_mode_state->wMode;
    interlace = video_mode_state->nSInterlace;
    output->pmode = 0x66;
    if (video_mode_state->nSInterlace != 0) {
        if (video_mode_state->nSFrame_mode == GS_FRAME_MODE_FIELD) {
            output->smode2 = 1;
        } else {
            output->smode2 = 3;
        }
    } else {
        output->smode2 = 2;
    }
    /* Where the picture is in the chip's memory: its colour format and its width in 64-dot units. */
    output->dispfb =
        (((u64)(pixel_storage_format & 15)) << 15) | (((u64)(((width + 63) >> 6) & 63)) << 9);
    /* Step 3, NTSC (mode 2). Across, the TV line is 2,560 of the chip's display-clock units wide, so the picture is
       stretched by a whole number to come close to that. Down is counted in TV lines. The picture's place is the
       standard starting point (636 units across; 50 lines down when interlaced, 25
       when not) plus the caller's shift. In frame mode the height is doubled. */
    if (((s16)display_mode) == 2) {
        if (((s16)interlace) == 1) {
            s32 scale;
            u64 value;
            scaled_horizontal = (s64)kernel_horizontal;
            scale = (width + 0x9ff) / width;
            display_vertical = ((u64)(((vertical_offset + kernel_vertical) + 0x32) & 0xfff)) << 12;
            display_width = ((u64)((s64)((scale * width) - 1))) << 32;
            scaled_horizontal = scaled_horizontal + 0x27c;
            scaled_horizontal = (scaled_horizontal + (horizontal_offset * scale)) & 0xfff;
            value = ((u64)((s64)(scale - 1))) << 23;
            if (video_mode_state->nSFrame_mode != GS_FRAME_MODE_FIELD) {
                display_width =
                    (value | display_width) |
                    (((u64)scaled_horizontal) | (((u64)((s64)((height * 2) - 1))) << 44));
            } else {
                display_width = (value | display_width) |
                                (((u64)scaled_horizontal) | (((u64)((s64)(height - 1))) << 44));
            }
            output->display = display_width | display_vertical;
        } else {
            s64 horizontal;
            u64 value;
            scale = (width + 0x9ff) / width;
            progressive_width = ((u64)((s64)((((width + 0x9ff) / width) * width) - 1))) << 32;
            value = (((s64)(((width + 0x9ff) / width) - 1)) << 23) | progressive_width;
            horizontal = ((s64)kernel_horizontal) + 0x27c;
            output->display = (value | (((horizontal + (horizontal_offset * scale)) & 0xfff) |
                                        (((s64)(height - 1)) << 44))) |
                              (((s64)(((vertical_offset + kernel_vertical) + 0x19) & 0xfff)) << 12);
        }
    /* Step 3, PAL (mode 3). The same sums with PAL's starting point (656 units across; 72 or 36 lines down). */
    } else if (((s16)display_mode) == 3) {
        if (((s16)interlace) == 1) {
            s32 scale;
            u64 value;
            scaled_horizontal = (s64)kernel_horizontal;
            scale = (width + 0x9ff) / width;
            display_vertical = ((u64)(((vertical_offset + kernel_vertical) + 0x48) & 0xfff)) << 12;
            display_width = ((u64)((s64)((scale * width) - 1))) << 32;
            scaled_horizontal = scaled_horizontal + 0x290;
            scaled_horizontal = (scaled_horizontal + (horizontal_offset * scale)) & 0xfff;
            value = ((u64)((s64)(scale - 1))) << 23;
            if (video_mode_state->nSFrame_mode != GS_FRAME_MODE_FIELD) {
                display_width =
                    (value | display_width) |
                    (((u64)scaled_horizontal) | (((u64)((s64)((height * 2) - 1))) << 44));
            } else {
                display_width = (value | display_width) |
                                (((u64)scaled_horizontal) | (((u64)((s64)(height - 1))) << 44));
            }
            output->display = display_width | display_vertical;
        } else {
            s64 horizontal;
            u64 value;
            scale = (width + 0x9ff) / width;
            progressive_width = ((u64)((s64)((((width + 0x9ff) / width) * width) - 1))) << 32;
            value = (((s64)(((width + 0x9ff) / width) - 1)) << 23) | progressive_width;
            horizontal = ((s64)kernel_horizontal) + 0x290;
            output->display = (value | (((horizontal + (horizontal_offset * scale)) & 0xfff) |
                                        (((s64)(height - 1)) << 44))) |
                              (((s64)(((vertical_offset + kernel_vertical) + 0x24) & 0xfff)) << 12);
        }
    /* Step 3, 480-line progressive (mode 0x50). The picture is centred in 720 dots and each dot is two units wide. */
    } else if (((s16)display_mode) == 0x50) {
        output->display =
            ((((((u64)((s64)(height - 1))) << 44) |
               (((u64)(((vertical_offset + kernel_vertical) + 0x23) & 0xfff)) << 12)) |
              0x800000ULL) |
             ((u64)((((s64)(((0x2d0 - width) / 2) * 2)) +
                     (((s64)kernel_horizontal) + (((s64)(horizontal_offset * 2)) + 0xe8))) &
                    0xfff))) |
            (((u64)((s64)((width * 2) - 1))) << 32);
    /* Any other mode is not supported: print a message for developers. */
    } else {
        /* @bug: the message prints the mode, but the call does not pass it. */
        scePrintf(D_0021A248 /* "sceGsDefDispEnv:Not support displaymode for 0x%x!!\n" */);
    }
    /* The colour shown outside the picture is black. */
    output->bgcolor = 0;
}
