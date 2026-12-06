/* NETWK.BIN: the network settings screens' dialogs, button legends and text rows.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/yn/ui2_nm.c.
 * The screen IDs and work offsets are Outbreak's; the #defines map MH1's names to the ones the asm uses. */
#define yn_button_font func_005CB390
#define yn_dialog_draw func_005CC1D0
#define yn_dialog_font_sub func_005CC2E0
#define yn_dialog_font_without_yesno func_005CC510
#define yn_dialog_font_once func_005CC5D0
#define yn_printf Yn_Print
#define yn_center_x func_005CCD50
#define yn_set_z forward_network_font_draw_order
#define yn_sprite_draw_sub func_005CD380
#define yn_hard_font_sub func_005CBA80
#define yn_id_pw_font_sub func_005CBCE0
#define yn_ipadrs_font_sub func_005CBE00
#define yn_dialog_font_setting func_005CC750
#define yn_port_font_sub func_005CBEF0
#define yn_connect_font_sub func_005CB870
#define yn_hard_more_font_sub func_005CBBA0
#include "common.h"
#include "netwk_yn.h"
#include "mh2/common.h"
#include "mh2/yn.h"

typedef struct DEVW {
    s32 state;          /* -1: no device in this slot; 1: ready */
    u8 unk04[0x10];
    char *name;
    char *vendor;
} DEVW;

extern char D_005FDC50[], D_005FDC70[], D_005FDC90[], D_005FDCB0[];  /* the text fields' labels */
extern char D_005FDD38[];   /* shown for an unusable entry */
extern char D_005FDD48[];   /* "%d.%s" */
extern char D_005FDD50[];   /* shown when the chosen entry is empty */
extern char D_005FDD68[];   /* the chosen entry's two strings */
extern char D_005FDDC0[];   /* "%d" */
extern char D_005FB9F0[];   /* shown for an unset field */
extern char D_005FDDC8[];   /* shown for a second name server left unset */
extern char D_005FDFB0[], D_005FDFD0[], D_005FDFF0[], D_005FE010[], D_005FE030[];   /* the summary's lines */
extern char D_005FE050[], D_005FE070[], D_005FE090[], D_005FE0B0[], D_005FE0D0[];
extern char *D_005EBD50[];  /* the kinds of connection */
void yn_dialog_font_ip_sub(char *dst, u8 *src);
extern u8 DeviceWork[];
extern char D_005FDD78[];   /* two strings joined: a device's name and vendor */
extern char D_005FDD80[];   /* shown when no user ID is set */
extern char D_005FDDA0[];   /* shown when no password is set */
int sprintf();
void str_outmode(u32 colour);
void sceNetcnfifConvAuthname(char *src, char *dst, s32 len);
int func_005CCDE0();        /* strlen */
char *strcpy();
char *yn_netcnf_search_usr_name(u8 *netcnf, u8 *entry);
void convert_three_byte_font_tokens_to_shifted_two_byte_codes(char *dst, char *src);
void yn_adname_font_sub(u8 *text, char *label, s16 x, s16 y, s32 w);
void func_005CB7B0(void);
void yn_hard_more_font_sub(void);
void func_005CBC20(void);
void func_005CC080(u8 *src, s32 n, s16 x, s16 y, s32 len);
void yn_connect_font_sub(void);
void yn_hard_font_sub(void);
void yn_id_pw_font_sub(void);
void yn_ipadrs_font_sub(u8 *ip, s16 x, s16 y);
void yn_port_font_sub(u16 *port, s16 x, s16 y);

extern char *D_005EBD30[];  /* the button legends */
extern YnLine *D_005EC740[];  /* the lines of each dialog */
extern s8 D_005EC830[];     /* how many lines each dialog has, counting its three buttons */

s16 yn_center_x(char *str, s32 w);
void yn_printf(s16 x, s16 y, char *text);
#ifdef VERSION_F2
void func_005C42D0(s16 x, s16 y, char *text);
#endif
void yn_set_z();
void yn_sprite_draw_sub(s32 part, s32 x, s32 y);
void yn_dialog_font_without_yesno(void);
void yn_dialog_font_once(s32 line);
void yn_dialog_font_setting(void);
void func_005CC450(void);
void func_005CC640(s32 sel);

// src: MH1 yn_button_font
void yn_button_font(void) {
    char **tbl = D_005EBD30;

    switch (D_0023C224->unk4B) {
    case 1:
        yn_printf(0x122, 0x190, tbl[0]);
        break;
    case 2:
        yn_printf(0xF6, 0x190, tbl[0]);
        yn_printf(0x17A, 0x190, tbl[1]);
        break;
    case 3:
        yn_printf(0xB2, 0x190, tbl[0]);
        yn_printf(0x122, 0x190, tbl[1]);
        yn_printf(0x192, 0x190, tbl[2]);
        break;
    case 4:
        yn_printf(0xB2, 0x190, tbl[0]);
        yn_printf(0x122, 0x190, tbl[1]);
        yn_printf(0x192, 0x190, tbl[3]);
        break;
    case 5:
        yn_printf(0x122, 0x190, tbl[4]);
        break;
    case 0:
    default:
        break;
    }
}

// src: MH1 yn_dialog_draw
void yn_dialog_draw(void) {
    switch ((u8)D_0023C224->unk4E) {
    case 2: case 5: case 6: case 7: case 8: case 9: case 11: case 12: case 13: case 14: case 15: case 19: case 20:
    case 21: case 22: case 23: case 25: case 27: case 28: case 29: case 30: case 31: case 32: case 33: case 34:
    case 36: case 42: case 43: case 44: case 45: case 46: case 47: case 50: case 51: case 52: case 54: case 56:
        yn_sprite_draw_sub(0x1B, 0, 0);
        break;
    case 1: case 3: case 4: case 10: case 24: case 26: case 48: case 49: case 53: case 55:
        yn_sprite_draw_sub(0x1B, 0, 0);
        yn_sprite_draw_sub(0x1A, 0, (s16)(-D_0023C224->unk1F * 30));
        break;
    case 16: case 17: case 18: case 37: case 38: case 39: case 40: case 41:
        yn_sprite_draw_sub(0x1B, 0, 0);
        if (D_0023C224->unk23 != 3) {
            yn_sprite_draw_sub(0x1A, 0, (s16)(-D_0023C224->unk1F * 30));
        }
        break;
    case 35:
        yn_sprite_draw_sub(0x1B, 0, 0);
        yn_sprite_draw_sub(0x1E, 0, 0x24);
        break;
    case 0:
        break;
    }
}

// src: MH1 yn_dialog_font_sub
void yn_dialog_font_sub(void) {
    yn_set_z(-0x10);
    switch ((u8)D_0023C224->unk4E) {
    case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 12: case 13: case 14: case 15: case 19: case 20:
    case 21: case 22: case 23: case 24: case 26: case 27: case 30: case 35: case 43: case 44: case 45: case 47:
    case 48: case 49: case 50: case 53: case 54: case 55: case 56:
        func_005CC450();
        break;
    case 8: case 31: case 46:
        func_005CC640(2);
        break;
    case 9: case 10:
        func_005CC640(0);
        break;
    case 11:
        func_005CC640(1);
        break;
    case 28: case 51:
        func_005CC640(0);
        break;
    case 29:
        func_005CC640(0);
        break;
    case 32:
        func_005CC640(0);
        break;
    case 33:
        func_005CC640(0);
        break;
    case 34:
        func_005CC640(0);
        break;
    case 52:
        func_005CC640(0);
        break;
    case 16: case 17: case 18: case 37: case 38: case 39: case 40: case 41:
        if (D_0023C224->unk23 == 3) {
            yn_dialog_font_without_yesno();
        } else {
            func_005CC450();
        }
        break;
    case 25:
        func_005CC450();
        yn_dialog_font_setting();
        break;
    case 36: case 42:
        yn_dialog_font_once(0);
        yn_dialog_font_once(1);
        if (D_0023C224->unk29 & 0x20) {
            yn_dialog_font_once(2);
        }
        break;
    case 0:
        break;
    }
    yn_set_z(-0x20);
}

#ifdef VERSION_F2   /* File 2 prints this with func_005C42D0 */
#undef yn_printf
#define yn_printf func_005C42D0
#endif
// src: MH1 yn_dialog_font_without_yesno
void yn_dialog_font_without_yesno(void) {
    YnLine *l = D_005EC740[(u8)D_0023C224->unk4E];
    s8 n = D_005EC830[(u8)D_0023C224->unk4E] - 3;
    s8 i;
    s16 x;

    for (i = 0; i < n; i++, l++) {
        x = l->x;
        if (x == -1) {
            x = yn_center_x(l->text, 0x16);
        }
        yn_printf(x, l->y, l->text);
    }
}
#ifdef VERSION_F2
#undef yn_printf
#define yn_printf Yn_Print
#endif

#ifdef VERSION_F2   /* File 2 prints this with func_005C42D0 */
#undef yn_printf
#define yn_printf func_005C42D0
#endif
// src: MH1 yn_dialog_font_once
void yn_dialog_font_once(s32 line) {
    YnLine *l = D_005EC740[(u8)D_0023C224->unk4E];
    s16 x;

    l += line;
    x = l->x;
    if (x == -1) {
        x = yn_center_x(l->text, 0x16);
    }
    yn_printf(x, l->y, l->text);
}
#ifdef VERSION_F2
#undef yn_printf
#define yn_printf Yn_Print
#endif

// src: MH1 yn_hard_font_sub
void yn_hard_font_sub(void) {
    char text[0x100];
    s32 i;
    s32 line = 0;
    s32 ready = 0;
    DEVW *d;

    str_outmode(0x80808080);
    for (i = 0; i < 35; i++) {
        d = &((DEVW *)DeviceWork)[i];
        if (d->state != -1) {
            if (d->state == 1) {
                str_outmode(0x80808080);
            } else {
                str_outmode(0x80404040);
            }
            if (d->state == 1 && ready >= D_0023C224->unk1D) {
                sprintf(text, D_005FDD78, d->name, d->vendor);
                yn_printf(0x65, line * 0x1C + 0xC4, text);
                line++;
            }
            ready++;
        }
    }
    str_outmode(0x80808080);
}

// src: MH1 yn_id_pw_font_sub
void yn_id_pw_font_sub(void) {
    char shown[0x40];
    char name[0x40];
    s32 i;
    s32 n;

    if (((u8 *)D_0023C224)[0x4BC] == 0) {
        yn_printf(0x115, 0xC4, D_005FDD80);
    } else {
        sceNetcnfifConvAuthname((char *)D_0023C224 + 0x4BC, name, 0x20);
        Yn_CopyForPrint(shown, (u8 *)name, 0x18);
        yn_printf(0x115, 0xC4, shown);
    }
    if (((u8 *)D_0023C224)[0x6BC] == 0) {
        yn_printf(0x115, 0xFC, D_005FDDA0);
    } else {
        n = func_005CCDE0((char *)D_0023C224 + 0x6BC);
        if (n > 0x18) {
            for (i = 0x15; i >= 0; i--) {
                shown[i] = '*';
            }
            shown[0x18] = 0;
            shown[0x16] = '.';
            shown[0x17] = '.';
        } else {
            for (i = 0; i < n; i++) {
                shown[i] = '*';
            }
            shown[i] = 0;
        }
        yn_printf(0x115, 0xFC, shown);
    }
}

/* The four numbers of an address, each in three columns with leading blanks, separated by dots. */
// src: MH1 yn_ipadrs_font_sub
void yn_ipadrs_font_sub(u8 *ip, s16 x, s16 y) {
    char text[0x40];
    s32 i;
    char *p = text;
    s32 v;
    u8 hundreds;
    u8 tens;
    u8 ones;

    for (i = 0; i < 4; i++) {
        v = *ip++;
        tens = v / 10 % 10;
        ones = v % 10;
        hundreds = v / 100;
        if (hundreds == 0) {
            *p++ = ' ';
            if (tens == 0) {
                *p++ = ' ';
            } else {
                *p++ = tens + '0';
            }
        } else {
            *p++ = hundreds + '0';
            *p++ = tens + '0';
        }
        p[0] = ones + '0';
        p[1] = '.';
        p[2] = ' ';
        p += 3;
    }
    p[-2] = 0;
    yn_printf(x, y, text);
}

// src: MH1 yn_port_font_sub
void yn_port_font_sub(u16 *port, s16 x, s16 y) {
    s8 d[8];
    char text[0x48];
    s32 i;
    s32 div;
    s32 started;
    s32 count;
    s32 j;
    s32 n;

    started = 0;
    div = 10000;
    for (i = 0, count = 0; i < 5; i++) {
        d[i] = (*port / div) % 10;
        div = div / 10;
        if (d[i] != 0) {
            started = 1;
        }
        if (started != 0) {
            count++;
        }
    }
    if (count == 0) {
        count++;
    }
    if (D_0023C224->numEditing == 0 || D_0023C224->numTarget != port) {
        n = 0x12 - count;
        for (i = 0; i < n; i++) {
            text[i] = ' ';
        }
        sprintf(text + n, D_005FDDC0, *port);
    } else {
        for (i = 12; i >= 0; i--) {
            text[i] = ' ';
        }
        n = 13;
        for (j = 0; j < 5; j++) {
            text[n++] = d[j] + '0';
        }
        text[n] = 0;
    }
    yn_printf(x, y, text);
}

/* The rows of the connection settings list, and the entry in use. */
// src: MH1 yn_connect_font_sub
void yn_connect_font_sub(void) {
    char name[0x100];
    char text[0x100];
    char *found;
    s32 i;

    str_outmode(0x80808080);
    for (i = 0; i < 2; i++) {
        if (D_0023C224->unk1E + i >= D_0023C224->unk24) {
            break;
        }
        if (D_0023C224->entries[D_0023C224->unk14 + i].id == -1) {
            str_outmode(0x80000080);
        } else if (D_0023C224->entries[D_0023C224->unk14 + i].state == 2) {
            str_outmode(0x80404040);
        }
        found = yn_netcnf_search_usr_name((u8 *)D_0023C224 + 0x1180,
                                          (u8 *)D_0023C224 + (D_0023C224->unk14 + i) * 0x1340 + 0xAF00);
        if (found == 0 || D_0023C224->entries[D_0023C224->unk14 + i].state == 2) {
            str_outmode(0x80000080);
            strcpy(name, D_005FDD38);
        } else {
            Yn_CopyForPrint(text, (u8 *)found, 0x2C);
            convert_three_byte_font_tokens_to_shifted_two_byte_codes(name, text);
        }
        sprintf(text, D_005FDD48, (i + 1) + D_0023C224->unk14, name);
        yn_printf(0x2C, i * 0x1A + 0xCC, text);
        str_outmode(0x80808080);
    }
    if (D_0023C224->unk10 >= 2) {
        if (D_0023C224->entries[D_0023C224->unk13].state == 0) {
            strcpy(name, D_005FDD50);
        } else {
            sprintf(name, D_005FDD68, D_0023C224->entries[D_0023C224->unk13].name,
                    D_0023C224->entries[D_0023C224->unk13].vendor);
        }
        yn_printf(0x2C, 0x109, name);
    }
}

void func_005CB510(void) {
    s32 n;
    s32 i;

    switch (D_0023C224->unk4D) {
    case 1:
        yn_connect_font_sub();
        func_005CB7B0();
        break;
    case 3: case 4: case 5: case 6: case 21:
        func_005CBC20();
        func_005CB7B0();
        break;
    case 7:
        func_005CB7B0();
        yn_hard_font_sub();
        break;
    case 9:
        func_005CB7B0();
        yn_id_pw_font_sub();
        break;
    case 11:
        yn_ipadrs_font_sub((u8 *)D_0023C224 + 0xABC, 0x157, 0xC4);
        yn_ipadrs_font_sub((u8 *)D_0023C224 + 0xAC0, 0x157, 0xE0);
        yn_ipadrs_font_sub((u8 *)D_0023C224 + 0xAC4, 0x157, 0xFC);
        func_005CB7B0();
        break;
    case 13:
        yn_ipadrs_font_sub((u8 *)D_0023C224 + 0xAC8, 0x157, 0xC4);
        yn_ipadrs_font_sub((u8 *)D_0023C224 + 0xACC, 0x157, 0xFC);
        func_005CB7B0();
        break;
    case 14:
        yn_adname_font_sub((u8 *)D_0023C224 + 0x8BC, D_005FDC50, 0x115, 0xE0, 0x18);
        func_005CB7B0();
        break;
    case 15:
        yn_adname_font_sub((u8 *)D_0023C224 + 0xAD0, D_005FDC70, 0x115, 0xE0, 0x18);
        func_005CB7B0();
        break;
    case 16: case 17: case 18:
        for (i = 0; i < 3; i++) {
            n = D_0023C224->unk1E + i;
            if (n < D_0023C224->unk24) {
                func_005CC080((u8 *)yn_netcnf_search_usr_name((u8 *)D_0023C224 + 0x1180,
                                                              (u8 *)D_0023C224 + n * 0x1340 + 0xAF00),
                              n, 0x65, i * 0x1C + 0xC4, 0x26);
            }
        }
        func_005CB7B0();
        break;
    case 23:
        yn_adname_font_sub((u8 *)D_0023C224 + 0xED8, D_005FDC90, 0x157, 0xBA, 0x12);
        yn_adname_font_sub((u8 *)D_0023C224 + 0xFD8, D_005FDCB0, 0x157, 0xEA, 0x12);
        yn_port_font_sub((u16 *)((u8 *)D_0023C224 + 0xED4), 0x157, 0xD2);
        yn_port_font_sub((u16 *)((u8 *)D_0023C224 + 0xED6), 0x157, 0x102);
        func_005CB7B0();
        break;
    case 24:
        yn_hard_more_font_sub();
        func_005CB7B0();
        break;
    default:
    case 2: case 8: case 10: case 12: case 19: case 20: case 22:
        func_005CB7B0();
        break;
    case 0:
        break;
    }
}

/* The summary of the chosen connection settings: its name, kind, login or addresses. */
// src: MH1 yn_dialog_font_setting
void yn_dialog_font_setting(void) {
    char raw[0x200];
    char text[0x200];
    YnEntry *e;
    NetcnfData *config;
    s32 kind;
    s32 y;

    y = 0x82;
    e = &D_0023C224->entries[D_0023C224->unk13];
    config = (NetcnfData *)e->config;
    if (e->state == 1) {
        sprintf(raw, D_005FDFB0, e->name, e->vendor);
        Yn_CopyForPrint(text, (u8 *)raw, 0x2E);
    } else {
        str_outmode(0x80000080);
        strcpy(text, D_005FDFD0);
    }
    str_outmode(0x80808080);
    yn_printf(0x44, y, text);
    y += 0x19;
    if (config != 0 && e->state == 1) {
        switch (config->phyConfig) {
        case 1:
            kind = 0;
            break;
        case 2:
            kind = 1;
            break;
        case 3:
            kind = 2;
            break;
        case 5:
            kind = 3;
            break;
        case 6:
            kind = 4;
            break;
        }
        sprintf(raw, D_005FDFF0, D_005EBD50[kind]);
        Yn_CopyForPrint(text, (u8 *)raw, 0x2C);
        yn_printf(0x44, y, text);
        y += 0x19;
        if (config->pppoe == 1) {
            Yn_CopyForPrint(raw, (u8 *)config->authName, 0x1C);
            sceNetcnfifConvAuthname(raw, text, 0x100);
            sprintf(raw, D_005FE010, text);
            yn_printf(0x44, y, raw);
            y += 0x19;
        } else if (config->dhcp == 1) {
            if (config->dhcpHostname[0] == 0) {
                strcpy(raw, D_005FB9F0);
            } else {
                Yn_CopyForPrint(raw, (u8 *)config->dhcpHostname, 0x1C);
            }
            sprintf(text, D_005FE030, raw);
            yn_printf(0x44, y, text);
            y += 0x19;
        } else if (config->address[0] != 0) {
            yn_dialog_font_ip_sub(text, (u8 *)config->address);
            sprintf(raw, D_005FE050, text);
            yn_printf(0x44, y, raw);
            y += 0x19;
            yn_dialog_font_ip_sub(text, (u8 *)config->netmask);
            sprintf(raw, D_005FE070, text);
            yn_printf(0x44, y, raw);
            y += 0x19;
            yn_dialog_font_ip_sub(text, (u8 *)config->gateway);
            sprintf(raw, D_005FE090, text);
            yn_printf(0x44, y, raw);
            y += 0x19;
        }
        if (config->dns1Address[0] == 0) {
            strcpy(raw, D_005FB9F0);
        } else {
            yn_dialog_font_ip_sub(raw, (u8 *)config->dns1Address);
        }
        sprintf(text, D_005FE0B0, raw);
        yn_printf(0x44, y, text);
        if (config->dns2Address[0] == 0) {
            if (config->dns1Address[0] == 0) {
                strcpy(raw, D_005FB9F0);
            } else {
                strcpy(raw, D_005FDDC8);
            }
        } else {
            yn_dialog_font_ip_sub(raw, (u8 *)config->dns2Address);
        }
        sprintf(text, D_005FE0D0, raw);
        yn_printf(0x44, y + 0x19, text);
    }
}
