// cc: ee-gcc2.9-991111 -O2 -G0
/* main: Sony and C runtime library code (mc2fat). */
#define _sceMcFatGetNextClust func_00182B88
#define _sceMcFatReadFatData func_00182A70

int _sceMcFatReadFatData(int idx, int n, int *err);
int _sceMcFatGetNextClust(int idx, int n, int *err);

extern char D_00512B88_66A0[] __asm__("D_00512B88");
extern char *D_00512B80_66A0 __asm__("D_00512B80");

typedef struct MC2Port_6808 { char cwd[0x898]; } MC2Port_6808;
extern MC2Port_6808 D_00513490_6808[] __asm__("D_00513490");

typedef struct MC2Cache69A0_69A0 { int buf[0x200]; int f800; int f804; char cwd[0x80]; int f888; int f88C; int f890; int f894; } MC2Cache69A0_69A0;
extern MC2Cache69A0_69A0 D_00512C88_69A0[] __asm__("D_00512C88");

typedef struct MC2Cache_6A00 { int buf[0x200]; int f800; int f804; char cwd[0x8C]; int f894; } MC2Cache_6A00;
typedef struct MC2Super_6A00 { char pad[0x50]; int ifc[0x4D]; } MC2Super_6A00;
extern MC2Cache_6A00 D_00512C88_6A00[] __asm__("D_00512C88");
extern MC2Super_6A00 D_0048BD90_6A00[] __asm__("D_0048BD90");

typedef struct MC2Cache_6B28 { int buf[0x100]; int buf2[0x100]; int f800; int f804; char cwd[0x8C]; int f894; } MC2Cache_6B28;
extern MC2Cache_6B28 D_00512C88_6B28[] __asm__("D_00512C88");

typedef struct MC2Cache_6BB0 { int buf[0x100]; int buf2[0x100]; int f800; int f804; char cwd[0x8C]; int f894; } MC2Cache_6BB0;
extern MC2Cache_6BB0 D_00512C88_6BB0[] __asm__("D_00512C88");

/* merge_units: end func_002B6BB0 */
/* merge_units: begin func_002B6D20 */
// src: SYPHON src/lib/mc2fat/mc2fat.c _sceMcFatGetNextClust
int _sceMcFatGetNextClust(int idx, int n, int *err) {
    int v = _sceMcFatReadFatData(idx, n, err);
    if (v == 0x7FFFFFFF) *err = 0x81019002;
    return v;
}

typedef struct MC2Cache_6D60 { int buf[0x100]; int buf2[0x100]; int f800; int f804; char cwd[0x8C]; int f894; } MC2Cache_6D60;
extern MC2Cache_6D60 D_00512C88_6D60[] __asm__("D_00512C88");

typedef struct MC2Cache_6EA8 { int buf[0x100]; int buf2[0x100]; int f800; int f804; char cwd[0x88]; int f890; int f894; } MC2Cache_6EA8;
typedef struct MC2Super_6EA8 { char pad[0x170]; int f170; char pad2[0x10]; } MC2Super_6EA8;
extern MC2Cache_6EA8 D_00512C88_6EA8[] __asm__("D_00512C88");
extern MC2Super_6EA8 D_0048BD90_6EA8[] __asm__("D_0048BD90");

typedef struct MC2Cache_6FF0 { int buf[0x100]; int buf2[0x100]; int f800; int f804; char cwd[0x88]; int f890; int f894; } MC2Cache_6FF0;
typedef struct MC2Super_6FF0 { char pad[0x170]; int f170; char pad2[0x10]; } MC2Super_6FF0;
extern MC2Cache_6FF0 D_00512C88_6FF0[] __asm__("D_00512C88");
extern MC2Super_6FF0 D_0048BD90_6FF0[] __asm__("D_0048BD90");

typedef struct MC2Ent_70C8 { char d[0x200]; } MC2Ent_70C8;
extern MC2Ent_70C8 D_00513DC0_70C8[] __asm__("D_00513DC0");

typedef struct MC2Cache_7360 { int buf[0x100]; int buf2[0x100]; int f800; int f804; char cwd[0x80]; int f888; int f88C; int f890; int f894; } MC2Cache_7360;
typedef struct MC2Super_7360 { char magic[0x1C]; char ver[0x14]; int f30; int f34; int f38; int f3C; char pad[0x130]; int f170; char pad2[0x10]; } MC2Super_7360;
extern MC2Cache_7360 D_00512C88_7360[] __asm__("D_00512C88");
extern MC2Super_7360 D_0048BD90_7360[] __asm__("D_0048BD90");

typedef struct MC2Cache_7718 { int buf[0x100]; int buf2[0x100]; int f800; int f804; char cwd[0x80]; int f888; int f88C; int f890; int f894; } MC2Cache_7718;
typedef struct MC2Super_7718 {
    char magic[0x1C];
    char ver[0xC];
    unsigned short pagesize;
    unsigned short ppc;
    unsigned short ppb;
    unsigned short f2E;
    int cpc;
    int alloc_off;
    int alloc_end;
    int root;
    int bb1;
    int bb2;
    int f48;
    int f4C;
    int ifc[32];
    int bad[32];
    unsigned char type;
    unsigned char flags;
    unsigned short f152;
    int clsize;
    int fpc;
    int cpb;
    int form;
    int f164;
    int f168;
    int f16C;
    int maxalloc;
    int f174;
    int f178;
    int f17C;
    int f180;
} MC2Super_7718;
typedef struct MCDate_7718 { unsigned char zero, sec, min, hour, day, month; unsigned short year; } MCDate_7718;
typedef struct MCEnt_7718 { unsigned short mode, pad; int size; MCDate_7718 created; int cl, index; MCDate_7718 modified; int f20; char pad24[0x1C]; short name[0x10]; char rest[0x1A0]; } MCEnt_7718;
extern MC2Cache_7718 D_00512C88_7718[] __asm__("D_00512C88");
extern MC2Super_7718 D_0048BD90_7718[] __asm__("D_0048BD90");
extern MCEnt_7718 D_00513DC0_7718[] __asm__("D_00513DC0");

typedef struct MC2Cache_8070 { int buf[0x100]; int buf2[0x100]; int f800; int f804; char cwd[0x84]; int f88C; int f890; int f894; } MC2Cache_8070;
extern MC2Cache_8070 D_00512C88_8070[] __asm__("D_00512C88");

typedef struct E2B8188_8188 { int x; char pad[0x894]; } E2B8188_8188;
extern E2B8188_8188 D_00513514_8188[] __asm__("D_00513514");

typedef struct MC2Super_84E0 { char pad[0x3C]; int f3C; char pad2[0x144]; } MC2Super_84E0;
extern MC2Super_84E0 D_0048BD90_84E0[] __asm__("D_0048BD90");

typedef struct MC2Ent_8928 { char d[0x200]; } MC2Ent_8928;
extern MC2Ent_8928 D_00513DC0_8928[] __asm__("D_00513DC0");

extern unsigned short D_00513DC0_8AE8[] __asm__("D_00513DC0");

typedef struct MCDate_8C10 { unsigned char b[8]; } MCDate_8C10;
typedef struct MCName_8C10 { char b[32]; } MCName_8C10;
typedef struct MCEnt_8C10 {
    unsigned short mode, pad;
    int size;
    MCDate_8C10 created;
    int cl, index;
    MCDate_8C10 modified;
    int f20;
    char pad24[0x1c];
    MCName_8C10 name;
    char rest[0x1a0];
} MCEnt_8C10;
extern MCEnt_8C10 D_00513DC0_8C10[] __asm__("D_00513DC0");

typedef struct MCDate_9108 { unsigned char zero,sec,min,hour,day,month; unsigned short year; } MCDate_9108;
typedef struct MCName_9108 { char b[32]; } MCName_9108;
typedef struct MCEnt_9108 { unsigned short mode,pad; int size; MCDate_9108 created; int cl,index; MCDate_9108 modified; int f20; char pad24[0x1c]; MCName_9108 name; char rest[0x1a0]; } MCEnt_9108;
extern struct Tail3_9108 { short a; signed char b; };
extern MCEnt_9108 D_00513DC0_9108[] __asm__("D_00513DC0");

extern char D_00513DC0_96D0[] __asm__("D_00513DC0");

extern char D_00513DC0_98D0[] __asm__("D_00513DC0");

typedef struct MCPortTail_9F10 { int busy; char pad[0x894]; } MCPortTail_9F10;
extern MCPortTail_9F10 D_00513518_9F10[] __asm__("D_00513518");

typedef struct MC2Port_A110 { char cwd[0x898]; } MC2Port_A110;
extern MC2Port_A110 D_00513490_A110[] __asm__("D_00513490");

typedef struct MCDate_A220 { unsigned char zero, sec, min, hour, day, month; unsigned short year; } MCDate_A220;
typedef struct MCEnt_A220 {
    unsigned short mode, pad; int size; MCDate_A220 created; int cl; int index; MCDate_A220 modified;
    int f20; char pad24[0x1C]; char name[0x20]; char rest[0x1A0];
} MCEnt_A220;
typedef struct E2BA220_A220 { int x; char pad[0x894]; } E2BA220_A220;
extern E2BA220_A220 D_00513514_A220[] __asm__("D_00513514");
extern MCEnt_A220 D_00513DC0_A220[] __asm__("D_00513DC0");

typedef struct E2BA790_A790 { int x; char pad[0x894]; } E2BA790_A790;
extern E2BA790_A790 D_00513514_A790[] __asm__("D_00513514");

#include "syphon/types.h"

extern char D_005141C0_A9E8[] __asm__("D_005141C0");
