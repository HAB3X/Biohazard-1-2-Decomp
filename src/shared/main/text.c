/* Text tables: the title menus, the save files' descriptions, item names from the event list. */
#include "common.h"

extern u8 *D_00306654[];
extern char D_00308E30[];

extern char *D_00217870[];          /* menu labels */
extern char *D_002177F0[];
extern char *D_00217830[];
extern char **D_00217900[];         /* description lines of each save file */
extern char *D_0023A078[2];
extern u8 *D_00306650[];            /* (Options) the event list (evelist.dat) */
extern char D_00308F30[];           /* converted text */
s32 strlen(const char *s);

extern char *D_002180F0[90];        /* the extra characters' names */

#ifdef VERSION_F2
extern u8 D_003065CD[];             /* (Options) the language */
extern char **D_0021ECC0[];         /* per language: the extra characters' names */
#endif

extern char *D_002176F0[];

/* The event list's text is stored inverted: dst = each byte of src xor 0xFF, up to its end. */
void func_001BFFB0(u8 *src, char *dst) {
    s32 n = strlen((char *)src);
    s32 i;
    s32 c;

    for (i = 0; i < n; i++) {
        if ((c = *(s8 *)src) == 0) {
            break;
        }
        *dst = c ^ 0xFF;
        src++;
        dst++;
    }
    *dst = 0;
}

#ifdef VERSION_F2
extern u8 D_003065CD[];             /* (Options) the language */
extern char **D_0021EBE0[];         /* per language: menu labels */

char *func_001C0240(s32 n) {
    return D_0021EBE0[D_003065CD[0]][n];
}
#else
char *func_001C0240(s32 n) {
    return D_00217870[n];
}
#endif

#ifdef VERSION_F2
extern char **D_0021EB60[];         /* per language: the two strings */

char *func_001C0140(s32 n) {
    return D_0021EB60[D_003065CD[0]][n];
}
#else
extern char *D_00239FF8[2];

char *func_001C0140(s32 n) {
    return D_00239FF8[n];
}
#endif

char *func_001C0160(s32 n) {
    return D_00217830[n];
}

char **func_001C0260(s32 file) {
    return D_00217900[file];
}

char *func_001C0280(s32 n) {
    return D_0023A078[n];
}

/* An item's name: entry `item` of file `file` in the event list, converted for the font. */
char *func_001C02A0(s32 file, s32 item) {
    u8 *p = D_00306650[0];

    if (p == NULL) {
        return NULL;
    }
    p += file * 0x1000;
    p += item * 0x40;
    func_001BFFB0(p, D_00308F30);
    return D_00308F30;
}

/* Save description n's name (D_00306654 + n * 0x108 + 4), converted into D_00308E30. */
char *func_001C02F0(s32 n) {
    if (D_00306654[0] == 0) {
        return NULL;
    }
    func_001BFFB0(D_00306654[0] + n * 0x108 + 4, D_00308E30);
    return D_00308E30;
}

char *func_001C0180(s32 n) {
#ifdef VERSION_F2
    if (n < 0 || n >= 93) {
        return NULL;
    }
    return D_0021ECC0[D_003065CD[0]][n];
#else
    if (n < 0 || n >= 90) {
        return NULL;
    }
    return D_002180F0[n];
#endif
}

/* System message id's text. */
#ifdef VERSION_F2
extern char **D_0021EAE0[];         /* per language */
extern char **D_0021EB20[];
extern char **D_0021EBC0[];

char *func_001C0020(s32 id) {
    return D_0021EAE0[D_003065CD[0]][id];
}

char *func_001C0100(s32 n) {
    return D_0021EB20[D_003065CD[0]][n];
}

char *func_001C01C0(s32 n) {
    return D_0021EBC0[D_003065CD[0]][n];
}
#else
extern char *D_00217780[];
extern char *D_00217850[];

char *func_001C0020(s32 id) {
    return D_002176F0[id];
}

char *func_001C0100(s32 n) {
    return D_00217780[n];
}

char *func_001C01C0(s32 n) {
    return D_00217850[n];
}
#endif

char *func_001C0120(s32 n) {
    return D_002177F0[n];
}
