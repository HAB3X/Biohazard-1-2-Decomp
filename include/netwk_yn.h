#ifndef NETWK_YN_H
#define NETWK_YN_H
/* NETWK.BIN: the network settings overlay's work area, which D_0023C224 points at. The number editor's members
 * follow Monster Hunter 2's YnWork (mh2-decomp include/yn.h), 4 bytes later here; other members are named by offset. */

typedef struct ObYnWork {
    u8 unk00[0x1F];
    u8 unk1F;           /* 0x1F */
    s8 unk20;           /* 0x20 */
    s8 unk21;           /* 0x21 */
    u8 unk22[0x30 - 0x22];
    s32 unk30;          /* 0x30 */
    u8 unk34[0x40 - 0x34];
    s8 numDigitPos;     /* 0x40 */
    s8 numEditing;      /* 0x41 */
    u16 numBackup;      /* 0x42: the value before the edit */
    u16 *numTarget;     /* 0x44: the number being edited */
    u16 numStep;        /* 0x48: the digit being changed */
    u8 unk4A[0x4E - 0x4A];
    s8 unk4E;           /* 0x4E */
    u8 unk4F[0x1180 - 0x4F];
    u8 unk1180[0x1AEC0 - 0x1180];   /* 0x1180: the settings file's entries */
    s32 state;          /* 0x1AEC0: the main state machine, as MH2's YnWork.state */
} ObYnWork;

extern ObYnWork *D_0023C224;

/* One line of a settings screen's text: x = -1 centres it (func_005CCD50 gives the x). */
typedef struct YnLine {
    s16 x;
    s16 y;
    char *text;
} YnLine;

#endif
